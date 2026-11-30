/*
 * MQ-7 gas sensor (Nanit port 5) + LEDs (port 3)
 * ----------------------------------------------
 * Reads analog value from MQ-7 A0.
 * Red LED when value > 500, green LED when lower.
 * Serial Monitor shows raw value and current state.
 *
 * Wiring:
 *   MQ-7 A0   -> P5_3  (analog)
 *   Green LED -> P3_3
 *   Red LED   -> P3_4
 *
 * Open Serial Monitor at 9600 baud.
 */

#include <NanitLib.h>

const uint8_t MQ_ANALOG_PIN = P5_3; // A0
const uint8_t LED_GREEN = P3_3;
const uint8_t LED_RED = P3_4;

const int ANALOG_THRESHOLD = 60;
const unsigned long PRINT_INTERVAL_MS = 500;

void setup() {
  Nanit_Base_Start();

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, LOW);
  // P5_3 is analog — no pinMode needed for analogRead

  Serial.begin(NANIT_SERIAL_SPEED);
  while (!Serial) {
    ; // wait for USB serial on boards that need it
  }

  Serial.println(F("MQ-7 sensor ready"));
  Serial.println(F("P5_3=A0  P3_3=GREEN  P3_4=RED  threshold=500"));
  Serial.println(F("value | state"));
}

void loop() {
  static unsigned long lastPrintMs = 0;
  const unsigned long now = millis();

  if (now - lastPrintMs < PRINT_INTERVAL_MS) {
    return;
  }
  lastPrintMs = now;

  const int value = analogRead(MQ_ANALOG_PIN); // 0..1023
  const bool alarm = value > ANALOG_THRESHOLD;

  digitalWrite(LED_RED, alarm ? HIGH : LOW);
  digitalWrite(LED_GREEN, alarm ? LOW : HIGH);

  Serial.print(F("A="));
  Serial.print(value);
  Serial.print(F("\tstate="));
  Serial.println(alarm ? F("RED (>500)") : F("GREEN (<=500)"));
}
