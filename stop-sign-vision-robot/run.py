#!/usr/bin/env python3
"""Stop-sign robot main loop, on the Raspberry Pi.

    python3 run.py --model yolo11n.onnx --port /dev/ttyACM0 --log run1.csv
    python3 run.py --model yolo11n.onnx --dry-run --video 0     # PC + webcam, no robot

A detector thread grabs frames and runs YOLO; the 20 Hz control loop feeds each finished
frame to the tracker (matched to the odometry at its capture time), asks the controller
for a speed and sends it to the base. The base stops by itself if commands stop coming.
"""
import argparse
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (138 of 153 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#


if __name__ == "__main__":
    main()
