# Exoskeleton Sensor & Actuator Control System

A Wokwi-based simulation of a **single lower-limb exoskeleton joint
control system** using a joint-position sensor, Arduino Uno, L293D motor
driver, and DC motor actuator.

## Project Overview

The system follows the required control chain:

**Joint Position Sensor → Microcontroller → Motor Driver → DC Motor**

The potentiometer represents the joint-position sensor. The Arduino Uno
reads the analog sensor signal, converts it into a joint angle, applies
predefined control logic, and generates PWM and direction signals for
the L293D motor driver.

The external power supply is used for the **motor-driver/motor power
path only**.

## Objectives

-   Interface a joint-position sensor with a microcontroller.
-   Convert the sensor reading into joint-angle information.
-   Implement basic angle-based control logic.
-   Generate a motor command using PWM and direction signals.
-   Drive a DC motor through an L293D H-bridge.
-   Demonstrate safe stopping outside the defined joint-angle limits.
-   Verify operation using the Wokwi Serial Monitor.

## System Block Diagram

![System Block Diagram](block%20diagram.png)

### Signal Flow

``` text
Joint Position Sensor
        │
        │ Analog Signal (0–5 V)
        ▼
Microcontroller
(Arduino Uno)
        │
        │ PWM + Direction
        ▼
Motor Driver
(L293D)
        │
        │ Motor Drive Output
        ▼
DC Motor
(Actuator)

External Power Supply
        │
        └──────────► L293D Motor Driver
```

## Components

  ------------------------------------------------------------------------
  Reference        Component                     Quantity Function
  ---------------- ---------------- --------------------- ----------------
  RPOT1            250 kΩ                               1 Joint-position
                   Potentiometer                          sensor

  U1               Arduino Uno R3                       1 Sensor
                                                          processing and
                                                          control

  U2               L293D H-bridge                       1 Motor drive and
                   motor driver                           direction
                                                          control

  M1               DC Motor                             1 Exoskeleton
                                                          actuator

  BAT1             9 V Battery /                        1 Motor-driver
                   External Supply                        power source
  ------------------------------------------------------------------------

## Control Logic

The measured joint angle is divided into five operating regions:

  --------------------------------------------------------------------------
  State        Joint Angle    ENA / PWM          IN1          IN2 Motor
                                                                  Action
  ----------- ------------ ------------ ------------ ------------ ----------
  Out of          θ \< 10°            0          LOW          LOW Motor
  Bounds ---                                                      halted
  Low                                                             

  Assist        10° ≤ θ \<          200         HIGH          LOW Forward
  Extension            60°                                        rotation

  Neutral        60° ≤ θ ≤            0          LOW          LOW Motor
  Zone                120°                                        standby

  Assist       120° \< θ ≤          200          LOW         HIGH Reverse
  Flexion             160°                                        rotation

  Out of         θ \> 160°            0          LOW          LOW Motor
  Bounds ---                                                      halted
  High                                                            
  --------------------------------------------------------------------------

### Angle Conversion

The potentiometer is connected to an Arduino analog input.

For a 0--5 V sensor range and a 10-bit Arduino ADC:

``` text
ADC range = 0–1023
```

For a selected 0--160° angle range:

``` text
θ = ADC × 160 / 1023
```

The exact mapping should match the angle range implemented in the final
Wokwi sketch.

## Interface

### Potentiometer

``` text
Potentiometer VCC   → Arduino 5V
Potentiometer GND   → Arduino GND
Potentiometer Wiper → Arduino A0
```

### Arduino to L293D

``` text
Arduino PWM output       → L293D ENA
Arduino direction output → L293D IN1
Arduino direction output → L293D IN2
```

### L293D to DC Motor

``` text
L293D OUT1 → DC Motor terminal 1
L293D OUT2 → DC Motor terminal 2
```

### Power

``` text
External Motor Supply + → L293D motor supply
External Motor Supply − → L293D GND/common reference
```

The external supply is dedicated to the motor-driver side rather than
powering the Arduino sensor/control electronics.

## Simulation

The project is implemented in **Wokwi**.

The potentiometer can be adjusted to simulate different joint positions.
The Arduino calculates the corresponding angle and reports the
controller state through the Serial Monitor.

