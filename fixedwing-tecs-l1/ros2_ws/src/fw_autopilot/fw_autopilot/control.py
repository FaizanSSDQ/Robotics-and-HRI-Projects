"""Attitude loops and the two longitudinal controllers: TECS and a decoupled PID baseline.

Attitude gains come from the airframe's transfer functions at the trim airspeed, as in
Beard and McLain ch. 6: pick a natural frequency and damping, solve for kp and kd.
"""
import math
from dataclasses import dataclass

from fw_autopilot.model import G, trim


def clamp(x, lo, hi):
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (142 of 158 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        err = clamp(h_dem - s.h, -5.0 * self.climb_max, 5.0 * self.climb_max)
        pitch = self.alt(err, dt, rate=s.hdot, ff=self.th_trim)
        thr = self.spd(v_dem - s.Va, dt, ff=self.dt_trim)
        return pitch, thr
