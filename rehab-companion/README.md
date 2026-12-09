# Wearable-Guided Rehabilitation Companion

**A wearable arm band that measures every repetition of an arm exercise, and a small
companion robot that coaches the person through the set, built to study one question:
does a socially expressive robot change motivation and movement quality, compared with
the same feedback given as plain numbers?**

![Arm band](https://img.shields.io/badge/arm%20band-nRF52840%20%C2%B7%20Zephyr%20%C2%B7%20BMI270-00A9CE?logo=nordicsemiconductor&logoColor=white)
![Robot](https://img.shields.io/badge/robot-ESP32%20%C2%B7%20OLED%20%C2%B7%20servos-E7352C?logo=espressif&logoColor=white)
![Study](https://img.shields.io/badge/HRI%20study-within--subject%20protocol-7c3aed)
![Tests](https://img.shields.io/badge/host%20tests-59%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation, figures and study materials are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System overview](docs/img/system.png)

## Why

Recovering arm function after a stroke takes many repetitions of simple exercises, most of them
done at home, alone, with nobody to say whether a movement was good. Adherence drops quickly.
Socially assistive robots are one proposed answer. Before building on that idea, it is worth
separating its two ingredients:

- **Measurement:** can a single low-cost wearable judge repetitions well enough? Wrong
  praise or wrong correction destroys trust.
- **Social presentation:** does a face, a gesture and an encouraging tone add anything beyond
  the same information shown as numbers?

The system keeps the measurement and the rules for *when* to give feedback identical, and
switches only *how* feedback is given. So a study can compare the two directly.

## What it does

| Part | What it does |
|---|---|
| **Arm band** (nRF52840, Zephyr, BMI270) | Tracks the arm angle at 100 Hz from any mounting rotation. Detects each repetition and scores range, duration, peak speed and smoothness. Sends the angle at 20 Hz and each repetition over BLE. |
| **Companion robot** (ESP32, OLED, 2 servos, buzzer) | Connects to the band and starts the set. Watches the arm with its eyes, then reacts to every repetition: praise, "lift a little higher", "slow down", a rest when the range keeps falling, a celebration at the end. |
| **Two study conditions** | **Social:** face, gestures, chimes and varied sentences. **Neutral:** the same feedback as numbers, a neutral face and one beep. Selected from the experimenter console. |
| **Study kit** | Research questions, counterbalanced protocol, consent form, questionnaires (IMI, Godspeed, SUS, Borg CR10), interview guide and analysis plan. |
| **Tools** | PC logger for the band, and an analysis script: per-set performance from the robot's log, then a paired Wilcoxon comparison with effect sizes. |

## The robot's behaviour

![Companion robot screens](docs/img/faces.png)

One reason is chosen for every repetition, in this order of priority:
**set done > fatigue > too fast > incomplete > jerky > milestone > good**.

- **Too fast** ranks above **incomplete** for safety.
- **Fatigue** means three falling ranges in a row, the last below 85 % of the person's best. It is suggested at most once every 5 repetitions.
- After 20 s without a repetition, the robot prompts once.
- Each reason has several sentences that rotate, because identical praise every time stops meaning anything.

## Measurement, verified in simulation

![Simulated set](docs/img/session.png)

The host tests drive the band's algorithms with a simulated arm. The movements follow minimum-jerk profiles, with accelerometer noise, gyro noise and a 1.5 °/s gyro bias.

| Check | Result |
|---|---|
| Angle error | ≤ 0.5° |
| 10 smooth repetitions | 10 detected; range error ≤ 0.34°, duration error ≤ 0.22 s, 2 speed peaks each |
| Too low (62° of 90°) | flagged incomplete |
| Too fast (1.0 s) | flagged too fast |
| 18° wiggle | ignored |
| Arm held up 32 s | not counted |
| 6° tremor at 4 Hz | flagged jerky (34 speed peaks) |
| Coaching rules, both conditions | priorities, fatigue, idle prompt, set completion, varied wording |

The test program runs 59 checks; the plot above is drawn from its simulated session.

## Study design

**Within-subject pilot**:
- 10 to 12 healthy adults;
- social and neutral conditions in counterbalanced order;
- 10 elbow flexions to 90° per condition;
- questionnaires after each set and a short interview at the end.

The outcomes are:
- motivation (IMI interest / enjoyment);
- movement quality (range, good repetitions, duration);
- perception of the robot (Godspeed, SUS);
- whether the band's count agrees with the experimenter's tally.

The interview asks what feedback helped or felt patronising, and how people expect to be encouraged in their own language and culture.

| Document | Content |
|---|---|
| [study/STUDY_PROTOCOL.md](study/STUDY_PROTOCOL.md) | research questions, hypotheses, design, procedure with timings, measures, ethics, staged plan |
| [study/CONSENT_FORM.md](study/CONSENT_FORM.md) | consent form template |
| [study/QUESTIONNAIRES.md](study/QUESTIONNAIRES.md) | IMI interest/enjoyment, Godspeed (3 scales), SUS, Borg CR10, scoring |
| [study/INTERVIEW_GUIDE.md](study/INTERVIEW_GUIDE.md) | semi-structured interview, thematic analysis |
| [study/ANALYSIS_PLAN.md](study/ANALYSIS_PLAN.md) | statistics and decisions, written before data collection |

> **Status:** the system is built and verified in simulation, and the study is designed. It has
> **not yet been run with participants**: no participant data exists. The files in `study/data/`
> are clearly labelled synthetic examples that test the analysis script. Any work with stroke
> survivors needs a clinical partner and ethics approval.

## Source code

> 🔒 **Code hidden by the author.** The firmware of the arm band, the companion robot sketch, the
> shared core, the host tests and the tools are published as stubs: about 10 % of every file (its start
> and end), with the rest hidden. The architecture, protocol, hardware guide and the complete study kit
> (protocol, consent form, questionnaires, interview guide, analysis plan) are public. Request full access at
> **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

## Repository layout

```
rehab-companion/
├── core/         portable C11: rc_motion (angle, repetitions), rc_coach (rules), rc_proto (BLE payloads)
├── armband/      Zephyr firmware for the nRF52840 + BMI270 band
├── companion/    Arduino sketch for the ESP32 robot: BLE client, face, gestures, console, study log
├── tests/        test_core.c: simulated arm, 59 checks
├── tools/        rehab_logger.py, analyze_session.py, make_figures.py, make_faces.py
├── study/        protocol, consent form, questionnaires, interview guide, analysis plan
└── docs/         ARCHITECTURE.md, HARDWARE.md, img/
```

More detail: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/HARDWARE.md](docs/HARDWARE.md).

## Limitations

- A single forearm sensor cannot see compensation by the trunk or shoulder. A second band would be needed.
- Angles come from gravity, so a movement about a vertical axis is not measured.
- One short session per condition measures first impressions; adherence needs a deployment of several weeks.
- The robot's sentences are in English; the interview explores which language and tone people would prefer.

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
