[Back to all projects](../README.md)

# Roll control for a 55 kg rocket, Liquid Rocketry at Illinois

**Role:** control systems member, September 2026 to present

**Goal:** stop a Mach 0.85 rocket from rolling, using two ailerons (small flaps on the fins).

**Result:** a fin only 0.5 degrees crooked needed more aileron than the design had. The fix cuts the needed angle by about 70%, and the team adopted the larger ailerons.

**What I did**

- Used OpenRocket and my own script to calculate how fast the rocket rolls for each degree of aileron, about 60 degrees per second.
- Found that a 0.5 degree fin misalignment needs about 12 degrees of aileron to cancel. The design only had 10 degrees of travel.
- Calculated a fix: larger ailerons plus a jig that aligns the fins within 0.25 degrees.
- Drafted first-pass actuator requirements of at least 5 N·m of torque and 200 degrees per second.

![Aileron angle needed against fin misalignment. The original ailerons pass the 10 degree limit at a 0.5 degree error. The larger ailerons with the jig need about 3.6 degrees.](aileron-needed.png)

The original ailerons (orange) pass their 10 degree limit before the fin error reaches 0.5 degrees. The fix (blue dot) needs about 3.6. The lines assume the angle grows in proportion to the misalignment. These are calculations, not flight data.

## How the numbers fit together

A crooked fin makes a steady rolling torque, and the ailerons have to make an equal torque the other way. If both grow in proportion to their angle, the aileron needed is a constant times the fin error:

```math
\begin{aligned}
\delta_a &= k\,\varepsilon \\
k &= \frac{12^\circ}{0.5^\circ} = 24
\end{aligned}
```

Here δ is the aileron angle, ε is the fin misalignment, and k is how many degrees of aileron one degree of fin error costs.

**How crooked a fin can be.** Setting the aileron to its 10 degree limit gives the largest error the original design could cancel:

```math
\varepsilon_{max} = \frac{10^\circ}{24} \approx 0.42^\circ
```

At that point nothing is left for wind, so the real limit is smaller.

**What each fix does.** The jig alone halves the worst fin error, from 0.5 to 0.25 degrees. The larger ailerons do the rest:

| Design | Aileron needed | Within 10 degrees of travel? |
|---|---|---|
| Original | 12° | No |
| Jig only | 6° | Yes |
| Jig and larger ailerons | about 3.6° | Yes, with about 6° left for wind |

**Why it couldn't be fixed in software.** The original ailerons hit their limit before they could cancel the roll, so no controller could have held it.

## What this doesn't cover yet

The analysis is a first pass. It treats the ailerons as linear and hasn't been checked against a wind tunnel or a flight.
