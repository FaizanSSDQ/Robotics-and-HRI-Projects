# Architecture

![Data flow](img/system.png)

## Layers

| Layer | Files | Runs on |
|---|---|---|
| Portable core, C11 | `core/dd_ekf.c`, `core/dd_drive.c`, `core/dd_proto.c` | robot and host tests, unchanged |
| Board drivers | `firmware/main/imu.c`, `encoders.c`, `motors.c` (shared with the self-balancing robot) | ESP32-S3 |
| Tasks | `firmware/main/app_main.c` | ESP32-S3 |
| Host tools | `tools/drive.py`, `tools/ros2_bridge.py` | PC |

## The EKF (`dd_ekf.c`)

State s = [x, y, θ, v, ω, b]. Prediction with constant speed and yaw rate:

```
x += v cos θ dt     y += v sin θ dt     θ += ω dt     v, ω, b: random walk
F = I + ∂f/∂s dt,   P = F P Fᵀ + Q,   Q = diag(·, ·, ·, (q_a dt)², (q_α dt)², q_b² dt)
```

Measurements are applied one scalar at a time, so no matrix inversion is needed:

| Measurement | Model | Noise | When |
|---|---|---|---|
| gyro z | ω + b | 0.004 rad/s | every sample |
| wheel speed | v = (v_L + v_R) / 2 | 0.01 m/s | moving, not slipping |
| ZUPT | v = 0, ω = 0 | 0.001 | standing still |
| wheel yaw rate | ω = (v_R − v_L) / track | 0.03 rad/s | only if `fuse_wheel_yaw` (off) |

Defaults: q_a = 1 m/s², q_α = 6 rad/s², q_b = 2·10⁻⁴ rad/s/√s.

### Why the wheel yaw rate is left out

With wheels of radius r(1 ± δ/2), the encoders report a yaw rate of about δ·v / track when the
robot really drives straight. For δ = 0.5 %, v = 0.3 m/s and a 15 cm track, that is
0.01 rad/s (0.57 °/s). That is the same size as the gyro bias. Fused, the wheels pull the bias
estimate toward a value that makes the gyro agree with them. Heading then drifts as it does with
plain odometry. The test with `fuse_wheel_yaw = true` ends 38 cm from the start, against 7–9 cm
without it.

The wheel yaw rate is still useful in two places where its systematic error does not matter:
- **while standing still** it is exactly zero (that is the ZUPT);
- **for slip detection**, where only large disagreements count.

### Standing still (`dd_still_step`)

Still = no encoder count on either wheel and no command, for 20 samples (0.2 s). With 1400
counts per revolution, one count is 0.15 mm of travel. So 0.2 s without a count means the robot
moves less than 1 mm/s.

### Slip

`d = lowpass₅₀ms((v_R − v_L)/track − (gyro − b))`. If |d| > 0.15 rad/s + 10 % of |ω|, slip is
flagged and the wheel speed update is skipped for 300 ms. The low-pass is needed: at 100 Hz, one
encoder count on one wheel changes the raw wheel yaw rate by 0.1 rad/s.

### Error budget (simulation, 3 laps, 18 m)

| Source | Effect on the EKF run |
|---|---|
| gyro scale error 0.3 % | about 0.27° per quarter turn, about 3° after 12: dominant |
| gyro bias residual after ZUPTs | well under 1° |
| wheel size difference, track error | mostly removed: heading comes from the gyro |
| encoder quantisation, motor lag | small; averaged by the filter |

With the scale error calibrated out, the robot returns within 4 cm instead of 7–9 cm.

## Driving (`dd_drive.c`)

- **Wheel PI:** target wheel speed from (v, ω) and the track. Output = feed-forward
  (target / no-load speed) + kp·e + ki∫e. The integrator freezes while saturated and is cleared
  when stopped.
- **Acceleration limits:** 0.6 m/s² and 6 rad/s² on the commands. Besides comfort, this is
  what keeps the wheels from slipping when starting off.
- **Waypoints:** TURN until facing within 0.03 rad, then DRIVE with ω = 4·heading error. The
  robot slows over the last 0.3 m and reaches a point within 2 cm (or once it has passed it).
  It then PAUSEs for 0.8 s, and the next point starts. The pause is the ZUPT window.

## Tasks (`app_main.c`)

| Core | Task | Rate | Does |
|---|---|---|---|
| 1 | control | 100 Hz from an `esp_timer` | encoders, gyro, EKF, wheel odometry, navigation, wheel PI, motors |
| 0 | link | 50 Hz | reads command lines from USB, writes one odometry line |

Commands and the odometry snapshot are copied under a spinlock. A velocity command expires
500 ms after it was sent; `tools/drive.py` and the ROS 2 bridge re-send at 10 Hz. If the gyro
stops answering, the robot stops: without it, the heading cannot be trusted.

## Protocol (`dd_proto.c`)

See the header for the full grammar. Design choices:

- **Text, one command per line:** it can be driven from any serial terminal, and logs can be
  read directly.
- **Strict:** plain decimal numbers only (no `nan`, `inf`, exponents or hex), ranges checked,
  extra tokens rejected, lines over 200 characters rejected. A malformed line is answered with
  `E ...` and changes nothing.
- **Odometry lines carry the EKF variances** of x, y and θ, which the ROS bridge puts into the
  `Odometry` covariance.