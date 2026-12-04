# Wiring Guide

The report explicitly identifies LM35 -> A0, OLED I2C -> A4/A5, and buzzer -> D8.
It does not provide LED pin numbers. The LED pins below are a proposed, convenient
assignment for this project folder; verify with your instructor and your physical
circuit before powering the board.

| Component | Module pin | Arduino UNO pin |
|---|---|---|
| LM35 | VCC | 5V |
| LM35 | GND | GND |
| LM35 | OUT | A0 |
| OLED SSD1306 | VCC | 5V only if your specific module supports 5V; otherwise use 3.3V |
| OLED SSD1306 | GND | GND |
| OLED SSD1306 | SDA | A4 |
| OLED SSD1306 | SCL | A5 |
| Piezo buzzer | Signal/+ | D8 |
| Piezo buzzer | GND/- | GND |
| Green LED | Anode through 220–330 ohm resistor | D5 |
| Yellow LED | Anode through 220–330 ohm resistor | D6 |
| Red LED | Anode through 220–330 ohm resistor | D7 |
| Each LED | Cathode | GND |

## LM35 orientation

LM35 package pin order depends on the exact package and viewing orientation. Identify
the Vs, Vout and GND pins from the datasheet for the exact part you have before wiring.
Do not guess the pin order.

## Notes

- All circuit grounds must be common.
- Use a current-limiting resistor in series with each LED.
- Check the OLED module's voltage requirements; not every breakout board is 5 V tolerant.
- The sketch uses OLED I2C address `0x3C`. Some modules use `0x3D`.
- The project report says the OLED uses I2C pins A4/A5 on Arduino UNO.
- Keep this prototype on a safe bench setup, away from operating LPG equipment.
