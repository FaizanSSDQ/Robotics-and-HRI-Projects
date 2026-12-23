#!/usr/bin/env python3
"""People-aware navigation on the robot (Raspberry Pi + RPLIDAR A1 + diff-drive base).

First map the place without people, with lidar-mapping-navigation:
    python3 ../../Robotics_Projects/lidar-mapping-navigation/run.py --lidar /dev/ttyUSB0 --map-only --out flat
Then, starting the robot at the same spot and heading as when mapping:
    python3 run.py --map flat.yaml --lidar /dev/ttyUSB0 --base /dev/ttyACM0 --goal 4 0 --goal 0 0
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (90 of 100 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
