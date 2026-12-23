"""People-aware planning on top of the A* planner of lidar-mapping-navigation.

Two modes, the same in everything else (detection, tracking, follower, safety stop):

  baseline  people are moving obstacles: the cells within 0.45 m of each tracked person
            are blocked, nothing more.
  social    each person also gets a "personal space" cost, an egg-shaped Gaussian that
            reaches further ahead of a walking person (they need room to walk into) than
            behind or to the side, plus the same shape at where they will be in 1 s and 2 s.
            The side the robot should NOT pass on is wider, so it keeps to the local
            walking rule. Near people the robot slows down, and when someone is about to
            walk past close by, it stands still until they have passed.

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (159 of 177 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        if self.cfg.mode == "social" and self.someone_passing(pose):
            return 0.0, 0.0, "yielding"
        if self.cfg.mode == "social" and dmin < self.cfg.slow_near:
            v *= float(np.clip((dmin - 0.5) / (self.cfg.slow_near - 0.5), self.cfg.slow_min, 1.0))
        return v, w, "driving"
