# Architecture

## Layers

| Layer | Files | Runs on |
|---|---|---|
| Portable core, C11, no OS calls | `core/sb_est.c`, `core/sb_ctrl.c`, `core/sb_proto.c` | robot and host tests, unchanged |
| Board drivers | `firmware/main/imu.c`, `encoders.c`, `motors.c`, `battery.c` | ESP32-S3 |
| Tasks and link | `firmware/main/app_main.c`, `ble.c` | ESP32-S3 |
| Simulation | `tests/wip_sim.c` | host only, double precision |

The core is compiled with `-Wdouble-promotion -Wconversion`, so no hidden double-precision maths
reaches the ESP32-S3 FPU, which is single precision only.

## Sign conventions

Body frame: x forward, y left, z up. Pitch θ is positive when the robot leans forward. A positive
motor command turns the wheel so the robot moves forward. A positive encoder count is the same
direction. The firmware maps the sensor onto this frame from two menuconfig choices: which sensor
axis points forward, and which points up. Left is up × forward. Each motor and encoder can be
inverted separately. The bring-up checklist in [HARDWARE.md](HARDWARE.md) checks every sign
before the wheels are allowed to turn.

## The model

`tests/wip_sim.c` is a wheeled inverted pendulum with:

- body mass M, centre of mass at height l above the axle, inertia I;
- two wheels of mass m_w and radius r;
- motor torque per wheel: `τ = τ_stall (u − ω_rel / ω_nl) − b ω_rel − c tanh(ω_rel / 0.3)`.
  `u` is the command as a fraction of battery voltage. `ω_rel` is the wheel speed **relative to
  the body**, because that is what the motor and the encoder see. The first term includes
  back-EMF; the last two are viscous and Coulomb friction.

The equations of motion for x (wheel travel) and θ come from the Lagrangian of the cart-pole with
wheel inertia. They are integrated at 1 kHz with a shove force applied at body height when a test
asks for one. Yaw is a separate first-order model driven by the wheel torque difference.

The simulated IMU sits 10 cm above the axle. Its accelerometer reads the **specific force**:
gravity plus the robot's own acceleration, including the tangential and centripetal terms from
pitching. This is what makes the accelerometer-only tilt angle wrong while the robot balances,
and the reason for the estimator design below. The gyro has a constant bias (1.15 °/s in the
tests) and white noise. The encoders are quantised to the configured counts per revolution.

| Parameter | Default | Meaning |
|---|---|---|
| M | 0.55 kg | chassis, battery, electronics |
| l | 0.07 m | axle to centre of mass |
| r | 0.034 m | 68 mm wheels |
| τ_stall, ω_nl | 0.28 N·m, 29 rad/s | per motor at 7.4 V (JGA25-370 class, ~280 rpm) |
| track | 0.16 m | wheel separation |

## Tilt estimation (`sb_est.c`)

**Kalman filter.** State: angle and gyro bias. The prediction integrates the bias-corrected gyro.
The update uses `atan2(−a_x, a_z)` from the accelerometer. The update is skipped when |a| is not
within 0.85–1.15 g, because then the reading is dominated by the robot's acceleration.

The noise parameters were tuned in the closed loop, not taken from the usual tutorial values
(Q_angle 0.001, Q_bias 0.003, R 0.03). With those, the filter trusted the accelerometer too much
and did worse than a complementary filter. A sweep gave Q_angle 0.0002, Q_bias 0.00005, R 0.5:
the accelerometer is used only to pull slowly against drift, which is all it is good for on a
balancing robot.

| | Tilt RMS error while balancing | Gyro bias |
|---|---|---|
| Complementary filter (τ = 0.5 s) | 0.92° | not estimated; leaves a steady offset |
| Kalman filter | **0.41°** | estimated 1.16 °/s against a true 1.15 °/s |

**Odometry.** `x = r · (wheel angle relative to body + θ)`. The speed is differentiated and
low-passed (τ = 30 ms). Without the `+ θ` term, the robot leaning forward would look like it was
rolling backwards. The PID speed loop then makes this worse.

## Control (`sb_ctrl.c`)

Both controllers sit inside the same shell: arming, fall detection, feed-forward, the yaw loop,
battery compensation, dead band and clamping.

### Cascaded PID (default)

```
outer, 50 Hz:   v_target = v_cmd                              while driving
                v_target = −kx · (x − x_hold), ±0.2 m/s       when the stick is centred
                e = v_target − v
                tilt_ref = kpv · e + kiv ∫e                   limited to ±0.25 rad
inner, 200 Hz:  u = kp (θ − tilt_ref) + kd θ' + ki ∫(θ − tilt_ref)    (ki = 0 by default;
                the integrator stops while the output is saturated)
```

To move forward, the robot first has to lean forward. The outer loop asks for the lean and the
inner loop produces it. The position hold keeps the robot from creeping while it stands. It
latches the position when the stick is released.

