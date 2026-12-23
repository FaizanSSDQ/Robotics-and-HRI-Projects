"""6-DOF fixed-wing model: rigid body, quaternion attitude, aerodynamic coefficients, wind.

Airframe: the Aerosonde-class UAV of Beard and McLain, "Small Unmanned Aircraft: Theory and
Practice" (Princeton, 2012): mass, inertia, geometry and every aerodynamic coefficient as in
the book's companion code (mavsim_public, parameters/aerosonde_parameters.py), with the
book's blended stall model and drag polar. Propulsion is the book's simpler first-edition
model, T = 0.5 rho S_prop C_prop ((k_motor dt)^2 - Va^2), with k_motor chosen here (K_MOTOR)
so that the aircraft runs out of climb at about 5 m/s; with a strong motor no controller is
ever thrust-limited, and that case is half of what TECS is for.

Frames: NED world, body x forward / y right / z down. State (13):
    p_n p_e p_d | u v w (body velocity) | q0 q1 q2 q3 (body->NED) | p q r (body rates)
Controls: aileron, elevator, rudder (rad), throttle 0..1.
"""
import math
from dataclasses import dataclass, field

import numpy as np

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (244 of 271 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    ac = Aircraft(af, wind)
    tr = trim(ac.af, Va)
    ac.x[:] = 0.0
    ac.x[2] = -alt
    ac.x[3], ac.x[5] = Va * math.cos(tr["alpha"]), Va * math.sin(tr["alpha"])
    ac.x[6:10] = euler_to_quat(0.0, tr["theta"], heading)
    ac.trim = tr
    return ac
