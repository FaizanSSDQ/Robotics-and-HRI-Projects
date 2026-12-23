# Hardware (planned, not built)

Nothing here has been built yet; the results in the README are simulation only.

## Sensors

| Part | Interface | Notes |
|---|---|---|
| PMW3901 optical flow breakout | SPI | needs texture and light; minimum focus around 8 cm |
| VL53L1X time-of-flight range | I2C | up to ~4 m in the dark, less in sunlight |
| or a combined flow + range module (PMW3901 + VL53L0X) | UART | simpler wiring; the VL53L0X range is shorter (~2 m) |

Both look straight down, next to each other, near the centre of the frame.

## Two ways to connect

1. **Companion computer** (Raspberry Pi class) running ROS 2. The sensors go on its SPI/I2C,
   and the flight controller's attitude and IMU come over MAVLink. A small driver node
   publishes `/optical_flow` (`flow_msgs/OpticalFlow`) and `/range` (`sensor_msgs/Range`), and
   `flow_ekf` runs as in the simulation.
2. **The micro quad from #14** (ESP32-S3): read the sensors on the ESP32, send them with
   ATTITUDE over the existing MAVLink link, and let the ROS 2 bridge republish them.

## Bring-up checks before flying

- **Flow axes and sign.** Hold the vehicle 0.5–1 m over a textured floor and rotate it by hand
  about x, then y. The raw flow must follow the gyro, as `flow_x ≈ ω_y` and `flow_y ≈ −ω_x`;
  fit a scale factor if it does not. That is the convention `flow_msgs/OpticalFlow.msg`
  documents, and `test_rotation_only` relies on it.
- **Range tilt.** Tilt by 20° over a flat floor: `r · cos(tilt)` should not change.
- **Noise.** Log the raw sensors in a still hover and refit `flow_n_min`, `sigma_range` and
  `sigma_acc` in `config/flow_ekf.yaml`. The defaults are datasheet-level guesses.
- **Diagnostics.** `/diagnostics` should report level 0, flow and range counts rising, and NIS
  values mostly below 9.
