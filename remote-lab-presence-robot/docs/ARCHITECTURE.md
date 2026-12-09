# Architecture

```
browser (remote student)                     robot (ESP32-S3)
───────────────────────                      ───────────────────────────────────────────
page  ── WebSocket /ws (port 80) ──────────► access key ─► tp_parse ─► app_command
                                                                      │  drive cmd │ head / gesture / hand
                                                                      ▼            ▼
                                               control task 50 Hz: tp_drive_step   tp_social_step
                                                     ▲ range (ultrasonic)  │ wheels       │ pan, tilt, arm
                                                     │                     ▼              ▼
                                                     └──────────────── DRV8833         servos, light
      ◄── telemetry JSON 5 Hz ─────────────────────────────── (same task)
      ◄── MJPEG /stream (port 81) ──── stream task: fb_get ─► send ─► send time ─► tp_video ─► sensor size/quality
      ◄── /events?after=N (CSV) ───── tp_events ring (256)
```

## Core modules (`core/`, portable C11)

| Module | Role |
|---|---|
| `tp_drive` | Normalised commands → v, w; dead-man; acceleration and braking limits; range-based slow-down and stop; e-stop that discards commands; curvature-preserving differential mix |
| `tp_social` | Gaze base pose (slewed at 90 °/s), presets, click-to-look; gesture keyframes (cosine-interpolated offsets) with a 4-deep queue and a repeat filter; raised hand state machine (raised → answered → down) with reminder waves |
| `tp_video` | Ladder of 6 (size, quality) levels; EWMA of send time; down 2 on congestion or a failed send; up 1 after 30 easy frames and 4 s since the last step down; settle frames after each change |
| `tp_proto` | Strict line parser (no exponents, NaN, embedded NUL or extra arguments; range checks); event ring with sequence numbers for loss-free polling |

Everything is compiled with `-Wconversion -Wdouble-promotion`. The firmware compiles the same
files that the host tests run.

## Timing

| Loop | Rate | Notes |
|---|---|---|
| control | 50 Hz | drive, social, servos, light, button, telemetry every 10th cycle |
| ultrasonic | every 60 ms | echo timed in a GPIO interrupt with `esp_timer` |
| remote driving | 10 Hz | the page repeats `D v w` while a key is held; 300 ms dead-man = 3 missed messages |
| video | up to 15 fps | paced in the stream handler |

## Safety reasoning

- The robot stops by itself: a lost link, a closed tab or a frozen laptop all end in "no
  commands", which the dead-man timer turns into braking.
- Commands are never queued: only the newest drive command counts, and only for 300 ms.
- An emergency stop is a state, not a command. It must be released explicitly, and commands
  sent during it are dropped.
- Forward is the only direction the sensor covers, so only forward motion is limited. Turning
  away and reversing are allowed, so the robot is never trapped against a wall.

## Pins (XIAO ESP32S3 Sense)

All 11 free pins are used: 4 motor PWM, 3 servos, ultrasonic trigger and echo, light, button.
GPIO 43/44 are the UART0 pins, so the console runs over USB Serial/JTAG
(`CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG`). LEDC use:
- timer 0 / channel 0: camera clock;
- timer 1, channels 1–4: motors at 20 kHz;
- timer 2, channels 5–7: servos at 50 Hz.

That is all 8 channels.
