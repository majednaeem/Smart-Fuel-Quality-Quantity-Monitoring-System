# ⛽ Smart Fuel Quality & Quantity Monitoring System

An **ESP32** device that measures how much fuel flows (litres and cost) and checks the fuel's quality,
then sends live readings over **Bluetooth** to a **Flutter Android app**.

## How it works

1. A **YF-S201 flow sensor** gives pulses as fuel flows. The ESP32 counts them to get flow rate and total litres (about 450 pulses per litre, calibrate per sensor).
2. A **capacitive / resistive quality sensor** is read on the ADC and averaged. The value is graded as Good, Moderate or Poor using thresholds in `config.h`.
3. Cost is calculated from the price per litre (BDT) set in `config.h`.
4. Every second the ESP32 prints the data on Serial and sends it over **Bluetooth SPP** as device `FuelMeter`.
5. The Flutter app connects to `FuelMeter` and shows volume, cost and quality live. A buzzer and LED give alerts.

## Repository layout

```
ESP32/          Arduino firmware (FuelMeter.ino, sensors, bluetooth, config.h)
Android_App/    Flutter companion app (see Android_App/README.md)
```

## Hardware

| Part | Pin |
|---|---|
| ESP32 Dev Module | |
| YF-S201 flow sensor (signal) | GPIO 18 |
| Fuel quality sensor (analog) | GPIO 35 |
| Buzzer | GPIO 19 |
| Status LED | GPIO 2 (on-board) |

## Getting started

**Firmware:** install the ESP32 board package in Arduino IDE, open `ESP32/FuelMeter.ino`,
select *ESP32 Dev Module* and upload. Details are in `ESP32/libraries.txt`.

**App:** pair your phone with `FuelMeter` first, then:

```bash
cd Android_App
flutter pub get
flutter run
```

## Tech

ESP32 · Arduino C++ · Bluetooth SPP · Flutter / Dart

---
Made by [Majedul Islam Naeem](https://github.com/majednaeem)
