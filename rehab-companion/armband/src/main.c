/*
 * Rehabilitation arm band -- nRF52840 + Bosch BMI270
 *
 * Worn on the forearm (elbow flexion) or the upper arm (shoulder flexion /
 * abduction). Samples the IMU at 100 Hz, tracks the arm angle from the rest
 * pose, detects and scores repetitions, and sends them over BLE to the
 * companion robot (and optionally a PC logger).
 *
 *   Button 1   capture the rest pose (arm relaxed by the side / on the table)
 *   Button 2   start / stop a set with the default exercise
 *   LED 1      advertising (blink) / connected (on)
 *   LED 2      rest pose captured
 *   LED 3      set running, toggles at every repetition
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (232 of 258 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
		if (n % 50 == 0) {
			/* LED 1: solid when connected, blinking at 1 Hz while advertising */
			gpio_pin_set_dt(&led_link, ble_svc_connected() ? 1 : (n / 50) % 2);
		}
	}
	return 0;
}
