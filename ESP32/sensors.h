#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

// Call once in setup() to attach the flow sensor interrupt
void initFlowSensor();

// ISR-safe pulse counter, call from the attached interrupt
void IRAM_ATTR onFlowPulse();

// Returns litres passed since the last call and resets the internal counter
float readVolumeDelta();

// Returns instantaneous flow rate in L/min based on pulses seen in dtMillis
float readFlowRateLpm(unsigned long dtMillis);

// Reads the fuel-quality sensor (averaged) and returns the raw ADC value
int readQualityRaw();

// Classifies a raw ADC quality reading into a human-readable label
String getFuelQuality(int raw);

#endif // SENSORS_H
