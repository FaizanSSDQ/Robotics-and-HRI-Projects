"""Host tests, no ROS needed:  python -m unittest discover -s tests -v   (about 30 s)

- protocol, clock sync and message conversions (plain Python);
- the package files: URDF, package.xml, setup.py, launch files and YAML agree with each
  other and with the firmware of project #6;
- both nodes, run against tests/fake_ros.py instead of rclpy; the mapping node drives
  the simulated robot of project #9 to a goal through the fake ROS topics.
"""
import ast
import math
import os
import queue
import re
import sys
import time
import unittest
import xml.etree.ElementTree as ET

import numpy as np
import yaml

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, "ros2_ws", "src")
MAPNAV = os.path.join(ROOT, "..", "lidar-mapping-navigation")
DDR = os.path.join(ROOT, "..", "diff-drive-ekf-robot")
sys.path[:0] = [HERE, os.path.join(SRC, "ddbot_bridge"), os.path.join(SRC, "ddbot_mapnav"), MAPNAV,
                os.path.join(ROOT, "tools")]

import fake_ros  # noqa: E402

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (390 of 433 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        self.assertFalse(node.active)
        self.assertEqual(node.logger.lines[-1][0], "warn")


class Strictness(unittest.TestCase):
    def test_fake_messages_reject_unknown_fields(self):
        with self.assertRaises(AttributeError):
            fake_ros.Odometry().child_frame = "x"


if __name__ == "__main__":
    unittest.main()
