/*
 * pc_policy.c - see pc_policy.h.
 */
#include "pc_policy.h"

#include <string.h>

void pc_policy_default_cfg(pc_policy_cfg_t *cfg)
{
    cfg->request_window_ms = 20000;
    cfg->consent_ms = 120000;
    cfg->absent_ms = 5000;
    cfg->detector_deadline_ms = 500;
    cfg->boot_mode = PC_MODE_SHUTTER;
}

static void audit_add(pc_policy_t *p, uint32_t now, pc_mode_t from, pc_mode_t to, pc_why_t why)
{
    pc_audit_entry_t *e = &p->audit[p->audit_next];
    e->t_ms = now;
    e->from = (uint8_t)from;
    e->to = (uint8_t)to;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (282 of 313 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    }
    if (b->down) {
        b->down = false;
        if (!b->long_sent && (now_ms - b->t0) >= b->min_ms) {
            return PC_BTN_SHORT;
        }
    }
    return PC_BTN_NONE;
}
