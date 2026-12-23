# ROS 2 Stack for the Differential-Drive Robot

**A ROS 2 (Jazzy) workspace for the [differential-drive robot](../diff-drive-ekf-robot) with its
LiDAR: a URDF model, a bridge node for the base, my own mapping navigator from
[project #9](../lidar-mapping-navigation) as a ROS node, and the standard slam_toolbox + Nav2
stack set up the same way, so the two can be compared on the same robot.**

![ROS 2](https://img.shields.io/badge/ROS%202-Jazzy-22314E?logo=ros&logoColor=white)
![Nav2](https://img.shields.io/badge/Nav2-slam__toolbox-1f6fd1)
![Python](https://img.shields.io/badge/Python-3.12-3776AB?logo=python&logoColor=white)
![Tests](https://img.shields.io/badge/host%20tests-30%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![Nodes and topics](docs/img/system.png)

## Why

The earlier robots talk to a PC through their own small text protocols. That is fine for one
project, but most robotics software is built on ROS 2, and tools like RViz, slam_toolbox and
Nav2 only work with a robot that publishes the usual topics and frames. This project is the
step from "my own scripts" to "a normal ROS 2 robot", for the robot I already have:

- the robot described in **URDF**, so RViz and the TF tree know where the wheels and the
  LiDAR are;
- the base's protocol turned into **`/odom`, TF and `/cmd_vel`** by a bridge node (the robot's
  firmware stays as it is);
- **two ways to navigate**: my navigator from #9 wrapped as a node, and slam_toolbox + Nav2
  with the same speeds and margins.

## What is in it

| Package | What it does |
|---|---|
| `ddbot_description` | URDF: chassis, two 68 mm wheels 150 mm apart (the firmware's values; a test checks they match), caster, IMU and LiDAR frames. `display.launch.py` shows it in RViz. |
| `ddbot_bridge` | Reads the base's 50 Hz odometry lines, publishes `/odom` with the EKF's variances and the `odom → base_footprint` transform, sends `/cmd_vel` as `V v w` and repeats it while fresh (the base stops itself 0.5 s after the last command). Replaces the simpler `tools/ros2_bridge.py` of #6 (all but its `/waypoints` topic, which a planner on the Pi does not need). |
| `ddbot_mapnav` | #9's navigator in a node: `/scan` + `/odom` + `/goal_pose` in; `/map`, `/plan`, `/cmd_vel` and the `map → odom` correction out. The navigator code is imported from #9, not copied. |
| `ddbot_bringup` | `robot.launch.py` (model, bridge, rplidar_ros), `mapnav.launch.py` (option A), `slam_nav2.launch.py` (option B: slam_toolbox, NavFn A* planner, regulated pure pursuit, spin / back-up / wait) with its parameter files. |

## One thing measured: timestamps

Each odometry line carries the base's own millisecond counter. The old bridge ignored it and
stamped every line with the time it arrived on the PC. That time includes the USB and
scheduling delay, which jitters, and slam_toolbox and the Nav2 costmaps use those stamps to
find where the robot was when each scan was taken.

The new bridge keeps the smallest (arrival − base time) seen over the last 5 s and stamps with
base time + that, which removes the jitter and follows the drift between the two clocks.

![Clock sync](docs/img/clock_sync.png)

| 10 min of 50 Hz odometry, simulated USB delay | Stamp error: spread (std) | 99 % within | Sideways error at 4 m, turning at 1 rad/s (99 %) |
|---|---|---|---|
| Arrival time (old bridge) | 3.0 ms | 19.4 ms | 66 mm |
| **Base time + running-minimum offset** | **0.09 ms** | **1.0 ms** | **2 mm** |

The delay model is an assumption: 0.5 ms fixed, 0–1 ms USB polling, about 1.5 ms of
scheduling, and a 5–30 ms stall in 2 % of the lines. The bridge logs the real numbers every
10 s, so this can be checked on the Pi.

## Status and tests

> **Status: not run on ROS yet.** ROS 2 is not installed on the PC this was written on. The
> launch files and the Nav2 / slam_toolbox parameter names are written for ROS 2 Jazzy from its
> documentation and have not been started. The robot and the LiDAR have not been run with it.

What *is* tested (`make test`, 30 tests, about 5 s, no ROS needed):
- protocol parsing against the exact `printf` format in the #6 firmware source; clock sync
  with jitter, 100 ppm clock drift, counter wrap and a base restart; frame transforms; LaserScan
  conversion with a turned laser; the map message layout;
- the package files against each other and against the firmware: wheel size and spacing, the
  URDF tree, laser frame and offset in URDF and launch files, entry points, dependencies, Nav2
  servers and plugins, RViz topics;
- **both nodes running on a small fake rclpy** (`tests/fake_ros.py`, with strict messages so a
  wrong field name fails). The mapping node drives #9's simulated robot to a goal 3 m away
  only through the ROS topics, and its `map → odom` transform puts the robot within 6 cm of
  where it really is.

I broke the code on purpose twice to make sure the tests notice: a scan turned by 180° and
switching the clock sync off both make a test fail.

## Build and run

On the Raspberry Pi with Ubuntu 24.04 and ROS 2 Jazzy (full list in [docs/HARDWARE.md](docs/HARDWARE.md)):

```bash
sudo apt install ros-jazzy-rplidar-ros ros-jazzy-slam-toolbox ros-jazzy-navigation2 python3-serial
cd ros2_ws && colcon build --symlink-install && source install/setup.bash
export PYTHONPATH=$PYTHONPATH:$HOME/robot/lidar-mapping-navigation

ros2 launch ddbot_bringup robot.launch.py          # just the robot: /odom, /scan, TF
ros2 launch ddbot_bringup mapnav.launch.py         # option A: my navigator
ros2 launch ddbot_bringup slam_nav2.launch.py      # option B: slam_toolbox + Nav2
```

Send goals from RViz with "2D Goal Pose".

On any PC, without ROS:

```bash
make test             # make test PY=python on Windows
make figures          # the clock-sync study
```

## Repository layout

```
ros2-diffdrive-stack/
├── ros2_ws/src/
│   ├── ddbot_description/   urdf/, launch/display.launch.py, rviz/
│   ├── ddbot_bridge/        protocol.py, clock_sync.py, bridge_node.py
│   ├── ddbot_mapnav/        convert.py, mapnav_node.py
│   └── ddbot_bringup/       launch/ (robot, mapnav, slam_nav2), config/ (nav2, slam_toolbox)
├── tests/      fake_ros.py, test_stack.py
├── tools/      clock_sync_study.py
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **Not run on ROS** (see Status). Expect some parameter or launch fixes on the first start.
- **Scan time vs odometry time** in `ddbot_mapnav`: each scan is matched starting from the
  latest odometry pose, not the pose at the scan's own time. At 0.25 m/s that is at most a few
  centimetres, which the matcher's ±10 cm window absorbs. slam_toolbox (option B) does use the
  stamps.
- **No IMU topic.** The gyro is already fused into the base's EKF; the bridge does not publish
  raw IMU data.
- **Wheel joints are fixed at 0** in `/joint_states`: the protocol has no wheel angles. The
  wheels show in RViz but do not turn.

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
