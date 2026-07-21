#include "bluetooth.h"
#include "config.h"
#include <BluetoothSerial.h>

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Enable it in "Tools -> Board -> ... -> Partition Scheme / Bluetooth".
#endif

BluetoothSerial SerialBT;

void initBluetooth() {
  SerialBT.begin(BT_DEVICE_NAME);
  Serial.println("Bluetooth initialized. Device name: " + String(BT_DEVICE_NAME));
}

void sendBluetooth(String message) {
  SerialBT.println(message);
}

void sendReading(float volumeL, float costBDT, const String &quality) {
  // CSV format: volume,cost,quality
  String payload = String(volumeL, 3) + "," + String(costBDT, 2) + "," + quality;
  SerialBT.println(payload);
}
