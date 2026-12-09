# Stop-Sign Vision Robot

**A Raspberry Pi with a camera rides on the [differential-drive robot](../diff-drive-ekf-robot),
finds stop signs with YOLO, and stops 30 cm before them: a full stop for 3 seconds, then on
again. The hard part is not the detection: the sign leaves the side of the camera's view
before the stop point, and every result arrives 0.15 s late.**

![Raspberry Pi](https://img.shields.io/badge/Raspberry%20Pi-Camera%20Module%203-A22846?logo=raspberrypi&logoColor=white)
![YOLO](https://img.shields.io/badge/YOLOv8%20%2F%2011-ONNX%20Runtime-1f6fd1)
![Python](https://img.shields.io/badge/Python-3.11%2B-3776AB?logo=python&logoColor=white)
![Tests](https://img.shields.io/badge/host%20tests-19%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 % of
> its lines. The design, documentation and figures are complete. Request full
> access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

![Approach](docs/img/approach.png)

## Why

During my time as a research assistant in autonomous-vehicle engineering (COMSIP lab, QAU) I
worked on stop-sign detection with YOLO. This is a rebuild from scratch, as a complete small
robot. No code or results from the lab are reused.

Detecting the sign is the easy part: the COCO-pretrained YOLO models already know the class
"stop sign". The project is about what comes after the detector, the questions that decide
whether a robot stops in the right place:

- **How far away is it?** A box is only pixels. With a known sign size and a calibrated
  focal length, the box height gives the distance: 4 % box noise is 4 % distance noise.
- **When was that true?** A Pi needs roughly 0.1–0.2 s from exposure to a YOLO result (to be
  measured on the real board). At 0.25 m/s the robot has moved 3–5 cm by then.
- **What happens when it is gone?** A sign 25 cm to the side leaves a 66° view 38 cm before it,
  which is before a 30 cm stop point. From there, only odometry knows how far is left.
- **Was it real?** One frame with a "stop sign" in it should not stop the robot.

## How

| Part | What it does |
|---|---|
| **Detector** | YOLOv8 or YOLO11 nano, exported to ONNX, run with ONNX Runtime in its own thread. Only the stop-sign class is kept. Letterbox, decode and NMS are in numpy (`stopbot/detector.py`). |
| **Range** | Distance from the box height (a sign seen at an angle gets narrower, not shorter), side offset from the box centre. A box cut by the image edge is handled. |
| **Sign tracker** | Each sign is stored as a fixed position along the path: where the robot was **when the frame was captured** (from odometry history) + the measured distance. This compensates the latency, averages the detections with a scalar Kalman filter, and keeps counting down from odometry after the sign has left the view. A sign is confirmed after 3 hits in 5 frames in which it should have been visible. |
| **Stop controller** | Cruise at 0.25 m/s, then brake along a curve (0.3 m/s², allowing 0.15 s of reaction), stop, wait 3 s standing still, drive on and ignore that sign. Signs more than 60 cm to the side are another lane's. No camera frames for 0.5 s: halt. |
| **Robot base** | The differential-drive robot (project #6) over USB: `V v w` speed commands at 20 Hz, odometry lines back at 50 Hz. The Pi does not touch motors. |

## Verified in simulation

`stopbot/sim.py` simulates:
- the camera: 66°, 8 frames/s, 0.15 s from capture to result;
- the detector: 4 % box noise, 10 % missed detections, random false positives;
- odometry: 1 % scale error, 20 ms old when it arrives;
- the base: command delay, acceleration limit and motor lag.

The Pi-side code under test is the real one. `make test` runs 19 tests.

| 30 approaches with noise: sign 4 m ahead, 25 cm to the side | Where the robot stopped, against the stop point |
|---|---|
| **Full design** | **mean −0.8 cm, worst 2.1 cm off** |
| Without latency compensation (detection used as if it were current) | mean +2.3 cm late, worst 4.1 cm |
| Vision only (no odometry once the sign leaves the view) | mean +24.7 cm late, **ran the sign in 1 of 30 runs** |

Other tests:
- holds a full stop for 3 s, then drives on;
- two signs in a row: stops at both;
- a sign 1 m to the side: ignored;
- 10 minutes of false positives in 1 of 10 frames: no stop, barely slows;
- a sign that only appears 0.9 m away: still stops well before it;
- a 2 s camera stall: halts within 0.5 s and drives on when frames return;
- YOLO output decoding and NMS against a synthetic output tensor (both layouts);
- range and side-offset geometry, including boxes cut by the image edge;
- the odometry line parser and the speed command formatter.

> **Status:** the decision logic is verified in simulation, and the decoder against synthetic
> model output. The full Pi program ran on a PC with a fake camera, detector and base. **YOLO
> itself, the camera and the robot have not been run yet.** The 8 frames/s and 0.15 s in the
> simulation are assumptions; `tools/eval_images.py` measures the real numbers on the Pi.

## Build and run

On the Raspberry Pi (Raspberry Pi OS Bookworm, 64-bit; full steps in [docs/HARDWARE.md](docs/HARDWARE.md)):

```bash
sudo apt install python3-picamera2 python3-opencv
python3 -m venv --system-site-packages .venv && . .venv/bin/activate
pip install -r requirements.txt
```

Export the model once, on any PC with `pip install ultralytics`:

```bash
yolo export model=yolo11n.pt format=onnx imgsz=320
```

The Ultralytics weights are AGPL-3.0 licensed and are not included here.

Calibrate, then drive:

```bash
python3 tools/calibrate_focal.py --model yolo11n.onnx --distance 1.0 --sign-size 0.20
python3 run.py --model yolo11n.onnx --port /dev/ttyACM0 --fx 493 --log run1.csv
python3 run.py --model yolo11n.onnx --dry-run --video 0      # on a PC with a webcam, no robot
```

Host tests and figure (no dependencies; numpy only for the decoder test):

```bash
make test             # make test PY=python on Windows
make figures
```

## Repository layout

```
stop-sign-vision-robot/
├── stopbot/    geometry, odometry, tracker, behavior (no dependencies); detector (numpy,
│               onnxruntime); camera (Picamera2 / OpenCV); base (pyserial); sim
├── run.py      main loop on the Pi
├── tests/      test_stopbot.py: unit tests and simulated approaches
├── tools/      calibrate_focal.py, eval_images.py, make_figures.py
└── docs/       ARCHITECTURE.md, HARDWARE.md, img/
```

## Limitations

- **One sign size.** Distance comes from the known height of the sign. A different-size sign
  gives a proportionally wrong distance. Stereo or a depth camera would remove that assumption.
- **Straight paths.** The tracker measures signs along the path driven, which is right for a
  corridor or a lane, not for signs seen across a turn.
- **COCO stop signs** are real road signs, photographed outdoors. A printed desk-size sign is
  usually detected, but how reliably, at what distance and in what light has to be measured
  (`tools/eval_images.py`). Fine-tuning on photos from the robot's own camera is the next step
  if it is not good enough.
- **The capture delay** is set, not measured automatically. A wrong value shifts the stop point
  by speed × error. [docs/HARDWARE.md](docs/HARDWARE.md) shows how to measure it.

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
