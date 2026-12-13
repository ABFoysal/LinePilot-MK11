# LinePilot-MK11 · Six-sensor line follower

A differential-drive robot estimates the position of a black stripe and steers by changing the speed of each wheel.

## Hardware and software

Arduino Uno, six analog reflectance sensors, L298N bridge, two DC motors and PlatformIO.

## Working principle

The controller normalizes each sensor using its EEPROM calibration and calculates a weighted position. At 100 Hz, a PID controller turns that error into a bounded steering command.

## System design

Mount the sensors 10 mm apart. The bridge enables have pull-downs so the motors stay off during reset. See [power, calibration and recovery](Hardware/commissioning.md).

## Results

In the synthetic 500-step run the line shifts at 2.5 s. The final error is 0.00113 sensor spacings. The graph also shows the two wheel commands.

![Synthetic tracking error and wheel commands after a lateral step](Results/response.png)

## Project files

[Controller](Firmware/src/control.h) · [Wiring](Hardware/schematic.svg) · [BOM](Hardware/bom.csv) · [Samples](Results/response.csv) · [Build log](Results/build.log)

## How to run

Host tests use Python 3.12 and GCC or Zig 0.14.1. Install PlatformIO for the firmware build.

```powershell
python -m pip install -r requirements.txt
pio run -d Firmware
python Tests/verify.py
```

With wheels raised, use a 115200 baud terminal. Send `c` and sweep both surfaces for five seconds. Confirm READY after reset. Use `g` to start and `s` to stop.

## Validation status and limitations

Reconstructed from an earlier robot. Host checks cover loss of the line at 699 and 700 ms and clock rollover. Wheel slip, motor current and physical tracking remain unmeasured.

[Automated checks](.github/workflows/checks.yml) · [Tests](Tests/)
