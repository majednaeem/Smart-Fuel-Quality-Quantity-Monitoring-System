#include "sensors.h"
#include "config.h"

volatile unsigned long pulseCount = 0;

void IRAM_ATTR onFlowPulse() {
  pulseCount++;
}

void initFlowSensor() {
  pinMode(FLOW_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN), onFlowPulse, FALLING);

  pinMode(QUALITY_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
}

float readVolumeDelta() {
  noInterrupts();
  unsigned long pulses = pulseCount;
  pulseCount = 0;
  interrupts();

  return pulses / PULSES_PER_LITRE;
}

float readFlowRateLpm(unsigned long dtMillis) {
  noInterrupts();
  unsigned long pulses = pulseCount;
  interrupts();

  if (dtMillis == 0) return 0.0;
  float litres = pulses / PULSES_PER_LITRE;
  return (litres / dtMillis) * 60000.0; // L/min
}

int readQualityRaw() {
  long sum = 0;
  for (int i = 0; i < QUALITY_SAMPLES; i++) {
    sum += analogRead(QUALITY_PIN);
    delay(2);
  }
  return sum / QUALITY_SAMPLES;
}

String getFuelQuality(int raw) {
  if (raw >= QUALITY_GOOD_MIN) {
    return "GOOD";
  } else if (raw >= QUALITY_MODERATE_MIN) {
    return "MODERATE";
  } else {
    return "POOR / ADULTERATED";
  }
}
