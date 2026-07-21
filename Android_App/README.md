# Fuel Meter — Flutter Companion App

Connects over classic Bluetooth (SPP) to the ESP32 `FuelMeter` device and
displays live volume, cost, and fuel-quality readings.

## Setup

```bash
flutter pub get
flutter run
```

## Requirements

- Flutter SDK >= 3.0
- Android device/emulator with Bluetooth (physical device required for real testing —
  emulators don't support Bluetooth)
- Pair the phone with the ESP32's `FuelMeter` device in system Bluetooth settings
  **before** opening the app

## Permissions

Add the following to `android/app/src/main/AndroidManifest.xml` (already required
by `flutter_bluetooth_serial`):

```xml
<uses-permission android:name="android.permission.BLUETOOTH" />
<uses-permission android:name="android.permission.BLUETOOTH_ADMIN" />
<uses-permission android:name="android.permission.BLUETOOTH_CONNECT" />
<uses-permission android:name="android.permission.BLUETOOTH_SCAN" />
<uses-permission android:name="android.permission.ACCESS_FINE_LOCATION" />
```

## Data Format

The ESP32 streams one CSV line per sample over Bluetooth:

```
<volume_litres>,<cost_bdt>,<quality_label>
```

Example: `2.345,250.91,GOOD`

`lib/main.dart` parses this line and updates the dashboard in real time.
