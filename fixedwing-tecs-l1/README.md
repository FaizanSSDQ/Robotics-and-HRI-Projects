# Fixed-Wing Autopilot: TECS and L1 Guidance on a 6-DOF Model, with ROS 2

**A small fixed-wing UAV autopilot built from the textbook up, in three layers:**
- **attitude loops** (roll, pitch, sideslip), with gains computed from the airframe's own
  transfer functions;
- **TECS**, total energy control: throttle sets the total energy, pitch sets how it is split
  between height and speed;
- **L1 guidance** for waypoint legs and loiter circles: the aircraft version of the pure-pursuit
  controller from my [path-tracking project](https://github.com/FaizanSSDQ/Automation-and-Signal-Processing-Projects/tree/main/python/autonomous-path-tracking).

**Each layer is compared with the simple controller it replaces, on a 6-DOF model with wind,
and runs as ROS 2 nodes. Simulation only.**

![ROS 2](https://img.shields.io/badge/ROS%202-rclpy%20%C2%B7%20custom%20msgs%20%C2%B7%20diagnostics-22314E?logo=ros)
![Flight dynamics](https://img.shields.io/badge/model-6--DOF%20%C2%B7%20quaternions%20%C2%B7%20RK4-0f766e)
![Tests](https://img.shields.io/badge/tests-21%20Python-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System](docs/img/system.png)

## Why

My earlier projects steered a car along a path (pure pursuit, Stanley) and flew quadrotors. A
fixed-wing aircraft adds two problems that neither has:
- **Height and speed are coupled.** Pull up and you climb, but you also slow down. Two separate
  loops (pitch for height, throttle for speed) fight each other. TECS treats them as one energy
  budget.
- **It cannot stop or turn on the spot, and the wind moves it.** Path following has to work
  with a minimum speed, a bank limit and a crosswind that can be 40 % of the airspeed.

## How

| Part | What it does |
|---|---|
| Model | Rigid body with quaternion attitude, RK4 at 100 Hz. Airframe: the Aerosonde-class UAV of Beard and McLain, *Small Unmanned Aircraft* (2012), with every aerodynamic coefficient from the book's companion code, the blended stall model and the drag polar. Simple propeller model, with a motor I sized to give about 5.5 m/s of climb at 25 m/s. Steady wind plus gusts. |
| Attitude | Roll → aileron, pitch → elevator (with trim feed-forward), sideslip → rudder. kp and kd come from the roll and pitch transfer functions at 25 m/s. |
| TECS | Total energy rate `ḣ + V·V̇/g` → throttle; energy balance rate `w·ḣ − (2−w)·V·V̇/g` → pitch. Near the minimum speed, w goes to 0: pitch then controls only the speed. |
| Baseline (longitudinal) | Decoupled PID: pitch holds altitude, throttle holds airspeed. |
| L1 | Lateral acceleration `a = 2 V² sin η / L1`, bank = atan(a/g) (at most 35°), with `L1 = damping · period · V / π`. Legs as lines, loiter as a circle. |
| Baseline (lateral) | Fly to waypoint: turn the course toward the next waypoint. |
| ROS 2 | `sim_node` (/fw/controls → /fw/odom, /fw/air_data), `autopilot_node` (→ /fw/controls, /fw/l1_target, /diagnostics), `mission_pub` (/fw/mission as nav_msgs/Path). Custom messages in `fw_msgs`. |

More in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Results (simulation)

### Height and speed: TECS vs decoupled PID

![TECS](docs/img/tecs.png)

| Manoeuvre (from 100 m, 25 m/s) | TECS | Decoupled PID |
|---|---|---|
| Climb 100 m | no overshoot; airspeed 24.8–25.7 m/s | 13 m overshoot; airspeed down to 24.0 m/s |
| Slow down to 19 m/s | height within 1.4 m | height drops 4.8 m |
| Speed up to 28 m/s | height within 1.1 m | height within 1.4 m |
| Weak motor and a climb demand | keeps 20.4 m/s, **descends 97 m in 115 s** (0.8 m/s) | climbs 100 m, airspeed **down to 15.8 m/s** |

### Path following: L1 vs fly-to-waypoint

A 1.5 × 1 km box at 25 m/s. Cross-track error on the straight parts of the legs (from 300 m
after a corner to 100 m before the next):

| Wind | L1: RMS / max (m) | Fly to waypoint: RMS / max (m) |
|---|---|---|
| calm | **0.8 / 2.3** | 24.6 / 41.4 |
| 5 m/s | 1.4 / 13.0 | 27.6 / 63.1 |
| 10 m/s from the west | 3.5 / 34.3 | 34.2 / 84.7 |
| 7 + 7 m/s (diagonal) | 4.3 / 45.1 | 31.5 / 117 |

![L1](docs/img/l1.png)

**What the experiments showed:**

1. **TECS removes the fight between the loops, until it runs out of energy.**
   - In normal manoeuvres it climbs without overshoot, and when slowing down it holds height
     within 1.4 m (PID: 4.8 m).
   - With a weak motor, the climb and the speed demand were both saturated. TECS then settled
     where its weighted errors balance: a steady 0.8 m/s descent at 20.4 m/s, all the way down.
     The PID held height and let the speed fall to 15.8 m/s, 2 m/s below the minimum I set.
   - Neither answer is complete: protecting the speed is the safer rule, but something above
     TECS (the mission) must notice that the climb is impossible and change the demand. PX4 and
     ArduPilot add such logic; I did not.
2. **L1 holds the line; fly-to-waypoint does not try.** After every corner the baseline points at
   the next waypoint from wherever it is, so it flies a diagonal and never rejoins the leg
   (24 m RMS even in calm air). At the corners themselves both are the same (60–120 m): that is
   the turn radius at 35° of bank, not the guidance.
3. **The L1 period has a sweet spot.** In gusty crosswind, 10 s gave the smallest error
   (0.5 m RMS). At 6 s the aircraft chased every gust (roll activity 6.5° against 2.7°) and
   tracked worse; at 30 s it was too slow to correct (6.9 m). The common default of 20 s gave
   1.8 m here. The best value for a real aircraft depends on its sensor delays.
4. **The bank limit sets the smallest circle you can fly in wind.** A 120 m loiter is fine in
   calm air (118 m flown). In 10 m/s of wind, the downwind side needs a 46° bank, so the circle
   blew out to 183 m. The limit `(V + W)² / (g · tan 35°)` = 178 m predicts it. At 200 m the
   radius stayed within 2.6 m in every wind.
5. **On a circle, L1 is exact.** With damping 1/√2 the gain is 2, and on the circle `sin η = L1/2R`,
   so L1 commands exactly `V²/R`: the same geometry as pure pursuit on a car (a unit test checks
   it).

## Build and run

Python 3 with numpy. `tests/fake_ros.py` stands in for rclpy and the message packages.

```bash
make test          # 21 tests: model physics, loops, TECS, L1, mission, both nodes (~1 min)
make experiments   # results/*.csv (~12 min)
make figures       # docs/img/*.svg
```

With ROS 2 (Humble or Jazzy):

```bash
cd ros2_ws && colcon build && source install/setup.bash
ros2 launch fw_autopilot fw.launch.py wind_e:=7.0
ros2 topic echo /diagnostics
```

> **Status:**
> - **Verified in simulation:** 21 tests, including physics checks of the model (trim, free fall,
>   coordinated-turn radius, ENU/NED frames) and the nodes flying a mission on a fake rclpy. The
>   tests were checked by breaking the code on purpose: the L1 sign, the TECS speed priority, the
>   body-frame conversion and the leg switching each make them fail.
> - **Not run on a ROS 2 install, in PX4/ArduPilot SITL or on an aircraft.**
> - **The autopilot flies on the true state.** There is no estimator, no sensor noise and no
>   delay; a real aircraft would need a larger L1 period and softer gains.

## Repository layout

```
ros2_ws/src/fw_autopilot/fw_autopilot/
    model.py        6-DOF model, airframe, wind, trim
    control.py      attitude loops (gain design), TECS, decoupled PID
    guidance.py     L1 (lines, loiter), fly-to-waypoint, mission
    autopilot.py    the layers wired together; a flight runner
    frames.py       NED/FRD <-> ENU/FLU for ROS
    sim_node.py, autopilot_node.py, mission_pub.py
ros2_ws/src/fw_msgs/   Controls.msg, AirData.msg
tests/          test_model.py, test_control.py, test_nodes.py, fake_ros.py
tools/          run_experiments.py, make_figures.py
results/        CSVs behind the tables
```

## Limits

- **True state, no estimator.** Combining this with an attitude/position estimator (like the
  EKF of my earlier projects) is the obvious next step.
- **One airframe, one altitude, no ground.** The "descent" in the weak-motor case would end in
  the ground; nothing models terrain or landing.
- **No take-off, landing or stall recovery.** Cruise, climb and loiter only.
- **The motor is sized by me**, so that the aircraft can run out of climb performance; the book's
  motor is far stronger.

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
