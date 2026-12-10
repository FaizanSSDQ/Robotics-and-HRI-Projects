# LiDAR Mapping and Navigation

**The [differential-drive robot](../diff-drive-ekf-robot) gets a 2D LiDAR and a Raspberry Pi. It
builds a map of a flat it has never seen, keeps track of where it is in that map, and plans its
own way to the goals you give it, around walls and through doors, replanning when a door it
knew is suddenly closed.**

![RPLIDAR](https://img.shields.io/badge/LiDAR-RPLIDAR%20A1-1f6fd1)
![Python](https://img.shields.io/badge/Python-3.11%2B-3776AB?logo=python&logoColor=white)
![NumPy](https://img.shields.io/badge/NumPy-only-013243?logo=numpy&logoColor=white)
![Tests](https://img.shields.io/badge/host%20tests-21%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![Maps](docs/img/maps.png)

## Why

The robots in the earlier projects only know how far they have driven. The EKF of project #6
makes that good over a few metres, but over a tour of a flat the error grows to tens of
centimetres, enough to miss a door. And they have no idea where the walls are.

This project adds the missing layer, kept deliberately small:

- **Mapping:** an occupancy grid, 5 cm cells, built from the LiDAR scans.
- **Localisation:** each scan is fitted to the map built so far, which corrects the odometry.
- **Planning:** A* on that map. Unknown space counts as free, so the robot explores as it goes.
- **Following:** pure pursuit along the path, the same idea as in my
  [path-tracking project](https://github.com/FaizanSSDQ/Automation-and-Signal-Processing-Projects/tree/main/python/autonomous-path-tracking),
  here for a robot that can turn on the spot instead of a car with a
  [bicycle model](https://github.com/FaizanSSDQ/Automation-and-Signal-Processing-Projects/tree/main/python/bicycle-kinematic-model).

It is not a full SLAM system: no loop closure and no particle filter. The aim is to understand
each piece well enough to write it, then measure what it gets right and wrong.

## How

![Data flow](docs/img/system.png)

| Part | What it does |
|---|---|
| **Occupancy grid** | Log-odds per cell. Each beam makes the cells it passes more "free" and its end cell more "wall". Values are clamped, so the map can change when something moves. Saved in the ROS `map_server` format (`.pgm` + `.yaml`). |
| **Scan matching** | Tries every pose within ±10 cm and ±3° of the odometry guess and scores how close the scan's end points land to walls in the map. Coarse search first (2 cm, 0.5°), then fine (1 cm, 0.2°). Not trusted if too few points match, e.g. when looking through a door into unknown space. |
| **A\* planner** | 8-connected A* on the map with walls grown by 22 cm (15 cm robot + 7 cm margin), and extra cost near walls so paths stay in the middle of doors. The path is shortened with straight line-of-sight segments. Replans every 2 s, and at once if a new scan shows a wall across the path. |
| **Pure pursuit** | Follows the path at 0.25 m/s with 0.35 m look-ahead; turns on the spot if the path is behind it; slows down for the goal. |
| **Robot** | The base from project #6 sends its EKF pose at 50 Hz and takes `V v w` speed commands. An RPLIDAR A1 driver (`mapnav/rplidar.py`) reads the scans. |

## Results (simulation)

`mapnav/sim.py` simulates a 10 m × 8 m flat with two rooms, two doors, a divided room on each
side and some furniture. The LiDAR has 360 beams, 5 scans/s, 8 m range and 1 % range noise.
The odometry drifts like project #6's EKF: 1 % distance scale error, 1 % turn scale error and a
small left-over gyro bias. The navigator only sees odometry and scans, never the true pose.

**An 8-goal tour of the flat, 36 m** (figure at the top and below):

| | Goals reached | Position error, mean / worst / at the end | Map walls within 7.5 cm of a real wall |
|---|---|---|---|
| **With scan matching** | **8 of 8** | **2.0 / 4.4 / 0.4 cm** | **72 %** |
| Odometry only | 3 of 8 | 29 / 64 / 55 cm | 23 % |

![Error](docs/img/error.png)

**10 random tours of 6 goals each** (280 m in total):

| | Goals reached | Position error |
|---|---|---|
| **With scan matching** | **60 of 60** | mean 2.7 cm, worst 8.6 cm |
| Odometry only | 43 of 60 | 15 cm on average at the end of a tour |

The closest the robot came to a wall in any run was 19 cm (the body's edge is at 15 cm).

**Door closed after mapping:** the robot drives through the lower door to the far room; the door
is then closed. On the way back it plans through the door it knows, sees the new wall, replans
and goes round through the upper door (right-hand map above).

Things I learned on the way, in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md):
- With only the coarse search, the heading settled 0.3–0.8° off on average, the map grew
  slightly crooked, and the error stayed at 5–8 cm. The fine second pass brought it to 2 cm.
- If the walls lie exactly on cell boundaries, the map is a little off from the real walls, and
  the matching error is four times larger than with walls through cell centres (1.6 vs 0.4 cm). The simulator uses a
  grid shifted by a quarter cell, the middle case, so the results are not flattered.
- With only 3 cm of margin around walls, pure pursuit cut a door corner to 5 mm from the wall.

> **Status:** simulation only. The navigator in the simulator is the same code `run.py` runs on
> the Pi, and the RPLIDAR node parser is tested against hand-made packets. **No LiDAR and no robot
> have been run yet.** The scan is taken at one instant in the simulator; the real A1 takes
> 0.18 s per turn while the robot moves. [docs/HARDWARE.md](docs/HARDWARE.md) lists the floor tests.

## Build and run

On the Raspberry Pi (parts and setup in [docs/HARDWARE.md](docs/HARDWARE.md)):

```bash
python3 -m venv .venv && . .venv/bin/activate && pip install -r requirements.txt
python3 run.py --lidar /dev/ttyUSB0 --map-only                     # push it around, get map.pgm
python3 run.py --lidar /dev/ttyUSB0 --base /dev/ttyACM0 --goal 3 0 --goal 3 2.5 --goal 0 0
```

Goals are in metres, in the frame of where the robot started (facing +x).

On a PC (numpy only):

```bash
make test             # 21 tests, about 40 s.  make test PY=python on Windows
make figures          # the figures and the random-tour table, about 8 min
```

## Repository layout

```
lidar-mapping-navigation/
├── mapnav/     world (simulated rooms, LiDAR), grid, matcher, planner, robot, navigator,
│               sim; rplidar and base (pyserial, on the robot)
├── run.py      the program on the Pi
├── tests/      test_mapnav.py
├── tools/      make_figures.py
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **No loop closure.** Errors that slip past the matcher stay in the map. Fine for one flat; for
  a building, a SLAM package such as `slam_toolbox` is the right tool.
- **Brute-force matching** only corrects small errors (±10 cm, ±3° per scan). If the robot is
  picked up and moved, it is lost.
- **Python speed.** Matching takes about 30 ms per scan and one plan 50–70 ms on a PC. A Pi is
  slower; the hardware notes say what to trade if it cannot keep up.
- **Static world in the simulator,** apart from the closed door: no people walking past.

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
