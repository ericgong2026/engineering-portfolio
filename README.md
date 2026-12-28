# Eric Gong: engineering portfolio

I'm an aerospace engineering student at the University of Illinois Urbana-Champaign (expected May 2029) looking for a summer 2027 internship in guidance and control, flight test or systems integration. I'm a US citizen.

Short on time? The first two projects are my guidance and control work.

[LinkedIn](https://www.linkedin.com/in/gongeric)

## Projects

### [Roll control for a 55 kg rocket](roll-control/README.md)

**Found that a fin only 0.5 degrees crooked would need more aileron than the rocket had.** Ailerons are the small moving flaps that stop the rocket from spinning. I calculated a fix, larger ailerons plus a fin alignment jig, that cuts the needed angle by about 70%. The team adopted the larger ailerons. Liquid Rocketry at Illinois.

[![Aileron angle needed against fin misalignment, before and after the fix](roll-control/aileron-needed.png)](roll-control/README.md)

*The original ailerons (orange) pass their 10 degree limit before the fin error reaches 0.5 degrees. The fix (blue dot) needs about 3.6. Calculated, not flight tested.*

### [Engine gimbal control and trajectory simulation](rocket-simulations/README.md)

**Cut a rocket's worst tilt in a 15 m/s gust by 56% in a 2-D simulation.** I implemented and tested the PID controller that steers the engine. The rocket model and a starting set of gains were supplied. I also wrote a 1-D trajectory simulation in Python that showed the original design falling more than 60 km short of its target, and that design has since been replaced. Stellar Aerospace, a student rocket startup.

[![Rocket tilt over time with the engine locked and with PID control](rocket-simulations/gimbal-pid-response.png)](rocket-simulations/README.md)

*Left: the worst tilt in the gust drops from 1.15 to 0.50 degrees. Right: starting 3 degrees off vertical, the controller brings the rocket back within 0.1 degrees in 0.7 seconds.*

### [Autonomous electric car](electric-vehicle/README.md)

**Placed 5th at the Illinois State Championship.** The car drives itself through a turn to a target distance and time given on event day, and usually stopped within about 10 cm. I led a team of 3, built the drive system and coded the regression that sets the motor commands. Science Olympiad.

| LEGO EV3, early prototype | Belt drive, November 2025 | Arduino car, March 2026 |
|---|---|---|
| ![Small four-wheeled car built around a LEGO EV3 brick](electric-vehicle/lego-ev3-first-prototype.jpg) | ![Plywood car with a brushed motor and timing belts](electric-vehicle/belt-drive-nov-2025.jpg) | ![Brushless motor geared to an axle, next to a red Arduino-compatible board](electric-vehicle/brushless-gear-drive-mar-2026.jpg) |

### [Model rocket](model-rocket/README.md)

**Flew to about 362 ft, within about 3% of the 350 ft I predicted in OpenRocket.** I designed the 20 in rocket in Siemens NX to carry an egg and an altimeter. AE 100 class project.

[![Photos of the rocket finished in the lab, on launch day and after landing](model-rocket/finished-launch-landing.jpg)](model-rocket/README.md)

### [LaunchPad door organizer](launchpad/README.md)

**Made the engineering drawings for five parts of a dorm door organizer that goes up without tools.** ME 170 class project, team of 3.

[![CAD views of the organizer on a door, exploded, and cut through the pins](launchpad/cad-views.jpg)](launchpad/README.md)

### [Drone and one-axis tilt rig (in progress)](drone/README.md)

Personal project, at the planning stage. The first step is a beam with a motor and propeller at each end that an Arduino will hold level, to learn how a drone's flight controller works. The rig is not built yet. The code and simulation on the page were written with Claude, an AI assistant.

## Tools

- **CAD:** SolidWorks, Siemens NX, Fusion 360, Onshape
- **Code:** Python, C++, Java, Arduino
- **Analysis:** OpenRocket, trajectory simulation, PID control, regression, trade studies

## Certifications

- SOLIDWORKS CSWP (professional) and CSWA (associate)
- Microsoft Office Specialist: Excel
- Python Essentials 1
- MathWorks MATLAB, Simulink and Control Design Onramps (short introductory courses)
