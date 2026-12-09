/*
 * tp_proto.c - see tp_proto.h.
 */
#include "tp_proto.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 48

static const char *skip(const char *p)
{
    while (*p == ' ' || *p == '\t') {
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (171 of 190 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    static const char *const n[TP_EV_COUNT] = {
        "connect", "disconnect", "drive_start", "drive_stop", "look", "gesture", "hand_raise",
        "hand_ack", "hand_lower", "obstacle", "deadman", "estop", "video_level"};
    return t < TP_EV_COUNT ? n[t] : "?";
}
