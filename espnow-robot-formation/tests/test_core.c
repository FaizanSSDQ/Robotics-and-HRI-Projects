/*
 * test_core.c - host tests for the formation core.
 *
 * Unit tests for the packet, the peer table, the slots, separation and the
 * leader's wait logic; then a simulation of four robots:
 *   - unicycle physics at 500 Hz with the base's acceleration limits and motor lag;
 *   - each robot believes in its own drifting pose (scale errors of a few tenths
 *     of a percent, like the EKF in project #6), and a 1 cm / 1 deg placement error;
 *   - ESP-NOW broadcast at 20 Hz per robot, 4 ms delay, bursty loss on each link
 *     (Gilbert-Elliott: 5 % loss, bursts of 80 % loss averaging 5 packets);
 *   - control at 100 Hz, the leader driving a 1.8 m x 1.6 m race track at 0.15 m/s.
 *
 *   build/test_core                 run the checks
 *   build/test_core --export build  also write CSVs for tools/make_figures.py
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mf_formation.h"
#include "mf_proto.h"
#include "mf_team.h"

static int checks, fails;
#define CHECK(cond, ...)                                              \
    do {                                                              \
        checks++;                                                     \
        if (!(cond)) {                                                \
            fails++;                                                  \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);               \
            printf(__VA_ARGS__);                                      \
            printf("\n");                                             \
        }                                                             \
    } while (0)

#define NR 4
#define DT 0.002
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (479 of 532 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//

    /* 6. scattered start */
    s = base_scen();
    s.scatter = 1;
    s.t_end = 60.0;
    if (exp) { snprintf(path, sizeof(path), "%s/scatter.csv", exp); s.csv = path; }
    res_t sca = simulate(&s);
    printf("  scattered start: every follower within 5 cm of its slot after %.1f s, closest robots %.3f m\n",
           sca.settle, sca.min_sep);
    CHECK(sca.min_sep > 0.23, "assembles without contact: closest %.3f m, limit 0.24 m", sca.min_sep);
    CHECK(sca.settle < 20.0, "assembled in %.1f s", sca.settle);
    CHECK(sca.rms_belief < 0.01, "then holds the wedge (rms %.4f m)", sca.rms_belief);
    printf("%d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
