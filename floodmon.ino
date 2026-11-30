/*
  FloodMon - Smart Flood & Pollution Alert System (starter prototype)
  Board: ESP32 DevKit
  Assumed sensors: HC-SR04 ultrasonic water-level sensor, analog water-quality sensor,
                   buzzer, DFPlayer Mini (UART2).
  IMPORTANT: Validate wiring, sensor calibration and thresholds before deployment.
  HC-SR04 Echo must be voltage-divided to 3.3V for ESP32 input safety.
*/

#include <Arduino.h>
#include "DFRobotDFPlayerMini.h"

const int TRIG_PIN = 5;
const int ECHO_PIN = 18;       // Use a divider: HC-SR04 Echo is commonly 5V
const int WATER_QUALITY_PIN = 34; // ADC1 input
const int BUZZER_PIN = 26;
const int DF_RX_PIN = 16;       // ESP32 RX <- DFPlayer TX
const int DF_TX_PIN = 17;       // ESP32 TX -> DFPlayer RX (consider series resistor)

HardwareSerial dfSerial(2);
DFRobotDFPlayerMini player;
bool playerReady = false;

const float ALERT_DISTANCE_CM = 15.0; // example threshold: distance from sensor to water
const int WATER_QUALITY_ALERT_RAW = 2200; // example only; calibrate for your sensor

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) return -1.0;
  return (duration * 0.0343f) / 2.0f;
}

int readQualityRaw() {
  return analogRead(WATER_QUALITY_PIN);
}

void alertLocal(bool floodAlert, bool qualityAlert) {
  if (floodAlert || qualityAlert) {
    digitalWrite(BUZZER_PIN, HIGH);
    if (playerReady) {
      // Put a suitable recorded alert in /MP3 or numbered folder on the SD card.
      // Example: track 1 is a Tamil warning message.
      player.play(1);
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  analogReadResolution(12); // ESP32 ADC range: 0..4095

  dfSerial.begin(9600, SERIAL_8N1, DF_RX_PIN, DF_TX_PIN);
  delay(500);
  playerReady = player.begin(dfSerial);
  if (playerReady) {
    player.volume(20); // range typically 0..30
    Serial.println("DFPlayer ready");
  } else {
    Serial.println("DFPlayer not detected; buzzer-only alerts will work");
  }
}

void loop() {
  float distance = readDistanceCm();
  int qualityRaw = readQualityRaw();

  // For a sensor mounted above water: smaller distance means higher water level.
  bool floodAlert = (distance > 0 && distance <= ALERT_DISTANCE_CM);
  bool qualityAlert = (qualityRaw >= WATER_QUALITY_ALERT_RAW);

  Serial.print("Distance cm: ");
  Serial.print(distance);
  Serial.print(" | Quality raw: ");
  Serial.print(qualityRaw);
  Serial.print(" | Flood alert: ");
  Serial.print(floodAlert);
  Serial.print(" | Quality alert: ");
  Serial.println(qualityAlert);

  alertLocal(floodAlert, qualityAlert);
  delay(1500);
}
