#!/usr/bin/env python3
"""
rehab_logger.py -- connect to the RehabBand from a PC and record a set.

Useful for bring-up and for collecting motion data without the robot (the
band accepts two connections, so it can also run next to the robot).

  pip install bleak
  python rehab_logger.py --rest --start 0 90 10 15 --csv p01_elbow.csv
  python rehab_logger.py --selftest          # payload decoders, no radio
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (116 of 129 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
