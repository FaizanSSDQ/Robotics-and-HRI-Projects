/*
 * app_main.c - quadrotor flight controller on an ESP32-S3.
 *
 * Core 1: an esp_timer fires every 1 ms and wakes the control task:
 *           read IMU -> fc_step() (estimate, modes, control, mix) -> PWM.
 *         The core (../../core) is the same code the PC tests and SITL run.
 * Core 0: Wi-Fi, the MAVLink receive task (link.c) and the telemetry task.
 *
 * Boot: motors off, then the quad must stand still for 0.5 s; the mean gyro is
 * its bias and the mean accelerometer gives roll and pitch. If it moves, the
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (129 of 143 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    esp_timer_handle_t timer;
    ESP_ERROR_CHECK(esp_timer_create(&ta, &timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(timer, PERIOD_US));
}
