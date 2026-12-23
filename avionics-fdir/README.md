# Avionics FDIR: Triplex Sensor Redundancy Management in C, with a ROS 2 Node

**Fault detection, isolation and recovery (FDIR) for three IMUs and three barometers, the way
flight-control computers handle redundant sensors:**
- **vote** the channels (mid-value select);
- **monitor** each one (range, stale, stuck, miscompare), with persistence counters;
- **latch** the faulty channel and keep flying on the others;
- **use an analytical reference** (altitude from the accelerometer, tilt rate from gravity)
  when only two channels are left and they disagree.

**The core is plain C (no heap, no recursion, strict warnings), written against numbered
requirements, with a traceability matrix, branch coverage and a fault-injection campaign. A
ROS 2 node runs the same C code through ctypes. DO-178C-*style* practice: nothing here is
certified, reviewed or flown. Simulation only.**

![C11](https://img.shields.io/badge/C11-no%20heap%20%C2%B7%20-Wconversion%20-Werror-283593)
![ROS 2](https://img.shields.io/badge/ROS%202-rclpy%20%C2%B7%20ctypes%20%C2%B7%20diagnostics-22314E?logo=ros)
![Tests](https://img.shields.io/badge/tests-85%20C%20checks%20%C2%B7%2012%20Python-2f855a)
![Coverage](https://img.shields.io/badge/branch%20coverage-99%25-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System](docs/img/system.png)

## Why

A single sensor fault should not bring down an aircraft. Airliners carry three or more of each
flight-critical sensor and decide, many times a second, which ones to believe. The easy part
is the vote: with three channels, the median ignores one bad one. The hard parts are knowing
*which* channel to blame, and what to do when only two are left and they disagree. Then there
is no majority, and a wrong guess (switching off the good sensor) is worse than admitting
"I don't know".

This project builds that logic as a small C library, tests it the way avionics software is
expected to be tested, and measures what it can and cannot catch.

## How

| Part | What it does |
|---|---|
| Vote | 3 channels: median per axis. 2: mean, status DEGRADED. 1: that channel. 0: hold the last value, FAILED. |
| Monitors | Range (NaN counts), stale (no sample within the timeout), stuck (no change while the vote moves), miscompare (far from the others). Persistence counts up while the condition holds and down when it clears, so intermittent faults still latch. |
| Two left, disagreeing | Compare both with the analytical reference. Latch one only if it is 3× further from the reference than the other; otherwise flag UNISOLATED and keep the mean. |
| Baro reference | 3rd-order baro-inertial filter (altitude, vertical speed, accelerometer bias). It follows the baro vote only while no single channel can pull it, and is withdrawn after 5 s of coasting. |
| Gyro reference | Roll/pitch rate from the change of the gravity direction, only while the accelerometer reads 1 g ± 5 %. |
| ROS 2 | `fdir_node`: `/imuN/data` (Imu), `/baroN/pressure` (FluidPressure) → `/fdir/imu`, `/fdir/altitude`, `/fdir/events`, `/diagnostics`. `sensor_sim_node` publishes the six sensors and takes faults live on `/sim/inject`. |

| Document | Contents |
|---|---|
| [REQUIREMENTS.md](docs/REQUIREMENTS.md) | 22 numbered requirements (selection, monitors, analytical redundancy, robustness) |
| [TRACE.md](docs/TRACE.md) | Requirement → test → result, generated from tags in the tests |
| [COVERAGE.md](docs/COVERAGE.md) | gcov line and branch coverage, and why the untaken branches cannot be taken |
| [ARCHITECTURE.md](docs/ARCHITECTURE.md) | Design, the tuning decisions and the bugs the campaign found |

## Results (simulation)

A multirotor climbs to 10 m and hovers with sway. Each sensor has its own bias and noise, each
baro drifts slowly, and each IMU sees its own frame vibration. Faults are injected on one
channel at a random time; 30 flights per case.

![Example](docs/img/example.png)

**No fault:** 200 flights of 60 s (3.3 h), **0 false latches** on any sensor.

**One fault (three channels):** **0 wrong channels latched** in 1,620 faulty flights (54 cases × 30).

| Fault | Caught | Time to latch (mean) |
|---|---|---|
| Gyro bias 0.2 / 0.5 rad/s | 30/30, 30/30 | 0.34 s, 0.20 s |
| Gyro bias 0.1 rad/s | 0/30 (below threshold, masked by the vote) | – |
| Gyro drift 0.05 rad/s² | 30/30 | 3.9 s |
| Gyro, accel, baro dropout / NaN | 30/30 each | 0.20–0.69 s |
| Gyro or accel stuck | 30/30 | 0.5 s |
| Baro bias 2 m / drift 0.2 m/s | 29/30, 30/30 | 0.56 s, 9.0 s |
| Spikes (any size, 1 sample every 0.5 s) | 0/30 (masked) | – |
| Gyro scale +100 % | 28/30 | 5.9 s (up to 15 s) |

**Two faults (the second on the two left):** 360 flights, **0 good channels latched** with the
chosen margin of 3.

![Campaign](docs/img/campaign.png)

**What the experiments showed:**

1. **Most small faults are masked, not detected, and that is fine.**
   - A gyro bias of 0.1 rad/s, spikes, or a 5–20 % scale error never latched.
   - The median kept them out of the output: the worst voted-rate error stayed at the
     fault-free level (0.11 rad/s against 0.09).
   - They become a problem only if a second channel fails, which is why the design reports
     DEGRADED as soon as one is gone.
2. **A scale fault sleeps in hover.** A gyro reading twice the true rate differs from the
   others only when the vehicle rotates. In gentle hover it took 5.9 s on average and up to
   15 s; 2 flights in 30 ended before it was caught.
3. **With two channels left, the analytical tie-break is a trade-off.**
   - At margin 2 it latched the *good* baro once in 360 runs (a slow drift, where accelerometer
     bias makes the reference uncertain).
   - At margin 3, never; it catches fewer faults and flags the rest UNISOLATED (gyro bias
     0.3 rad/s: 29 → 5 of 30 isolated).
   - I chose 3: saying "unisolated" is recoverable, switching off the good sensor is not.
4. **Lower thresholds catch smaller faults, and in this model they cost nothing.**
   - From 0.3 down to 0.05 rad/s, the smallest gyro bias caught in 95 % of flights falls from
     0.4 to 0.075 rad/s, with no false latches.
   - A real airframe has more vibration and temperature drift than this model, so I kept a
     margin: 0.15 rad/s, which still catches 0.2 rad/s.

**Three bugs the campaign caught in my first version** (details in ARCHITECTURE.md):
1. **A 2nd-order altitude filter.** Accelerometer bias became a 0.2 m/s velocity error, so the
   reference drifted like a faulty baro → a 3rd-order filter with a bias state.
2. **The reference followed the faulty channel.** With two baros it tracked their mean, so a
   slow drift pulled the reference along → it stops following when the spread grows.
3. **The last baro was never trusted.** The reference coasted forever, drifted away, and the
   monitor latched the healthy last channel → trust it when it is the only one left.

## Build and run

C11 and gcc (MinGW works on Windows); Python 3 with numpy for the ROS tests and figures.
`tests/fake_ros.py` stands in for rclpy.

```bash
make test          # 24 C tests, 85 checks
make strict        # core/ with -Wall -Wextra -Wconversion -Wdouble-promotion -Wshadow -Werror
make coverage      # gcov
make trace         # docs/TRACE.md (also runs tools/check_rules.py)
make campaign      # results/*.csv: single, dual, false-alarm and threshold campaigns (~30 s)
make lib ros-test  # build/libfdir.so, then 12 Python tests of the nodes on the C core
make figures       # docs/img/*.svg
```

With ROS 2 (Humble or Jazzy):

```bash
make lib
cd ros2_ws && colcon build && source install/setup.bash
ros2 launch fdir_ros fdir.launch.py sim:=true lib_path:=$PWD/../build/libfdir.so
ros2 topic pub --once /sim/inject std_msgs/String "{data: 'gyro 1 bias 0.5'}"
ros2 topic echo /fdir/events
```

> **Status:**
> - **Verified in simulation:** the C core (85 checks, 100 % lines, 99 % branches; the tests
>   were checked by breaking the code on purpose: the median, the persistence, the stale
>   monitor, the NaN check, the tie-break, its margin, the coast limit and the last-baro rule
>   each make them fail) and both ROS nodes on a fake rclpy, calling the real C library.
> - **Not run on a ROS 2 install or on hardware.** No real IMU or baro data yet.
> - **Not certified.** The requirements, trace and coverage follow the DO-178C *pattern* for
>   practice. There is no independent review, no MC/DC, no tool qualification.

## Repository layout

```
core/          fdir.c (vote, monitors), fdir_ana.c (analytical references), fdir_unit.c (the unit, flat API)
tests/         test_fdir.c (requirements-tagged), sim.c (triplex sensors + faults), campaign.c, test_ros.py
tools/         trace.py, check_rules.py, make_figures.py
ros2_ws/src/   fdir_ros: fdir_node, sensor_sim_node, ctypes binding, launch, config
docs/          REQUIREMENTS, TRACE, COVERAGE, ARCHITECTURE, img/
results/       campaign CSVs
```

## Limits

- **Only sensor faults.** Actuator, power and processor faults are out of scope.
- **One vehicle model.** Hover and gentle sway; an aggressive flight would excite scale faults
  sooner and the tilt-rate reference less often.
- **Common-mode faults are invisible.** Three identical sensors that fail the same way (heat,
  vibration, a bad batch) agree with each other; voting cannot see that.
- **No yaw-rate reference.** A yaw-gyro fault with two channels left ends UNISOLATED.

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
