# Remote Lab Presence Robot

**A small robot that sits at a lab bench for a student who cannot be in the room. Through it
the student can look around, drive to a neighbour's bench, nod, and raise a hand that stays up
until the instructor answers it. Built to study one question: in hands-on lab teaching, does
giving a remote student a body change how much they take part, compared with a video call?**

![Robot](https://img.shields.io/badge/robot-ESP32--S3%20%C2%B7%20OV2640%20%C2%B7%202WD%20%C2%B7%203%20servos-E7352C?logo=espressif&logoColor=white)
![Control](https://img.shields.io/badge/control-WebSocket%20%C2%B7%20adaptive%20MJPEG-1f6fd1)
![Study](https://img.shields.io/badge/HRI%20study-within--subject%20protocol-7c3aed)
![Tests](https://img.shields.io/badge/host%20tests-74%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation, figures and study materials are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System overview](docs/img/system.png)

## Why

I teach embedded-systems lab courses: STM32 with FreeRTOS, and ESP32 interfacing. In a lab,
most learning happens at the bench: looking over a neighbour's shoulder, catching the
instructor's eye, asking a quick question while the board is in your hand. A student who joins
by video call sees one fixed view and can only speak into a laptop. They quickly become an
observer.

Telepresence robots are one answer. Studies of robots in classrooms find that a presence in the
room alone does not make a remote student a full participant: they still struggle to be noticed
and to join in. This project builds
the smallest robot that gives a remote student the social signals a lab runs on:
- where they are looking;
- a raised hand that cannot be missed;
- a nod;
- moving to someone's bench.

It also logs those signals, so a study can measure participation, not only opinions.

## What it does

| Part | What it does |
|---|---|
| **Look** | Pan/tilt head. Four presets (instructor, board, own bench, neighbour) that can be re-saved on site, and click-to-look: click anywhere in the video and the head turns there. |
| **Body language** | Nod, shake and an "excuse me" gesture (small lean and hand lift). Gestures ride on top of the gaze direction and queue if sent together. A double click does not make the robot twitch. |
| **Raise hand** | An arm servo and a blinking light. The hand stays up until the instructor presses the robot's button. If it is ignored, the robot waves twice, 15 s apart, then waits quietly. The time from raise to answer is logged. |
| **Safe driving** | Dead-man stop 300 ms after the last command, acceleration limits, an ultrasonic sensor that slows from 40 cm and stops at 15 cm (turning and reversing still allowed), a speed cap if the sensor goes silent, and an emergency stop from the page or the instructor's button. |
| **Video that follows the Wi-Fi** | MJPEG from the camera's JPEG engine. The robot measures how long each frame takes to send and moves along a 6-step ladder (160×120 to 640×480): down two steps within a fraction of a second when the link drops, back up one step at a time when it recovers. |
| **No install for the student** | One web page: video, buttons, keyboard driving, telemetry, round-trip time. An access key keeps classmates on the same network from taking over. |
| **Participation log** | Every hand raise and answer, look, gesture, drive, safety stop and video change is time-stamped on the robot. `session_metrics.py` collects it and computes the study measures. |

## Verified in simulation

![Video adaptation](docs/img/video.png)

The host tests drive the real control code with a simulated base, wall, range sensor and Wi-Fi link:

| Check | Result |
|---|---|
| Wi-Fi lost while driving at full speed | stopped 420 ms after the last command (300 ms dead-man + braking) |
| Full speed toward a wall 1.5 m away (1 cm sensor resolution, 40 ms updates) | stops 16 cm from the wall, never closer |
| In front of the wall | can still turn and reverse; forward stays blocked |
| Range sensor silent | forward speed capped at 40 % |
| Emergency stop | immediate; commands sent during the stop are ignored, and releasing it does not resume an old command |
| Link 500 → 150 → 900 kB/s | settles at 320×240 q12, steps down in 0.11 s after the drop, recovers to 640×480; at most 3 changes on a steady link |
| Gestures | nod moves tilt only, shake pan only, both end exactly at the gaze pose; queue, repeat filter |
| Raised hand | up within 1 s; answer latency measured; lowered 2 s after the answer; exactly 2 reminder waves in 60 s if ignored |
| Command parser | 25 valid and malformed inputs: out of range, missing or extra arguments, exponents, NaN, embedded NUL, too long |

`make test` runs 74 checks. One of them found a real bug while this was being written: a drive
command sent during an emergency stop was remembered, so releasing the stop would have resumed
it. The drive module now drops every command that arrives during a stop.

## Study design

**Question:** in a hands-on lab session, does a remote student take part more through the robot
than through a video call on a laptop at the bench?

**Pilot plan:**
- **Participants:** 12 adult participants (none from courses taught by the researchers), each
  joining remotely in both conditions.
- **Sessions:** two 15-minute mini-labs taught live by an instructor, with ESP32 exercises of
  matched difficulty.
- **Conditions:** video call vs robot, counterbalanced, with the same audio channel in both.

**Outcomes:**
- participation: questions asked, hand raises, the instructor's response time, looks;
- social presence: Networked Minds co-presence and attentional engagement;
- task completion;
- interviews with the student and the instructor.

| Document | Content |
|---|---|
| [study/STUDY_PROTOCOL.md](study/STUDY_PROTOCOL.md) | research questions, hypotheses, design, procedure, measures, ethics |
| [study/QUESTIONNAIRES.md](study/QUESTIONNAIRES.md) | social presence items, SUS, observer tally sheet, interview guides |
| [study/ANALYSIS_PLAN.md](study/ANALYSIS_PLAN.md) | statistics and decisions, written before data collection |

> **Status:** the core is verified on the host (74 checks). The ESP-IDF firmware is written and
> syntax-checked against the ESP-IDF APIs but **not yet built or run on the robot**. The study is
> designed and **has not been run**: no participant data exists. The `--demo` of
> `session_metrics.py` runs on a generated session that is labelled synthetic.

## Build and run

**Robot** (ESP-IDF 5.3 or newer, Seeed XIAO ESP32S3 Sense; parts and wiring in [docs/HARDWARE.md](docs/HARDWARE.md)):

```bash
cd firmware
idf.py set-target esp32s3
idf.py menuconfig            # "Remote lab presence robot": Wi-Fi, access key, pins
idf.py build flash monitor   # prints the robot's address
```

The student opens `http://<robot address>/` and types the access key.

**Tools and tests:**

```bash
make test                                                           # 74 host checks
make figures                                                        # redraw docs/img/video.svg
python tools/session_metrics.py fetch --host <robot> --out P01.csv  # during a session
python tools/session_metrics.py report P01.csv
python tools/session_metrics.py --demo                              # synthetic, tests the script
```

## Repository layout

```
remote-lab-presence-robot/
├── core/       portable C11: tp_drive (safe teleop), tp_social (gaze, gestures, hand),
│               tp_video (adaptive quality), tp_proto (command parser, event log)
├── firmware/   ESP-IDF app: camera, DRV8833 motors, servos, ultrasonic, WebSocket page, MJPEG
├── tests/      test_core.c: simulated base, wall and Wi-Fi link, 74 checks
├── tools/      session_metrics.py, make_figures.py
├── study/      protocol, questionnaires, analysis plan
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **Audio is not on the robot.** The student talks through the lab's usual call on a laptop or
  phone at the bench. Sound does not come from the robot's position, which weakens the sense
  that the student is "at" the robot.
- One student per robot; no shared control.
- The ultrasonic sensor sees a narrow cone in front only. There is no protection when reversing
  or against drops such as a table edge: use it on the floor or on a bench with a raised border.
- The access key protects against classmates, not against a determined attacker on the network.
  There is no TLS on the device.
- The robot's height and a 2.4 GHz camera link are lab-bench scale, not a full classroom robot.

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
