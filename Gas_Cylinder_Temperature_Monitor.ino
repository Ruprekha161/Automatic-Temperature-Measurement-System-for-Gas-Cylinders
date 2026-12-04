/*
  Automatic Temperature Measurement System for Gas Cylinders
  Educational bench prototype based on the supplied project report.

  Hardware:
    Arduino UNO, LM35 on A0, SSD1306 128x64 I2C OLED,
    piezo buzzer, green/yellow/red status LEDs.

  Safety: Not a certified LPG safety device. Test only on a safe
  metal test object/dummy cylinder, not on an operating LPG cylinder.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

const byte TEMP_PIN = A0;
const byte BUZZER_PIN = 8;

// Proposed LED pin assignments; the report does not specify LED pins.
const byte GREEN_LED_PIN = 5;
const byte YELLOW_LED_PIN = 6;
const byte RED_LED_PIN = 7;

const float WARNING_THRESHOLD_C = 30.0;
const float CRITICAL_THRESHOLD_C = 50.0;
const float ADC_REFERENCE_V = 5.0; // UNO default analog reference assumption

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

enum SafetyState {
  NORMAL_STATE,
  WARNING_STATE,
  CRITICAL_STATE
};

float readTemperatureC() {
  const byte SAMPLE_COUNT = 10;
  unsigned int total = 0;

  for (byte i = 0; i < SAMPLE_COUNT; i++) {
    total += analogRead(TEMP_PIN);
    delay(5);
  }

  float averageAdc = total / (float)SAMPLE_COUNT;

  // LM35: nominal 10 mV per degree Celsius.
  float voltage = averageAdc * (ADC_REFERENCE_V / 1023.0);
  return voltage * 100.0;
}

SafetyState getSafetyState(float temperatureC) {
  if (temperatureC >= CRITICAL_THRESHOLD_C) {
    return CRITICAL_STATE;
  }
  if (temperatureC >= WARNING_THRESHOLD_C) {
    return WARNING_STATE;
  }
  return NORMAL_STATE;
}

void updateOutputs(SafetyState state) {
  digitalWrite(GREEN_LED_PIN, state == NORMAL_STATE ? HIGH : LOW);
  digitalWrite(YELLOW_LED_PIN, state == WARNING_STATE ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, state == CRITICAL_STATE ? HIGH : LOW);

  if (state == CRITICAL_STATE) {
    tone(BUZZER_PIN, 1500);
  } else if (state == WARNING_STATE) {
    tone(BUZZER_PIN, 500);
  } else {
    noTone(BUZZER_PIN);
  }
}

void updateDisplay(float temperatureC, SafetyState state) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(25, 0);
  display.println(F("SAFETY MONITOR"));

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(8, 20);
  display.print(temperatureC, 1);
  display.print(F(" C"));

  display.setTextSize(1);
  display.setCursor(0, 49);

  switch (state) {
    case NORMAL_STATE:
      display.print(F("STATE: GREEN (OK)"));
      break;
    case WARNING_STATE:
      display.print(F("STATE: YELLOW (WARN)"));
      break;
    case CRITICAL_STATE:
      display.print(F("STATE: RED (CRITICAL)"));
      break;
  }

  display.display();
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(YELLOW_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  noTone(BUZZER_PIN);

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    // Stop here if the OLED cannot be initialized.
    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Temperature Monitor"));
  display.println(F("Initializing..."));
  display.display();
  delay(1000);
}

void loop() {
  float temperatureC = readTemperatureC();
  SafetyState state = getSafetyState(temperatureC);

  updateOutputs(state);
  updateDisplay(temperatureC, state);

  Serial.print(F("Temperature: "));
  Serial.print(temperatureC, 1);
  Serial.print(F(" C | State: "));
  if (state == NORMAL_STATE) {
    Serial.println(F("NORMAL"));
  } else if (state == WARNING_STATE) {
    Serial.println(F("WARNING"));
  } else {
    Serial.println(F("CRITICAL"));
  }

  delay(200);
}
