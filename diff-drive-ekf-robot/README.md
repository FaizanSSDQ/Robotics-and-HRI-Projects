# Differential-Drive Robot with an EKF

**A two-wheeled robot that knows where it is from its wheel encoders and a gyro, fused in an
extended Kalman filter. It drives waypoint paths, notices when a wheel slips, and talks a simple
text protocol over USB. A ROS 2 bridge turns that protocol into `/odom`, TF and `/cmd_vel`.**

![Robot](https://img.shields.io/badge/robot-ESP32--S3%20%C2%B7%20BMI270%20%C2%B7%20encoders%20%C2%B7%20DRV8833-E7352C?logo=espressif&logoColor=white)
![Estimation](https://img.shields.io/badge/estimation-EKF%20%C2%B7%20ZUPT%20%C2%B7%20slip%20detection-1f6fd1)
![ROS 2](https://img.shields.io/badge/ROS%202-bridge%20(optional)-22314E?logo=ros&logoColor=white)
![Tests](https://img.shields.io/badge/host%20tests-26%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![Square runs](docs/img/squares.png)

## Why

Wheel odometry is the first thing every mobile robot has, and it drifts for small, ordinary
reasons:

- two wheels that differ in size by half a percent;
- a wheel base measured a millimetre wrong;
- one wheel spinning on a smooth patch of floor.

Heading errors are the expensive ones: one degree off is 1.7 cm sideways per metre, and it keeps
growing. A gyro measures heading change directly, but it has its own bias and scale error.

This project answers a practical question: how should a small robot combine the two, and which
obvious idea makes things worse? I worked on autonomous-vehicle localisation as a research
assistant. This is the same problem at desk scale, with every error source simulated so each
design decision can be tested.

## What it does

| Part | What it does |
|---|---|
| **EKF** | State: position, heading, speed, yaw rate and gyro bias. Speed comes from the wheels and yaw rate from the gyro. |
| **ZUPT** | Whenever the robot stands still (no encoder count, no command for 0.2 s), the EKF is told that it is not turning. That is exactly true, so the gyro bias is learned cleanly. The robot pauses 0.8 s at each waypoint, which gives a fresh bias update for free. |
| **No wheel yaw rate while moving** | The obvious design also fuses the wheels' yaw rate. The tests show it makes the result 4× worse: unequal wheels make the wheels "see" a turn while the robot drives straight, the filter blames the gyro bias, and the heading drifts like plain odometry. The wheels' yaw rate is used for slip detection only. |
| **Slip detection** | If the wheels and the gyro disagree about turning (after a 50 ms low-pass), a wheel is slipping. The wheel speed is ignored for 300 ms, and the filter coasts on its motion model. |
| **Driving** | Wheel PI speed control with feed-forward and anti-windup. Acceleration limits keep the wheels from slipping. The waypoint follower turns on the spot, drives with heading correction and slows over the last 0.3 m. |
| **Text protocol over USB** | `V v w`, `P x y ...`, `S`, `R`; strictly parsed. Odometry lines at 50 Hz with the EKF variances. `tools/drive.py` runs square tests and logs them. |
| **ROS 2 (optional)** | `tools/ros2_bridge.py` publishes `nav_msgs/Odometry` with covariance and the `odom → base_link` transform, and accepts `/cmd_vel` and `/waypoints`. The robot needs no ROS code. A full ROS 2 workspace (URDF, a bridge node with clock-synced stamps, Nav2) is in [ros2-diffdrive-stack](../ros2-diffdrive-stack). |

## Verified in simulation

The simulated robot has the faults that make real odometry drift:
- wheels 0.5 % different in size;
- a track 1 % wider than configured;
- 1400-count encoders, motor lag;
- a gyro with 0.5 °/s bias, 0.3 % scale error and noise.

Physics runs at 1 kHz and the robot's code at 100 Hz. `make test` runs 26 checks.

| Test: 3 laps of a 1.5 m square (18 m, 12 turns) | Ends this far from the start | Heading error |
|---|---|---|
| Navigating on wheel odometry, counter-clockwise / clockwise | 83 cm / 40 cm | 43° / 24° |
| **Navigating on the EKF**, counter-clockwise / clockwise | **9 cm / 7 cm** | **3.8° / 2.6°** |
| EKF, gyro scale error calibrated out | 4 cm | |
| EKF that also fuses wheel yaw rate while moving | 38 cm | 18° |
| One lap with a slippery patch (left wheel 50 % slip), EKF / wheel odometry | 3 cm / 52 cm | |

Other checks:
- gyro bias (true 0.5 °/s) learnt to within 0.03 °/s in 2 s of standing still, and held within
  0.06 °/s through the runs;
- no false slip detections in the clean runs;
- wheel speed reaches 90 % of a step in under 0.6 s, with no steady-state error;
- wheel odometry is exact on an arc;
- 21 malformed commands are rejected, including NaN, infinity, exponents, out of range and
  over-long lines.

**What is left over** is the gyro's scale error. Every quarter turn is measured 0.3 % short, so
after 12 turns the heading is about 3° off. With that error calibrated out, the run ends 4 cm
from the start. A spin test ([docs/HARDWARE.md](docs/HARDWARE.md)) measures the correction for
`menuconfig`.

> **Status:** the core is verified on the host (26 checks). The ESP-IDF firmware is written and
> syntax-checked against the ESP-IDF APIs, but **not yet built or run on a robot**. The board
> drivers are shared with the [self-balancing robot](../self-balancing-robot). The ROS 2 bridge
> is syntax-checked only; ROS 2 is not installed here.

## Build and run

**Robot** (ESP-IDF 5.3 or newer, ESP32-S3; parts and wiring in [docs/HARDWARE.md](docs/HARDWARE.md)):

```bash
cd firmware
git clone https://github.com/boschsensortec/BMI270_SensorAPI components/bmi270/BMI270_SensorAPI
idf.py set-target esp32s3
idf.py menuconfig            # "Differential-drive robot": pins, wheel size, track, IMU mounting
idf.py build flash
```

**Driving it** (`pip install pyserial`):

```bash
python tools/drive.py --port COM5 square --side 1.5 --laps 3 --csv ccw1.csv
python tools/drive.py --port COM5 square --side 1.5 --laps 3 --cw --csv cw1.csv
python tools/drive.py --port COM5 vel 0.2 0.5 --secs 3
```

**ROS 2** (on a machine with ROS 2):

```bash
python3 tools/ros2_bridge.py --port /dev/ttyACM0
ros2 run teleop_twist_keyboard teleop_twist_keyboard     # drive it; watch /odom in RViz
```

**Tests and figures:**

```bash
make test        # 26 host checks
make figures     # redraw docs/img/squares.svg
```

## Repository layout

```
diff-drive-ekf-robot/
├── core/       portable C11: dd_ekf (EKF, ZUPT, slip, wheel odometry), dd_drive (wheel PI,
│               waypoints, standing-still detector), dd_proto (text protocol)
├── firmware/   ESP-IDF app: BMI270, PCNT encoders, DRV8833, USB serial link, 100 Hz control
├── tests/      test_core.c: simulated robot with wheel, track and gyro errors, slip patches
├── tools/      drive.py, ros2_bridge.py, make_figures.py
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **No absolute reference.** Encoders and a gyro both drift, only slowly. Anything beyond a few
  tens of metres needs landmarks, a map or a camera. The covariance output is there so a ROS
  localisation stack can add them.
- **Slip on both wheels at once** (spinning in place on a slippery floor while driving straight)
  is not detected: the gyro sees no turn. Detecting it needs the accelerometer and a
  forward-speed check.
- The motion model assumes flat ground.
- The 3-lap test is one simulated robot with one set of errors. The real test is the UMBmark-style
  run in [docs/HARDWARE.md](docs/HARDWARE.md), repeated several times in both directions.

---
## 👤 About the Author

**Faizan Saleem Siddiqui**, Embedded Firmware Engineer | Visiting Faculty | Research Scholar

Electronics engineer with 2+ years of experience in embedded systems and firmware development.
I build firmware for **BLE wearables** and **Bluetooth TWS audio devices** on Nordic nRF52 (Zephyr /
nRF Connect SDK), including **secure OTA updates (MCUboot, signed images)**, **low-power battery
management** and **charging-case firmware**. My background also covers STM32 and ESP32 with
FreeRTOS, real-time data acquisition, digital signal processing, industrial IoT, and Python tooling
for data, automation and machine learning.

- 🎓 MS Electronics, Quaid-i-Azam University, Islamabad (BS Electronics: 1st position, merit scholar)
- 🧑‍🏫 Visiting Faculty Member, Quaid-i-Azam University: teaching Real-Time Systems (STM32, FreeRTOS),
  Microcontroller Interfacing (ESP32) and AI/ML on Embedded Devices (TinyML)
- 🔬 Former Research Assistant, Autonomous Vehicle Engineering (COMSIP Lab, QAU)
- 🌍 Open to embedded / firmware engineering opportunities worldwide

[![LinkedIn](https://img.shields.io/badge/LinkedIn-Faizan%20Saleem%20Siddiqui-0A66C2?logo=linkedin&logoColor=white)](https://www.linkedin.com/in/faizan-saleem-siddiqui-4411bb247/)
[![GitHub](https://img.shields.io/badge/GitHub-FaizanSSDQ-181717?logo=github&logoColor=white)](https://github.com/FaizanSSDQ)
[![Email](https://img.shields.io/badge/Email-faizansaleemsdq%40yahoo.com-6001D2?logo=yahoo&logoColor=white)](mailto:faizansaleemsdq@yahoo.com)

<p align="center">
  <a href="https://faizanssdq.github.io"><img src="https://img.shields.io/badge/Visit%20My%20Website-faizanssdq.github.io-E2BD55?style=for-the-badge&logo=googlechrome&logoColor=white&labelColor=232326" alt="Visit My Website" height="42"></a>
</p>
