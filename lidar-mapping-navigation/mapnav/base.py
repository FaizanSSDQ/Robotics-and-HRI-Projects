"""Link to the differential-drive base (diff-drive-ekf-robot firmware, USB serial).

The base sends `O ms x y th v w bias var_x var_y var_th flags` at 50 Hz (its EKF pose)
and accepts `V v w` (expires after 500 ms) and `S` (stop). Here only the pose is used,
turned into increments for the navigator. Same protocol as stop-sign-vision-robot.
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (61 of 68 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
            self._th.join(timeout=0.5)
            self.ser.close()
