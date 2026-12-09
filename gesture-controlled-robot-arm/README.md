# Gesture-Controlled Robot Arm

**A hand strap with an IMU drives a 4-joint servo arm over Bluetooth. Point your hand left and the
arm turns left. Tilt your fingers up and it rises. Twist your wrist like a knob and it reaches
out. Double-tap the strap to open or close the gripper. The arm moves only while a clutch button
is held, and it never leaves its safe workspace, however the hand moves.**

![Strap](https://img.shields.io/badge/hand%20strap-nRF52840%20%C2%B7%20Zephyr%20%C2%B7%20BMI270-00A9CE?logo=nordicsemiconductor&logoColor=white)
![Arm](https://img.shields.io/badge/arm-ESP32%20%C2%B7%20PCA9685%20%C2%B7%204%20DOF%20%2B%20gripper-E7352C?logo=espressif&logoColor=white)
![Method](https://img.shields.io/badge/method-AHRS%20%C2%B7%20inverse%20kinematics%20%C2%B7%20BLE-1f6fd1)
![Tests](https://img.shields.io/badge/host%20tests-31%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System overview](docs/img/system.png)

## Why

Teleoperating an arm with a joystick means thinking in joint angles or in x-y-z. Moving your own
hand is more natural, but a hand never keeps still. If the arm copied it directly, every tremor,
every glance at the screen and every gesture would move the robot too. Three design questions
follow:

- **When should the arm follow the hand?** Only while a clutch is held. When the clutch is
  released, the hand is free.
- **What should it follow?** Changes in orientation since the clutch press, not absolute
  orientation. A 6-axis IMU has no compass, so absolute yaw drifts; a change over a few seconds
  does not drift much.
- **What happens at the edges?** A hand can ask for any position, but the arm cannot reach every
  position. It should go as far as it can and slide along the edge, not freeze or jump.

The strap reuses the nRF52840 + BMI270 hardware of my
[rehabilitation arm band](https://github.com/FaizanSSDQ/Human-Robot-Interaction-Projects/tree/main/rehab-companion),
with new firmware.

## What it does

| Part | What it does |
|---|---|
| **Hand orientation** | Mahony filter at 100 Hz on the strap. Whenever the hand rests for a second, the gyro offset is measured again, so drift from the sensor warming up does not accumulate. |
| **Clutch mapping** | Hold the clutch button: hand yaw turns the base, hand pitch moves the tool height (2.6 mm per degree), wrist twist moves the reach (2.1 mm per degree). Release it: the arm stays, whatever the hand does. Like lifting a mouse off the desk to move it back. |
| **Double tap** | Two sharp taps on the strap, 100–450 ms apart, toggle the gripper. Taps are found from sample-to-sample jerk, which normal hand motion does not produce. A single tap, three taps, or taps while the clutch is held are ignored. |
| **Inverse kinematics** | Closed form for base yaw, shoulder, elbow and wrist pitch, keeping the tool level. Targets the arm cannot reach are followed as far as they stay valid. The base is clamped on its own, and height and reach slide along the edge of the workspace. |
| **Safety** | Tool tip, wrist and elbow stay at least 15 mm above the table. Every joint stays inside its limits. Joint speed is limited to 115°/s. The arm freezes 250 ms after the last packet. After a dropout the clutch must be released and pressed again. Home moves slowly in joint space. |
| **Robust over BLE** | The gripper is toggled by a tap *counter* in every packet, not a one-off event. A lost packet cannot lose a tap, and two taps in lost packets cancel out correctly. |
| **Bench tools** | Serial console on the arm: `status`, `home`, `demo` (a built-in hand motion, no strap needed), and `pulse <ch> <us>` for servo calibration. |

## Verified in simulation

![Hand to arm](docs/img/tracking.png)

`make test` runs 31 checks. A simulated hand drives them: smooth hand motions, the sensor swinging
on a 30 cm forearm, gyro bias and noise, and taps as 1.5 g, 30 ms jolts. The signal goes through
the strap's algorithms, the real 12-byte BLE packet, and the arm's mapping into a servo model
(300°/s, 30 ms lag):

| Check | Result |
|---|---|
| Inverse kinematics | 17 408 reachable grid targets; forward kinematics returns each one exactly |
| Out-of-reach, below the table, past the base limit, NaN | rejected; the arm stops on the edge and still follows the other directions |
| Tilt while waving the hand (gyro bias on) | 0.57° RMS error |
| Orientation change over any 10 s window | correct within 1.0° (0.97° worst) |
| Gyro offset after a warm-up drift of 0.7 °/s | measured again at the next rest |
| 10 double taps while waving | 10 detected |
| 5 min of fast waving, no taps | 0 false detections (motion jerk 0.03 g per sample, threshold 0.6) |
| Single taps, triple taps | ignored |
| Hand turns 30°, tilts 20°, twists 15° in 1.5 s | arm at the mapped target within 0.5 mm; while moving it lags about 120 ms (the simulated radio adds no delay) |
| Clutch released, hand keeps moving | arm moves less than 0.5 mm |
| Link lost mid-move for 1 s, back with the clutch held | arm stops, then waits for a new press |
| 2 min of random hand motion, with re-grips | joints always inside their limits, never below the floor; 3 435 requests cut at the edge |
| Hand pressed 80° down | tool tip stops at exactly 15.0 mm |

Writing these tests found two real problems in my first version:

- **The fuzz test found a usability bug.** When the base reached its ±90° limit, the safety
  clamp cut the whole move, so height and reach froze as well. The target stayed stuck for over
  a minute of hand motion. The base is now clamped on its own, and the other directions slide
  along the edge.
- **A false "spike" came from the test, not the detector.** The simulated hand motion started
  with a step in velocity, which looked like a 1.3 g jolt. A real hand cannot do that. The
  simulated hand now starts smoothly.

![Workspace](docs/img/workspace.png)

> **Status:** the core is verified on the host (31 checks). The hand-strap firmware **builds**
> with nRF Connect SDK v3.1.1 for the nRF52840 DK (169 kB flash, 29 kB RAM), but has **not run**
> on hardware yet. The arm sketch is syntax-checked against mock Arduino/ESP32 headers and not
> yet compiled with the real ESP32 core. The tap threshold, the mapping gains and the servo
> calibration all need checking on the real hardware ([docs/HARDWARE.md](docs/HARDWARE.md)).

## Build and run

**Hand strap** (nRF Connect SDK 3.x, nRF52840 DK + BMI270 breakout):

```bash
west build -b nrf52840dk/nrf52840 band
west flash
```

**Arm** (Arduino IDE or arduino-cli, ESP32 core): open `arm/gesture_arm/gesture_arm.ino`, set the
servo calibration in `config.h`, then upload. The core files in the sketch folder are copies:
after changing `core/`, run `make sync`.

Using it:
1. Power the arm with it parked near home.
2. Switch on the strap with the hand resting for a second.
3. When the arm prints `band connected`, press and hold the clutch to move.

**Tests and figures:**

```bash
make test        # 31 host checks
make figures     # redraw docs/img/tracking.svg and workspace.svg
make sync        # copy core/ into the Arduino sketch
```

## Repository layout

```
gesture-controlled-robot-arm/
├── core/       portable C11: ga_ahrs (Mahony, rest detector), ga_gesture (double tap),
│               ga_ik (kinematics, edge sliding), ga_map (clutch, safety), ga_proto (BLE packet)
├── band/       Zephyr app for the hand strap (nRF52840 + BMI270)
├── arm/        Arduino sketch for the arm (ESP32 + PCA9685), with a copy of the core
├── tests/      test_core.c: simulated hand, BLE packet, servo model (31 checks)
├── tools/      make_figures.py
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **No usability evaluation yet.** The mapping gains (2.6 mm and 2.1 mm per degree) are a
  first guess. Whether people find the yaw/pitch/twist mapping natural, and how it compares with
  a joystick, is an open question. A small task-time study would answer it.
- **Hobby servos have no feedback.** At power-up the arm jumps to home, and under load it does
  not know where it really is. The model assumes the servos reach their commands.
- **Taps are tested on simulated jolts.** Real taps through a strap and skin are softer. Bumps
  against a table could look like taps. That is one reason taps are ignored while the clutch is
  held.
- The strap is a development kit with a breakout. A wearable version needs a small nRF52840
  module board, a battery and a proper enclosure.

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
