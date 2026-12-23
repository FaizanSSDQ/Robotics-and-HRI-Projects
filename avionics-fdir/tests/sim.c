#include "sim.h"

#include <math.h>
#include <string.h>

#define PI_F 3.14159265f
#define G_STD 9.80665f

const char *fault_name(fault_kind_t k)
{
    static const char *n[F_COUNT] = {"none", "bias", "drift", "stuck", "noise", "spikes", "dropout", "scale", "nan"};
    return (unsigned)k < (unsigned)F_COUNT ? n[k] : "?";
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (142 of 158 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    }

    fdir_unit_step(&f->u, f->t, SIM_IMU_DT);
}
