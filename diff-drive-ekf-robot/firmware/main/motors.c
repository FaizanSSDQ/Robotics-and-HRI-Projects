/*
 * motors.c - DRV8833 dual H-bridge, two geared DC motors.
 *
 * Slow decay (drive / brake): forward holds IN1 high and puts the inverted
 * PWM on IN2, so in the off part of each cycle the winding is shorted
 * instead of left floating. Average voltage is then close to duty x Vbat at
 * any speed, which is what the controller and the simulation model assume.
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (88 of 98 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    }
    sleep_pin(0);
}
