"""Client for the differential-drive robot base (its text protocol over USB serial).

The base sends `O ms x y th v w bias var_x var_y var_th flags` at 50 Hz and accepts
`V v w` (expires after 500 ms), `S` (stop). See diff-drive-ekf-robot/core/dd_proto.h.
"""
import threading
import time
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (86 of 96 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        finally:
            self._th.join(timeout=0.5)
            self.ser.close()
