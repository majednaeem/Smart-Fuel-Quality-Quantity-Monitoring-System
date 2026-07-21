/*
  Smart Fuel Quality & Quantity Monitoring System
  ------------------------------------------------
  Board   : ESP32 Dev Module
  Sensors : YF-S201 flow sensor (quantity), capacitive/resistive fuel
            quality sensor (quality)
  Output  : Serial monitor + Bluetooth SPP (consumed by the Flutter app)

  Author  : Majedul Islam Naeem
  License : MIT
*/

#include "config.h"
#include "sensors.h"
#include "bluetooth.h"

float totalVolumeL = 0.0;
unsigned long lastSampleTime = 0;

void setup() {
  Serial.begin(115200);
  delay(200);

  initFlowSensor();
  initBluetooth();

  Serial.println("=================================");
  Serial.println(" Smart Fuel Monitoring System");
  Serial.println(" Waiting for flow...");
  Serial.println("=================================");

  lastSampleTime = millis();
}

void loop() {
  unsigned long now = millis();

  if (now - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    unsigned long dt = now - lastSampleTime;
    lastSampleTime = now;

    // --- Quantity ---
    float deltaVolume = readVolumeDelta();
    totalVolumeL += deltaVolume;
    float flowRate = (deltaVolume / dt) * 60000.0; // L/min

    // --- Cost ---
    float cost = totalVolumeL * PRICE_PER_LITRE;

    // --- Quality ---
    int rawQuality = readQualityRaw();
    String quality = getFuelQuality(rawQuality);

    // --- Alerts ---
    digitalWrite(LED_PIN, quality == "GOOD" ? HIGH : LOW);
    digitalWrite(BUZZER_PIN, quality == "POOR / ADULTERATED" ? HIGH : LOW);

    // --- Report ---
    Serial.println("---------------------------------");
    Serial.print("Flow Rate : "); Serial.print(flowRate, 2); Serial.println(" L/min");
    Serial.print("Volume    : "); Serial.print(totalVolumeL, 3); Serial.println(" L");
    Serial.print("Cost      : "); Serial.print(cost, 2); Serial.println(" BDT");
    Serial.print("Quality   : "); Serial.print(quality);
    Serial.print(" (raw="); Serial.print(rawQuality); Serial.println(")");

    sendReading(totalVolumeL, cost, quality);
  }
}
