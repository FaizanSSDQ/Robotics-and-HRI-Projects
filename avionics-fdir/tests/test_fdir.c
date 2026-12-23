/* Requirement-based tests for core/. Each test names the requirements it verifies with
 * REQ("..."); tools/trace.py reads those tags and this program's output to build
 * docs/TRACE.md. Output lines: "PASS <test>" or "FAIL <test>: <message>". */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "fdir.h"
#include "fdir_ana.h"
#include "sim.h"

static int g_fail, g_checks, g_test_failed;
static const char *g_test;

#define REQ(id) ((void)(id))
#define CHECK(cond, ...) do { g_checks++; if (!(cond)) { g_test_failed = 1; g_fail++; \
    printf("FAIL %s: ", g_test); printf(__VA_ARGS__); printf("  [%s:%d]\n", __FILE__, __LINE__); } } while (0)
#define RUN(fn) do { g_test = #fn; g_test_failed = 0; fn(); if (!g_test_failed) printf("PASS %s\n", #fn); } while (0)

static const float DT = 0.005f;

static fdir_cfg_t cfg1(void)
{
    /* 1-axis set for the synthetic tests: threshold 1, persistence 0.2 s, timeout 0.05 s.
     * The inputs here are exactly constant, which the stuck monitor rightly flags, so it is
     * switched off (window 1000 s) except in its own test. */
    fdir_cfg_t c = {1u, -100.0f, 100.0f, 1.0f, 0.2f, 0.05f, 1e-4f, 1000.0f, 0.2f, 2.0f, 3.0f};
    return c;
}

/* feed three channels v0..v2 for `secs`; returns the time reached */
static float feed(fdir_set_t *s, float t, float secs, float v0, float v1, float v2, const float *ana)
{
    int n = (int)(secs / DT + 0.5f);
    for (int k = 0; k < n; k++) {
        t += DT;
        float v[3] = {v0, v1, v2};
        for (uint8_t i = 0; i < 3u; i++) {
            if (!isnan(v[i]) || i < 3u) {
                fdir_input(s, i, &v[i], t);
            }
        }
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (541 of 601 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    RUN(test_range_monitor);
    RUN(test_nan_is_out_of_range);
    RUN(test_api_guards);
    RUN(test_stale_monitor);
    RUN(test_stuck_monitor);
    RUN(test_miscompare_monitor);
    RUN(test_persistence_counts_down_not_reset);
    RUN(test_latch_holds_until_reset);
    RUN(test_altitude_filter);
    RUN(test_dual_baro_never_wrong);
    RUN(test_last_baro_jump_detected);
    RUN(test_gyro_analytic);
    RUN(test_dual_gyro_bias_isolated);
    RUN(test_flat_api);
    RUN(test_no_false_alarms);
    printf("%d checks, %d failed\n", g_checks, g_fail);
    return g_fail != 0;
}
