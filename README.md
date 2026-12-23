# LinePilot-MK11 · Line-following robot

A reconstructed controller for a university contest robot uses six reflectance sensors to estimate stripe position and steer two motors independently.

## Original contest robot

<p align="center">
  <img src="Images/original-robot.jpg" width="320" alt="Top view of the two-wheel robot with a Nano controller, motor driver and battery pack">
</p>

The original robot used a Nano board. The wiring diagram and firmware below target an Arduino Uno, so the pin assignments describe the reconstruction only.

## Reconstructed controller

**Arduino Uno · L298N · PlatformIO**

![Reconstructed wiring. A buck converter supplies logic separately from the motor rail.](Hardware/schematic.svg)

*Reconstructed wiring. A buck converter supplies logic separately from the motor rail.*

## Simulation results

The synthetic plant shifts the stripe at 2.5 s. Across 500 updates the controller recovers to a final error of 0.00113 sensor pitches. The two wheel commands show how steering corrects the error.

![Simulated lateral error and signed motor commands. No encoder measurements.](Results/response.png)

*Simulated lateral error and signed motor commands. No encoder measurements.*

## Key specifications

| Parameter | Design basis |
|---|---|
| Sensor geometry | Six channels at 10 mm pitch, A0–A5 |
| Calibration | Five seconds, at least 120 ADC counts per channel |
| Controller | 100 Hz nominal, steering limited to ±170 PWM units |
| Recovery | 700 ms limit after the last valid reading |

## Working principle

Each channel is normalized against its stored light and dark readings. A weighted centroid gives position. Proportional action steers toward the stripe, integral action compensates persistent bias and filtered derivative action damps rapid changes. The bridge enables have pull-downs to inhibit motion at reset.

## Engineering files

[Controller](Firmware/src/control.h) · [Wiring](Hardware/schematic.svg) · [BOM](Hardware/bom.csv) · [Samples](Results/response.csv) · [Build log](Results/build.log)

[Build configuration](Firmware/platformio.ini) · [Host tests](Tests/) · [power, calibration and recovery](Hardware/commissioning.md)

[Reproduction instructions](Docs/reproduce.md) · [Automated checks](.github/workflows/checks.yml)

## Verification and limitations

The original robot was built for a contest. Its original engineering files are unavailable. The reconstructed AVR build and host tests cover loss of line and timer rollover. Motor current, grip and real tracking error remain unmeasured on this revision.
