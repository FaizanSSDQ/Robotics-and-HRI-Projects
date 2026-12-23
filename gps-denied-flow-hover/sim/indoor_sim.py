"""Indoor hover simulator: a quadrotor over a floor with a box and a glossy patch.

Frames: world ENU (x forward, y left, z up, metres above the room floor), body FLU.
Yaw is held at zero. Everything is deterministic for a given seed.

Vehicle   point mass; roll and pitch follow the commanded thrust direction with a 0.08 s lag;
          linear drag. Thrust magnitude follows the command instantly.
IMU       200 Hz. Specific force in body axes + constant bias (0.1 m/s^2 1 sigma per axis)
          + white noise incl. vibration (0.3 m/s^2). Gyro: true rate + 0.02 rad/s noise.
          The flight controller's attitude estimate is the truth plus a slowly wandering
          error (about 0.5 deg).
Flow      50 Hz, PMW3901-like: raw rates (v_bx/d + w_y, v_by/d - w_x) + noise that grows as
          the surface quality drops; quality 0 over the glossy patch; saturates at 7 rad/s.
Range     ~29 Hz, VL53L1X-like: distance along body -z to whatever is below, 3 cm noise,
          valid between 0.05 and 3.5 m.
Control   position P -> velocity PI -> acceleration (PX4-like gains), on the ESTIMATE, so
          estimator error turns into real drift.
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (206 of 229 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        for e in ekfs:
            row += [*e.x[0:6], e.x[9]]
            if with_nees:
                row.append(nees(e, sim.p, sim.v))
        log.append(row)
    return sim, np.array(log)
