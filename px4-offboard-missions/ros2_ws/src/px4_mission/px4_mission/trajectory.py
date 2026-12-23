"""Minimum-snap trajectories through waypoints (Mellinger and Kumar 2011; closed form as a
linear system, as in Richter, Bry and Roy 2013), plus time allocation.

Each axis is a chain of 7th-order polynomial segments, one per pair of waypoints. The
polynomials pass through every waypoint, start and end at rest (velocity, acceleration
and jerk zero), are continuous up to the 4th derivative at the inner waypoints, and
minimise the integral of squared snap. For fixed segment times that is a quadratic
program with only equality constraints, so one KKT solve gives the answer.

Segment times come from a trapezoidal speed profile per segment and are then scaled
together until the sampled trajectory just respects the speed and acceleration limits.
"""
from dataclasses import dataclass
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (163 of 181 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    speed = np.linalg.norm(v, axis=1)
    acc = np.linalg.norm(a, axis=1)
    s = max(speed.max() / lim.v_max, np.sqrt(acc.max() / lim.a_max),
            (-v[:, 2]).max() / lim.v_up, v[:, 2].max() / lim.v_down)
    return Trajectory(waypoints, times * s * 1.01)
