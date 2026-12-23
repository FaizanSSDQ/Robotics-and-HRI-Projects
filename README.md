# Robotics and Human-Robot Interaction Projects

**Robots built end to end, from firmware and control to the people who use them: embedded
robotics on ESP32, nRF52840 and Raspberry Pi, and human-robot interaction systems with the
studies to evaluate them.**

![Robotics](https://img.shields.io/badge/field-robotics%20%C2%B7%20HRI-7c3aed)
![Embedded](https://img.shields.io/badge/embedded-ESP32%20%C2%B7%20nRF52840-00A9CE)
![Methods](https://img.shields.io/badge/methods-firmware%20%2B%20simulation%20%2B%20user%20studies-2f855a)

> 🔒 **Code hidden by the author.** Source files are published as stubs showing about 10 % of their
> lines; documentation, figures and study materials are complete. Request full access at
> **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

Every project has a portable core with host tests, so the algorithms are verified before they
reach hardware. Each README states which parts were verified in simulation and which on a
real robot.

## Human-robot interaction

| Project | Question | System | Status |
|---|---|---|---|
| [**Privacy-Aware Camera Robot**](privacy-aware-camera-robot) | Can people next to a camera robot tell what it is sending, and does a physical shutter and head posture help more than a light alone? | ESP32-S3 pan/tilt robot, on-device face detection and redaction, consent given at the robot, fail-closed policy, audit log | core verified in simulation (95 checks); firmware not yet run on hardware; study designed |
| [**Remote Lab Presence Robot**](remote-lab-presence-robot) | In a hands-on lab, does a remote student take part more through a small robot than through a video call? | ESP32-S3 2WD robot, pan/tilt head, hand servo, safe teleoperation, adaptive video, participation log | core verified in simulation (74 checks); firmware not yet run on hardware; study designed |
| [**Wearable-Guided Rehabilitation Companion**](rehab-companion) | Does a socially expressive companion robot change motivation and movement quality during arm exercises? | nRF52840 + BMI270 arm band over BLE, ESP32 robot with OLED face, servos and buzzer | verified in simulation (59 checks); study designed |
| [**People-Aware Navigation**](people-aware-navigation) | Does a LiDAR robot that respects personal space and the local walking rule pass people better than one that treats them as obstacles? | RPLIDAR A1 + Raspberry Pi, leg detection, Kalman people tracking, social-cost A* with yielding, pedestrian simulator | verified in simulation (16 tests, 180 runs): slower, no clear distance gain, wrong walking rule clearly worse; not yet run on hardware; study designed |

## Robotics

| Project | Question | System | Status |
|---|---|---|---|
| [**Self-Balancing Robot**](self-balancing-robot) | How do a Kalman filter and a complementary filter, and cascaded PID and LQR, compare on the same balancing robot? | ESP32-S3, BMI270, encoders on the pulse counter, DRV8833; physics simulation of the robot; LQR design script; live BLE tuning | core verified in simulation (49 checks); firmware not yet run on hardware |
| [**Gesture-Controlled Robot Arm**](gesture-controlled-robot-arm) | Can a hand strap with an IMU drive a 4-joint arm naturally and safely: clutch mapping, gestures, a workspace it never leaves? | nRF52840 + BMI270 hand strap (Zephyr), ESP32 + PCA9685 servo arm, Mahony AHRS, double-tap detection, inverse kinematics with edge sliding | core verified in simulation (31 checks); strap firmware builds (NCS 3.1.1); not yet run on hardware |
| [**Differential-Drive Robot with an EKF**](diff-drive-ekf-robot) | How should a small robot fuse wheel encoders and a gyro, and which obvious idea makes it worse? | ESP32-S3, BMI270, encoders, DRV8833; EKF with zero-velocity updates and slip detection; waypoint driving; text protocol over USB; optional ROS 2 bridge | core verified in simulation (26 checks: 7–9 cm after an 18 m square run, against 40–83 cm for wheel odometry); firmware not yet run on hardware |
| [**Stop-Sign Vision Robot**](stop-sign-vision-robot) | Can a robot stop in the right place for a sign it detects late and loses from view before the stop point? | Raspberry Pi + Camera Module 3, YOLO11 (ONNX Runtime), latency-compensated sign tracking with odometry dead reckoning, rides on the differential-drive robot | logic verified in simulation (19 tests: stops within 2.1 cm, against 25 cm late for vision alone); YOLO, camera and robot not yet run |
| [**ESP-NOW Robot Formation**](espnow-robot-formation) | How well can robots hold a formation with nothing but their own odometry and a lossy broadcast radio? | 4 × ESP32-S3 differential-drive robots, ESP-NOW at 20 Hz, feed-forward slot tracking with extrapolation, steering avoidance, leader that waits for the team | core verified in simulation (36 checks: 4 mm control error, 65 mm true error from odometry drift between robots); firmware not yet run on hardware |
| [**LiDAR Mapping and Navigation**](lidar-mapping-navigation) | Can a small robot map a flat it has never seen, know where it is in that map, and plan its own way to goals? | RPLIDAR A1 + Raspberry Pi on the differential-drive robot, occupancy grid, scan-to-map matching, A* with replanning, pure pursuit (Python, numpy) | verified in simulation (21 tests: 60 of 60 goals, 2.7 cm mean position error, against 43 of 60 on odometry alone); LiDAR and robot not yet run |
| [**ROS 2 Stack for the Differential-Drive Robot**](ros2-diffdrive-stack) | What does it take to turn my own robot into a normal ROS 2 robot, and does my navigator hold up next to slam_toolbox + Nav2? | ROS 2 Jazzy: URDF, a bridge node with clock-synced odometry stamps, the #9 navigator as a node, slam_toolbox + Nav2 (regulated pure pursuit) with matching parameters | 30 host tests incl. both nodes on a fake rclpy (goal reached through ROS topics); stamp jitter 19.4 ms → 1.0 ms (99 %, simulated); not yet run on ROS or hardware |
| [**Quadrotor Flight Controller from Scratch**](quadrotor-flight-controller) | What is inside a flight controller, and what does a naive one get wrong? | ESP32-S3 + BMI270 micro quad: Mahony attitude with boot gyro calibration, cascaded angle/rate PID, priority mixer, arming and failsafe landing, MAVLink v2 over Wi-Fi; 6-DOF simulator, real-time SITL, ROS 2 bridge | 77 C checks + 10 Python tests (MAVLink byte-exact with pymavlink; a flight through the ROS 2 bridge against SITL); 20/20 failsafe landings in simulation; firmware not yet compiled or flown |
| [**PX4 Offboard Missions with ROS 2**](px4-offboard-missions) | How should a companion computer send a mission to PX4, and what happens when it stops? | ROS 2 node over uXRCE-DDS: minimum-snap trajectories scaled to limits, geofence check before arming, offboard handshake and yield state machine; PX4-like emulator with PX4 default gains | 26 Python tests on every exit path; 150 emulated flights: feed-forward cuts tracking error from 3.6 to 0.46 m RMS; not yet run on real PX4 |
| [**GPS-Denied Indoor Hover: an Optical-Flow EKF in ROS 2**](gps-denied-flow-hover) | How does a drone hold position indoors without GPS, and what breaks it? | 10-state EKF fusing IMU, optical flow and a downward rangefinder, with a terrain state for boxes under the vehicle; ROS 2 nodes, custom flow message, simulator that flies on the estimate | 24 Python tests; 0.21 m drift after a 60 s square; terrain state cuts the climb over a 0.3 m box from 0.43 to 0.05 m; simulation only |
| [**Avionics FDIR: Triplex Sensor Redundancy Management**](avionics-fdir) | How does a flight computer decide which of three sensors to believe, and what if only two are left? | C core (no heap, strict warnings) that votes three IMUs and three baros, latches faults with persistence monitors and breaks two-channel ties with an analytical reference; 22 requirements traced to tests; ROS 2 node on the same C code via ctypes | 85 C checks + 12 Python tests, 99 % branch coverage; 0 false latches in 3.3 h; 0 wrong isolations in 1,620 single- and 360 dual-fault flights; simulation only |
| [**Fixed-Wing Autopilot: TECS and L1 Guidance**](fixedwing-tecs-l1) | How does a fixed-wing UAV hold height and speed together, and follow a path in wind? | 6-DOF model (Beard and McLain Aerosonde coefficients), attitude loops designed from transfer functions, TECS vs decoupled PID, L1 (pure pursuit for aircraft) vs fly-to-waypoint; ROS 2 sim and autopilot nodes, custom messages | 21 Python tests; L1 0.8 m vs 24.6 m cross-track RMS in calm air; TECS climbs without overshoot but sinks 0.8 m/s when out of thrust; simulation only |

## Approach

- **Verify the core first:** control, perception and policy code is portable C, tested on the
  host with simulated sensors, then compiled unchanged into the firmware.
- **Honest status:** every project says what ran in simulation, what ran on hardware, and what
  has not been tested yet.
- **People first:** human studies are designed before data collection, use pseudonymous data
  and record no video. No results are reported until a study has been run.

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
