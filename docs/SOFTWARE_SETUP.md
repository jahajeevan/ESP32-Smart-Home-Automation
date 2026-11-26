# Software Setup Guide

This guide explains how to configure the Arduino IDE, install required dependencies, and flash `src/SmartHomeFan.ino` to your ESP32.

## Compatibility Requirements

| Dependency | Required Version | Reason |
|---|---|---|
| **ESP32 Arduino Core** (by Espressif) | **v3.0.0 or newer (v3.x)** | `SmartHomeFan.ino` uses the v3.x LEDC API: `ledcAttach(pin, freq, resolution)` and pin-based `ledcWrite(pin, duty)`. |
| **HomeSpan Library** | **v1.9.0+ / v2.x** (ESP32 Core v3.x compatible) | Provides Apple HomeKit HAP bridge, services, characteristics, and Wi-Fi provisioning. |
| **Arduino IDE** | **2.x** (recommended) | Board Manager, Library Manager, and Serial Monitor at `115200` baud. |

> **Note on ESP32 Core v2.x:** If you are using an older ESP32 Arduino Core v2.x, `ledcAttach` will fail to compile because v2.x used `ledcSetup()` and `ledcAttachPin()`. Upgrade your ESP32 board package to v3.x in the Arduino Boards Manager.

## Step 1: Install ESP32 Board Support

1. Open **Arduino IDE**.
2. Go to **Preferences** (`Cmd + ,` on macOS, `Ctrl + ,` on Windows/Linux).
3. In **Additional Boards Manager URLs**, add the official Espressif ESP32 index URL:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
4. Open **Tools > Board > Boards Manager...**, search for **esp32** by Espressif Systems, and install **v3.x**.

## Step 2: Install HomeSpan Library

1. Open **Tools > Manage Libraries...** in Arduino IDE.
2. Search for **HomeSpan**.
3. Install the latest version compatible with ESP32 Arduino Core v3.x.

## Step 3: Board & Upload Settings

1. Select your ESP32 board under **Tools > Board** (e.g., `ESP32 Dev Module`).
2. Select the correct serial port under **Tools > Port**.
3. Ensure **Upload Speed** is set appropriately (default `921600` or `115200` if upload fails).
4. Set **Partition Scheme** if required by HomeSpan (the default ESP32 partition scheme with OTA/NVS support works for standard ESP32 boards with 4MB+ flash).

## Step 4: Compile and Flash

1. Open [src/SmartHomeFan.ino](../src/SmartHomeFan.ino) in Arduino IDE.
   *(Note: Arduino IDE requires the `.ino` file to be inside a folder of the same name if opening directly, or you can copy `SmartHomeFan.ino` into a `SmartHomeFan/` sketch folder when opening in the IDE.)*
2. Click **Verify** to confirm clean compilation.
3. Click **Upload** to flash the ESP32.
4. Open **Serial Monitor** at **115200 baud**. You should see:
   ```text
   SMART HOME FAN HUB READY
   ```
