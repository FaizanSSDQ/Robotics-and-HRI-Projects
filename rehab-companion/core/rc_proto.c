/*
 * rc_proto.c -- encode / decode of the BLE payloads.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "rc_proto.h"

#include <string.h>

static void put16(uint8_t *p, uint16_t v)
{
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (136 of 151 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
	static const char *const n[RC_EX_COUNT] = {"elbow flexion", "shoulder flexion",
						   "shoulder abduction"};
	return ex < RC_EX_COUNT ? n[ex] : "?";
}
