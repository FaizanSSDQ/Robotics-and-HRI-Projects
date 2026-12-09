"""Tracks stop signs along the path the robot drives.

Each sign is stored as a position along the path, `pos` = where the robot was when the
frame was captured + the measured depth. That one choice gives three things:

- latency compensation: a detection that arrives 150 ms late is matched to where the robot
  was when the frame was taken, not where it is now;
- dead reckoning: the remaining distance is `pos - s_now`, so it keeps counting down from
  odometry after the sign has left the side of the image;
- filtering: `pos` does not move, so successive detections are averaged by a scalar Kalman
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (121 of 134 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
                continue
            keep.append(tr)
        self.tracks = keep
