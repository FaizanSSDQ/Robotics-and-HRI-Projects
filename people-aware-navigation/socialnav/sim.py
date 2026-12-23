"""Scenarios with walking people, and the measures used to compare the two modes.

The robot knows the static map (built beforehand, e.g. with lidar-mapping-navigation)
and its own pose; this project is about people, not localisation. People are only
known to the robot through its simulated LiDAR scans, detection and tracking.

Measures (per run):
  reached, robot_time    did the robot get there, and how long it took
  min_dist               closest robot-person distance, centre to centre (m)
  intimate_s             person-seconds closer than 0.45 m (Hall's intimate zone)
  personal_s             person-seconds closer than 1.2 m (personal zone)
  in_way_s               person-seconds with the robot less than 1.5 m in front of a
                         walking person (within 30 deg of their direction)
  ped_delay              extra seconds people needed to reach their goals, compared
                         with the same people walking without the robot
  pass_left / right      for each person who met the robot head-on within 2 m: on which
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (193 of 215 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
            res.pass_left += side > 0
            res.pass_right += side <= 0
    delays = [p.done_t - a for p, a in zip(people, alone) if p.done_t is not None and a is not None]
    res.ped_delay = float(np.mean(delays)) if delays else np.nan
    res.detections_ok = tracked_ok / scans_with_people if scans_with_people else np.nan
    return res
