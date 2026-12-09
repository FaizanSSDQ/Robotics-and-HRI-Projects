# Architecture

- [1. Components](#1-components)
- [2. Arm angle](#2-arm-angle)
- [3. Repetition detection](#3-repetition-detection)
- [4. Coaching rules](#4-coaching-rules)
- [5. BLE protocol](#5-ble-protocol)
- [6. Companion loop](#6-companion-loop)
- [7. Verification](#7-verification)

## 1. Components

```mermaid
flowchart LR
    subgraph Band["Arm band · nRF52840 · Zephyr"]
        IMU["BMI270<br/>100 Hz"] --> TILT["rc_tilt<br/>gravity tracking"]
        TILT --> REPS["rc_reps<br/>detect + score"]
        REPS --> GATT["GATT service"]
    end
    subgraph Robot["Companion · ESP32 · Arduino"]
        CLIENT["BLE client"] --> COACH["rc_coach<br/>rules, 2 conditions"]
        COACH --> FACE["OLED face"] & ACT["servos + buzzer"]
        COACH --> LOG["serial LOG lines"]
        CON["experimenter console"] --> COACH
    end
    GATT <-- "LIVE · REP · STATUS / CONTROL" --> CLIENT
    GATT <-.-> PC["PC logger (optional)"]
    LOG --> ANALYSIS["analyze_session.py"]
```

The three files in `core/` are plain C11 with no platform code. The band compiles
`rc_motion` and `rc_proto`, the robot compiles `rc_coach` and `rc_proto`, and the host test
program compiles all of them.

## 2. Arm angle

The band does not need to know how it sits on the arm. It tracks the gravity direction **g**
in its own frame with a complementary filter:

- **gyro prediction:** **g** ← **g** − Δt (**ω** × **g**), a vector fixed in the world seen from a rotating body;
- **accelerometer correction:** **g** ← α **g**_pred + (1 − α) **a**/|**a**|, with α = τ/(τ + Δt) and τ = 0.5 s,
  only while |**a**| is between 0.7 and 1.3 g (so accelerations during fast movement are not mistaken for gravity);
- **angle** = arccos(**g** · **g**_rest), where **g**_rest is captured with the arm relaxed.

With a 1.5 °/s gyro bias and sensor noise the simulated angle error stays below **0.5°**.

## 3. Repetition detection

```mermaid
stateDiagram-v2
    [*] --> Rest
    Rest --> Active: angle > start (15 % of target, min 8°)\nonset = last still moment
    Active --> Rest: back below 0.7 x start,\npeak < 30 % of target (a wiggle)
    Active --> Settling: back below 0.7 x start
    Settling --> Active: lifted again
    Settling --> Rest: speed < 8 °/s or 1 s:\nREPETITION (score it)
    Active --> Blocked: longer than 30 s
    Blocked --> Rest: back in the rest zone
```

| Score | How | Flag |
|---|---|---|
| Range of motion | peak angle of the excursion | incomplete if < 80 % of the target |
| Duration | from movement onset to the arm being still again | too fast if < minimum (1.5 s) |
| Peak speed | maximum of the low-passed angular speed | |
| Smoothness | speed peaks, with hysteresis: a smooth lift-and-lower has 2 | jerky if > 4 |

## 4. Coaching rules

One reason per repetition, by priority: **set done > fatigue > too fast > incomplete > jerky >
milestone (every 5th) > good**. Too fast ranks above incomplete for safety. Fatigue means three
falling ranges in a row, the last below 85 % of the session's best, and at most once every 5
repetitions. After 20 s without a repetition the robot prompts once.

| Reason | Social condition | Neutral condition |
|---|---|---|
| good | happy face, nod, chime, varied praise | "Rep 4/10 86 deg 96%", beep |
| milestone | happy, wave, "5 done, keep going!" | same numbers |
| incomplete | encouraging face, nod, "Try to lift a little higher" | numbers |
| too fast / jerky | calm face, tilt, "Slow and steady, please" | numbers |
| fatigue | concerned face, tilt, "Let's rest for 30 seconds" | numbers + "rest 30 s" |
| done | celebration, cheer, fanfare | "Set done 10/10 avg 87 deg" |
| idle | encouraging, wave, "Ready when you are" | "Rep 4/10 waiting" |

The wording rotates through several sentences per reason: identical praise every time
quickly stops meaning anything.

## 5. BLE protocol

Service `5c1e0001-8d6b-4a2f-9e53-7b1a3f0c2d41`, all integers little endian.

| Characteristic | UUID | Properties | Payload |
|---|---|---|---|
| CONTROL | `5c1e0002-…` | write | `01 ex rom reps mindur` start · `02` stop · `03` rest pose · `04` ping |
| LIVE | `5c1e0003-…` | notify, 20 Hz | seq u16, angle 0.1° i16, velocity °/s i16, state u8, reps u8 (8 B) |
| REP | `5c1e0004-…` | notify | index, flags, range 0.1° u16, duration ms u16, peak speed u16, speed peaks, exercise (10 B) |
| STATUS | `5c1e0005-…` | read, notify | version, state, IMU ok, exercise, target reps, reps, target range, min duration (8 B) |

Exercises: 0 elbow flexion, 1 shoulder flexion, 2 shoulder abduction. Flags: 1 incomplete, 2 too fast, 4 jerky.
The band accepts two connections, so a PC logger can record next to the robot.

## 6. Companion loop

Every pass of `loop()`, about every millisecond:

1. read console lines and the button;
2. take BLE events from the queue (filled by the BLE task);
3. advance the demo script;
4. check the idle prompt;
5. advance the gestures and melodies;
6. redraw the face at 20 frames/s, with random blinks every 3 to 6 s;
7. while disconnected, scan for the band.

Nothing in the loop blocks except the 3 s scan, which only happens while disconnected.

## 7. Verification

| Check | Result |
|---|---|
| Host tests (`make test`) | 59 checks: angle filter, 10 smooth repetitions, incomplete / fast / wiggle / held / tremor cases, all coaching rules, protocol |
| Angle accuracy, simulated | max error 0.5° with noise and 1.5 °/s gyro bias |
| Repetition scoring, simulated | range error ≤ 0.34°, duration error ≤ 0.22 s, 2 speed peaks per smooth repetition |
| Arm band firmware | builds for nrf52840dk/nrf52840 (NCS 3.1.1): 157 KB flash (15 %), 30 KB RAM (12 %) |
| Companion sketch | syntax-checked on the host with header mocks; CI compiles it for ESP32 and ESP32-S3 |
| Hardware | not yet tested on the body |
