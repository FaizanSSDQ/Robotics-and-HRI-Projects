# GPS-Denied Indoor Hover: an Optical-Flow EKF in ROS 2

**An extended Kalman filter that lets a drone hold position indoors without GPS. It fuses the
IMU, a downward optical-flow sensor and a downward rangefinder, and handles the cases that
break naive versions:**
- **a box or table passing under the vehicle;**
- **a floor with no texture;**
- **the vehicle's own rotation, which the flow sensor also sees.**

**ROS 2 nodes, a custom flow message, and a simulator that flies on the filter's own output.
Simulation only: no hardware yet.**

![ROS 2](https://img.shields.io/badge/ROS%202-rclpy%20%C2%B7%20custom%20msg%20%C2%B7%20diagnostics-22314E?logo=ros)
![Estimation](https://img.shields.io/badge/estimation-EKF%20%C2%B7%20flow%20%2B%20range%20%2B%20IMU-0f766e)
![Tests](https://img.shields.io/badge/tests-24%20Python-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System](docs/img/system.png)

## Why

Project #14 found that a multirotor's accelerometer cannot tell tilt from acceleration, and
that the real fix is a sensor that measures velocity. Indoors that sensor is optical flow: a
small downward camera that reports how fast the floor moves. It gives velocity divided by
height, so it needs a rangefinder for scale. Both sensors see the vehicle's rotation and
whatever is lying on the floor. This project builds the filter, and measures what each part
of it is worth.

## How

| Part | What it does |
|---|---|
| State | Position, velocity, accelerometer bias, and the height of the terrain under the vehicle (10 states). Attitude comes from the flight controller. |
| Predict | IMU at 200 Hz: `a = R (f − b) + g`. |
| Range | `r cos(tilt) = z − t`, 3σ gate. If readings stay outside the gate, on one side, for 0.25 s, the terrain moved: `t` takes the step and `z` stays. |
| Flow | Gyro rotation removed, then `flow = v_body / distance`. Noise grows as the sensor's quality drops (as in PX4's EKF2); skipped at quality 0 or when saturated. |
| ROS 2 | `flow_ekf` node: `/imu`, `/optical_flow` (`flow_msgs/OpticalFlow`), `/range` → `/odom`, TF, `/diagnostics` (innovations, terrain steps, sensor counts). |
| Simulator | Quad with attitude lag and drag, a 0.3 m box, a glossy patch with no texture, gusts. Its position controller flies on `/odom`, so estimate error becomes real drift. |

More in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Results (simulation)

A 3 m square at 1 m height and 0.5 m/s, 60 s, over a 0.3 m box and a glossy patch. 10 seeds;
every estimator gets the same sensor data, and the controller flies on the full EKF.

![Estimate](docs/img/estimate.png)

| Estimator | Calm: final drift, mean / worst (m) | Gusts: final drift, mean / worst (m) | Gusts: velocity error RMS (m/s) |
|---|---|---|---|
| **This EKF** (flow + range + terrain) | **0.21 / 0.46** | **0.18 / 0.34** | **0.058** |
| without gyro compensation of the flow | 0.23 / 0.50 | 0.49 / 1.18 | 0.142 |
| flow scaled by a fixed 1 m height | 1.03 / 2.11 | lost in 2 of 10 runs | – |
| IMU only | 212 | 258 | 5.1 |

**What the experiments showed:**

1. **Range is altitude only if nothing is on the floor.**
   - Treating range as altitude, the vehicle climbed 0.43 m over the 0.3 m box: the controller
     "corrects" the apparent drop.
   - With the terrain state it moved 0.05 m, which is its normal altitude wobble.
   - Steps smaller than the gate (about 0.17 m) still leak through. A 0.15 m step is the worst
     case: 0.22 m of climb, the same as without the terrain state.
2. **Gyro compensation matters only when the vehicle rotates.**
   - In calm air the drift with and without it is nearly the same (0.21 / 0.23 m).
   - In gusts the attitude keeps correcting, the flow sees the rotation as motion, and the drift
     grows 2.7 times (0.49 m).
   - The filter also becomes overconfident: NEES 8.6 against 1.6.
3. **The flow needs the measured height.**
   - With a fixed 1 m scale, drift is 5 times larger in calm air.
   - In 2 of 10 gusty runs the estimate left the flow gate during the takeoff (real height ≪
     1 m) and never came back.
4. **Holding still for two minutes:** after 120 s the vehicle was 0.22 m from its start on
   average (worst 0.37 m). Position is not observable from flow, so it random-walks; it does not
   run away.
5. **No texture: about 2 s without flow over the glossy patch.** The error grew from 0.16 to
   0.31 m on average (worst 0.75 m). The filter coasts on the IMU, and `/diagnostics` shows the
   flow count stop.

![Box sweep](docs/img/box.png)

**Three bugs the simulator caught in my first version** (details in ARCHITECTURE.md):
1. **Process noise as a density.** I entered the accelerometer's per-sample noise as a noise
   density: 200× too much. The filter then trusted every range reading and the gate never
   fired.
2. **A 5σ gate.** At 1 m height that is 28 cm, and the 30 cm box slipped through.
3. **The terrain step.** With a loose terrain covariance and no hysteresis, one noisy reading
   after a brief crossing put 0.37 m into the altitude (1 seed in 200). After the fix: 0 in
   200, and a regression test covers that seed.

## Build and run

Tests and experiments need Python 3 and numpy; `tests/fake_ros.py` stands in for rclpy and
the message packages.

```bash
make test          # 24 tests: filter maths, gating, terrain, and full flights through the ROS nodes (~20 s)
make experiments   # results/*.csv (~6 min)
make figures       # docs/img/*.svg
```

With ROS 2 (Humble or Jazzy):

```bash
cd ros2_ws && colcon build && source install/setup.bash
ros2 launch flow_ekf flow_ekf.launch.py sim:=true sim_script:=$PWD/../sim/sim_node.py
ros2 topic echo /diagnostics
```

> **Status:**
> - **Verified in simulation:** the filter (24 tests, including a finite-difference check of the
>   flow Jacobian) and both nodes on a fake rclpy. The tests were checked by breaking the
>   code on purpose: the flow-rotation sign, the terrain step, the Jacobian, the bias coupling and
>   the range tilt each make them fail.
> - **Not yet run on a ROS 2 install or on hardware.** [docs/HARDWARE.md](docs/HARDWARE.md)
>   lists the planned sensors and the bring-up checks.
> - **Sensor noise values are datasheet-level guesses.** The NEES is about 1.9 against 6 for
>   a consistent filter, so the covariance is conservative.

## Repository layout

```
ros2_ws/src/flow_ekf/   ROS 2 package: ekf.py (the filter), ekf_node.py, launch, config
ros2_ws/src/flow_msgs/  OpticalFlow.msg
sim/                    indoor_sim.py (vehicle, room, sensors, controller), sim_node.py (ROS 2)
tests/                  test_ekf.py, test_nodes.py, harness.py, fake_ros.py
tools/                  run_experiments.py, make_figures.py, svgplot.py
results/                CSVs from run_experiments.py
docs/                   ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **Flat floor plus boxes.** Slopes, stairs taller than the range limit, and moving objects
  (people, a robot) are not modelled. A person walking under the drone is a terrain step that
  moves.
- **Attitude from the flight controller**, assumed good to about 0.5°. The filter does not
  estimate it.
- **No yaw estimate.** The simulated vehicle keeps its heading.
- **No latency.** Real flow sensors deliver their reading tens of milliseconds late; EKF2
  buffers for that and this filter does not.
- **Position drifts.** Flow gives velocity; without a map or markers, position random-walks.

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
