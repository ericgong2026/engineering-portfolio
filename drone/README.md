[Back to all projects](../README.md)

# Drone and one-axis tilt rig (in progress)

**Role:** personal project, December 2026 to present

**Goal:** learn how a drone's flight controller works by getting one axis working on a test rig, then move on to flying a small quadcopter.

**Status:** planning stage. The rig has not been built, and the code has not been run on hardware. The rig code has been run against a [simulated rig](#simulation), so the only results so far are simulated.

**The plan**

1. Work through short [Arduino Mega lessons](#lessons) on sensors, motor control and feedback loops, using a starter kit.
2. Build the tilt rig: a 30 cm beam on a pivot with a motor and propeller at each end. The Arduino reads a motion sensor and changes the two motor speeds to hold the beam level.
3. Learn to fly and tune a ready-made 65 mm quadcopter.

**Where the code stands:** a first version of the [rig code](tilt_rig/tilt_rig.ino) compiles for the Arduino Mega. The rig code, the simulation and the lesson sketches were written with Claude, an AI assistant. The rig code estimates the beam angle from a gyroscope and an accelerometer, then uses a PID controller to set the motor speeds, 250 times per second.

**Safety in the code:** it stops both motors if the kill button is pressed, the beam tips past 45 degrees, or the motion sensor stops answering three times in a row. The starting gains come from simulation and still need tuning on the real rig.

**Target for the rig:** hold level within about 3 degrees and recover from a light tap in under 1 second.

## Simulation

[sim.cpp](simulation/sim.cpp) runs the actual Arduino sketch on a computer. Claude wrote this simulation and picked the gains with it. It is simulation only, and nothing here has been tested on hardware. It stands in for the hardware: a beam on a pivot, two motors that take time to change speed, and a noisy motion sensor. The beam weight, motor thrust and motor delay are estimates, to be replaced with measurements once the rig exists.

![Two simulated runs. With P only, the beam swings wider and tips over in about 1 second. With PID, it settles within 3 degrees and recovers from a tap.](simulation/tilt_rig_sim.png)

What it showed:

- **P control alone tips the beam over.** The motors take about 0.06 s (estimated) to respond, so the correction arrives late and each swing gets bigger. The D term, which pushes against rotation, is what makes it stable.
- **Starting gains:** Kp 2 and Kd 0.6, with Ki 1 added last to remove the lean caused by one motor being weaker.
- **Margin for wrong estimates:** those gains met the target on all 40 simulated rigs with randomly varied weight, thrust, motor delay, friction and balance.
- **A flaw found and fixed:** the first version read the motion sensor once per control step, 250 times per second. Shaking at almost exactly that rate looks like a slow tilt, because each reading catches the shake at nearly the same point (this is called aliasing). With 1 g of simulated shaking at 250.5 Hz, the beam wandered up to 8 degrees off level. Averaging two readings per step brought that back to about 1 degree. Shaking near 500 Hz still causes the problem, so the vibration test below has to check for it.

To rerun it: `cd simulation && python3 plot.py` (needs g++ and matplotlib).

**Replacing the guesses:** of the estimates, motor delay hurts recovery the most. In simulation, recovery from a tap goes from about 0.17 s with a 0.06 s delay to about 1.5 s with a 0.18 s delay, which misses the 1 second goal. Lowering Kp from 2 to 1 fixes that in simulation: at 0.18 s, 40 of 40 randomly varied rigs met the goal, against 8 of 40 with Kp 2. [motor_delay.py](simulation/motor_delay.py) is meant to measure the real delay from a phone recording, by tracking how the pitch of the propeller's whine rises after a speed change. Claude wrote it. It finds the right delay within about 0.005 s on made-up sound (`python3 motor_delay.py --test`), and it has not been tried on a real motor.

## Vibration test (next)

Motor shaking makes the motion sensor's readings noisy, so the plan is to measure it before tuning the controller. [vibration_logger.ino](vibration/vibration_logger/vibration_logger.ino) records the sensor 1,000 times per second with the motors running, and [spectrum.m](vibration/spectrum.m) shows which frequencies the shaking is at. It prints a warning if there is strong shaking near 500 Hz, the case the rig code can't handle. Claude wrote both. The logger compiles for the Mega and the plot script finds a known test frequency, but neither has been used with real sensor data.

## Lessons

| Sketch | What it covers |
|---|---|
| [L0_blink](lessons/L0_blink/L0_blink.ino) | Uploading code, serial output |
| [L1_led](lessons/L1_led/L1_led.ino) | Driving an LED from a pin |
| [L2_button](lessons/L2_button/L2_button.ino) | Reading a button and ignoring contact bounce |
| [L3_pot](lessons/L3_pot/L3_pot.ino) | Reading an analog voltage |
| [L4_pwm](lessons/L4_pwm/L4_pwm.ino) | Dimming an LED with pulse-width modulation (PWM) |
| [L5_timing](lessons/L5_timing/L5_timing.ino) | A fixed-rate 250 Hz loop without `delay()` |
| [L6_sensors](lessons/L6_sensors/L6_sensors.ino) | Light and temperature sensors, low-pass filtering |
| [L6b_tilt](lessons/L6b_tilt/L6b_tilt.ino) | Tilt switch and buzzer |
| [L7_motor](lessons/L7_motor/L7_motor.ino) | Motor speed control with a kill button |
| [L8_light_loop](lessons/L8_light_loop/L8_light_loop.ino) | Closed-loop (PI) control of light level |
| [L9_lcd](lessons/L9_lcd/L9_lcd.ino) | Showing sensor readings on an LCD |
