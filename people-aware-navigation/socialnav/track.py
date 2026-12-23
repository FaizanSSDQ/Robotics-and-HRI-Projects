"""Track detected people with a constant-velocity Kalman filter each.

State (x, y, vx, vy). Detections are matched to tracks by nearest distance within a
gate. A track is confirmed after 3 matches and dropped after 1 s without one.
The velocity gives each person a walking direction and a short prediction (the same
constant-velocity predictor as the CV baseline in my bicycle-model project).
"""
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (87 of 97 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

    def people(self):
        return [tr for tr in self.tracks if tr.confirmed]
