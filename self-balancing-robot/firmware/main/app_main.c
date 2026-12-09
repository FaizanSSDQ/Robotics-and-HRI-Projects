/*
 * app_main.c - self-balancing robot on an ESP32-S3.
 *
 * Core 1: an esp_timer fires every 5 ms and wakes the control task:
 *   IMU -> Kalman tilt -> wheel odometry -> sb_ctrl (PID or LQR) -> motors.
 *   Nothing else runs there: no BLE, no flash, no logging.
 * Core 0: NimBLE host, and a 50 Hz housekeeping task that samples the
 *   battery, sends telemetry and saves new gains to flash - but only while
 *   the robot is lying down, because a flash write stalls both cores' caches
 *   for long enough to drop a balancing robot.
 *
 * Shared state between the two (gains, drive command, telemetry) is copied
 * under a spinlock; neither side ever waits on the other for long.
 */
#include <math.h>
#include <string.h>

#include "app.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hw.h"
#include "nvs.h"
#include "nvs_flash.h"
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (314 of 349 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    ble_start(CONFIG_SBR_NAME);
    xTaskCreatePinnedToCore(house_task, "house", 4096, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(control_task, "ctrl", 4096, NULL, configMAX_PRIORITIES - 2, &s_task, 1);

    const esp_timer_create_args_t ta = {.callback = tick, .name = "ctrl"};
    esp_timer_handle_t timer;
    ESP_ERROR_CHECK(esp_timer_create(&ta, &timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(timer, PERIOD_US));
    ESP_LOGI(TAG, "running: stand it up and hold it still for a second");
}
