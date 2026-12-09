/*
 * ble_svc.c -- GATT service, advertising and connection handling of the band.
 *
 * Several clients may connect at once (the companion robot and a PC logger),
 * so notifications go to every subscribed connection.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "ble_svc.h"

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/gatt.h>
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (159 of 177 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
	rc_status_encode(s, status_value);
	if (ble_svc_connected()) {
		(void)bt_gatt_notify(NULL, STATUS_ATTR, status_value, sizeof(status_value));
	}
}
