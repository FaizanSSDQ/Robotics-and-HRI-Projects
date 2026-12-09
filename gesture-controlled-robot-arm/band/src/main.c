/*
 * Gesture hand strap - nRF52840 + Bosch BMI270
 *
 * Worn on the back of the hand. Samples the IMU at 100 Hz, estimates the
 * hand's orientation, detects double taps, and sends the pose with the
 * button states to the arm at 50 Hz over BLE.
 *
 *   Button 1   clutch: hold to move the arm (dead-man)
 *   Button 2   send the arm home
 *   LED 1      advertising (blink) / connected (on)
 *   LED 2      clutch held
 *   LED 3      toggles on every double tap
 *
 * Keep the hand still for a second after power-up: the gyro offset is
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (168 of 187 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
				still.updates, imu_errors);
		}
	}
	return 0;
}
