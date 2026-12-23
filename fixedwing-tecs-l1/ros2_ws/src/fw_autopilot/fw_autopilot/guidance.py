"""Lateral guidance: L1 (Park, Deyst and How, 2004; the form PX4 used until 2022) and a
fly-to-waypoint baseline, plus a small waypoint-and-loiter mission manager.

L1 is pure pursuit for aircraft. Pure pursuit on a car steers onto the circle through the
vehicle and a look-ahead point, curvature 2 sin(eta) / L. L1 commands the lateral
acceleration of that circle, a = 2 V^2 sin(eta) / L1, and sets L1 from a period and a
damping instead of a fixed look-ahead: L1 = damping * period * V / pi. With damping
1/sqrt(2) the gain 4 damping^2 is exactly 2, the pure-pursuit value.
"""
import math
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (121 of 135 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        return self.wps[self.leg][:2], self.wps[self.leg + 1][:2]

    def altitude(self):
        return float(self.wps[-1][2] if self.loitering else self.wps[self.leg + 1][2])
