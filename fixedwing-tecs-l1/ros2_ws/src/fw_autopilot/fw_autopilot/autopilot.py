"""The autopilot: mission -> lateral guidance -> roll; altitude/speed -> TECS (or PID) -> pitch,
throttle; attitude loops -> surfaces. Runs on the true state (no estimator; see README)."""
import math
from dataclasses import dataclass

import numpy as np

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (90 of 100 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

COLS = ["t", "n", "e", "h", "Va", "phi", "theta", "psi", "alpha", "beta", "phi_c", "theta_c", "thr",
        "h_dem", "v_dem", "vn", "ve"]
