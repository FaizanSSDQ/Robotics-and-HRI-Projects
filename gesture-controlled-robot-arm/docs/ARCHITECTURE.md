# Architecture

## Split between the strap and the arm

| | Hand strap (nRF52840, Zephyr) | Arm (ESP32, Arduino) |
|---|---|---|
| Core modules | `ga_ahrs`, `ga_gesture`, `ga_proto` | `ga_ahrs` (angles only), `ga_ik`, `ga_map`, `ga_proto` |
| Rate | 100 Hz sensing, 50 Hz packets | 50 Hz control |
| Decides | orientation, taps, button states | everything about motion and safety |

The strap sends what it measured; the arm decides what to do with it. Every safety rule lives
on the arm, which is the side that can hurt something. It is also the side that knows when the
link has gone quiet.

## Frames

Hand: x along the fingers, y to the left, z out of the back of the hand. World: z up. Yaw has no
absolute reference, because there is no magnetometer.

Pointing angles come from the rotation matrix R (hand → world):
- yaw = atan2(R₁₀, R₀₀);
- pitch = asin(R₂₀);
- roll = atan2(R₂₁, R₂₂).

Pitch is how far the fingers point up. Roll is the twist about the fingers.

## Orientation (`ga_ahrs.c`)

Mahony complementary filter with a proportional gain of 1.0 and no integral term:

```
e = a_measured × up_estimated              (only when |a| is within 0.8-1.2 g)
ω = gyro − offset + kp · e
q ← q + ½ q ⊗ (0, ω) dt, normalised
```

The integral term is left out on purpose. It can learn the pitch and roll bias, but not the yaw
bias, because gravity says nothing about rotation around the vertical. And yaw is what matters
most here. Instead, **the rest detector** (`ga_still`) measures the offset directly: when the gyro
reads under 3 °/s (6 °/s before the first calibration) and |a| is within 5 % of 1 g for 100
samples in a row, the average becomes the new offset on all three axes. A hand resting on a knee
between moves is enough.

Simulation results: pitch/roll error 0.57° RMS while waving; orientation change over any 10 s
window correct within 1°. After a 0.7 °/s warm-up drift, the offset is re-measured at the next
rest.

## Double tap (`ga_gesture.c`)

Jerk per sample, `j = |a[k] − a[k−1]|` in g. A tap is a short jolt, so j jumps for a sample or two.
Hand motion changes acceleration smoothly: fast waving gives j ≈ 0.03 g per sample at 100 Hz.

```
idle --spike--> one --spike, 100-450 ms later--> two --250 ms quiet--> FIRE
                 |                                 |
                 +-- nothing for 450 ms: idle      +-- third spike: wait for quiet, no fire
```

There is 60 ms of dead time after each spike, so the ringing of one tap does not count twice.
The threshold (0.6 g per sample) sits far above motion (0.03 g) and below the simulated tap
(about 1.3 g). The real margin depends on the strap and the skin and has to be measured.

## Mapping and safety (`ga_map.c`)

On the clutch's rising edge, the hand angles h₀ and the arm target T₀ are latched. While the
clutch is held:

```
azimuth = T₀.azimuth + k_az · wrap(yaw − yaw₀)       k_az = 1      (degree for degree)
height  = T₀.z       + k_z  · (pitch − pitch₀)       k_z  = 150 mm/rad (2.6 mm/°)
reach   = T₀.r       + k_r  · wrap(roll − roll₀)     k_r  = 120 mm/rad (2.1 mm/°)
```

The request is low-passed (τ = 80 ms, to take out tremor). Then it is passed through
`ga_ik_toward`, which keeps the target valid:

1. the base angle is clamped to its limits on its own;
2. the straight-line move is bisected to the furthest valid point;
3. each coordinate (azimuth, reach, height, tool pitch) is then slid alone toward the request,
   twice, so the target settles into corners of the workspace.

The IK result is rate limited per joint: 2 rad/s normally, and 0.5 rad/s when going home.

| Rule | Why |
|---|---|
| Moves only with the clutch held | a dead-man switch: letting go always stops the arm |
| Change since the clutch press, not absolute | yaw drift only matters during a hold |
| Link watchdog 250 ms → clutch off | a lost link must not leave the arm following stale data |
| Clutch held when the link comes up → ignored until re-pressed | the arm never starts moving on its own after a reconnection |
| Taps only with the clutch released | tapping the strap shakes the hand |
| Tap counter, toggle on odd differences | a lost packet can neither lose nor invent a toggle |
| Floor clearance for tip, wrist and elbow | the arm never drives into the table |

## Kinematics (`ga_ik.c`)

Joints: base yaw q₀, shoulder q₁ (from horizontal), elbow q₂ (relative, negative folds down),
wrist q₃ (relative). Target: (azimuth, r, z, φ). Here r is the horizontal reach of the tool tip,
z its height above the table, and φ the tool pitch.

```
wrist centre:  w_r = r − L3 cos φ,   w_z = z − L3 sin φ − h0
cos q2 = (w_r² + w_z² − L1² − L2²) / (2 L1 L2),   q2 = −acos(...)            (elbow up)
q1 = atan2(w_z, w_r) + atan2(L2 sin(−q2), L1 + L2 cos q2)
q3 = φ − q1 − q2,   q0 = azimuth
```

| Parameter | Default |
|---|---|
| shoulder height h0 | 70 mm |
| upper arm L1, forearm L2, wrist to tip L3 | 105, 100, 90 mm |
| joint limits (base, shoulder, elbow, wrist) | ±90°, 10°…170°, −150°…−5°, ±90° |
| floor clearance | 15 mm |

## BLE packet (`ga_proto.c`)

Service `7a3e0001-4c2b-4f1d-8e6a-19c5d0b2f3a7`, characteristic `7a3e0002-...`. Notify, 50 Hz,
12 bytes, little-endian:

| Bytes | Content |
|---|---|
| 0-7 | quaternion w, x, y, z as i16 Q14 (1.0 = 16384) |
| 8 | buttons: bit 0 clutch, bit 1 home |
| 9 | double-tap counter (wraps) |
| 10 | sequence number |
| 11 | battery % (255 = unknown) |

The arm rejects packets of the wrong length and quaternions more than 1 % away from unit
length. The strap asks for a 15 ms connection interval, so one notification is sent per
connection event, with some slack.

**Latency budget** (estimated, not measured):
- IMU sample to packet: up to 20 ms;
- radio: up to 15 ms;
- arm tick: up to 20 ms;
- target low-pass and servo motion: about 120 ms in the simulation while moving.