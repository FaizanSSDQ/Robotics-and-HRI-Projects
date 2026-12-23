/* Monte Carlo fault campaign. Writes CSVs to the directory given (default results/).
 *
 *   single.csv     one fault: sensor x kind x magnitude x 30 trials (random channel and time)
 *   dual.csv       a second fault after the first is latched: isolated / wrong / unisolated,
 *                  for tie-break margins 2, 3 and 4
 *   false.csv      fault-free flights: latches per hour
 *   threshold.csv  gyro miscompare threshold vs false alarms and the smallest detected bias
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "sim.h"

#define TRIALS 30
#define T_END_AFTER 15.0f

static const char *SENSOR[3] = {"gyro", "accel", "baro"};

//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (229 of 255 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    fclose(f);
    if ((f = open_csv(dir, "threshold.csv")) == NULL) return 1;
    threshold(f);
    fclose(f);
    printf("\nwrote %s/{single,dual,false,threshold}.csv\n", dir);
    return 0;
}
