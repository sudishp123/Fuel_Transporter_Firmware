# Fuel Transporter Robot: Drive Firmware

Firmware for the drive system of a remote-controlled **fuel transporter robot**, built for *The Harvest* competition in ME 4683 (Mechatronics Applications) at the University of New Brunswick, Fall 2024. The robot **placed 2nd out of 8 teams**.

The designed transporter's job was to pick up an empty fuel container with a claw on a servo arm, fill it with fuel cells drawn in by a vacuum intake, and deliver it back to base. This repository contains the firmware that drives the robot: it reads a FlySky RC transmitter and turns the right joystick into speed and direction for the two drive motors, along with the knobs to activate the servo arm, and the vacuum intake

## How it works

```
FlySky transmitter ──RF ──▶ receiver ──iBUS (UART2)──▶ dsPIC33CK ──PWM + direction──▶ H-bridges ──▶ left / right motors
```

1. **Receive.** The receiver streams iBUS frames over UART2. Every CCP1 timer period the firmware decodes the latest channel values (1000–2000 µs, centred at 1500).
2. **Convert.** [`MotorMath.c`](FuelTransporter.X/MotorMath.c) scales the right stick's X/Y channels to [-1, 1] and converts them to polar form: a **magnitude** (0–1) and an **angle** (0–2π).
3. **Mix.** [`MotorControl.c`](FuelTransporter.X/MotorControl.c) maps the angle and magnitude to the two motors:
   - The joystick circle is split into four quadrants. In each one, the **outer** motor runs at full joystick deflection in a fixed direction, while the **inner** motor is scaled by `|cos(2φ)|`, where φ is the angle into the quadrant.
   - The inner motor drops to its minimum speed at the quadrant's midpoint and reverses past it, so the robot blends from driving straight, through arcing turns, to spinning in place.
   - A moving motor's duty cycle runs from 50 % to 100 %, and a small dead zone around the centre stops both motors.
4. **Drive.** CCP2 and CCP3 generate the right and left motor PWM. GPIO pins RC2/RC3 (right) and RC12/RC13 (left) set each H-bridge's direction.

| Stick direction | Right motor | Left motor | Robot motion |
|---|---|---|---|
| Up (90°) | Forward | Forward | Drives forward |
| Down (270°) | Backward | Backward | Reverses |
| Right (0°) | Backward | Forward | Spins clockwise |
| Left (180°) | Forward | Backward | Spins counter-clockwise |
| In between | Scaled | Full | Arcing turn |


## Hardware


| Part | Role |
|---|---|
| Microchip **dsPIC33CK64MC105** | Main controller |
| FlySky transmitter + iBUS receiver | Operator input |
| Two H-bridge motor drivers | Left and right drive motors |





| Pin | Function |
|---|---|
| RC6 (CCP3) | Left motor PWM |
| RC12 / RC13 | Left motor direction |
| RC7 (CCP2) | Right motor PWM |
| RC2 / RC3 | Right motor direction |
| UART2 RX | iBUS from receiver |
| UART1 | `printf` debug output (stick magnitude and angle) |



## Repository layout

```
FuelTransporter.X/             MPLAB X project
├── Main.c                     Start-up and main loop
├── MotorMath.c/.h             Joystick to polar (magnitude, angle)
├── MotorControl.c/.h          Differential-drive mixing and motor output
├── IBUS.c/.h, Flysky.h        iBUS decoding and transmitter channel map
├── UART1.c/.h, UART2.c/.h     Serial ports
├── CCP1-3.c/.h, Timer1.c/.h   Timers and PWM
├── ADC1.c/.h                  ADC driver
├── ConfigDevice.c/.h          Oscillator, I/O and configuration bits
├── Makefile
└── nbproject/                 MPLAB X project configuration
```

## Building

1. Install **MPLAB X IDE** and the **XC-DSC** compiler (the project was built with XC-DSC v3.10).
2. In MPLAB X, choose **File → Open Project** and select `FuelTransporter.X`.
3. Build, then program the board with a Microchip debugger (the project is configured for an nEDBG debugger).

## Credits

- **Sudhish Poojary**: drive firmware (`MotorMath`, `MotorControl`, `Main`) and peripheral pin configuration
- **Derek Clement**:   designed and built the vacuum-based intake system, the chassis, and necessary parts for the transporter.
- The peripheral drivers (UART, timers, CCP/PWM, ADC, iBUS and device configuration) come from the ME 4683 course library. Their original authors are credited in each file's header.
