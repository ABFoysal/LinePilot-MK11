# LinePilot-MK11

**Six-sensor line-following robot**

Arduino Uno, L298N, PID control and EEPROM calibration.

![Six-sensor line-following robot — project output](response.png)

Synthetic control response; firmware compiled, reconstructed hardware not bench-tested.

## Project files

[Firmware](src/) · [Wiring](schematic.svg) · [BOM](bom.csv) · [Response data](response.csv) · [Build log](build.log)

<details>
<summary>Technical notes, build instructions and validation</summary>

Abul Bashar Foysal · ATmega328P differential-drive line follower

Reconstruction from a previous build. This revision has no bench data.

![Module wiring](schematic.svg)

## Assembly
Use the [parts list](bom.csv) and add a two-wheel chassis, caster, battery holder and wiring. Match the motors to the supply after bridge drop and check stall current before assembly. Design target below 0.8 A per channel at stall. Use a heatsinked module with flyback diodes. Remove ENA, ENB and regulator enable jumpers. Fit the 10 kΩ pull-downs at the enables, C1 at VS and C2/C3 at the motors. Return motor current directly to supply ground. Feed the buck through the Uno USB connector and substitute PC USB during commissioning. Check 5 V at the logic rail under load. Budget 50 mA for Uno, 6 × 20 mA for sensors and 50 mA for bridge logic, subject to component checks.

Mount sensors left to right on 10 mm centers about 30 mm forward of the axle. Start with a 15 mm black stripe. Use analog outputs that increase on black.

## Build and commission
Run `pio run` here, then `pio run -t upload` with wheels raised. Open a 115200 baud serial terminal. Send c and sweep all sensors over both surfaces for five seconds. Each span must reach 120 ADC counts. Check READY after reset to verify EEPROM persistence. Invalid data or checksum inhibits starting. Send g on the stripe and s to stop. Confirm forward polarity, faster left wheel for rightward tape and vice versa. Remove tape and check that the pivot stops after 700 ms and requires g to restart. Test at low speed on the floor before tuning.

## Control and evidence
At nominal 100 Hz, subtract each minimum and divide by span. Ignore weights below 0.15 and reject total outside 0.5–4.5. Divide the first moment by total weight. Positive error lies to the right. Gains in PWM units per pitch are 68 proportional, 9 per second integral and 1.15 seconds derivative. Filter derivative with a 30 ms time constant. Limit the integrator to ±32 and steering to ±170. A wide intersection can trigger recovery. No encoder feedback is assumed.

Run `zig c++ -nostdlib++ tests/check.cpp -o check.exe` then `./check.exe > response.csv` in PowerShell 7. The synthetic plant filters 0.028 times the wheel command difference with a 0.1 update fraction every 10 ms. The test applies a lateral step at 2.5 s. It checks sign and convergence under this assumed model only. Regenerate wiring with `python tests/schematic.py`.

![Synthetic step response](response.png)

## Validation evidence

[Local build log](build.log). This revision has not been tested on physical hardware.

### Recovery boundary

After losing a previously tracked stripe, reacquisition must occur before 700 ms from the last valid sample. A valid sample at or beyond that deadline leaves drive disabled until a new start command. Host checks exercise 699 ms, 700 ms and 32-bit clock rollover. The timeout is evaluated during a control update. It cannot stop a processor that has stalled completely.

## Source checks

Install Python 3.12 or later and a host GCC toolchain or Zig 0.14.1. Run `python verify.py` in this directory. The [GitHub workflow](.github/workflows/checks.yml) runs the same host checks. Hardware verification is separate.

</details>
