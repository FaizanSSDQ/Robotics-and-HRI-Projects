/*
 * ble_svc.c - GATT service, advertising and connection handling of the
 * hand strap. Advertises the service UUID so the arm can find it.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "ble_svc.h"

#include <zephyr/bluetooth/bluetooth.h>
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (107 of 119 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
		(void)bt_gatt_notify(NULL, POSE_ATTR, buf, GA_POSE_LEN);   /* best effort, 50 Hz */
	}
}
