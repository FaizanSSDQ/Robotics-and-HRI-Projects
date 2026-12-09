"""Simulated robot, camera and detector for the tests and figures (standard library only).

Physics at 200 Hz. The Pi side is the real code: OdomHistory, SignTracker, StopController.
Modelled: frame rate and inference time, camera delay, odometry delay and a 1 % scale
error, command delay, the base's acceleration limit and motor lag, detector noise,
missed detections and random false positives.
"""
import math
import random
from collections import deque
from dataclasses import dataclass, field

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (143 of 159 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        near = [st for st in res["stops"] if sg.pos - 1.5 < st < sg.pos]
        if near:
            errs.append(near[0] - (sg.pos - stop_offset))
    return errs
