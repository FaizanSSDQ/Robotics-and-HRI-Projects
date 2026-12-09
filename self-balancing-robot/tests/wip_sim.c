/*
 * wip_sim.c - see wip_sim.h. Double precision: this is the "real world".
 */
#include "wip_sim.h"

#include <math.h>

//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (90 of 100 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    out->enc_l = (int32_t)floor(s->wheel_l / (2.0 * M_PI) * counts_per_rev);
    out->enc_r = (int32_t)floor(s->wheel_r / (2.0 * M_PI) * counts_per_rev);
}
