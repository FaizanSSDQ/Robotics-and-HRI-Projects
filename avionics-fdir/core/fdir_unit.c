#include "fdir_unit.h"

#include <math.h>
#include <string.h>

#define G_STD 9.80665f

void fdir_default_cfg(int kind, fdir_cfg_t *cfg)
{
    /* dim, lo, hi, threshold, persist, timeout, stuck tol, stuck window, stuck activity,
     * ana threshold, ana margin. Margin 3: the campaign's dual-fault runs latched the GOOD
     * channel once in 360 at margin 2, never at 3 (at the cost of fewer isolations). */
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (139 of 155 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
int fdir_api_latched(int h, int kind, int ch) { fdir_chan_t *c = chan_of(h, kind, ch); return c ? (int)c->latched : 0; }
int fdir_api_reason(int h, int kind, int ch) { fdir_chan_t *c = chan_of(h, kind, ch); return c ? (int)c->reason : 0; }
float fdir_api_latched_at(int h, int kind, int ch) { fdir_chan_t *c = chan_of(h, kind, ch); return (c != NULL && c->latched) ? c->latched_at : NAN; }
float fdir_api_ana_alt(int h) { fdir_unit_t *u = unit(h); return u ? u->ana_alt : NAN; }
