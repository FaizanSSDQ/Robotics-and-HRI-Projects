/*
 * ble.c - NimBLE peripheral: one service, three characteristics.
 *
 *   6b2f0001-5b1a-4c3e-9f1d-2a7e5c0b9d41  service
 *   ...0002  gains      read / write   (sb_proto.h, 25 bytes)
 *   ...0003  drive      write (no rsp) (2 bytes, expires after 500 ms)
 *   ...0004  telemetry  notify, 50 Hz  (14 bytes)
 *
 * No pairing in this version: anyone in range can connect. The gains are
 * range-checked before they reach the controller, and a lost link stops
 * the drive command, but treat this as a bench tool, not a product.
 */
#include <string.h>
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (162 of 180 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    struct os_mbuf *om = ble_hs_mbuf_from_flat(buf, (uint16_t)len);
    if (om != NULL) {
        ble_gatts_notify_custom(conn, s_tel_handle, om);   /* frees om */
    }
}
