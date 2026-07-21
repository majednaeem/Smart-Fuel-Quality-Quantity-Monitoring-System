#ifndef CONFIG_H
#define CONFIG_H

// ---------------- Pin Mapping ----------------
#define FLOW_PIN      18   // YF-S201 flow sensor signal (interrupt capable pin)
#define QUALITY_PIN   35   // Capacitive / resistive fuel quality sensor (ADC1 input, input-only pin)
#define BUZZER_PIN    19   // Optional buzzer for low-quality / leak alerts
#define LED_PIN       2    // Onboard LED, used as status indicator

// ---------------- Flow Sensor Calibration ----------------
// YF-S201 datasheet: frequency (Hz) = 7.5 * flow rate (L/min)
// => pulses per litre ≈ (7.5 * 60) / 1 = 450 pulses/L (typical, calibrate per unit)
#define PULSES_PER_LITRE   450.0

// ---------------- Pricing ----------------
const float PRICE_PER_LITRE = 107.0;   // BDT per litre, update to current market price

// ---------------- Fuel Quality Thresholds ----------------
// Raw ADC (0-4095) thresholds from the capacitive/resistive sensor.
// Calibrate against known-good and known-adulterated fuel samples.
#define QUALITY_GOOD_MIN     2600
#define QUALITY_MODERATE_MIN 1800

// ---------------- Sampling ----------------
#define SAMPLE_INTERVAL_MS   1000   // How often we compute flow rate & broadcast data
#define QUALITY_SAMPLES      10     // Number of ADC reads averaged per quality check

// ---------------- Bluetooth ----------------
#define BT_DEVICE_NAME  "FuelMeter"

#endif // CONFIG_H
