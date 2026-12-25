[Back to all projects](../README.md)

# Roll control for a 55 kg rocket, Liquid Rocketry at Illinois

**Role:** control systems member, September 2026 to present

**Goal:** stop a Mach 0.85 rocket from rolling, using two ailerons (small flaps on the fins).

**What I did**

- Used OpenRocket and my own script to calculate how fast the rocket rolls for each degree of aileron, about 60 degrees per second.
- Found that a 0.5 degree fin misalignment needs about 12 degrees of aileron to cancel. The design only had 10 degrees of travel.
- Calculated a fix: larger ailerons plus a jig that aligns the fins within 0.25 degrees.
- Drafted first-pass actuator requirements of at least 5 N·m of torque and 200 degrees per second.

**Result:** the fix cuts the needed deflection by about 70%. The team adopted the larger ailerons.

![Aileron angle needed against fin misalignment. The original ailerons pass the 10 degree limit at a 0.5 degree error. The larger ailerons with the jig need about 3.6 degrees.](aileron-needed.png)

Aileron angle needed to cancel a crooked fin, before and after the fix. The lines assume the angle grows in proportion to the misalignment. These are calculations, not flight data.
