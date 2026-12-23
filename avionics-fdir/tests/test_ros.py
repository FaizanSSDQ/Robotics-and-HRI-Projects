"""fdir_ros on the fake ROS bus: the ctypes binding, the sensor model and both nodes together.

Needs the shared library (make lib). These run the real C core through ctypes; only ROS
is faked (tests/fake_ros.py).
"""
import math
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "..", "ros2_ws", "src", "fdir_ros"))

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (180 of 200 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        self.assertAlmostEqual(t_latch - t_fail, 0.5, delta=0.02)
        self.assertIn(("error", f.events[0]), f.logger.lines)


if __name__ == "__main__":
    unittest.main()
