#!/usr/bin/env python3
"""Mapping + navigation on the robot (Raspberry Pi + RPLIDAR A1 + diff-drive base).

    python3 run.py --lidar /dev/ttyUSB0 --base /dev/ttyACM0 --goal 3.0 0.0 --goal 3.0 2.0
    python3 run.py --lidar /dev/ttyUSB0 --map-only          # push the robot by hand, just map

The robot starts at (0, 0) facing +x; goals are in metres in that frame. The map is
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (84 of 93 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
if __name__ == "__main__":
    main()
