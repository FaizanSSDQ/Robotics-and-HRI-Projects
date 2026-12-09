/*
 * Gesture-controlled robot arm - ESP32 + PCA9685 + 4 servos and a gripper.
 *
 * Connects to the hand strap ("GestureBand") over BLE, receives the hand's
 * orientation, buttons and double-tap count at 50 Hz, and moves the arm
 * through core/ga_map (clutch mapping, inverse kinematics, safety limits).
 *
 * Arduino IDE / arduino-cli, board "ESP32 Dev Module" (esp32 core 2.x or 3.x).
 * The core files in this folder are copies of ../../core: run 'make sync'.
 *
 * Serial monitor, 115200 baud:
 *   status            link, clutch, target, joints, gripper
 *   home              go to the home pose
 *   demo              move the arm with a built-in hand motion (band not connected)
 *   pulse <ch> <us>   calibration: one servo to a raw pulse (band not connected)
 *   resume            leave 'pulse' mode
 *
 * Power-up: hobby servos have no position feedback, so at power-up they jump
 * to the home pose. Park the arm near home before switching on.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (277 of 308 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
			last_hand.tap_count = p.taps;
			hp = &last_hand;
		} else if (got) {
			rx_bad++;
		}
	}
	ga_map_step(&arm, &cfg, &geom, hp, now, 0.02f);
	write_servos(0.02f);
}
