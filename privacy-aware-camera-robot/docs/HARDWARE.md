# Hardware

## Parts

| Part | Notes |
|---|---|
| Seeed Studio XIAO ESP32S3 Sense | ESP32-S3, 8 MB PSRAM, OV2640 camera board. Any ESP32-S3 camera board with PSRAM works after editing the pin table in `firmware/main/camera_hw.c` |
| 2 × SG90 (or MG90S) servos | pan and tilt |
| 1 × SG90 servo | lens shutter: a small 3D-printed or card flap in front of the lens |
| RGB LED, common cathode, 3 × 220 Ω | privacy indicator; place it next to the lens, visible from the front and sides |
| Push button | privacy button on the robot's base, to GND |
| 5 V 2 A supply | servos from 5 V directly, not from the XIAO 3V3 pin |
| Pan/tilt bracket | any SG90 pan/tilt kit |

## Wiring (defaults, change in `menuconfig`)

| Signal | XIAO pin | GPIO |
|---|---|---|
| Pan servo | D0 | 1 |
| Tilt servo | D1 | 2 |
| Shutter servo | D2 | 3 |
| LED red | D3 | 4 |
| LED green | D4 | 5 |
| LED blue | D5 | 6 |
| Button (other leg to GND, internal pull-up) | D8 | 7 |
| Servo and board ground | GND | common ground |

The camera uses GPIO 10–18, 38–40, 47 and 48 inside the Sense board.

## Mechanics

- Centre all servos (90°) before fixing the horns: pan 0° and tilt 0° then look straight ahead.
- Mount the shutter flap so that 110° covers the lens fully and 20° clears the field of view.
  Adjust `SHUTTER_OPEN_DEG` / `SHUTTER_CLOSED_DEG` in `actuators.c`.
- The firmware flips the image vertically for a camera mounted upside down; change
  `set_vflip` in `camera_hw.c` for your mounting.
- The rest pose (head bowed, tilt −38°) must clearly point the lens at the table. Check this from
  where study participants sit.

## Power

Three servos moving at once can draw over 1 A. Feed them from the 5 V supply with a 470 µF
capacitor across the servo rail, and share ground with the XIAO. A brown-out shows as camera
init failures or resets when the head moves.

## Bring-up order

1. Flash, open the serial monitor: the camera is closed, LED off, head bowed.
2. Short press: LED blue (presence), head rises; the console shows face counts.
3. Join the `PrivacyCam` network, open `http://192.168.4.1`, choose **Blurred video**: LED amber, faces pixelated.
4. Press **Ask to see faces**: LED blinks red, head nods. Hold the button 2 s: LED red, your face visible.
5. Let a second person step in: their face stays blurred.
6. Hold the button 2 s again: shutter closes, head bows, the page shows "Camera closed".
