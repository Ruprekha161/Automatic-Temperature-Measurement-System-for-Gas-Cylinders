# Bench Test Plan

Perform these checks using a safe temperature test setup and instructor supervision.
Do not heat an LPG cylinder or test this DIY device on an operating gas cylinder.

## 1. Power-on and display
- [ ] Arduino UNO powers up.
- [ ] OLED initializes and shows the monitor screen.
- [ ] Serial Monitor is set to 9600 baud.

## 2. Sensor reading
- [ ] LM35 output is connected to A0.
- [ ] Temperature reading is plausible at room temperature.
- [ ] Compare against a trusted thermometer.
- [ ] Record any calibration offset.

## 3. Threshold logic (use simulated values or controlled bench testing)
- [ ] Below 30.0 °C: green LED on, yellow/red off, buzzer silent.
- [ ] From 30.0 °C to below 50.0 °C: yellow LED on, other LEDs off, 500 Hz buzzer.
- [ ] At or above 50.0 °C: red LED on, other LEDs off, 1500 Hz buzzer.

## 4. Display and serial output
- [ ] OLED temperature agrees reasonably with Serial Monitor.
- [ ] OLED status matches the active threshold state.
- [ ] No text overlap or display flicker that prevents reading.

## 5. Record results
Document test conditions, measured values, observed state, and any deviations.
Do not claim certified safety performance from this classroom prototype.