### Demonstrated Conditions

#### Assist Extension

Example:

``` text
Angle: 32 deg
Status: ASSIST_EXTENSION
Driving Forward
```

The controller commands forward motor rotation.

#### Neutral Zone

Example:

``` text
Angle: 86 deg
Status: NEUTRAL_ZONE
Motor Standby
```

The motor is stopped and the user is allowed to remain in the neutral
region.

#### Assist Flexion

Example:

``` text
Angle: 140 deg
Status: ASSIST_FLEXION
Driving Reverse
```

The controller commands reverse motor rotation.

#### Low-Angle Safety Limit

Example:

``` text
Angle: 0 deg
Status: OUT_OF_BOUNDS
Motor Halted
```

The motor is stopped when the joint angle is below the safe lower
boundary.

## Safety Considerations

The simulation incorporates angle-based safety boundaries:

-   Stop the motor when `θ < 10°`.
-   Stop the motor when `θ > 160°`.
-   Use PWM to limit motor drive.
-   Keep the motor power path separate from the Arduino logic supply.
-   In a physical implementation, provide appropriate current
    protection.
-   Consider voltage drops during motor operation.
-   Use suitable decoupling/noise suppression for motor switching.
-   Consider motor current spikes and thermal protection.

## Power System

The motor driver is supplied from an external source. The final physical
design should select the supply according to the DC motor's rated
voltage and current requirements.

Important design quantities include:

``` text
Motor Power:
P_motor = V_motor × I_motor

Approximate Operating Time:
T ≈ Battery Capacity (Ah) / Average Current (A)
```

Actual operating time depends on motor loading, driver losses, battery
characteristics, and duty cycle.

## Expected Operation

``` text
                    Read Joint Sensor
                           │
                           ▼
                    Calculate Angle
                           │
              ┌────────────┴────────────┐
              │                         │
          θ < 10°                  θ > 160°
              │                         │
              ▼                         ▼
        Motor HALT                 Motor HALT
              │                         │
              └────────────┬────────────┘
                           │
                     10° ≤ θ ≤ 160°
                           │
              ┌────────────┴────────────┐
              │                         │
          10°–60°                    60°–120°
              │                         │
              ▼                         ▼
      Forward Assistance             Standby
              │
              └──────────────┐
                             │
                         120°–160°
                             │
                             ▼
                     Reverse Assistance
```

## Project Structure

A suggested GitHub repository structure is:

``` text
exoskeleton-joint-control/
│
├── README.md
├── src/
│   └── sketch.ino
│
├── docs/
│   ├── block-diagram.png
│   └── report.pdf
│
└── screenshots/
    ├── assist-extension.png
    ├── neutral-zone.png
    ├── assist-flexion.png
    └── out-of-bounds.png
```

## How to Run

1.  Open the project in Wokwi.
2.  Load the Arduino sketch.
3.  Start the simulation.
4.  Adjust the potentiometer to change the simulated joint angle.
5.  Observe the DC motor response.
6.  Open the Serial Monitor.
7.  Verify the displayed angle, state, and motor action.
8.  Test the low and high angle safety boundaries.

## Results

The simulation demonstrates:

-   Joint-position sensing.
-   Analog-to-angle conversion.
-   Angle-based motor control.
-   Forward motor operation for extension assistance.
-   Reverse motor operation for flexion assistance.
-   Neutral-zone motor standby.
-   Safe motor shutdown outside the defined angle limits.

## Limitations

This is a **simulation-level prototype**. The potentiometer represents
the joint-position sensor and the DC motor represents the exoskeleton
actuator. Mechanical torque, human interaction, real motor current,
physical thermal behavior, and actual exoskeleton biomechanics are not
experimentally validated in this simulation.

## Conclusion

The Wokwi implementation demonstrates a basic embedded control
architecture for a lower-limb exoskeleton joint. The Arduino processes
joint-position feedback and controls a DC motor through an L293D
H-bridge. The defined angle regions provide extension assistance,
neutral standby, flexion assistance, and safety shutdown at the limits.

------------------------------------------------------------------------

### Project Type

**Embedded Systems \| Biomedical Electronics \| Exoskeleton Control \|
Motor Control \| Wokwi Simulation**
