"""Host tests: python -m unittest discover -s tests -v  (standard library; numpy for the decoder)."""
import math
import os
import statistics
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

from stopbot.base import format_vel, parse_odom                      # noqa: E402
from stopbot.behavior import BehaviorConfig, Mode, StopController     # noqa: E402
from stopbot.geometry import Camera, sign_range                       # noqa: E402
from stopbot.odometry import OdomHistory, PathLength                  # noqa: E402
from stopbot.sim import Det, Sign, SimConfig, run, stop_errors        # noqa: E402
from stopbot.tracker import SignTracker, TrackerConfig                # noqa: E402

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (198 of 220 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    if REPORT:
        print("\n" + "\n".join("  " + line for line in REPORT))


if __name__ == "__main__":
    unittest.main()
