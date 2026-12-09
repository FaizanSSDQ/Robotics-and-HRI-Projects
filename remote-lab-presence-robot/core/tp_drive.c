/*
 * tp_drive.c - see tp_drive.h.
 */
#include "tp_drive.h"

#include <math.h>
#include <string.h>

void tp_drive_default_cfg(tp_drive_cfg_t *c)
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (106 of 118 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    d->w = slew(d->w, tw, c->alpha * dt);
    return tp_drive_mix(d->v, d->w, c);
}