Default gains: kp 5.0, kd 0.30, kpv 0.60, kiv 0.02, kx 0.20. They were found by sweeping each gain
in the closed-loop simulation, using the `SB_KP=...` environment hooks in `tests/test_core.c`.
The sweep looked for the most damped response that still passes the ±20 % mass and
centre-of-mass test.

### LQR

`u = −K (s − s_ref)` with s = [x, ẋ, θ, θ̇]. `tools/lqr_design.py` linearises the same model
around upright. It discretises the model at 5 ms with a matrix exponential and iterates the
discrete Riccati equation until it converges. It uses only the Python standard library.

```
Q = diag(30, 8, 40, 1), R = 40   →   K = [−0.7398, −2.5855, −2.8597, −0.3041]
open-loop poles 0, +7.5, −6.4, −119 rad/s; closed-loop spectral radius 0.9967
```

When driving, `s_ref` moves: ẋ_ref = v_cmd, and x_ref is dragged along, limited to 0.3 m from x,
so a long drive does not wind up a large position error.

### Comparison in the simulation

| | PID | LQR |
|---|---|---|
| 1.5 N × 100 ms shove, peak tilt | **5.8°** | 7.5° |
| back to its spot | yes (1 mm) | yes (1 mm) |
| 0.20 m/s command | 0.222 m/s | **0.198 m/s** |
| tilt at the end of the run | 0.02° | 0.31° |

The LQR weights put more cost on position than on tilt, so it lets the body swing further and
brings the wheels back sooner. This shows in the figure: the LQR position returns faster after
the shove. The PID was tuned for a small tilt. Neither is "better". They trade the same two
things differently. On the real robot the comparison that matters is how each one copes with
gearbox backlash, which the model leaves out.

### Shared shell

- **Feed-forward:** `u += kff · v_cmd`, with kff in motor command per m/s ≈ 1 / (r · ω_nl), so the
  speed loop only has to correct errors, not supply the whole command.
- **Yaw:** `Δu = kff · ω_cmd · track / 2 + kyaw (ω_cmd − ω_gyro)`, added to the right wheel and
  subtracted from the left.
- **Battery:** `u · v_nominal / v_bat`, measured at 50 Hz and low-passed. Below the cut-off
  (6.4 V) the robot is held down.
- **Dead band:** a fixed 0.03 is added to |u| to overcome static friction. Then the command is
  clamped to ±1.

### States

```
DOWN ── upright (|θ| < 5°) and still (|θ'| < 0.3 rad/s) ──► ARMING
ARMING ── 1 s without moving ──► BALANCING          (moved: back to DOWN)
BALANCING ── |θ| > 40°, IMU silent 15 ms, or battery low ──► DOWN, motors off at once
```

The robot never tries to get up by itself, and it never re-arms while it is being carried
around: the one-second still check sees to that.

## Timing (`app_main.c`)

| Core | Task | Rate | Does |
|---|---|---|---|
| 1 | control | 200 Hz, woken by an `esp_timer` | IMU burst read (I2C at 1 MHz), Kalman, odometry, controller, motors |
| 0 | NimBLE host | event driven | GATT reads and writes |
| 0 | housekeeping | 50 Hz | battery ADC, telemetry notify, flash save, status log every 2 s |

The control task does nothing that can block: no BLE, no flash, no logging. Shared values
(gains, drive command, telemetry snapshot) are copied under a spinlock in a few microseconds.
`dt` is measured, not assumed. A period longer than 7.5 ms is counted as an overrun and shown
in the log.

**Why gains are saved only while the robot is down:** writing to flash on the ESP32-S3 disables
the cache on both cores. Any code running from flash then stalls, and an erase can take tens of
milliseconds. Without control, a 1° lean grows to a fall in about half a second (unstable pole +7.5 rad/s), so a long stall is a real risk.
So a gain change takes effect at once in RAM. It is written to flash the next time the robot is
lying down.

## BLE protocol (`sb_proto.c`, `ble.c`)

Service `6b2f0001-5b1a-4c3e-9f1d-2a7e5c0b9d41`; all values little-endian.

| Characteristic | UUID suffix | Access | Payload |
|---|---|---|---|
| gains | `0002` | read, write | 6 × f32 (kp, kd, kpv, kiv, kx, kyaw) + u8 mode = 25 bytes |
| drive | `0003` | write without response | i8 forward, i8 turn, each −100..100 |
| telemetry | `0004` | notify, 50 Hz | i16 pitch (0.01°), i16 rate (0.1 °/s), i16 v (mm/s), i16 x (mm), i16 u (×1000), u8 state, u16 battery (mV), u8 sequence = 14 bytes |

A gain write is accepted only if every value is finite and in range. Otherwise the robot answers
with an ATT error and nothing changes. A PID/LQR switch is refused while the robot is balancing,
because the two controllers keep different internal state. Drive commands expire after 500 ms
and are cleared when the link drops.