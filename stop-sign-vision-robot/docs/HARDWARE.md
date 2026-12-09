# Hardware

Not built yet. The parts the software was written for, and the measurements to make on the
real robot.

## Parts

| Part | Suggested | Notes |
|---|---|---|
| Computer | Raspberry Pi 5, 4 GB (a Pi 4 works, slower) | active cooler: YOLO keeps the CPU busy |
| Camera | Raspberry Pi Camera Module 3, standard lens (66° horizontal) | facing forward, level, at about the sign's height |
| Robot base | the [differential-drive robot](../../diff-drive-ekf-robot/docs/HARDWARE.md), project #6 | connected with one USB cable |
| Power for the Pi | 5 V / 5 A buck converter from the base's 2S battery, or a USB-C power bank with 5 A PD | the Pi 5 throttles on weak supplies |
| Stop sign | printed octagon, 20 cm tall, red with white border and "STOP", on a stick | measure the octagon height exactly: it is the ruler |

## Setup

1. Raspberry Pi OS Bookworm 64-bit. `sudo apt install python3-picamera2 python3-opencv`, then the
   venv and `pip install -r requirements.txt`.
2. Export `yolo11n.onnx` at `imgsz=320` on a PC (see the README) and copy it over.
3. Plug the base in: it shows up as `/dev/ttyACM0`. With the wheels off the ground, check
   `python3 ../diff-drive-ekf-robot/tools/drive.py --port /dev/ttyACM0 log` shows odometry.

## Measurements before trusting it

1. **Inference time.** Take 30 photos with the robot's camera at 0.5–4 m from the sign. Then
   `python3 tools/eval_images.py --model yolo11n.onnx photos/`. Note the median time and from
   how far the sign is still found. Try `--size 416` and `--size 256` too. The time sets the
   frame rate, and the detection range sets how early the robot knows.
2. **Focal length.** `tools/calibrate_focal.py` at 0.5, 1 and 2 m. The three fx values should
   agree within a few percent; use their mean as `--fx`.
3. **Capture delay.** Show a millisecond clock from the Pi on a monitor:
   `python3 -c "import time; [print(f'{time.monotonic():.3f}', end='\r') for _ in iter(int, 1)]"`.
   Point the camera at it and save a few frames with their capture times. The delay is the
   capture time minus the clock shown in the frame. Pass the median as `--capture-delay`.
4. **Stop accuracy.** Put the sign 4 m ahead and 25 cm to the side of the robot's path. Run
   `run.py --log approachN.csv` ten times. Each time, measure the distance from the lens to the
   sign's face with a tape, while the robot is stopped. Compare with 0.30 m, and with the
   simulated mean −0.8 cm and worst 2.1 cm.
5. **False positives.** Drive 10 minutes around a room without a sign, logging, and count the
   stops. Red objects (fire extinguishers, mugs, a red shirt) are the usual suspects.

Put the real numbers from steps 1, 4 and 5 into the README next to the simulated ones.