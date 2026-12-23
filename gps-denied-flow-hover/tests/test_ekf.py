"""FlowEKF on its own: models, Jacobians, gating, terrain steps, consistency."""
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [ROOT, os.path.join(ROOT, "ros2_ws", "src", "flow_ekf")]

import numpy as np  # noqa: E402

import sim.indoor_sim as S  # noqa: E402
from flow_ekf.ekf import Config, FlowEKF  # noqa: E402

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (183 of 203 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    def test_learns_horizontal_accel_bias(self):
        np.testing.assert_allclose(self.e.x[6:8], self.sim.bias[:2], atol=0.06)


if __name__ == "__main__":
    unittest.main()
