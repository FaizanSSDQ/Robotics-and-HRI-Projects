# Self-Balancing Robot

**A two-wheeled robot that balances itself, written so that every part of the control loop can be
tested on a laptop before it is trusted with motors. A Kalman filter estimates the tilt, and the
controller is either cascaded PID or LQR: the same robot, the same safety logic, a switch between
the two. Gains can be tuned live over Bluetooth.**

![Robot](https://img.shields.io/badge/robot-ESP32--S3%20%C2%B7%20BMI270%20%C2%B7%20DRV8833%20%C2%B7%20encoders-E7352C?logo=espressif&logoColor=white)
![Control](https://img.shields.io/badge/control-Kalman%20%C2%B7%20PID%20%7C%20LQR%20%C2%B7%20200%20Hz-1f6fd1)
![Link](https://img.shields.io/badge/tuning-BLE%20GATT%20(NimBLE)-7c3aed)
![Tests](https://img.shields.io/badge/host%20tests-49%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System overview](docs/img/system.png)

## Why

A balancing robot is the classic control problem that fits on a desk. It also shows quickly
whether firmware is written carefully: a missed deadline, a wrong sign, or an estimator that
trusts the accelerometer at the wrong moment ends with the robot on the floor.

I wanted to answer three questions with one build:

- How much better is a Kalman filter than the usual complementary filter on a robot that is
  accelerating all the time?
- How do a hand-tuned cascaded PID and a model-based LQR compare on the same hardware?
- How much of the bring-up can be done before the hardware exists?

The last question is why this repository has a physics simulation. The tests run the controller
code from the firmware, unchanged, against a model of the robot: motors with back-EMF and
friction, an IMU that also feels the robot's own acceleration, encoders that turn relative to
the body, and a hand that holds the robot until it takes over.

## What it does

| Part | What it does |
|---|---|
| **Tilt estimate** | Two-state Kalman filter (angle, gyro bias) at 200 Hz. The accelerometer correction is skipped while the measured force is far from 1 g, because then it measures the robot's acceleration, not its tilt. Gyro offset is calibrated at power-up only if the robot is lying still. |
| **Wheel odometry** | Position and speed from two quadrature encoders on the ESP32-S3 pulse counter. The encoders measure the wheel *relative to the body*, so the pitch angle is added back before computing distance. |
| **Cascaded PID** (default) | Outer loop at 50 Hz: speed error, plus position hold when standing still, gives a tilt target (at most 14 degrees). Inner loop at 200 Hz: tilt and tilt rate give the motor command. |
| **LQR** | One state-feedback law on position, speed, tilt and tilt rate. Gains come from `tools/lqr_design.py`: it linearises the same model as the simulation, discretises it at 5 ms and solves the Riccati equation. It uses only the Python standard library. |
| **Driving and turning** | Forward speed and turn rate from the remote. A speed feed-forward term and a yaw-rate loop on the gyro. |
| **Battery compensation** | Motor command scaled by nominal / measured voltage, so the gains behave the same from a full (8.4 V) to a nearly empty (6.8 V) 2S pack. It refuses to balance below 6.4 V. |
| **Safety** | Motors off at once past 40 degrees, and if the IMU stops answering for 15 ms. Re-arm is hands-off: stand it up and hold it still for one second. The drive command expires 500 ms after the last BLE write. |
| **Live tuning over BLE** | Read and write gains, switch PID/LQR (only while lying down), drive, and 50 Hz telemetry. Every gain write is range-checked as a whole: one bad value and nothing changes. New gains are saved to flash only while the robot is lying down, because a flash write stalls the CPU long enough to drop it. |

## Verified in simulation

![Shove response](docs/img/push.png)

`make test` runs 49 checks against the simulated robot (1 kHz physics, 200 Hz control, sensor
noise and gyro bias on):

| Check | Result |
|---|---|
| Tilt error while balancing (RMS) | Kalman **0.41°**, complementary filter 0.92° |
| Gyro bias, true 1.15 °/s | Kalman estimate 1.16 °/s |
| Wheel odometry over a full run | error under 1 cm |
| Arming | takes over 1.0 s after being held upright and still |
| 1.5 N shove for 100 ms at body height | PID: peak 5.8°, LQR: peak 7.5°. Both return to within 1 mm of where they stood |
| Drive 0.20 m/s | PID 0.222 m/s, LQR 0.198 m/s |
| Turn 1.2 rad/s | both 1.09 rad/s |
| Battery at 8.4 V and at 6.8 V | still recovers from the shove, both controllers |
| Mass and centre-of-mass height ±20 % (gains not retuned) | 4 of 4 cases stand and survive a 1.0 N shove, both controllers |
| 25 N shove | falls, as it should; motors are off from the moment the fall is detected |
| BLE payloads | gain writes with a negative value, a value too large, NaN or infinity are refused and leave the gains unchanged; telemetry saturates instead of wrapping |

The first run of these tests failed 22 of 38 checks. Three things had to change:

- the speed loop was too weak to stop the robot drifting, so it was retuned and given a
  feed-forward term;
- the shove I had first chosen was larger than a robot this size can take;
- the Kalman filter, with the noise values usually quoted for it, did *worse* than the
  complementary filter. A sweep of its noise parameters in the closed-loop simulation fixed
  that. The tuning hooks are still in the test (`SB_KP=... ./build/test_core`), so the sweep can
  be repeated with a measured robot.

> **Status:** the core is verified on the host (49 checks). The ESP-IDF firmware is written and
> syntax-checked against the ESP-IDF, NimBLE and Bosch BMI270 APIs, but **not yet built or run
> on a robot**. The robot parameters are estimates for a typical small build (see
> [docs/HARDWARE.md](docs/HARDWARE.md)). The bring-up checklist there is the plan for the real one.

## Build and run

**Robot** (ESP-IDF 5.3 or newer, any ESP32-S3 board; parts and wiring in [docs/HARDWARE.md](docs/HARDWARE.md)):

```bash
cd firmware
git clone https://github.com/boschsensortec/BMI270_SensorAPI components/bmi270/BMI270_SensorAPI
idf.py set-target esp32s3
idf.py menuconfig            # "Self-balancing robot": pins, IMU mounting, wheel size, directions
idf.py build flash monitor
```

Lay it down for two seconds after power-up (gyro calibration). Then stand it up and hold it
still. After one second it balances on its own.

**Tuning from a laptop** (`pip install bleak`):

```bash
python tools/tune_ble.py watch --csv run1.csv     # live telemetry, logged
python tools/tune_ble.py gains kp=5.5 kd=0.32     # change gains while it balances
python tools/tune_ble.py gains mode=lqr           # switch controller (lying down only)
python tools/tune_ble.py drive 30 0 --secs 2      # 30 % forward for 2 s
```

**Tests and design tools:**

```bash
make test                          # 49 host checks
make figures                       # redraw docs/img/push.svg from the shove test
make lqr                           # LQR gains for the default parameters, as C
python tools/lqr_design.py --M 0.62 --l 0.08 --c   # after measuring your robot
```

## Repository layout

```
self-balancing-robot/
├── core/       portable C11: sb_est (Kalman, complementary, odometry), sb_ctrl (PID, LQR,
│               safety, re-arm), sb_proto (BLE payloads)
├── firmware/   ESP-IDF app: BMI270, PCNT encoders, DRV8833, battery ADC, NimBLE GATT
├── tests/      wip_sim (wheeled inverted pendulum model), test_core.c (49 checks)
├── tools/      lqr_design.py, tune_ble.py, make_figures.py
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **The model is not measured yet.** Mass, centre-of-mass height, motor constants and friction
  are estimates. The ±20 % test shows the default gains have some margin, not that they are right
  for any particular robot. The first job on real hardware is to measure these values and rerun
  `lqr_design.py`.
- **Motor model:** a linear DC motor with Coulomb friction. Gearbox backlash, which is what
  usually limits small balancing robots, is not modelled.
- **BLE has no pairing** in this version: anyone in range can connect and drive it. It is a
  bench tool.
- Flat floor only. No ramps, no fall detection other than tilt angle, no getting up again by
  itself.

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
