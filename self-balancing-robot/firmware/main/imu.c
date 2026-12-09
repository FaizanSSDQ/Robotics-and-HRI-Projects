/*
 * imu.c - BMI270 through the Bosch BMI270 SensorAPI, ESP-IDF I2C master.
 *
 * 400 Hz output data rate for both sensors (twice the control rate),
 * accelerometer +-4 g, gyro +-1000 dps. bmi270_init() uploads the 8 kB
 * feature configuration the chip needs after every power-up; that takes
 * about 30 ms at 1 MHz I2C.
 *
 * The sensor can be mounted any way round: Kconfig says which sensor axis
 * points forward and which points up, and the left axis is up x forward.
 *
 * Written against SensorAPI v2.86 (bmi2_get_sensor_data with one struct);
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (156 of 173 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    gyr[0] = dot(g, s_fwd);
    gyr[1] = dot(g, s_left);
    gyr[2] = dot(g, s_up);
    return true;
}
