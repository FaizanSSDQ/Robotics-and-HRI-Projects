"""Host tests:  python -m unittest discover -s tests -v   (about a minute)"""
import os
import sys
import tempfile
import unittest

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [ROOT, os.path.join(ROOT, "..", "..", "Robotics_Projects", "lidar-mapping-navigation")]

from mapnav.grid import save_map                                  # noqa: E402
from mapnav.world import Lidar, box, ray_cast                     # noqa: E402
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (184 of 204 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
            self.assertTrue(r.reached)
            self.assertGreater(r.min_dist, 0.35)


if __name__ == "__main__":
    unittest.main()
