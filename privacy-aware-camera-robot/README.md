# Privacy-Aware Camera Robot

**A small pan/tilt robot with a camera that decides on the device what may leave it.
Faces are redacted before anything is sent, the person in the room always has the last word,
and the robot shows its privacy state with a light, a physical lens shutter and its head
posture. It is built to study one question: can people in the room tell what a camera robot
is sending, and does a physical signal help more than a light alone?**

![Robot](https://img.shields.io/badge/robot-ESP32--S3%20%C2%B7%20OV2640%20%C2%B7%203%20servos-E7352C?logo=espressif&logoColor=white)
![Vision](https://img.shields.io/badge/vision-on--device%20face%20detection%20(esp--dl)-0f766e)
![Study](https://img.shields.io/badge/HRI%20study-within--subject%20protocol-7c3aed)
![Tests](https://img.shields.io/badge/host%20tests-95%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation, figures and study materials are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System overview](docs/img/system.png)

## Why

Telepresence robots, lab assistants and classroom robots all carry cameras. The person using
the robot chose to be there, but the people around it often did not: a student at the next
bench, a visitor walking past. Two problems follow:

- **Software promises are invisible.** "Faces are blurred" means nothing to the person next to
  the robot unless they can check it.
- **A camera light says too little.** It shows the camera is on, not whether video, a blurred
  picture or only a head count is leaving the room.

This robot applies its privacy rules before the network: there is one path from the sensor
to the network, and redaction sits on it. It then repeats its state through three channels
(light, shutter and posture), so a study can measure which of them people actually understand.

## What it does

| Part | What it does |
|---|---|
| **Four privacy modes** | **Shutter:** camera driver stopped, lens covered. **Presence:** only a face count and direction leave. **Blurred:** video, every face redacted. **Consented:** faces of the people who consented are shown, everyone else stays redacted. |
| **The person in the room decides** | Short press: one step more private (or reopen when closed). Hold 2 s: close the camera. After a local close, the remote side cannot reopen it. |
| **Consent, not a setting** | The remote viewer can only *ask* to see faces. The light blinks red and the head nods; the person holds the button to agree. Consent covers only the faces in view at that moment. It ends after 120 s, when those people leave for 5 s, or on any detector fault. |
| **Fail closed** | Video is only sent in Blurred and Consented. In those modes, a late or failed detector, or more faces than can be tracked, redacts the whole frame. |
| **Faces stay hidden between detections** | A face stays redacted, and its box grows, for 5 frames after the detector loses it. Missed detections are the usual way faces slip through a "blurred" stream. |
| **Social gaze** | The pan/tilt head turns smoothly toward the nearest person (rate-limited), returns home when nobody is there, and bows when the camera is closed. |
| **Audit log** | Every mode change, consent and refused request is logged on the robot and shown on the viewer page. |
| **Study kit** | Two conditions (light only, or light + shutter + posture), protocol, questionnaires, analysis plan; a client that logs mode changes to CSV without ever storing images. |

## Privacy modes

![Privacy modes](docs/img/states.png)

## Verified in simulation

![What leaves the robot](docs/img/modes.png)

The host tests run the real policy, tracker and redaction code on synthetic frames. Faces are
drawn as a fine 1-pixel checker texture. After redaction no 2×2 checker window can remain, so
a leaked face pixel can be counted exactly. The figure above is produced by the tests (`make figures`).

| Check | Result |
|---|---|
| Two people walking, detector misses one in runs of 3 frames, 600 frames | **0** leaked face windows, 2 stable ids, no full-frame fallbacks needed |
| Same, misses in runs of 5 frames | **0** leaked |
| Same, misses in runs of 8 frames (longer than the 5-frame hold) | a face is visible in 150 of 600 frames: **the detector is the limit** (see Limitations) |
| Consented mode, consenting face plus a newcomer | consenting face intact, newcomer redacted |
| Remote tries to self-consent, or to reopen after a local close | refused and audited |
| Consent: request timeout, decline, absence (5 s), expiry (120 s), detector fault | all end correctly; consent with nobody in view refused |
| Fail closed: no detection yet, stale detection, fault, too many faces | whole frame redacted |
| Gaze toward a face 25° away | settles in 0.78 s, never faster than 60 °/s, stays inside the servo limits |
| Button | short press, bounce rejected, long press fires once while held |

`make test` runs 95 checks.

## Study design

**Question:** can bystanders tell what a camera robot is sending, and does adding a physical
shutter and head posture to the light improve that?

**Pilot plan:**
- **Participants:** 12 to 16 adults.
- **Design:** within-subject; condition A (light only) and condition B (light + shutter + posture), counterbalanced.
- **Task:** the participant does a bench task (assembling a small breadboard circuit) while a remote "teaching assistant" uses the robot.
- **Probes:** the robot passes through all modes in a scripted order. At 8 probe points the participant answers "what can the remote person see right now?" and gives their confidence.

**Outcomes:**
- comprehension accuracy (primary) and response time;
- privacy comfort and perceived safety;
- interview themes on consent and on being asked by a robot.

| Document | Content |
|---|---|
| [study/STUDY_PROTOCOL.md](study/STUDY_PROTOCOL.md) | research questions, hypotheses, design, procedure, measures, ethics |
| [study/QUESTIONNAIRES.md](study/QUESTIONNAIRES.md) | probe question, privacy comfort items, Godspeed perceived safety, interview guide |
| [study/ANALYSIS_PLAN.md](study/ANALYSIS_PLAN.md) | statistics and decisions, written before data collection |

> **Status:** the core is verified on the host (95 checks). The ESP-IDF firmware is written and
> syntax-checked against the ESP-IDF APIs but **not yet built or run on hardware**. The study
> is designed and **has not been run**: no participant data exists.

## Build and run

**Robot** (ESP-IDF 5.3 or newer, Seeed XIAO ESP32S3 Sense; wiring in [docs/HARDWARE.md](docs/HARDWARE.md)):

```bash
cd firmware
idf.py set-target esp32s3
idf.py menuconfig            # "Privacy camera robot": Wi-Fi, consent time, pins
idf.py build flash monitor
```

By default the robot creates its own Wi-Fi network (`PrivacyCam`). Join it and open
`http://192.168.4.1`. The robot boots with the camera closed; a short press opens it.

**Tools and tests:**

```bash
make test                                              # 95 host checks
make figures                                           # redraw docs/img/modes.svg from the tests
python tools/privacy_client.py --host 192.168.4.1 watch --csv session.csv
python tools/privacy_client.py --host 192.168.4.1 condition A
python tools/privacy_client.py --selftest
```

## Repository layout

```
privacy-aware-camera-robot/
├── core/       portable C11: pc_policy (modes, consent, audit), pc_track, pc_redact, pc_gaze
├── firmware/   ESP-IDF app: camera, esp-dl face detector, servos, LED, button, Wi-Fi, web viewer
├── tests/      test_core.c: synthetic scenes, leak counting, 95 checks
├── tools/      privacy_client.py (status, control, CSV log), make_figures.py
├── study/      protocol, questionnaires, analysis plan
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

More detail: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/HARDWARE.md](docs/HARDWARE.md).

## Limitations

- **Redaction is only as good as the face detector.** A face the detector misses for more than
  5 frames in a row is shown (the tests demonstrate this). Faces in profile, far away, partly
  covered or in poor light are missed more often. Bodies, voices, name tags and screens are not
  redacted at all.
- **A mosaic is not anonymisation.** The default coarse mosaic (5 blocks across a face) is
  friendly to watch. If the stream could be recorded, use the solid style (`menuconfig`).
- Consent is tied to tracker ids, not identities. If tracking breaks, consent is lost, never
  transferred: this is safe, but people may have to consent again.
- The LED, shutter and posture tell people about the robot's *own* rules. They cannot prove
  that the firmware is the published one; that would need signed firmware and attestation.
- The local web viewer has no login. On a shared network use the access-point mode with a strong password.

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
