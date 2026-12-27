[Back to all projects](../README.md)

# Engine gimbal control and trajectory simulation, Stellar Aerospace

**Role:** COO and GNC (guidance, navigation and control) lead at a student rocket startup, September 2026 to present

**Goal:** find out how high the design would fly, and whether steering the engine could hold it upright in wind.

**Result:** in a 15 m/s gust, the controller cut the worst tilt from 1.15 degrees with the engine locked to 0.50 degrees, a 56% cut in simulation. The trajectory simulation put the original design at about 70 to 90 km, more than 60 km below its target. That design has since been replaced.

**What I did**

- Built a 1-D trajectory simulation in Python, using numerical integration with drag.
- Traced the altitude shortfall to dry mass, specific impulse (how efficiently the engine uses propellant) and drag.
- Implemented and tested a PID controller for engine gimballing within 5 degrees in a 2-D Python simulation. The rocket model and a starting set of gains were supplied, and my part was the controller.

![Rocket tilt over time with the engine locked and with PID control, in a wind gust and when starting 3 degrees off vertical](gimbal-pid-response.png)

Left: the worst tilt in the gust drops from 1.15 to 0.50 degrees. Right: starting 3 degrees off vertical, the controller brings the rocket back within 0.1 degrees in 0.7 seconds, while the locked engine keeps drifting.

These results come from a 2-D model with placeholder fins, target masses and an assumed gimbal speed of 30 degrees per second. They show how the controller behaves, not how the real rocket will fly.

## Leading the team

- Set up the engineering teams in fall 2026 and built a system to track their progress.
- Prepared and presented the December 8 checkpoint meeting.
- Recruited about 8 members.

The team's design files and code are not public.
