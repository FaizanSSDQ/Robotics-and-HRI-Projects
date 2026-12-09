/*
 * servos.c - pan, tilt and hand servos (LEDC timer 2, 50 Hz, channels 5-7)
 * and the hand / online light (plain GPIO).
 */
#include "driver/gpio.h"
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (61 of 68 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    gpio_set_level((gpio_num_t)CONFIG_TPR_PIN_LED, on ? 1 : 0);
}
