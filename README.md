# Fuel Transporter Robot: Firmware

Firmware for a remote-controlled **fuel transporter robot**, built for *The Harvest* competition in ME 4683 (Mechatronics Applications) at the University of New Brunswick, Fall 2024. The robot **placed 2nd out of 8 teams**.

The designed transporter's job was to pick up an empty fuel container with a claw on a servo arm, fill it with fuel cells drawn in by a vacuum intake, and deliver it back to base. This repository contains the robot's firmware: it reads a FlySky RC transmitter and turns the right joystick into speed and direction for the two drive motors, while the switches and knobs run the servo arm, the claw, the vacuum intake and its gate.

<p align="center">
  <img src="media/fuel-transporter-demo.gif" width="300" alt="The robot vacuums a fuel cell into its container, then the claw and servo arm set the container on the platform">
</p>
<p align="center"><sub>Lab test run, December 2024: the vacuum picks up a fuel cell (shown at real speed), drops it into the container, and the claw and arm set the container on the platform. The rest is sped up. <a href="media/fuel-transporter-demo.mp4">Higher-quality MP4</a></sub></p>

## How it works

```
FlySky transmitter ──RF ──▶ receiver ──iBUS (UART2)──▶ dsPIC33CK ──PWM + direction──▶ H-bridges ──▶ left / right motors
                                                                 ├──servo pulses (HR PWM)──▶ arm, claw and gate servos
                                                                 └──RC8 ──▶ MOSFET ──▶ vacuum impeller
```

1. **Receive.** The receiver streams iBUS frames over UART2. Every CCP1 timer period the firmware decodes the latest channel values (1000–2000 µs, centred at 1500).
2. **Convert.** [`MotorMath.c`](FuelTransporter.X/MotorMath.c) scales the right stick's X/Y channels to [-1, 1] and converts them to polar form: a **magnitude** (0–1) and an **angle** (0–2π).
3. **Mix.** [`MotorControl.c`](FuelTransporter.X/MotorControl.c) maps the angle and magnitude to the two motors:
   - The joystick circle is split into four quadrants. In each one, the **outer** motor runs at full joystick deflection in a fixed direction, while the **inner** motor is scaled by `|cos(2φ)|`, where φ is the angle into the quadrant.
   - The inner motor drops to its minimum speed at the quadrant's midpoint and reverses past it, so the robot blends from driving straight, through arcing turns, to spinning in place.
   - A moving motor's duty cycle runs from 50 % to 100 %, and a small dead zone around the centre stops both motors.
4. **Drive.** CCP2 and CCP3 generate the right and left motor PWM. GPIO pins RC2/RC3 (right) and RC12/RC13 (left) set each H-bridge's direction.
5. **Mechanisms.** In the same CCP1 period, [`Main.c`](FuelTransporter.X/Main.c) maps the transmitter's switches and knobs to the mechanisms. The servos use the high-resolution PWM modules at 50 Hz with 0.5–2.5 ms pulses.

| Stick direction | Right motor | Left motor | Robot motion |
|---|---|---|---|
| Up (90°) | Forward | Forward | Drives forward |
| Down (270°) | Backward | Backward | Reverses |
| Right (0°) | Backward | Forward | Spins clockwise |
| Left (180°) | Forward | Backward | Spins counter-clockwise |
| In between | Scaled | Full | Arcing turn |

| Control | Channel | Mechanism | Behavior |
|---|---|---|---|
| Knob B | 10 | Servo arm (two servos) | Arm angle follows the knob |
| Switch D | 8 | Claw (left and right servos) | Low (1000): closed · High (2000): open |
| Switch C | 9 | Vacuum gate servo | Position 1: closed · Position 2: opens automatically when the proximity sensor sees a fuel cell · Position 3: open |
| Switch A | 5 | Vacuum impeller | High (2000): on · Low (1000): off |


## Hardware


| Part | Role |
|---|---|
| Microchip **dsPIC33CK64MC105** | Main controller |
| FlySky transmitter + iBUS receiver | Operator input |
| Two H-bridge motor drivers | Left and right drive motors |
| Five hobby servos | Servo arm (2), claw (2) and vacuum gate (1) |
| DC motor + MOSFET switch | Vacuum impeller |
| Digital proximity sensor | Detects a fuel cell at the vacuum gate |





| Pin | Function |
|---|---|
| RC6 (CCP3) | Left motor PWM |
| RC12 / RC13 | Left motor direction |
| RC7 (CCP2) | Right motor PWM |
| RC2 / RC3 | Right motor direction |
| RB15 / RB14 (PWM1L/H) | Servo arm servos |
| RB13 / RB12 (PWM2L/H) | Left / right claw servos |
| RB11 (PWM3L) | Vacuum gate servo |
| RC8 | Vacuum impeller MOSFET |
| RB2 | Proximity sensor input |
| UART2 RX | iBUS from receiver |
| UART1 | `printf` debug output (switch and knob values) |



## Repository layout

```
FuelTransporter.X/             MPLAB X project
├── Main.c                     Start-up, main loop and mechanism control
├── MotorMath.c/.h             Joystick to polar (magnitude, angle)
├── MotorControl.c/.h          Differential-drive mixing and motor output
├── IBUS.c/.h, Flysky.h        iBUS decoding and transmitter channel map
├── UART1.c/.h, UART2.c/.h     Serial ports
├── CCP1-3.c/.h, Timer1.c/.h   Timers and drive-motor PWM
├── HR_PWM.c/.h                High-resolution PWM for the servos
├── ADC1.c/.h                  ADC driver
├── ConfigDevice.c/.h          Oscillator, I/O and configuration bits
├── Makefile
└── nbproject/                 MPLAB X project configuration
media/                         Demo GIF and MP4
```

## Building

1. Install **MPLAB X IDE** and the **XC-DSC** compiler (the project was built with XC-DSC v3.10).
2. In MPLAB X, choose **File → Open Project** and select `FuelTransporter.X`.
3. Build, then program the board with a Microchip debugger (the project is configured for an nEDBG debugger).

## Credits

- **Sudhish Poojary**: firmware (`MotorMath`, `MotorControl`, `Main`, mechanism control) and peripheral pin configuration
- **Derek Clement**:   designed and built the vacuum-based intake system, the chassis, and necessary parts for the transporter.
- The peripheral drivers (UART, timers, CCP/PWM, high-resolution PWM, ADC, iBUS and device configuration) come from the ME 4683 course library. Their original authors are credited in each file's header.
