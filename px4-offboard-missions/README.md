# PX4 Offboard Missions with ROS 2

**A ROS 2 node that flies waypoint missions on PX4 in offboard mode. It:**
- **plans a minimum-snap trajectory and scales it to speed and acceleration limits;**
- **checks the plan against a geofence before it arms;**
- **does the offboard handshake PX4 requires;**
- **streams position, velocity and acceleration set-points at 50 Hz;**
- **hands the landing back to PX4.**

**It is tested against a PX4-like emulator (not PX4 itself) on every exit path: refused
offboard, a stalled stream, a pilot take-over, a geofence breach and a lost position. The
experiments compare three ways of sending the same mission, in wind.**

![ROS 2](https://img.shields.io/badge/ROS%202-rclpy%20%C2%B7%20px4__msgs%20%C2%B7%20uXRCE--DDS-22314E?logo=ros)
![PX4](https://img.shields.io/badge/PX4-v1.15%20offboard-2f6fd1)
![Planning](https://img.shields.io/badge/planning-minimum%20snap%20%C2%B7%20geofence-0f766e)
![Tests](https://img.shields.io/badge/tests-26%20Python-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System](docs/img/system.png)

## Why

Project #14 was the inner loop: a flight controller holding attitude. This one sits on the
other side, where most drone research code lives: a companion-computer node that tells PX4
where to go. The hard part is not the maths; it is the contract with PX4:
- PX4 refuses offboard mode until a set-point stream is already running.
- It fails over by itself when that stream stops.
- It can leave offboard mode at any time, and the node must notice and stop.

The trajectory side uses minimum snap (Mellinger and Kumar, 2011), the standard choice for
quadrotors, solved in closed form.

## How

| Part | What it does |
|---|---|
| Plan | 7th-order polynomial per segment, continuous to snap, start and end at rest; one KKT solve per axis. All segment times are scaled by one factor so the tightest limit (5 m/s, 2.5 m/s², 2 m/s up, 1 m/s down) is just met. |
| Geofence | Cylinder (40 m) + altitude band (1–30 m). The sampled plan must stay 2 m inside, or the node refuses to arm (`REJECTED`). In flight a breach → `VEHICLE_CMD_NAV_LAND`. |
| Handshake | Stream a hold set-point for 1 s → `DO_SET_MODE` offboard + `ARM`, repeated each second → wait for `nav_state` 14 and armed, or give up after 5 s (`ABORTED`). |
| Flight | `TAKEOFF` (rest-to-rest climb) → `MISSION` → `HOLD` 2 s → `LAND` (PX4's land mode) → `DONE` when disarmed. |
| Yield | If `nav_state` leaves offboard for any reason, the node goes to `YIELDED` and stops sending. PX4 keeps the last word. |
| Emulator | `sim/px4_emu.py`: PX4's offboard rules (COM_OF_LOSS_T = 1 s), arming and auto-disarm, the cascaded position controller with PX4 v1.15 default gains and tilt limit, land mode at 0.7 m/s, a point-mass vehicle with attitude lag, drag, wind and gusts. |

Detail: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md). Real PX4 SITL: [docs/SITL.md](docs/SITL.md).

## Results (PX4-like emulator)

A 15 m square at 5–8 m altitude, back to home. 10 seeds per row; wind from a different
direction for each seed, gusts at 30 % of the mean.

![Tracking](docs/img/tracking.png)

| Strategy | Wind (m/s) | Mission (s) | Tracking error RMS (m) | Off the straight lines, max (m) | Peak accel (m/s²) | Tilt max (°) |
|---|---|---|---|---|---|---|
| Step to each waypoint | 0 | 10.5 | – | 1.5 | 16.0 | 45 (limit) |
| Step, MPC_XY_VEL_MAX = 5 m/s | 0 | 15.2 | – | 1.8 | 10.7 | 45 (limit) |
| Min-snap, position only | 0 | 26.5 | 3.57 | 7.8 | 2.2 | 12.9 |
| Min-snap + feed-forward | 0 | 26.5 | **0.46** | 7.9 | 2.2 | 12.9 |
| Min-snap + feed-forward | 6 | 26.5 | 0.57 | 8.0 | 3.8 | 21.6 |
| Min-snap + feed-forward, segments ≤ 5 m | 0 | 37.7 | **0.21** | **0.6** | 2.9 | 17.0 |
| Min-snap + feed-forward, segments ≤ 5 m | 6 | 37.4 | 0.39 | 0.7 | 3.8 | 21.8 |

Every one of the 150 flights completed. Full table: `results/strategies.csv`.

**What the experiments showed:**

1. **Send the velocity and acceleration, not just the position.**
   - With position only, PX4's position loop (P = 0.95) lags a moving set-point by about
     speed / P: 3.6 m RMS at 5 m/s.
   - The same plan with feed-forward: 0.46 m RMS, 8 times less, with the same peak
     acceleration. It costs three more arrays in the message.
2. **Stepping the position set-point is fast and violent.**
   - PX4 does not smooth offboard position set-points. A jump of 15 m saturates the tilt
     limit (45°) and reaches 16 m/s².
   - Lowering MPC_XY_VEL_MAX to 5 m/s still saturates the tilt at every waypoint.
   - Min-snap flies the same square at 2.2 m/s² and 13° tilt, but takes 2.5 times as long.
3. **Minimum snap cuts corners wide, and only the pre-flight check saw it.**
   - With 4 long segments, the curve swings up to 7.9 m outside the square. The waypoints are
     21.2 m from home; the plan reaches 22.4 m and the flown path 23.3 m.
   - The geofence check rejected the mission for a 22 m fence before arming.
   - Splitting the segments to ≤ 5 m keeps the curve within 0.6 m, at 42 % more time.
   - The check is only as good as the plan: step mode passed it for the same fence (it flies
     the straight lines), then overshot a corner in 6 m/s wind. The in-flight check landed it.
4. **Offboard stalls: PX4 decides, after exactly 1 s.**
   - Stream gaps of 0.3, 0.6 and 0.9 s: the mission continues.
   - Gaps of 1.2, 1.5 and 3 s: PX4 switches to land 0.98 s after the last message, and the node
     sees `nav_state` 18 and yields.
5. **A lost position is PX4's problem first.**
   - When PX4 itself loses position, its own failsafe lands before the node's 0.5 s timeout.
   - The node's check matters when only the ROS side of the link fails. That case is tested
     too: the node lands 0.5 s after the topic stops.

![Offboard stall](docs/img/stall.png)

## Build and run

Tests and experiments need Python 3 and numpy; no ROS install is required (`tests/fake_ros.py`
stands in for rclpy and px4_msgs).

```bash
make test          # 26 tests: planner, geofence, and 15 flights against the emulator (~10 s)
make experiments   # results/*.csv (~2 min)
make figures       # docs/img/*.svg
```

With ROS 2 and PX4 SITL (Gazebo): see [docs/SITL.md](docs/SITL.md). In short:

```bash
make px4_sitl gz_x500                 # in PX4-Autopilot
MicroXRCEAgent udp4 -p 8888
ros2 launch px4_mission mission.launch.py mission:=config/square.yaml
```

> **Status:**
> - **Verified on the PC:** the planner, the geofence and the full state machine, against the
>   emulator (26 tests). The tests were checked by breaking the node on purpose: removing the
>   feed-forward, the stream, the yield check or either geofence check makes them fail.
> - **Not yet run against real PX4** (SITL or vehicle). Message fields and topic names follow
>   PX4 v1.15 and px4_msgs `release/1.15`.
> - **The emulator is not PX4.** It has PX4's rules and default gains but no EKF2, attitude
>   loop or motor model; real tracking errors will be larger.

## Repository layout

```
ros2_ws/src/px4_mission/   ROS 2 package: trajectory.py, geofence.py, mission_node.py,
                           launch/mission.launch.py, config/square.yaml
sim/                       px4_emu.py: PX4-like emulator (Python class + ROS 2 node)
tests/                     test_trajectory.py, test_mission.py, harness.py, fake_ros.py
tools/                     run_experiments.py, make_figures.py, svgplot.py
results/                   CSVs from run_experiments.py
docs/                      ARCHITECTURE.md, SITL.md, img/
```

## Limitations

- **Emulator, not PX4.** No EKF2, no attitude or rate loops, no motors; land detection is
  simplified. The numbers compare strategies; they are not a prediction of real tracking error.
- **Position-only geofence.** No obstacles, no terrain, no no-fly polygons.
- **Fixed yaw.** The vehicle keeps heading north.
- **Time allocation** is a trapezoid per segment plus one global scale, not optimised per
  segment.
- **No mission upload from a ground station.** Waypoints come from a YAML file.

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
