[Back to all projects](../README.md)

# Autonomous electric car, Science Olympiad

**Role:** team lead, 3 people, Libertyville High School, August 2024 to May 2026

**Goal:** build a car that drives itself through a turn to a target distance and time that are only given on event day.

**Result:** the car usually stopped within about 10 cm of its target. We placed 5th at the Illinois State Championship and won a 1st and two 2nd places across 10 invitationals.

**What I did**

- Built the drive system around a 12 V brushless motor on the rear wheels and a servo that steers the front wheels.
- Coded regression coefficients in Arduino C++ that turn the event-day angle, time and distance into motor commands.

## How the car changed

| LEGO EV3, early prototype | Belt drive, November 2025 | Arduino car, March 2026 |
|---|---|---|
| ![Small four-wheeled car built around a LEGO EV3 brick](lego-ev3-first-prototype.jpg) | ![Plywood car seen from above, with a brushed motor driving both axles through timing belts](belt-drive-nov-2025.jpg) | ![Orange brushless motor geared to a threaded axle, next to a red Arduino-compatible board](brushless-gear-drive-mar-2026.jpg) |
| Quick to build, but it couldn't turn. | A brushed motor turns both axles through timing belts. | A brushless motor drives the axle through gears. We ran the Arduino car at State. |

The belt-drive car in October and November 2025. Between the two photos it got larger tires and an upright wooden rod for aiming.

![Belt-drive car from above, first with small wheels, then with large knobby tires and a wooden rod](belt-drive-oct-to-nov-2025.jpg)

The car during a competition run:

![The car driving across a taped-off gym floor](competition-run.jpg)

## Prototype test run

An early prototype leaving the start ([download the video](test-run.mp4)):

![A small car rolling away from a hand on a hallway floor](test-run.gif)

## Test data, Arduino car

**Distance.** We measured distance in meters (vertical axis) against rotations (horizontal axis) and fitted a line, distance = 0.3285 × rotations + 0.1178, with R² = 0.9967.

![Distance against rotations, five measured points close to a straight line](distance-regression.png)

**Time.** Time in seconds (vertical axis) against rotations (horizontal axis): time = 0.4447 × rotations − 0.1993, with R² = 0.9976.

![Time against rotations, five measured points close to a straight line](time-regression.png)
