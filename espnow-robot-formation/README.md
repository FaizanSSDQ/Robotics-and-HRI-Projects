# ESP-NOW Robot Formation

**Four [differential-drive robots](../diff-drive-ekf-robot) drive in formation (column, line
or wedge) by broadcasting their poses to each other over ESP-NOW. There is no router, no
central computer and no camera. Followers hold their slots, the leader waits for the team,
and robots steer around each other, even when the radio drops packets in bursts.**

![Robots](https://img.shields.io/badge/robots-4%20%C3%97%20ESP32--S3%20diff--drive-E7352C?logo=espressif&logoColor=white)
![Radio](https://img.shields.io/badge/radio-ESP--NOW%20broadcast%2C%2020%20Hz-1f6fd1)
![Language](https://img.shields.io/badge/core-C11%2C%20portable-555555)
![Tests](https://img.shields.io/badge/host%20tests-36%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![Formation runs](docs/img/formation.png)

## Why

Getting several robots to move together raises questions that a single robot never faces:

- **Whose frame?** Each robot knows its pose only from its own odometry. They agree at the
  start, but they drift apart.
- **What if the radio drops packets?** ESP-NOW broadcast has no retries, and Wi-Fi loss comes
  in bursts.
- **What if one robot gets stuck?** The others should not drive off without it.
- **What if a robot's path to its slot runs through another robot?**

This project builds the smallest complete answer, on the robot from project #6. Every design
decision is tested in a simulation with the faults switched on.

## How

| Part | What it does |
|---|---|
| **Radio** | Every robot broadcasts a 32-byte state packet 20 times a second: pose, speed, yaw rate, formation, flags, slot error. Packets are checked strictly (team, version, ranges, NaN). Old and repeated sequence numbers are ignored. |
| **Shared frame** | Robots are placed on marked spots and powered on there. Each EKF starts at its spot, so all poses begin in one frame. |
| **Follower** | Its target is the slot (an offset in the leader's frame). It controls a point 10 cm ahead of its axle, which a differential-drive robot can move in any direction: **feed-forward** of the slot's velocity (from the leader's v and w) plus 1.5/s × the error. The leader's pose is **extrapolated** along its arc for the packet's age. After 0.5 s without the leader, the follower stands still. |
| **Formation change** | The leader announces it. Each follower blends from the old slot to the new one over 4 s, feed-forward included. |
| **Avoidance** | Within 38 cm of another robot, the part of the follower's motion that points at it is turned sideways, toward the side its slot is on. Without this, a follower whose path runs through the leader stops in front of it forever (the first scattered-start test found exactly that). |
| **Separation** | Every robot limits its speed toward any other robot so that it can stop in half the remaining gap before 24 cm (centre to centre). |
| **Leader** | Drives its path (the #6 commands over USB). It slows down when a follower is more than 15 cm from its slot, stops at 40 cm, and stops if a follower goes quiet. "G" starts the team and "S" stops it. Followers only move while the leader's packets carry the run flag. |

## Verified in simulation

The simulation (`make test`, 36 checks) runs four robots for two laps of a 1.8 m × 1.6 m race track at 0.15 m/s:
- physics at 500 Hz, with the base's acceleration limits and motor lag;
- ESP-NOW at 20 Hz per robot, 4 ms delay, with **bursty loss** on every link: 5 %, with bursts of 80 % loss averaging 5 packets;
- each robot's odometry 0.2–0.5 % off, differently for each robot, plus a 1 cm / 1° placement error.

| Wedge, 2 laps (17 m) | Slot error as the robots see it | True slot error |
|---|---|---|
| **Full design** | **rms 3.8 mm**, max 36 mm | rms 65 mm, max 172 mm |
| Full design, perfect odometry | | rms 4.0 mm, max 36 mm |
| Without feed-forward | rms 108 mm, max 155 mm | |
| Without extrapolation | rms 7.5 mm, max 78 mm | |

**The finding:** the formation control is good to millimetres, but the robots disagree about
where they are. With perfect odometry the true error equals the control error (4 mm). With
realistic odometry it is 65 mm rms after two laps, and still growing. The leader alone is 4 cm
off after 17 m; each follower drifts differently. A formation that runs on odometry alone needs
a shared reference: UWB ranging between the robots, a camera on the leader seeing tags on the
followers, or markers on the floor.

| Scenario | Result |
|---|---|
| Column → wedge → line → column, on the move | closest two robots came 31 cm apart; 8 mm rms in each formation |
| 1 s of total radio silence in a turn | followers stand still until the leader is heard again; no contact; back to 4.4 mm rms |
| A follower's wheels blocked for 4 s | it falls at most 40 cm behind; the leader covers 25 cm instead of 60 cm meanwhile; the team carries on |
| Scattered start, robots facing anywhere | in formation within 9.7 s; closest pass 24.1 cm (the limit is 24 cm) |

Unit tests cover:
- packet round trip, and 9 kinds of malformed packets rejected;
- sequence-number wrap, a late duplicate, a restarted sender;
- extrapolation on an arc;
- slot geometry;
- separation (slows when approaching, not when moving away or driving past);
- the leader's waiting rules.

> **Status:** the core is verified on the host. The ESP-IDF firmware is written and
> syntax-checked against the ESP-IDF APIs, but **not yet built or run on robots**. It reuses
> the differential-drive robot's EKF, drivers and configuration unchanged.

## Build and run

Every robot (ESP-IDF 5.3+, ESP32-S3); parts, start marks and tests are in [docs/HARDWARE.md](docs/HARDWARE.md):

```bash
cd firmware
git clone https://github.com/boschsensortec/BMI270_SensorAPI \
    ../../diff-drive-ekf-robot/firmware/components/bmi270/BMI270_SensorAPI
idf.py set-target esp32s3
idf.py menuconfig      # Formation: robot id (0 = leader), team, channel; Differential-drive robot: pins
idf.py build flash
```

Place the robots on their marks, power them on, wait 2 s (gyro bias), then from the leader's
USB port (`pip install pyserial`):

```bash
python tools/team.py --port COM5 status
python tools/team.py --port COM5 square --side 1.5 --laps 2 --csv run1.csv
python tools/team.py --port COM5 form line
python tools/team.py --port COM5 stop
```

Host tests and figures:

```bash
make test
make figures
```

## Repository layout

```
espnow-robot-formation/
├── core/       portable C11: mf_proto (packet), mf_team (peer table, extrapolation),
│               mf_formation (slots, follower, avoidance, separation, leader waiting)
├── firmware/   ESP-IDF app: radio.c (ESP-NOW), app_main.c; EKF, drivers and Kconfig come
│               from ../diff-drive-ekf-robot
├── tests/      test_core.c: unit tests and the four-robot simulation
├── tools/      team.py (drive and log through the leader), make_figures.py
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **Drift between robots** is not corrected (see above). It is the first thing to add, and
  the packet already has room for a relative measurement.
- **The leader is a single point of failure.** If it is lost, the followers stand still. No
  new leader is elected.
- **Broadcast is unencrypted** (ESP-NOW encrypts unicast only). Anyone on the channel who
  knows the format could inject packets. The team number keeps separate teams apart; it is not
  security.
- **Avoidance is local.** Robots go around each other one at a time. A crowd in a narrow space
  could still deadlock, and then the hard separation stop keeps them apart.
- **No clock sync.** Packet age is measured from arrival time. ESP-NOW's own delay (a few ms)
  is ignored.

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
