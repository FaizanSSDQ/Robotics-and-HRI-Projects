/*
 * test_core.c - closed-loop tests: the real estimator and controller (core/)
 * balancing the simulated robot (wip_sim.c) through simulated sensors.
 *
 *   make test
 *   build/test_core --export build    also write build/push_pid.csv, build/push_lqr.csv
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "sb_ctrl.h"
#include "sb_est.h"
#include "sb_proto.h"
#include "wip_sim.h"

static int g_checks;
static int g_fail;

#define CHECK(cond, ...)                                              \
    do {                                                              \
        g_checks++;                                                   \
        if (!(cond)) {                                                \
            g_fail++;                                                 \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);               \
            printf(__VA_ARGS__);                                      \
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (336 of 373 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
int main(int argc, char **argv)
{
    const char *export_dir = (argc == 3 && strcmp(argv[1], "--export") == 0) ? argv[2] : NULL;
    test_rearm_logic();
    test_proto();
    test_estimators();
    balance_suite(SB_MODE_PID, "PID", export_dir);
    balance_suite(SB_MODE_LQR, "LQR", export_dir);
    printf("%d checks, %d failed\n", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
