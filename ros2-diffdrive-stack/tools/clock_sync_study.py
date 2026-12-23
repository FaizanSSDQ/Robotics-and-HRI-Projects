#!/usr/bin/env python3
"""How much does stamping odometry with its arrival time cost?  python tools/clock_sync_study.py

Simulates 10 minutes of the base's 50 Hz odometry lines arriving over USB and compares
two ways to stamp them: the arrival time ("now", as diff-drive-ekf-robot/tools/ros2_bridge.py
did) and ClockSync (base time + running-minimum offset). Writes docs/img/clock_sync.svg.

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (88 of 98 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
