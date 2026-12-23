"""ROS 2 node between a gamepad and the flight controller (or build/sitl), over MAVLink/UDP.

    /joy (sensor_msgs/Joy) --> MANUAL_CONTROL at 50 Hz --> flight controller
    flight controller --> ATTITUDE    --> /fc/imu (sensor_msgs/Imu, ENU/FLU), TF map -> base_link
                      --> HEARTBEAT   --> /fc/armed (std_msgs/Bool), /diagnostics

Safety lives in the flight controller, not here: if this node stops, crashes or loses
the gamepad, it stops sending, and the flight controller goes to failsafe after 0.5 s.
So sticks are only sent while /joy is fresh (joy_timeout).

Gamepad (defaults fit an Xbox-style pad with the joy package):
    left stick up/down   throttle (fully down = 0, needed to arm)
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (145 of 161 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#


if __name__ == "__main__":
    main()
