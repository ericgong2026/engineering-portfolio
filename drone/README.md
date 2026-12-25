[Back to all projects](../README.md)

# Drone and one-axis tilt rig (in progress)

**Role:** personal project, December 2026 to present

**Goal:** learn how a drone's flight controller works by getting one axis working on a test rig, then move on to flying a small quadcopter.

**Status:** planning stage. The rig has not been built, and the code has not been run on hardware. There are no test results yet.

**The plan**

1. Work through short Arduino Mega lessons on sensors, motor control and feedback loops, using a starter kit.
2. Build the tilt rig: a 30 cm beam on a pivot with a motor and propeller at each end. The Arduino reads a motion sensor and changes the two motor speeds to hold the beam level.
3. Learn to fly and tune a ready-made 65 mm quadcopter.

**Where the code stands:** a first version of the rig code compiles for the Arduino Mega. It was written with Claude, an AI assistant. It estimates the beam angle from a gyroscope and an accelerometer, then uses a PID controller to set the motor speeds, 250 times per second.

**Target for the rig:** hold level within about 3 degrees and recover from a light tap in under 1 second.
