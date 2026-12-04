# Automatic Temperature Measurement System for Gas Cylinders

An educational Arduino UNO prototype based on the supplied college project documentation.

## Implemented design

- Arduino UNO (ATmega328P)
- LM35 analog temperature sensor connected to A0
- 128x64 SSD1306 I2C OLED display
- Piezo buzzer for audible warning
- Green, yellow and red LEDs for local status indication
- 10-sample averaging routine
- Three software states:
  - NORMAL: temperature < 30.0 °C
  - WARNING: 30.0 °C <= temperature < 50.0 °C
  - CRITICAL: temperature >= 50.0 °C

## Important scope and safety note

This is a classroom/bench prototype for learning sensor interfacing, ADC conversion,
embedded C/C++, display control and threshold-based alerts. It is **not** a certified
LPG-cylinder safety device, gas-leak detector, fire alarm, or substitute for approved
gas-safety equipment. Do not attach this DIY circuit to an operating LPG cylinder or
place electronics near a cylinder valve or possible gas-release area. Demonstrate it
on a safe metal test object or dummy cylinder under instructor supervision.

The supplied report describes an offline Arduino UNO system. Wi-Fi/cloud connectivity,
MQ-2 gas sensing and automatic shut-off are listed as future scope, not implemented
features in this version.

## Folder structure

- `src/Gas_Cylinder_Temperature_Monitor.ino` - Arduino sketch
- `docs/WIRING.md` - proposed pin connections
- `docs/TEST_PLAN.md` - bench test checklist
- `docs/PROJECT_NOTES.md` - design summary and assumptions

## Required Arduino libraries

Install through Arduino IDE Library Manager:
1. Adafruit GFX Library
2. Adafruit SSD1306

`Wire.h` is included with the Arduino AVR core.

## Build and upload

1. Open `src/Gas_Cylinder_Temperature_Monitor.ino` in Arduino IDE.
2. Select **Arduino Uno** under Tools > Board.
3. Select the correct serial/COM port.
4. Install the two Adafruit libraries above.
5. Wire the circuit using `docs/WIRING.md`.
6. Upload the sketch.
7. Confirm the OLED shows a temperature and status.

The sketch assumes a 5.00 V ADC reference and a 10-bit ADC (0–1023), as used in
the supplied report's LM35 conversion calculation. If your board's actual 5 V rail
differs, calibrate the conversion against a trusted thermometer.

## Calibration

The LM35 nominal output is 10 mV per °C. The sketch calculates:

`temperatureC = averageADC * (5.0 / 1023.0) * 100.0`

This is equivalent to converting ADC counts to millivolts and dividing by
10 mV/°C. Check readings against a trusted thermometer before interpreting results.
