# Noel Tree Smart Light (ESP32-C3)

Smart Christmas Tree LED & Motorized Turntable controller built on **ESP32-C3** with **ESP-IDF**, **ESP RainMaker**, and **ESP Insights** (firmware `v1.2`).

## Features

- **ESP RainMaker Control & Wi-Fi Provisioning**: BLE provisioning (`app_wifi`), cloud device–account linking, and mobile app control for power, brightness, hue, and saturation.
- **Addressable LED Strip Effects (`light_driver_final`)**: Supports `Rainbow`, `Disco`, `Blink`, `Breathing`, `Police`, `Xmas`, `Twinkle`, and `Chase` modes for WS2815 LEDs (`180` LEDs default, brightness capped at `50%`).
- **Motorized Turntable (`motor_driver_final`)**: Drives a 2-wire DC geared motor via an L298N H-bridge (`ENA` PWM + `IN1`/`IN2` direction) with `Turntable` on/off and `Reverse` direction switches.
- **Sleep Timer**: Fades LED brightness down smoothly after `SLEEP_TIMER_SEC` (`30 s` demo default) and automatically turns off both the light and turntable.
- **OTA Firmware Updates**: Remote HTTPS firmware upgrades via ESP RainMaker OTA Topics.
- **Power Management**: Dynamic Frequency Scaling (`10–80 MHz`), FreeRTOS Tickless Idle Automatic Light-sleep (`CONFIG_PM_ENABLE`, `CONFIG_FREERTOS_USE_TICKLESS_IDLE`, `CONFIG_PM_PROFILING`), PM locks (`l_apb`, `motor`), and periodic `esp_pm_dump_locks(stdout)` reporting every 5 seconds.
- **ESP Insights Monitoring**: Remote diagnostics for heap usage, Wi-Fi RSSI warnings/disconnect events, and custom variables (`Power`, `Brightness`, `Hue`, `Saturation`, `Effect`, `Firmware`).
- **Local Button Control**: Short press on `GPIO 9` toggles the light; long press triggers RainMaker factory reset.

## Hardware & Pinout

| Peripheral | Signal | ESP32-C3 GPIO | Notes |
| --- | --- | --- | --- |
| Push Button Module | `BTN` | `GPIO 9` | Active low (`LIGHT_BUTTON_ACTIVE_LEVEL = 0`) |
| WS2815 LED Strip | `DIN` | `GPIO 6` | Configured in `board_esp32c3_devkitc.h` (`XMAS_LED_COUNT = 180`) |
| L298N Motor Driver | `ENA` (PWM) | `GPIO 0` | `1000 Hz` PWM, remove `ENA` jumper on L298N |
| L298N Motor Driver | `IN1` | `GPIO 1` | Direction control |
| L298N Motor Driver | `IN2` | `GPIO 2` | Direction control |

**Power Architecture:** 36V 5A switching PSU -> LM2596 buck converter (`5V` rail for ESP32-C3 / logic), L298N H-bridge + DC geared motor, WS2815 LED strip, common GND.

## Project Structure

```text
.
├── CMakeLists.txt
├── partitions.csv
├── sdkconfig
├── sdkconfig.defaults
├── dependencies.lock
├── android_app/           # Customized ESP RainMaker Android app ("Noel w TSunset")
├── components/
│   ├── app_storage/
│   ├── app_wifi/
│   ├── button/
│   ├── light_driver/
│   ├── light_driver_final/
│   └── motor_driver_final/
└── main/
    ├── app_main.c
    ├── app_driver.c
    ├── app_pm.c
    ├── app_insights.c
    ├── CMakeLists.txt
    ├── idf_component.yml
    ├── server.crt
    └── include/
```

## Build & Flash

Requires **ESP-IDF >= 5.0.0** (configured with ESP-IDF `5.5.5`). Managed components (`esp_rainmaker`, `esp_insights`, `led_strip`, `qrcode`, etc.) are fetched automatically from `main/idf_component.yml` and `dependencies.lock`.

```bash
idf.py set-target esp32c3
idf.py build
idf.py -p COMx flash monitor
```

## Android App (`android_app/`)

Customized **ESP RainMaker Android** application (`Noel w TSunset`) with updated branding, theme/colors, home screen, device/parameter UI, and about screen.

1. Open `android_app/` in **Android Studio**.
2. Let Gradle sync (Android Studio generates `local.properties`, and `app/build.gradle` auto-creates `google-services.json` from `google-services.json.template` if missing).
3. Build and run on an Android device (`minSdk 27`, `targetSdk 35`).

> Adapted from Espressif's *ESP32-C3 Wireless Adventure* IoT project framework and *ESP RainMaker Android*.
