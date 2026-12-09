/*
 * test_core.c - host tests for the gesture-controlled arm.
 *
 * A simulated hand (orientation trajectories, a forearm that swings the
 * sensor on a 30 cm arc, gyro bias and noise, taps) feeds the band's
 * algorithms at 100 Hz. Its packets go through the real BLE encoding to the
 * arm's mapping at 50 Hz, and the arm's servos are modelled with a speed
 * limit and lag.
 *
 *   make test
 *   build/test_core --export build     also write tracking.csv, workspace.csv
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ga_ahrs.h"
#include "ga_gesture.h"
#include "ga_ik.h"
#include "ga_map.h"
#include "ga_proto.h"

static int fails, checks;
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

#define D2R (M_PI / 180.0)
#define R2D (180.0 / M_PI)
#define FS 100.0
#define DT (1.0 / FS)

static const char *export_dir;

/* ---------- small quaternion helpers (double) ---------- */

typedef struct { double w, x, y, z; } quat;

static quat qmul(quat a, quat b)
{
    return (quat){a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
                  a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
                  a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
                  a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w};
}

static quat qconj(quat a) { return (quat){a.w, -a.x, -a.y, -a.z}; }

static quat qaxis(double ax, double ay, double az, double ang)
{
    double s = sin(ang / 2);
    return (quat){cos(ang / 2), ax * s, ay * s, az * s};
}
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (770 of 856 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    ga_pose_t a = {{(float)q.w, (float)q.x, (float)q.y, (float)q.z}, GA_BTN_CLUTCH, 7, 200, 81}, b;
    uint8_t buf[GA_POSE_LEN];
    ga_pose_pack(&a, buf);
    CHECK(ga_pose_unpack(buf, sizeof(buf), &b) && qangle(q, b.q) < 0.02 && b.buttons == GA_BTN_CLUTCH &&
              b.taps == 7 && b.seq == 200 && b.battery == 81, "pose packet round trip (%.4f deg)", qangle(q, b.q));
    CHECK(!ga_pose_unpack(buf, 11, &b), "short packet rejected");
    memset(buf, 0, 8);
    CHECK(!ga_pose_unpack(buf, sizeof(buf), &b), "zero quaternion rejected");
}

int main(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "--export") == 0) {
        export_dir = argv[2];
    }
    test_ik();
    test_ahrs();
    test_taps();
    test_end_to_end();
    test_tap_parity();
    test_fuzz();
    test_proto();
    printf("%d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
