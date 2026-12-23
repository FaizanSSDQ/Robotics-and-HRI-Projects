"""A PX4-like vehicle emulator for testing the mission node without PX4.

THIS IS NOT PX4. It imitates the parts of PX4 v1.15 that an offboard ROS 2 node meets:
the uXRCE-DDS topics and message fields, the offboard rules (mode switch needs a live
OffboardControlMode stream; losing it for COM_OF_LOSS_T fails over), arming and auto-disarm,
the cascaded multicopter position controller with PX4's default gains, the land mode, and a
point-mass vehicle with attitude lag, drag and wind. Real PX4 adds an EKF, an attitude loop,
motor dynamics, the commander's full checks and much more; docs/SITL.md shows how to run the
same node against real PX4 SITL in Gazebo.

Frames: local NED, metres, home at the origin, ground at z = 0.
"""
import math
from dataclasses import dataclass, field

import numpy as np

G = 9.81

# vehicle_status values (px4_msgs/VehicleStatus)
DISARMED, ARMED = 1, 2
NAV_POSCTL, NAV_LOITER, NAV_OFFBOARD, NAV_LAND = 2, 4, 14, 18
CMD_LAND, CMD_SET_MODE, CMD_ARM = 21, 176, 400
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (291 of 323 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == "__main__":
    main()
