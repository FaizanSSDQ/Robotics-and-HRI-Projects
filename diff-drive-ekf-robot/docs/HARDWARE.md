# Hardware

Not built yet. The parts the simulation was set up for, wiring, and the tests for the real robot.

## Parts

| Part | Suggested | Notes |
|---|---|---|
| MCU | ESP32-S3 board with native USB | the USB port carries the protocol |
| IMU | BMI270 breakout | only the z gyro is used; mount it flat |
| Motors | 2 × N20 gear motor with magnetic encoder, ~200 rpm at 6 V | 7 pulses × 50:1 × 4 = 1400 counts per wheel turn |
| Wheels | 68 mm, with a caster at the back | radius and track go into menuconfig in micrometres |
| Driver | DRV8833 | same wiring as the self-balancing robot |
| Battery | 2S Li-ion with protection | |

## Wiring (menuconfig defaults)

| Signal | GPIO |
|---|---|
| IMU SDA / SCL | 8 / 9 |
| Left motor IN1 / IN2 | 4 / 5 |
| Right motor IN1 / IN2 | 6 / 7 |
| DRV8833 nSLEEP | 15 |
| Left encoder A / B | 10 / 11 |
| Right encoder A / B | 12 / 13 |

## Bring-up

1. **Directions.** `log` with `tools/drive.py`, then push the robot forward by hand: x grows.
   Turn it left by hand: θ grows and `w` is positive. If not, invert motors, encoders or IMU axes
   in menuconfig.
2. **Wheel radius.** Drive 2 m straight (`vel 0.2 0 --secs 10`) and measure the distance with a
   tape. Correct the radius by the ratio.
3. **Gyro scale (spin test).** Mark the robot's heading on the floor. Send `V 0 1.0` repeatedly
   until it has turned 10 full times by eye, and stop exactly on the mark. Compare the robot's
   accumulated θ (unwrap it in the CSV) with 10 × 360°. The correction in ppm is
   (3600° / measured − 1) × 10⁶. Put it in `DDR_GYRO_SCALE_PPM`.
4. **UMBmark-style test** (after Borenstein & Feng). Mark the start. Run
   `square --side 1.5 --laps 1` five times counter-clockwise and five times clockwise. Each time,
   measure where the robot really stopped. Do the same with the wheel-odometry fallback for
   comparison. The spread of the end points in each direction shows the systematic errors that
   are left.
5. **Slip.** Put a sheet of paper on a polished floor in the robot's path. In the log, bit 0 of
   the flags should come on while one wheel crosses it.
6. **ROS 2.** Run `tools/ros2_bridge.py`, open RViz with the `odom` fixed frame, and drive with
   `teleop_twist_keyboard`.

Put the real numbers from steps 4 and 5 in the README next to the simulated ones.