"""Aerospace frames (MAVLink: world NED, body FRD) to ROS frames (REP 103: world ENU, body FLU).

    q_enu_flu = Q_NED_TO_ENU * q_ned_frd * Q_FLU_TO_FRD
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (40 of 44 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    return (v[0], -v[1], -v[2])
