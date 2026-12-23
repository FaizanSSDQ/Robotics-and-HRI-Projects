"""Simulated pedestrians: a social force model, and the legs a LiDAR sees.

Each person walks towards a goal at their preferred speed and is pushed away from
other people, the robot and walls (Helbing & Molnar's social force model, in its
simple circular form). They also keep to their side: when someone comes towards
them, they veer 15 degrees to the right (or left, where people keep left). People therefore react to the robot too: if it blocks them,
they slow down or step aside, which is what the disturbance measures count.

At LiDAR height (about 20 cm) a person is two legs: circles of 6 cm radius, 20 cm
apart, swinging forwards and backwards while walking.
"""
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (133 of 148 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    with np.errstate(invalid="ignore"):
        t = b - np.sqrt(disc)
    t = np.where((disc >= 0) & (t > 0), t, np.inf)
    return t.min(1)
