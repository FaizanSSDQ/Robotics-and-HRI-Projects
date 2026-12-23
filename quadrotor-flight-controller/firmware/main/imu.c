/*
 * imu.c - BMI270 through the Bosch BMI270 SensorAPI, ESP-IDF I2C master.
 * Adapted from the self-balancing robot; here the output is body FRD.
 *
 * 1600 Hz output data rate for both sensors (above the 1 kHz loop, so every
 * read gets a fresh sample), accelerometer +-8 g and gyro +-2000 dps: motor
 * vibration on a small quad must not clip, or it turns into a bias.
 * A 12-byte read at 1 MHz I2C takes about 0.15 ms.
 *
 * The sensor can be mounted any way round: Kconfig says which sensor axis
 * points forward and which points up; right = down x forward.
 *
 * Written against SensorAPI v2.86 (bmi2_get_sensor_data with one struct);
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (157 of 175 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    gyr[0] = dot(g, s_fwd);
    gyr[1] = dot(g, s_right);
    gyr[2] = dot(g, s_down);
    return true;
}
