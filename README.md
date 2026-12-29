# Joystick-Controlled Robotic Arm

Two thumbsticks control four joints on an Arduino Uno robotic arm. The first joystick rotates the base and moves the shoulder. The second moves the elbow and opens or closes the gripper.

[Arduino sketch](RoboticArm/RoboticArm.ino) · [Wiring](#wiring) · [Host tests](#host-tests)

![Control map showing the four ADC inputs, servo outputs and joint limits](docs/control-map.svg)

## How it works

The Uno reads each axis as a 10-bit value from 0 to 1023. The sketch maps that reading directly to a target angle. Releasing a spring-centered joystick sends the joint back toward the midpoint. Holding the stick steady commands a fixed position.

At startup, the base moves to 90° and the other joints to 30°. Each loop updates all four servos, checks both switches and waits 15 ms. The switches print a message on every pass while held. They do not move the arm.

## Wiring

Use an Arduino Uno, two KY-023 dual-axis joysticks, four positional servos, a suitable external servo supply, jumper wires and a USB cable.

| Joint | Joystick | Uno analog input | Servo signal | Command range |
| --- | --- | --- | --- | --- |
| Base | 1 · VRx | A0 | D3 | 0–180° |
| Shoulder | 1 · VRy | A1 | D5 | 0–60° |
| Elbow | 2 · VRx | A2 | D6 | 0–60° |
| Gripper | 2 · VRy | A3 | D9 | 0–60° |

- Connect both joystick modules to Uno 5V and GND. Connect SW1 to D7 and SW2 to D8. The sketch enables internal pull-ups, so a press reads LOW.
- Power the servos from a separate regulated supply rated for their voltage and combined stall current. Connect the supply ground to Uno GND. Keep the external positive rail separate from the USB-powered Uno 5V pin. See [Arduino's servo troubleshooting guide](https://support.arduino.cc/hc/en-us/articles/360017053760-Troubleshoot-servo-motors).

> **Pin assignments**  
> The original report lists different digital pins in its wiring notes and source code. This guide follows the source code. Check any existing wiring before applying power. The angles above are software commands. Check the physical limits of your linkage separately.

## Run on an Arduino Uno

1. With power disconnected, verify the signal wiring. Leave servo horns detached for the initial movement check.
2. Open [RoboticArm.ino](RoboticArm/RoboticArm.ino) in the Arduino IDE. Install **Servo** by Arduino through Library Manager if needed.
3. Select **Arduino Uno** and the board's port. Verify and upload the sketch.
4. Open Serial Monitor at **9600 baud**. Press each joystick switch and check for `Joystick 1 button pressed!` or `Joystick 2 button pressed!`.
5. With the sticks centered, power the servos and move one axis at a time. Check direction and travel before fitting the linkage with power disconnected.

## Host tests

The [test harness](tests/test_arm.cpp) includes the actual sketch and supplies [fake Arduino and Servo interfaces](tests/fakes/Servo.h). Run these commands from the repository root in Windows PowerShell with MinGW G++ installed.

```powershell
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -Itests/fakes tests/test_arm.cpp -o test_arm.exe
.\test_arm.exe
```

| Check | Result on Windows |
| --- | --- |
| Servo pins, startup angles, pull-ups and serial speed | Passed |
| 1,024 values on each of four axes, with the others centered | 4,096 cases passed |
| All four switch combinations, including held buttons | Passed |
| Requested 15 ms delay per loop | Passed |

These checks cover the control logic. They do not measure physical travel, servo timing or current draw. The original team report describes joystick movement and serial button checks on the assembled arm.

## Project background

A team R&D project in Electrical and Electronics Engineering at Chaitanya Bharathi Institute of Technology, Hyderabad. This repository contains the Arduino sketch transcribed from the team report, a matching connection guide and host-side tests.
