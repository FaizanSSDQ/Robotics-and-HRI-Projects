# Architecture

![Data flow](img/system.png)

## Threads on the Pi (`run.py`)

| Thread | Rate | Does |
|---|---|---|
| detector | as fast as YOLO runs | grab a frame and stamp its capture time (`time.monotonic()` minus the capture delay), run YOLO, publish (sequence, capture time, detections) |
| serial reader | 50 Hz, as lines arrive | parse `O` lines from the base, turn pose into distance driven, add to the odometry history (timestamped on arrival minus 20 ms) |
| main | 20 Hz | feed any new frame to the tracker, ask the controller for a speed, send `V v 0` |

All timestamps are on `time.monotonic()`, so camera and odometry can be matched.

## Range from a box (`geometry.py`)

Pinhole model with the focal length fx in pixels:

```
depth   = fx · H / h          H: sign height (m), h: box height (px)
lateral = (u − cx) · depth / fx
```

The height is used because a sign seen at an angle gets narrower but not shorter. Boxes cut by
the top or bottom of the image are rejected. Boxes cut at the left or right take the centre half
a height in from the inner edge.

`expect_visible()` answers whether the detector *should* see a tracked sign now. Misses only
count against a track when it should have been seen, so a sign that has left the side of the
image is not dropped.

## Tracker (`tracker.py`)

The state of a sign is one number: `pos`, its position along the path, in the same units as the
odometry's distance driven `s`.

```
measurement:   z = s(t_capture) + depth          R = (0.05 · depth)² + (5 mm)²
prediction:    P += 0.03² · |Δs|                 (odometry error grows with distance driven)
update:        K = P / (P + R),  pos += K (z − pos),  P ·= (1 − K)
remaining now: pos − s(now)
```

- **Latency:** `s(t_capture)` comes from the odometry history, interpolated at the frame's
  capture time. A result that arrives 0.15 s after the exposure is still placed correctly.
- **Dead reckoning:** `pos − s(now)` keeps counting down after the last detection.
- **Weighting:** near detections have small R and dominate. The last frames before the sign
  leaves the view decide the stop point.
- **Association:** a detection joins the track whose `pos` is within 3σ (at least 10 cm).
  Otherwise it starts a new tentative track.
- **Confirmation:** 3 hits in the last 5 frames where the sign should have been visible.
  Tentative tracks that cannot reach that are dropped.
- **Removal:** a confirmed track goes after 1 s unseen while it should be visible, or once it
  is 1 m behind the camera.

The two switches `latency_comp` and `dead_reckoning` exist only so the tests can show what each
part is worth.

## Stop controller (`behavior.py`)

```
HALT      no processed frame for 0.5 s (and at start-up)          v = 0
CRUISE    no confirmed sign in our lane ahead                       v = 0.25 m/s
APPROACH  remaining to the stop point r, minus v · 0.15 s reaction:  v = min(0.25, max(0.04, √(2 · 0.3 · r_eff)))
STOPPED   r_eff ≤ 5 mm: v = 0; after 3 s with |v| < 1 cm/s, mark the sign served → CRUISE
```

- A target that vanishes within 25 cm of its stop point still makes the robot stop. This is
  safer than running it.
- A sign confirmed too late to brake at 0.3 m/s² gives v = 0 at once. The base then brakes at its
  own limit of 0.6 m/s².

## Simulation (`sim.py`)

| Element | Model |
|---|---|
| Physics | 200 Hz. The base ramps toward the commanded speed at ≤ 0.6 m/s² and follows with a lag of 80 ms. Commands arrive 30 ms after they are sent. |
| Odometry | Every 20 ms, 1 % long, received 20 ms late |
| Camera | 66°, 640×480, 8 frames/s, or slower if inference is slower; 30 ms capture delay; 120 ms inference |
| Detector | Box height ±4 % and ±1 px; detection probability 90 % above 20 px, falling to 0 at 10 px; signs cut by the image edge give clipped boxes; false positives in 2 % of frames (10 % in the false-positive test) at random size and place |

Not modelled:
- lens distortion;
- motion blur;
- lighting;
- a sign that is not upright;
- the detector's real failure modes on real images. Those are measured with
  `tools/eval_images.py`.