#!/usr/bin/env python3
"""Drive the robot over USB and log its odometry (needs: pip install pyserial).

    python tools/drive.py --port COM5 square --side 1.5 --laps 3 --csv run1.csv
    python tools/drive.py --port COM5 square --side 1.5 --laps 3 --cw
    python tools/drive.py --port COM5 vel 0.2 0.0 --secs 3
    python tools/drive.py --port COM5 log --secs 30 --csv idle.csv

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (97 of 108 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
