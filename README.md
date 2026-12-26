# Eric Gong: engineering portfolio

Aerospace engineering student at the University of Illinois Urbana-Champaign, expected May 2029. I work on guidance and control, simulation and CAD.

[LinkedIn](https://www.linkedin.com/in/gongeric)

## Projects

### [Rocket trajectory and engine gimbal simulations](rocket-simulations/README.md)

Stellar Aerospace, a student rocket startup. I built a 1-D trajectory simulation in Python that showed the original design falling more than 60 km short of its target. That design has since been replaced. I also implemented and tested a controller that steers the engine, which cut the tilt from a 15 m/s gust by 56% in a 2-D simulation.

[![Rocket tilt over time with the engine locked and with PID control](rocket-simulations/gimbal-pid-response.png)](rocket-simulations/README.md)

### [Roll control for a 55 kg rocket](roll-control/README.md)

Liquid Rocketry at Illinois. I found that a fin only 0.5 degrees out of line would need more aileron than the design had. Larger ailerons and a fin alignment jig cut the needed angle by about 70%.

[![Aileron angle needed against fin misalignment, before and after the fix](roll-control/aileron-needed.png)](roll-control/README.md)

### [Autonomous electric car](electric-vehicle/README.md)

Science Olympiad, team lead of 3. The car drives itself to a target distance and time given on event day, and usually stopped within about 10 cm. We placed 5th at the Illinois State Championship.

| LEGO EV3, early prototype | Belt drive, November 2025 | Arduino car, March 2026 |
|---|---|---|
| ![Small four-wheeled car built around a LEGO EV3 brick](electric-vehicle/lego-ev3-first-prototype.jpg) | ![Plywood car with a brushed motor and timing belts](electric-vehicle/belt-drive-nov-2025.jpg) | ![Brushless motor geared to an axle, next to a red Arduino-compatible board](electric-vehicle/brushless-gear-drive-mar-2026.jpg) |

### [Model rocket](model-rocket/README.md)

AE 100 class project. I designed a 20 in rocket in Siemens NX that carries an egg and an altimeter. It flew to about 362 ft, within about 3% of the 350 ft I predicted in OpenRocket.

[![Photos of the rocket finished in the lab, on launch day and after landing](model-rocket/finished-launch-landing.jpg)](model-rocket/README.md)

### [LaunchPad door organizer](launchpad/README.md)

ME 170 class project, team of 3. A dorm door organizer that goes up without tools. I made the engineering drawings for five of its parts.

[![CAD views of the organizer on a door, exploded, and cut through the pins](launchpad/cad-views.jpg)](launchpad/README.md)

### [Drone and one-axis tilt rig (in progress)](drone/README.md)

Personal project, at the planning stage. The first step is a beam with a motor and propeller at each end that an Arduino will hold level, to learn how a drone's flight controller works. The rig is not built yet.

## Tools

- **CAD:** SolidWorks, Siemens NX, Fusion 360, Onshape
- **Code:** Python, C++, Java, Arduino
- **Analysis:** OpenRocket, trajectory simulation, PID control, regression, trade studies

## Certifications

- SOLIDWORKS CSWP (professional) and CSWA (associate)
- Microsoft Office Specialist: Excel
- Python Essentials 1
- MathWorks MATLAB, Simulink and Control Design Onramps (short introductory courses)
