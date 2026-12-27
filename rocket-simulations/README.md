[Back to all projects](../README.md)

# Rocket trajectory and engine gimbal simulations, Stellar Aerospace

**Role:** COO and GNC (guidance, navigation and control) lead at a student rocket startup, September 2026 to present

**Goal:** find out how high the design would fly, and whether steering the engine could hold it upright in wind.

**What I did**

- Built a 1-D trajectory simulation in Python, using numerical integration with drag.
- Traced the altitude shortfall to dry mass, specific impulse (how efficiently the engine uses propellant) and drag.
- Implemented and tested a PID controller for engine gimballing within 5 degrees in a 2-D Python simulation. The rocket model and a starting set of gains were supplied, and my part was the controller.

**Result:** the trajectory simulation put the original design at about 70 to 90 km, more than 60 km below its target. That original design has since been replaced. In a 15 m/s gust, the controller cut the worst tilt from 1.15 degrees with the engine locked to 0.50 degrees, a 56% cut.

![Rocket tilt over time with the engine locked and with PID control, in a wind gust and when starting 3 degrees off vertical](gimbal-pid-response.png)

These results come from a 2-D model with placeholder fins, target masses and an assumed gimbal speed of 30 degrees per second. They show how the controller behaves, not how the real rocket will fly.

## Leading the team

- Set up the engineering teams in fall 2026 and built a system to track their progress.
- Prepared and presented the December 8 checkpoint meeting.
- Recruited about 8 members.

The team's design files and code are not public.
