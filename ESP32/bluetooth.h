#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include <Arduino.h>

// Initializes classic Bluetooth SPP with the configured device name
void initBluetooth();

// Sends a plain text line to any connected Bluetooth client
void sendBluetooth(String message);

// Sends volume, cost, and quality as a single CSV line: "volume,cost,quality"
// This is the format the Flutter app expects — easy to split() on the client side.
void sendReading(float volumeL, float costBDT, const String &quality);

#endif // BLUETOOTH_H
