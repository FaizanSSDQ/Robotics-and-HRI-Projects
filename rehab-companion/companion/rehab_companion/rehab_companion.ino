/*
 * rehab_companion.ino -- companion robot for arm rehabilitation exercises.
 *
 * ESP32 / ESP32-S3 (Arduino core 2.x or 3.x) with a 128x64 SSD1306 OLED face,
 * two hobby servos (head, arm) and a passive buzzer. The robot connects to
 * the RehabBand over Bluetooth LE, starts a set, watches the arm angle live
 * and reacts to every repetition the band reports, following the rules in
 * rc_coach.c, in one of two study conditions:
 *
 *   social   expressive face, gestures, sounds and coaching sentences
 *   neutral  the same information as numbers, a neutral face, a beep
 *
 * Every event is written to the USB serial port as a LOG line, the data of
 * a study session (tools/analyze_session.py reads it).
 *
 * Experimenter console (115200 baud, one command per line):
 *   start [exercise 0-2] [rom deg] [reps] [min duration 0.1 s]
 *   stop | rest | cond social|neutral | pid <participant id> | status
 *   demo           play a simulated set without the band (bring-up, rehearsal)
 *   help
 * BOOT button: start / stop a set with the current settings.
 *
 * Libraries: Adafruit SSD1306, Adafruit GFX, ESP32Servo. BLE from the core.
 * The core files (rc_*.c / .h) are copied in with `make companion-sync`.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include <BLEDevice.h>
#include <Wire.h>

#include "actuators.h"
#include "config.h"
#include "face.h"

extern "C" {
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (447 of 497 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//

		if (rc_coach_on_tick(&coach, now, &f)) {
			present(f);
			log_event("idle", nullptr, &f);
		}
	}
	act.update(now);
	if (now - last_draw >= 50) {                /* 20 frames/s */
		last_draw = now;
		if (link_state == Link::Connected || demo || set_running) {
			redraw();
		}
	}
	ble_poll();
}
