# Project Notes and Assumptions

## Source-aligned design

The supplied 10-page report describes:
- Arduino UNO / ATmega328P as the controller.
- LM35 analog temperature sensor on A0.
- SSD1306 128x64 I2C OLED using UNO I2C pins A4/A5.
- Piezo buzzer on D8.
- Green, yellow and red status indication.
- Ten analog samples separated by 5 ms, averaged before conversion.
- Normal below 30.0 °C, warning from 30.0 °C to below 50.0 °C,
  and critical at or above 50.0 °C.
- Local edge-based alerting without requiring network connectivity.

## Explicit implementation choices in this folder

The report does not state the LED pin assignments. This sketch uses D5, D6 and D7
for green, yellow and red LEDs respectively. These are proposed pin assignments,
not claims about the original physical model.

The sketch uses the nominal LM35 scale of 10 mV/°C and assumes a 5.00 V ADC
reference with a 10-bit ADC. Calibration may be needed because the actual UNO
supply/reference voltage and sensor tolerances affect the result.

The report's code excerpt shows the OLED and buzzer threshold logic but does not
show LED pin initialization or control. This folder adds LED outputs to match the
report's results section, which describes green/yellow/red indicators.

## Not included as implemented features

The report lists ESP8266/ESP32 Wi-Fi cloud reporting, MQ-2 gas sensing, predictive
analytics and automatic shut-off as future scope. They are not included in this
baseline project code.

## Safety limitation

Temperature monitoring alone cannot detect LPG leakage. This prototype is not
certified or suitable for life-safety decisions, and it must not be installed on
or used with an operating LPG cylinder.
