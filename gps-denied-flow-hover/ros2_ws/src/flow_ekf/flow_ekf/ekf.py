"""EKF for indoor hover: IMU + optical flow + downward rangefinder.

State (10): position p (3, world ENU, z up, metres above the room floor), velocity v (3),
accelerometer bias b (3, body FLU), terrain height t (1, height of whatever is under the
vehicle, 0 = the floor).

Attitude is an input, not a state: the flight controller's attitude estimate (sensor_msgs/Imu
orientation) is good to about a degree, which is what the flow and range models need.

    predict  a = R (f - b) + g          f: accelerometer (specific force, body)
    range    r cos(tilt) = z - t        (the sensor looks along body -z)
    flow     raw - rot(w) = (R^T v)_xy / d,   d = (z - t) / cos(tilt)

Optical-flow convention (matched in the simulator, checked by test_rotation_only): the raw
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (176 of 196 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        if self.nis_flow > 2 * c.gate_flow ** 2:           # 2 dof
            self.stats["flow_rejected"] += 1
            return False
        self._update(y, H, Rm)
        self.stats["flow_used"] += 1
        return True
