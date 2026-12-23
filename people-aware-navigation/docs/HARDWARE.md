# Hardware

Not run on the robot yet. Everything below is the plan for bring-up; all numbers in the README
come from the simulator.

## Parts

The same robot as [lidar-mapping-navigation](../https://github.com/FaizanSSDQ/Robotics-and-HRI-Projects/tree/main/lidar-mapping-navigation/docs/HARDWARE.md):
RPLIDAR A1M8 on top, Raspberry Pi 4/5, the differential-drive base from project #6 over USB.
Nothing new is needed. One thing matters for people detection: **the scan plane must be at leg
height** (about 20–40 cm above the floor). At 10–15 cm it sees shoes and ankles, which are too
small and too close together; above 60 cm it sees bags, arms and hips instead of two legs.

## Setup

1. Install as in `requirements.txt`, including `pip install -e` of lidar-mapping-navigation.
2. Map the place **with nobody in it**:
   `python3 https://github.com/FaizanSSDQ/Robotics-and-HRI-Projects/tree/main/lidar-mapping-navigation/run.py --lidar /dev/ttyUSB0 --map-only --out corridor`.
   Everything in this map counts as background; anything new is a candidate leg.
3. Put the robot back on its start mark, same heading, and run
   `python3 run.py --map corridor.yaml --lidar /dev/ttyUSB0 --base /dev/ttyACM0 --goal 6 0 --goal 0 0`.

## Checks before any study session

1. **Detection range.** One person stands still at 0.5, 1, 2, 3, 4 and 5 m in front, then
   sideways. Read the tracked position from the log. The detector looks up to 6 m, but with the
   A1's 1° steps a 6 cm leg at 5 m is hit by one beam at most, so expect the real limit to be
   closer.
2. **Tracker accuracy** (also in study/STUDY_PROTOCOL.md): a person walks along a taped line;
   logged positions must agree within 10 cm.
3. **Clothing.** Long skirts, coats and dresses join the two legs into one blob. The detector
   accepts a single blob up to 30 cm wide as a person; wider blobs are missed. Try it.
4. **False people.** Chair legs, table legs and bins that were moved after mapping look like
   legs. Drive through the empty place and count the confirmed tracks; it should be zero.
5. **Stopping.** Walk straight at the robot. It must stop (status `waiting`) with at least
   0.4 m to spare. The experimenter keeps a hand on the stop key during all of this.

## What the simulation leaves out

- Real legs swing, cross and hide each other; the simulated ones are two circles with a
  simple swing.
- Simulated people follow a social-force model with a keep-right habit. Real people stop,
  look at their phone, turn around and walk in groups.
- The simulated robot knows its pose exactly. On the robot, #9's scan matching gives the pose,
  with the person beams removed; a crowd that hides most of the walls will make it worse.
- Nobody in the simulator reacts to the robot because it is a robot (curiosity, fear,
  testing it). That is what the study is for.
