#!/usr/bin/env python3
"""Live tuning and driving over BLE (needs: pip install bleak).

    python tools/tune_ble.py watch                 print telemetry (50 Hz)
    python tools/tune_ble.py watch --csv run.csv   ... and log it
    python tools/tune_ble.py gains                 show the gains on the robot
    python tools/tune_ble.py gains kp=5.5 kd=0.32  change some, keep the rest
    python tools/tune_ble.py gains mode=lqr        (only while the robot is down)
    python tools/tune_ble.py drive 30 0 --secs 2   30 % forward for 2 s
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (104 of 116 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
