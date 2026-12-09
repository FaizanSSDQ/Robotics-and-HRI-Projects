# Architecture

## One path from the sensor to the network

```
camera frame (RGB565, PSRAM)
   │
   ├─► face detector (esp-dl)  ─► tracker (ids, hold lost faces 5 frames)
   │                                   │
   │                                   ▼
   │                            policy.on_detections / on_fault
   │                                   │
   └──────────────────────────► pc_redact_apply(frame, tracker, policy)
                                       │
                     BLOCKED ◄─────────┼─────────► FULL / n faces redacted
                 (shutter, presence)   │
                 publish "no video"    ▼
                 picture         JPEG encode ─► web_publish() ─► /stream (port 81)
```

- The camera buffer is redacted **in place** before it is encoded, so no unredacted copy exists
  in a form that can be sent.
- `web_publish()` is the only function that hands bytes to the network, and the vision task is
  its only caller. The stream handler can only send what was published.
- The policy lock is held from the policy decision through JPEG encoding. A mode change from the
  button or the web API cannot land between "decide" and "send".
- In SHUTTER the camera driver is de-initialised (`esp_camera_deinit`); the sensor is not read.

## Core modules (portable C11, `core/`)

| Module | Role |
|---|---|
| `pc_policy` | Modes, local/remote rules, consent (ids, timeout, absence, expiry), fail-closed frame rule, indicator colour, audit ring (32 entries), egress counters, button classifier |
| `pc_track` | Greedy IoU association, session-local ids (never reused), hold and grow lost boxes, overflow flag |
| `pc_redact` | In-place mosaic or solid fill on RGB565 big-endian or 8-bit gray, margin around faces, whole-frame mode |
| `pc_gaze` | Pan/tilt step: proportional with dead band, rate limit, no overshoot, home and rest poses |

The core has no platform headers and no allocation. It is compiled with `-Wconversion
-Wdouble-promotion`, because the ESP32-S3 FPU is single precision. The firmware compiles the
same files that the host tests run.

## Rules and where they are enforced

| Rule | Code |
|---|---|
| Local short press: one step more private; reopen from SHUTTER | `pc_policy_local_short` |
| Local hold: SHUTTER and lock; or consent if a request is pending | `pc_policy_local_long` |
| Remote can choose SHUTTER / PRESENCE / BLURRED, never CONSENTED, never reopen a locked shutter | `pc_policy_remote_mode` |
| Remote can request consent only with the camera on and a face in view | `pc_policy_remote_request` |
| Consent covers the faces visible at the moment of the hold (max 4) | `pc_policy_local_long` |
| Newcomers are redacted in CONSENTED | `pc_policy_face_shown` |
| Consent ends: 120 s, consenting faces absent 5 s, detector stale or failed | `pc_policy_tick`, `pc_policy_on_detector_fault` |
| Whole-frame redaction: no detection yet, detection older than 500 ms, fault, tracker overflow | `pc_policy_frame_rule` |
| Every change and refusal audited | `audit_add` |

## Tasks (firmware)

| Task | Core | Rate | Work |
|---|---|---|---|
| vision | 1 | as fast as detection allows | grab, detect, track, policy, redact, encode, publish |
| control | 0 | 50 Hz | button, policy tick, gaze, servos, shutter, LED blink |
| httpd ×2 | any | on request | page and API on :80, stream on :81 |

## Web API (port 80)

| Path | Result |
|---|---|
| `/` | viewer page: stream, mode banner, buttons, audit log |
| `/status` | JSON: mode, egress, full_frame, pending, local_lock, faces, bearing, pan, tilt, consent_left_s, frame counters, condition |
| `/audit` | JSON list, oldest first: t, from, to, why |
| `/mode?m=shutter\|presence\|blurred` | `{"ok":bool}`; any other value is refused and audited |
| `/consent` | request consent; `{"ok":bool}` |
| `/condition?c=A\|B` | study condition (experimenter only) |

## Indicator

| State | Light | Shutter (condition B) | Head (condition B) |
|---|---|---|---|
| SHUTTER | off | closed | bowed (tilt −38°) |
| PRESENCE | blue | open | follows people |
| BLURRED | amber (blinks on detector fault) | open | follows people |
| CONSENTED | red | open | follows people |
| consent requested | fast red blink | open | nods |
