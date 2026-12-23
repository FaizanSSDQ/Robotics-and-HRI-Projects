# Quadrotor Flight Controller from Scratch

**The flight software for a 45 g micro quad, written from scratch in C for an ESP32-S3 with a
BMI270 IMU. It covers:**
- **attitude estimation;**
- **cascaded attitude control;**
- **a motor mixer that decides what to give up when the motors saturate;**
- **arming and failsafe landing;**
- **MAVLink over Wi-Fi to a ROS 2 node.**

**A 6-DOF simulator with sensor noise, bias and motor vibration tests every part, and a
software-in-the-loop (SITL) program lets the ROS 2 side fly the simulated quad over the same UDP
link. The simulator found three things a naive design gets wrong, each with a measured fix.**

![MCU](https://img.shields.io/badge/MCU-ESP32--S3%20%C2%B7%20BMI270-E7352C?logo=espressif&logoColor=white)
![Control](https://img.shields.io/badge/control-Mahony%20%C2%B7%20cascaded%20PID%20%C2%B7%20priority%20mixer-0f766e)
![ROS 2](https://img.shields.io/badge/ROS%202-MAVLink%20bridge%20%C2%B7%20SITL-22314E?logo=ros)
![Tests](https://img.shields.io/badge/host%20tests-77%20C%20checks%20%2B%2010%20Python-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![System](docs/img/system.png)

## Why

My MS research was on reinforcement learning for adaptive drone control. A learnt controller
still sits on top of a flight controller, and I wanted to know what is inside one: how the attitude is estimated from a cheap IMU,
why flight controllers filter where they filter, and what happens when the motors cannot give
everything at once.

The scope is deliberately small: a brushed micro quad, angle mode, no GPS, no barometer. It is
the first of five drone projects:
- **#14** this flight controller;
- **#15** PX4 offboard missions;
- **#16** GPS-denied hover;
- **#17** fault-tolerant avionics;
- **#18** a fixed-wing autopilot.

## How

| Part | What it does |
|---|---|
| Attitude | Mahony filter on the quaternion. The gyro bias is measured at boot while the quad stands still. The accelerometer is low-passed and trusted only within ±5 % of 1 g. |
| Control | Angle P on the quaternion error → rate PID per axis. D acts on the gyro, through its own low-pass; the integrator freezes while the mixer saturates on that axis. 1 kHz. |
| Mixer | Quad X. Roll and pitch get room first, by moving the collective thrust; yaw gets what is left. Output is √thrust (thrust ∝ speed²). |
| Modes | Arming only with throttle low, level, battery and IMU good. Crash detection. On link loss: level, sink at 0.4 m/s on a velocity estimated from the accelerometer, detect the landing, disarm. |
| Link | MAVLink v2 (HEARTBEAT, ATTITUDE, MANUAL_CONTROL) over UDP on the quad's Wi-Fi access point. Byte-exact with pymavlink. |
| ROS 2 | `fc_bridge`: `/joy` → sticks at 50 Hz; telemetry → `/fc/imu` and TF in ROS frames (FLU/ENU), `/fc/armed`, `/diagnostics`. If the bridge stops, the quad fails safe. |

The same C files run on the ESP32-S3, in the tests and in SITL. More detail is in
[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Results (simulation)

![Step response and mixer](docs/img/response.png)

| Test | Result |
|---|---|
| Hover, 10 s, with noise, bias and vibration | tilt 0.48° RMS, estimate error 0.38° RMS; hover thrust learnt 0.447 (true 0.441) |
| 20° roll step | rise 150 ms (10–90 %), no overshoot |
| Full throttle + full roll + full yaw | priority mixer: roll in 203 ms, no overshoot, yaw given up. Clipping: 270 ms, 2° overshoot, full yaw |
| Transmitter off at 1.0–2.9 m, 20 runs | 20/20 landed and disarmed; touchdown 0.47 m/s mean, 0.62 worst (0.4 asked) |

**What the simulator taught me.** Each of these was wrong in my first version:

1. **Calibrate the gyro at boot, and don't let the filter learn bias in flight.**
   - In hover the accelerometer barely sees tilt, because thrust is along body z whether the quad
     is level or not.
   - Learning a 1°/s bias in flight takes about 15 s, and the quad drifts meanwhile.
   - Without boot calibration: 7.3° RMS estimate error and 4.7 m/s drift after 30 s, against
     0.34° and 0.24 m/s.
2. **There is no good accelerometer gain for a multirotor.**
   - While it accelerates, and while it slows down through rotor drag afterwards, the
     accelerometer reports the acceleration as tilt.
   - A high kp follows that: 21° error after a 25° manoeuvre at kp 5. A low kp cannot follow
     gyro drift: 13.5° at kp 0.01 with 0.5°/s drift.
   - I chose 0.2, the smallest worst case at about 3°. The real fix is a sensor that measures
     velocity, which is project #16.
3. **The ground matters for landing detection.**
   - With a simulated floor that stops the quad instantly, the land detector never fired:
     0 of 20 runs.
   - A spring-damper floor makes the touchdown visible in the accelerometer, as a real floor
     does. Then: 20 of 20.

![Trade-offs](docs/img/tradeoffs.png)

![Failsafe](docs/img/failsafe.png)

## Build and run

Host tests and SITL need a C compiler (gcc), Python 3 and `pip install pymavlink`.

```bash
make test       # 77 checks: unit tests + simulated flights (about 1 s)
make sitl       # build/sitl
make pytest     # MAVLink vs pymavlink, the ROS 2 bridge on a fake rclpy, and a
                # flight through the bridge against build/sitl over UDP (about 25 s)
make figures    # docs/img/*.svg from the experiments
```

With ROS 2 (Jazzy) and a gamepad:

```bash
cd ros2_ws/src && ln -s /path/to/quadrotor-flight-controller/ros2/fc_bridge .
cd .. && colcon build && source install/setup.bash
ros2 launch fc_bridge sitl.launch.py sitl:=/path/to/quadrotor-flight-controller/build/sitl
# the real quad: join its Wi-Fi, then
ros2 launch fc_bridge sitl.launch.py sitl:='' fc_host:=192.168.4.1
```

Firmware: see [docs/HARDWARE.md](docs/HARDWARE.md).

> **Status:**
> - **Verified on the PC:** the core, the simulator and SITL (77 C checks), and the MAVLink code
>   against pymavlink.
> - **ROS 2 bridge:** tested on a fake rclpy (10 Python tests, including a flight against SITL
>   over UDP). Not yet run on a real ROS 2 install.
> - **ESP-IDF firmware:** written, but **not yet compiled or flown**.
> - **Model parameters** (mass, inertia, thrust, vibration) are estimates for this class of
>   quad, not measurements.

## Repository layout

```
core/        flight controller: fc (step), fc_att, fc_ctrl (PID + mixer), fc_mode, fc_mav
tests/       quad_sim (6-DOF model), flight (FC + model loop), test_core.c,
             sitl_main.c (real-time SITL over UDP), test_mavlink.py, test_bridge.py, fake_ros.py
ros2/        fc_bridge: ROS 2 package (bridge node, frame conversion, launch)
firmware/    ESP-IDF project: IMU, motors, battery, Wi-Fi link, 1 kHz control task
tools/       make_figures.py, svgplot.py
docs/        ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **Angle mode only.** No altitude hold, position hold or GPS: the pilot flies the throttle. In
  the failsafe, the sink speed comes from the accelerometer alone and drifts.
- **Hand-tuned gains** in a model whose numbers are estimates. The real frame will need its own
  tuning (HARDWARE.md lists the steps).
- **Vibration model:** one sine per motor. Real vibration has harmonics, frame resonances and
  bent props.
- **Three MAVLink messages.** No parameters, missions or QGroundControl setup screens.
- **Wi-Fi link:** fine indoors at short range, not a radio-control link.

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
