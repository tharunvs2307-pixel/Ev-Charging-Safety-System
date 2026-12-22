#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>

// DS18B20 data line
const byte ONE_WIRE_PIN = 2;

// 16x2 LCD in 4-bit parallel mode:
// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 7);

OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature temperatureSensor(&oneWire);

// Relay module input
const byte RELAY_PIN = 8;

// Most common 5V relay modules are active LOW.
// Verify this against your exact module before testing.
const byte RELAY_ON  = LOW;
const byte RELAY_OFF = HIGH;

// Demonstration thresholds only; not certified EV safety limits.
const float WARNING_TEMP_C = 40.0;
const float CUTOFF_TEMP_C  = 45.0;
const float RESET_TEMP_C   = 40.0;

bool cutoffLatched = false;

void setRelay(bool allowLoad) {
  digitalWrite(RELAY_PIN, allowLoad ? RELAY_ON : RELAY_OFF);
}

void showSensorError() {
  cutoffLatched = true;
  setRelay(false);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SENSOR ERROR");
  lcd.setCursor(0, 1);
  lcd.print("LOAD DISABLED");

  Serial.println("Sensor error: relay output disabled.");
}

void setup() {
  Serial.begin(9600);

  // Set the output to the OFF state before normal operation.
  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);

  temperatureSensor.begin();

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("EV SAFETY DEMO");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1500);
}

void loop() {
  temperatureSensor.requestTemperatures();
  const float tempC = temperatureSensor.getTempCByIndex(0);

  // DS18B20 returns DEVICE_DISCONNECTED_C if no sensor is detected.
  if (tempC == DEVICE_DISCONNECTED_C || tempC < -55.0 || tempC > 125.0) {
    showSensorError();
    delay(1000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(tempC, 1);
  Serial.println(" C");

  // Latch cutoff at/above the cutoff threshold.
  if (tempC >= CUTOFF_TEMP_C) {
    cutoffLatched = true;
  }

  // Restore only after cooling below the reset threshold.
  if (cutoffLatched && tempC < RESET_TEMP_C) {
    cutoffLatched = false;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(tempC, 1);
  lcd.write((byte)223);
  lcd.print("C");

  if (cutoffLatched) {
    setRelay(false);
    lcd.setCursor(0, 1);
    lcd.print("LOAD CUT OFF");
  } else if (tempC >= WARNING_TEMP_C) {
    setRelay(true);
    lcd.setCursor(0, 1);
    lcd.print("HIGH TEMP WARN");
  } else {
    setRelay(true);
    lcd.setCursor(0, 1);
    lcd.print("STATUS: NORMAL");
  }

  delay(1000);
}
