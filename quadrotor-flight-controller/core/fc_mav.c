#include "fc_mav.h"

#include <string.h>

/* CRC_EXTRA and full payload length from the MAVLink common.xml definitions */
static bool msg_info(uint32_t id, uint8_t *extra, uint8_t *len)
{
    switch (id) {
    case FC_MAV_ID_HEARTBEAT: *extra = 50; *len = 9; return true;
    case FC_MAV_ID_ATTITUDE: *extra = 39; *len = 28; return true;
    case FC_MAV_ID_MANUAL_CONTROL: *extra = 243; *len = 11; return true;
    default: return false;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (142 of 158 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    mc->r = get_i16(payload + 6);
    mc->buttons = (uint16_t)(payload[8] | (payload[9] << 8));
    mc->target = payload[10];
}
