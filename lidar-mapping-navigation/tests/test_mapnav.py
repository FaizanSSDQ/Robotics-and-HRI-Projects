"""Host tests: python -m unittest discover -s tests -v   (about a minute)"""
import os
import sys
import tempfile
import unittest

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

from mapnav.base import parse_odom                                       # noqa: E402
from mapnav.grid import OccupancyGrid, dilate, likelihood_field, save_map  # noqa: E402
from mapnav.matcher import match                                         # noqa: E402
from mapnav.planner import line_free, path_blocked, plan                 # noqa: E402
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (185 of 205 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        self.assertEqual(parse_odom("O 120 1.5 -0.2 0.3 0.1 0.0 0 0 0 0 0"), (1.5, -0.2, 0.3))
        self.assertIsNone(parse_odom("O 120 1.5 nan"))


if __name__ == "__main__":
    unittest.main()
