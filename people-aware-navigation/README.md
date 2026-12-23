# People-Aware Navigation

**A small LiDAR robot that finds people's legs in its scans, tracks them, and plans around them
with a "personal space" cost that follows the local walking rule (keep right or keep left).
It runs on top of my [LiDAR mapping and navigation](https://github.com/FaizanSSDQ/Robotics-and-HRI-Projects/tree/main/lidar-mapping-navigation)
project. I compared it with a plain obstacle-avoiding planner in a simulator with walking
people. Over 20 seeds per scenario the polite planner did not keep people clearly further
away, and it was 11–20 % slower. Following the wrong walking rule clearly made things worse.
A study protocol for testing it with real people is included.**

![Robot](https://img.shields.io/badge/robot-RPLIDAR%20A1%20%C2%B7%20Raspberry%20Pi%20%C2%B7%20diff--drive-1f6fd1)
![Method](https://img.shields.io/badge/method-leg%20detection%20%C2%B7%20Kalman%20tracking%20%C2%B7%20social%20cost%20A*-0f766e)
![Study](https://img.shields.io/badge/HRI%20study-within--subject%20protocol-7c3aed)
![Tests](https://img.shields.io/badge/host%20tests-16%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation, figures and study materials are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![Social cost](docs/img/cost.png)

## Why

A robot that only avoids collisions treats a person like a moving box. It will cut in front
of them, squeeze past at arm's length and pick whichever side is shorter. People do none of
this to each other: they leave more room ahead of someone walking than behind, and in a
corridor they keep to one side by habit. That habit differs by country. I grew up with keep
left in Pakistan; Canada keeps right.

I wanted to see how much of this a small robot with one 2D LiDAR and a Raspberry Pi can
actually do, and how much it helps.

## How

| Step | File | What it does |
|---|---|---|
| Detect | `socialnav/detect.py` | Splits each scan at range jumps. Leg-sized segments that are not part of the map (made with nobody present) are legs, and two legs close together make one person. |
| Track | `socialnav/track.py` | Constant-velocity Kalman filter per person, nearest-neighbour matching, 3 hits to confirm. |
| Plan | `socialnav/social.py` | #9's A* plus an egg-shaped cost around each person: longer in front, wider on the side the robot should not pass on, repeated at where they will be in 1 s and 2 s. Slows down near people and stands still while someone walks past. |
| Localise | #9 `mapnav` | Scan matching on the static map, with the beams that hit people removed. |

The **baseline** mode uses the same detection, tracking and safety stop, but only blocks a
0.45 m circle around each person. Details are in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Results (simulation)

There are three scenarios: a 2.4 m corridor, a crossing and an office with four people walking
between rooms. Each was run in three conditions with 20 seeds per condition, 180 runs in all.

The simulated people follow a social-force model with a keep-right habit. The conditions were:
- **baseline**;
- **social, keep right**: the robot follows the same rule as the people;
- **social, keep left**: the robot follows the wrong rule for these people.

![Results](docs/img/results.png)

Paired differences, social minus baseline, mean over 20 seeds with a bootstrap 95 % CI:

| | corridor | crossing | office |
|---|---|---|---|
| Closest distance (m) | −0.04 [−0.09, +0.01] | −0.05 [−0.25, +0.16] | +0.08 [−0.06, +0.21] |
| Time within 1.2 m (person-s) | +0.28 [+0.05, +0.51] | +0.10 [−1.97, +2.28] | −1.11 [−6.15, +4.07] |
| Time in a walking person's way (s) | +0.47 [+0.29, +0.65] | +0.24 [−0.27, +0.73] | −0.44 [−0.96, +0.03] |
| Robot time to goal (s) | **+10.0** [+9.2, +10.7] | **+8.3** [+6.5, +10.0] | **+10.7** [+7.3, +14.5] |

What I take from it:

- **Being polite costs time, every time.** Slowing down and yielding added 8–11 s per run
  (11–20 %).
- **It did not clearly keep people further away.** The simulated people already step aside for
  the robot, which leaves little for the robot to improve.
  - In the **corridor** the social robot was slightly *more* in people's way: standing still
    to yield in a 2.4 m corridor leaves people to walk around it.
  - In the **office** it was the only mode with no run closer than 0.45 m: 0 of 20 runs, against
    3 of 20 for baseline, one of them at 0.10 m. That is the main safety gain, and with 20 seeds
    it is a small one.
- **The walking rule matters.** With the robot set to keep left among keep-right people, the
  corridor got clearly worse:
  - 10 of 20 runs came closer than 0.45 m, against 1 of 20 with the right rule;
  - closest distance −0.10 m [−0.14, −0.07];
  - people's delay +0.21 s [+0.13, +0.30].

  I had guessed it would matter; this is the clearest result.
- **Detection.** In 93–97 % of scans, every person in line of sight within 4 m was tracked
  within 0.3 m of where they really were.

![One crossing run](docs/img/crossing.png)

*One crossing run (seed 1), picked because it shows the behaviour clearly: the social robot
slows down and bends its path to pass behind them. Across all 20 seeds, social mode did not do
better than baseline in this scenario (see the table).*

These are simulation results from a simple pedestrian model. They say nothing about how people
*feel* about the robot. That is what the study is for.

## Study design

[study/STUDY_PROTOCOL.md](study/STUDY_PROTOCOL.md) plans a within-subject pilot (12–16
adults). Participants walk past the robot in a corridor, once in each mode, in
counterbalanced order.

- **Primary measure:** comfort rated after every pass.
- **Questionnaires:** RoSAS discomfort and Godspeed perceived safety.
- **From the robot's own log:** closest distance, sideways step and walking speed.

Questionnaires: [study/QUESTIONNAIRES.md](study/QUESTIONNAIRES.md). The analysis is fixed in
advance in [study/ANALYSIS_PLAN.md](study/ANALYSIS_PLAN.md). No camera is used.

> **Status:**
> - Detection, tracking, planning and the simulator are written and tested on the host
>   (16 tests).
> - `run.py` for the real robot is written but **has not run on hardware**; the bring-up checks
>   are in [docs/HARDWARE.md](docs/HARDWARE.md).
> - The study **has not been run**, and no participant data exists.

## Build and run

Needs Python 3.10+ and numpy, with
[lidar-mapping-navigation](https://github.com/FaizanSSDQ/Robotics-and-HRI-Projects/tree/main/lidar-mapping-navigation) installed with `pip install -e` (its `mapnav` package).

```bash
make test              # 16 tests, about 30 s
make results           # 180 simulated runs -> results/sim_results.csv (about 15 min)
make figures           # docs/img/*.svg
```

On the robot (Raspberry Pi, RPLIDAR on USB, base from project #6):

```bash
python3 run.py --map corridor.yaml --lidar /dev/ttyUSB0 --base /dev/ttyACM0 --goal 6 0 --goal 0 0
python3 run.py ... --mode baseline       # for the study
python3 run.py ... --keep left           # where people keep left
```

## Repository layout

```
socialnav/   detect.py, track.py, social.py (planner), people.py + sim.py (simulator), maps.py
run.py       the program for the robot
tools/       run_experiments.py, make_figures.py
results/     sim_results.csv (one row per simulated run)
tests/       16 unit and scenario tests
study/       protocol, questionnaires, analysis plan
docs/        ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- The pedestrian model is simple: no groups, no stopping, no looking at phones, and no one is
  curious about the robot. Its keep-right habit decides most passing sides on its own, so the
  robot's side rule changes less here than it might with real people.
- The robot knows its pose exactly in the simulator.
- Legs are thin: at 4–5 m a 1° LiDAR hits a leg with one beam at most. Long coats or skirts
  join the legs into one blob. Neither has been tested on hardware yet.
- The social-cost parameters were set by hand. I tuned them until the robot stopped doing
  unsafe things in the corridor, not to optimise the table above.
- 20 seeds per condition is enough to see the time cost and the wrong-rule effect, not small
  differences in distance.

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
