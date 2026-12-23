"""Offboard mission node for PX4 (ROS 2, uXRCE-DDS, px4_msgs).

Flies a list of waypoints: plans a minimum-snap trajectory, checks it against the geofence
before arming, takes over in offboard mode, follows the trajectory with position, velocity
and acceleration set-points, holds at the end and hands the landing to PX4.

State machine
    WAIT_POS  -> wait for a valid local position and a vehicle_status
    STREAM    -> send OffboardControlMode + a hold set-point for `stream_s` (PX4 refuses
                 offboard unless the stream is already running)
    ENGAGE    -> send DO_SET_MODE(offboard) and ARM, repeat every second, give up after
                 `engage_timeout_s`
    TAKEOFF   -> rest-to-rest minimum-snap climb to `takeoff_alt`
    MISSION   -> follow the planned trajectory (or step through waypoints, `mode: step`)
    HOLD      -> hold the last waypoint for `hold_s`
    LAND      -> NAV_LAND command, PX4 lands and disarms
    DONE      -> disarmed after landing
Exits
    REJECTED  -> the plan leaves the geofence (margin included); never arms
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (247 of 274 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == "__main__":
    main()
