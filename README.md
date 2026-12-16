<h1 align="center">⛽ Smart Fuel Quality &amp; Quantity Monitoring System</h1>

<p align="center">
  <b>An ESP32 fuel meter that measures how much fuel you really get, what it costs, and whether it is adulterated, and shows it live on an Android app over Bluetooth.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white"/>
  <img src="https://img.shields.io/badge/Arduino_C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white"/>
  <img src="https://img.shields.io/badge/Flutter-02569B?style=for-the-badge&logo=flutter&logoColor=white"/>
  <img src="https://img.shields.io/badge/Bluetooth_SPP-0082FC?style=for-the-badge&logo=bluetooth&logoColor=white"/>
  <img src="https://img.shields.io/badge/License-MIT-green?style=for-the-badge"/>
</p>

---

## 📌 The problem

At fuel stations in Bangladesh, customers often cannot check two things: **did I get the full amount I paid for**,
and **is the fuel pure or mixed with something cheaper**? Short-filling and adulterated fuel waste money and can
damage engines. This project puts both checks into one small, low-cost device that anyone can read on their phone.

## ✨ Features

- **Quantity:** live flow rate (L/min) and total volume (L) from a hall-effect flow sensor
- **Cost:** automatic bill in BDT from a configurable price per litre
- **Quality:** fuel graded as **GOOD**, **MODERATE** or **POOR / ADULTERATED** from a quality sensor
- **Alerts:** green LED for good fuel, buzzer for poor / adulterated fuel
- **Mobile app:** Flutter Android app connects over Bluetooth and shows volume, cost and quality live
- **Clean firmware:** split into `sensors`, `bluetooth` and `config` modules, all tuning values in one file

## 🧠 System architecture

```mermaid
flowchart LR
    F[YF-S201 flow sensor<br/>GPIO 18, interrupt] --> E[ESP32]
    Q[Fuel quality sensor<br/>GPIO 35, ADC] --> E
    E --> L[Status LED<br/>GPIO 2]
    E --> Z[Buzzer<br/>GPIO 19]
    E -->|Bluetooth SPP<br/>&quot;FuelMeter&quot;| A[Flutter Android app]
    E -->|USB Serial| S[Serial Monitor]
```

Every second the ESP32:

1. Counts flow-sensor pulses (interrupt) and converts them to litres: about **450 pulses per litre** for the YF-S201.
2. Adds to the running total and calculates flow rate and **cost = litres × price**.
3. Averages **10 ADC readings** of the quality sensor and grades it:

   | Raw ADC (0–4095) | Grade | Output |
   |---|---|---|
   | ≥ 2600 | ✅ GOOD | LED on |
   | 1800 – 2599 | ⚠️ MODERATE | — |
   | < 1800 | ⛔ POOR / ADULTERATED | Buzzer on |

4. Sends one CSV line over Bluetooth: `volume,cost,quality`, for example `2.350,251.45,GOOD`.

## 🛠 Hardware

| Component | Role | ESP32 pin |
|---|---|---|
| ESP32 Dev Module | Controller + Bluetooth | |
| YF-S201 hall-effect flow sensor | Fuel quantity | GPIO 18 |
| Capacitive / resistive fuel quality sensor | Fuel quality | GPIO 35 (ADC1) |
| Buzzer | Adulteration alert | GPIO 19 |
| LED | Good-fuel indicator | GPIO 2 (on-board) |

## ⚙️ Configuration

All tuning lives in [`ESP32/config.h`](ESP32/config.h):

| Setting | Default | What to change |
|---|---|---|
| `PULSES_PER_LITRE` | 450 | Calibrate with a measured 1 L sample |
| `PRICE_PER_LITRE` | 107.0 BDT | Current market price |
| `QUALITY_GOOD_MIN` / `QUALITY_MODERATE_MIN` | 2600 / 1800 | Calibrate with known-good and mixed samples |
| `SAMPLE_INTERVAL_MS` | 1000 | Reporting rate |
| `BT_DEVICE_NAME` | `FuelMeter` | Bluetooth name |

## 🚀 Getting started

### 1. Firmware

1. In Arduino IDE, install **esp32 by Espressif Systems** from Boards Manager (see [`ESP32/libraries.txt`](ESP32/libraries.txt)).
2. Open [`ESP32/FuelMeter.ino`](ESP32/FuelMeter.ino), select **ESP32 Dev Module**, and upload.
3. Open Serial Monitor at **115200** baud to see flow rate, volume, cost and quality.

### 2. Android app

Pair your phone with **FuelMeter** in Bluetooth settings first, then:

```bash
cd Android_App
flutter pub get
flutter run
```

More details are in [`Android_App/README.md`](Android_App/README.md).

## 📁 Repository structure

```
ESP32/
  FuelMeter.ino     Main loop: sampling, cost, alerts, reporting
  sensors.cpp/.h    Flow pulse counting and quality grading
  bluetooth.cpp/.h  Bluetooth SPP output
  config.h          Pins, calibration and thresholds
Android_App/
  lib/main.dart     Flutter dashboard (connect, live volume / cost / quality)
  pubspec.yaml
```

## 🔭 Next steps

- Calibrate the quality sensor against measured octane / diesel samples
- Save fill-up history in the app and export receipts
- Move to BLE so the app can also run on iPhone

## 🎯 Applications

Fuel stations · Fleet and vehicle owners · Fuel quality inspection · Generator fuel monitoring

---

<p align="center">Made by <a href="https://github.com/majednaeem">Majedul Islam Naeem</a> · MIT License</p>
