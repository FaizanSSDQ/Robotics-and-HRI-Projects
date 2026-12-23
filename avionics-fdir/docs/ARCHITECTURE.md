# Architecture

## Layers

```
fdir.c        one redundant set: 3 channels, monitors, vote          (no knowledge of sensors)
fdir_ana.c    analytical references: baro-inertial altitude, tilt rate (no knowledge of voting)
fdir_unit.c   the avionics unit: gyro, accel and baro sets wired to their references,
              default configurations, a flat API over a static pool   (for ctypes / other languages)
fdir_ros      ROS 2 node over the flat API; sensor simulator node
```

`fdir.c` is generic: a set has a dimension (1 to 3 axes), a physical range, a miscompare
threshold, a persistence time, a stale timeout, stuck-monitor settings, an analytical
threshold and a tie-break margin (`fdir_cfg_t`). The unit layer fills those in per sensor
(`fdir_default_cfg`): ±2000 °/s gyros, ±16 g accelerometers, barometric altitude.

## One step of a set (`fdir_step`)

1. **Availability.** A channel with no sample within `timeout_s` leaves the vote at once and
   counts toward a STALE latch. A sample outside the range (or NaN / Inf) leaves the vote and
   counts toward a RANGE latch.
2. **Miscompare** (three in the vote). Distance of each channel from the per-axis median,
   largest axis. Above `threshold`, the persistence counter goes up; otherwise down.
3. **Stuck.** A channel that has not moved by `stuck_tol` for `stuck_s` while the vote has
   moved by `stuck_activity` latches STUCK. "While the vote moves" matters: in a steady hover
   a good barometer can look frozen.
4. **Vote.** Median (3), mean (2), the channel (1), hold last (0).
5. **Two left, disagreeing.** Both channels' distance from the analytical reference is
   integrated while they disagree. After the persistence time, the further one is latched
   (MISCOMPARE | ANALYTICAL) if it is `ana_margin` times further than the other, and the
   reference was available for at least half the persistence time. Otherwise: UNISOLATED, keep
   the mean, keep integrating.
6. **One left.** The analytical monitor runs on it: far from the reference for the persistence
   time → latched, set FAILED, last value held.

### Persistence: up and down, not reset

A counter that resets on the first good sample never latches an intermittent fault (one that
is bad 60 % of the time). Here the counter goes up by `dt` while the condition holds and down
by `dt` while it does not, clamped at zero; the channel latches when it reaches
`persist_s`. A fault that is present more than half the time latches eventually; noise that
crosses the threshold now and then does not.

## Analytical references (`fdir_ana.c`)

**Baro-inertial altitude.** States: altitude `h`, vertical speed `v`, accelerometer bias `b`.

```
predict   h += v dt,   v += (a_z - b) dt
correct   e = baro - h;   h += 3w e dt,   v += 3w² e dt,   b -= w³ e dt      (w = 0.5 rad/s)
```

The three gains place all three poles at `-w`. It runs on the voted vertical acceleration and
the voted baro altitude, but **corrects only while the baro vote can be trusted**: three
channels, one channel, or two that agree (low-passed spread under a quarter of the threshold).
While two baros disagree it coasts on the accelerometer, and after 5 s of coasting it is
withdrawn (NaN), because its error by then is as large as the faults it should judge.

**Tilt rate.** The gravity direction in the body frame, from the voted accelerometer, rotates
with the body: `dĝ/dt = −ω × ĝ`. Its rate gives the roll and pitch rates (not yaw: yaw does not
move gravity in the body frame). Valid only while |f| is within 5 % of g, i.e. the vehicle is
not accelerating; otherwise NaN.

## Tuning decisions (with the campaign numbers behind them)

| Setting | Value | Why |
|---|---|---|
| Gyro miscompare threshold | 0.15 rad/s | The sweep had no false latch even at 0.05; real vibration is worse than the model, so a 3× margin over the model's worst vibration + noise. Catches 0.2 rad/s. |
| Persistence | 0.2 s (IMU), 0.5 s (baro) | Long enough to ride through a vibration burst; latency of a gross fault ≈ the persistence. |
| Tie-break margin | 3 | 0 wrong in 360 dual-fault runs (margin 2: 1 wrong). |
| Coast limit | 5 s | Before this limit, slow-drift dual cases latched the good baro in 22–25 of 30 runs. |
| Baro trust | spread low-passed 0.5 s, below threshold/4 | 1 s and threshold/3 latched the good baro in 7 of 30 slow-drift cases. |

## Bugs the campaign found

1. **`n_vote` was never written.** The unit layer read 0 and never trusted the baro vote. The
   unit tests of `fdir.c` passed, because they did not read it. A test now checks it.
2. **The 2nd-order altitude filter.** With a 0.05 m/s² accelerometer bias, the filter's
   vertical speed settled 0.2 m/s off whenever it coasted, so after a few seconds the reference
   looked like a drifting baro, and it pointed at the wrong channel. The 3rd state estimates
   the bias while the baros agree.
3. **The reference followed the faulty baro.** With two baros it followed their mean, so a slow
   drift pulled it halfway along and the two channels ended up equally far from it. Now it
   stops following as soon as the spread grows.
4. **The last baro was never trusted.** After the tie-break the reference kept coasting, drifted
   away from the one remaining good baro, and the single-channel monitor latched it. Fix: with
   one channel left, follow it again; the analytical monitor then catches jumps, not drifts.
5. **Slow drifts in dual mode.** Even after 2–4, accelerometer bias made the reference
   uncertain for slow drifts: the coast limit and the margin turn those cases into UNISOLATED.

## ROS 2 node

- The node calls the C library through `ctypes` (`fdir_ros/fdir_lib.py`), so the ROS
  behaviour is the tested behaviour; there is no Python copy of the logic.
- Sample times are the message stamps; the step time is the node clock. A driver that keeps
  publishing old stamps goes STALE.
- Barometers arrive as `FluidPressure` and are converted to ISA pressure altitude.
- A set that has never voted is STARTING (WARN, no events): the baros' first samples arrive a
  few IMU periods after the first IMU sample, and that is not a failure.
- Voted outputs are withheld while a set is FAILED; consumers see the topic stop, not a frozen
  value.
