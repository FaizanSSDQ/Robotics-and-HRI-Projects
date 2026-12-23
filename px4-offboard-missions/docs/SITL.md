# Running against real PX4 SITL

The tests and the numbers in the README use `sim/px4_emu.py`, a PX4-like emulator. **I have not
yet run this node against real PX4.** This page is the procedure for doing so; the node talks to
PX4 through the standard uXRCE-DDS topics and needs no change for it. What to check is listed at
the end.

Tested combination to aim for: Ubuntu 22.04, ROS 2 Humble, PX4-Autopilot v1.15, Gazebo Harmonic
(the `gz_x500` model).

## 1. PX4 SITL

```bash
git clone --recursive -b v1.15.4 https://github.com/PX4/PX4-Autopilot.git
cd PX4-Autopilot
bash ./Tools/setup/ubuntu.sh          # once; log out and in afterwards
make px4_sitl gz_x500
```

In the `pxh>` shell, make offboard loss land, as the emulator does, and let offboard run without
a radio:

```
param set COM_OBL_RC_ACT 4      # offboard lost -> Land
param set COM_RCL_EXCEPT 4      # ignore "no RC" while in offboard
param set NAV_DLL_ACT 0         # no ground station needed
```

## 2. Micro XRCE-DDS Agent

```bash
git clone -b v2.4.2 https://github.com/eProsima/Micro-XRCE-DDS-Agent.git
cd Micro-XRCE-DDS-Agent && mkdir build && cd build
cmake .. && make -j && sudo make install && sudo ldconfig /usr/local/lib/
MicroXRCEAgent udp4 -p 8888
```

PX4 SITL connects to it by itself; `ros2 topic list` then shows `/fmu/in/...` and `/fmu/out/...`.

## 3. This package

`px4_msgs` must match the PX4 version: the message definitions change between releases.

```bash
cd ros2_ws/src
git clone -b release/1.15 https://github.com/PX4/px4_msgs.git
cd .. && colcon build --symlink-install
source install/setup.bash
ros2 launch px4_mission mission.launch.py
```

PX4 v1.16 and later publish `vehicle_status` as `/fmu/out/vehicle_status_v1`: set
`status_topic: out/vehicle_status_v1` in the YAML, and use the matching `px4_msgs` branch.

## 4. Without Gazebo

The emulator also runs as a ROS 2 node with real `rclpy` and `px4_msgs`, in place of PX4 and
the agent:

```bash
python3 sim/px4_emu.py --wind 3 --gust 1
ros2 launch px4_mission mission.launch.py
```

## What to compare with the emulator results

| Check | Emulator | Expect in PX4 |
|---|---|---|
| Offboard accepted after the 1 s stream | yes, at ~1.1 s | same; PX4 also needs a valid local position |
| Tracking error, min-snap + feed-forward, calm | 0.46 m RMS | larger: real attitude loop, EKF2 noise |
| Tracking error, position only | 3.6 m RMS | similar lag (the same P gains) |
| Step mode tilt | 45° (MPC_TILTMAX_AIR) | same limit; MPC_XY_VEL_MAX = 12 m/s also applies |
| Stream gap 0.9 s / 1.2 s | continues / lands | same rule (COM_OF_LOSS_T = 1 s) |

Real PX4 differences the emulator leaves out: EKF2 and its innovations checks, the attitude and
rate loops, motor saturation, the land detector's own timings, and the commander's pre-flight
checks.
