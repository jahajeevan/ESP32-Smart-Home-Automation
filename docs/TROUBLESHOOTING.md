# Troubleshooting Guide

Use this guide to diagnose common compilation, hardware, Wi-Fi, and Apple HomeKit pairing issues.

## 1. Compilation Errors

### Error: `'ledcAttach' was not declared in this scope`
- **Cause**: You are compiling with **ESP32 Arduino Core v2.x**, whereas `src/SmartHomeFan.ino` uses the **v3.x** LEDC API (`ledcAttach` and pin-based `ledcWrite`).
- **Fix**: Open **Tools > Board > Boards Manager...** in Arduino IDE and update **esp32 by Espressif Systems** to **v3.0.0 or newer**.

### Error: `HomeSpan.h: No such file or directory`
- **Cause**: The HomeSpan library is not installed in Arduino IDE.
- **Fix**: Open **Tools > Manage Libraries...**, search for **HomeSpan**, and install it.

## 2. Hardware & Button Issues

### LED Does Not Light Up
- Verify LED polarity: **Anode (+, longer leg)** connects to `GPIO 25` through the current-limiting resistor; **Cathode (-, shorter leg / flat edge)** connects to `GND`.
- Run [examples/hardware-test/hardware-test.ino](../examples/hardware-test/hardware-test.ino) and check Serial Monitor (`115200` baud) to isolate wiring from HomeKit/Wi-Fi.

### Physical Buttons Do Not Respond
- Confirm each button is wired between the assigned GPIO (`GPIO 32` for Power, `GPIO 27` for Speed) and `GND`.
- Do **not** wire buttons to `3.3V` or `5V`—the firmware uses `INPUT_PULLUP` and expects a `HIGH -> LOW` transition when pressed.
- Ensure you wait at least `300 ms` between rapid presses (software debounce window).

## 3. Wi-Fi & Apple HomeKit Issues

### ESP32 Cannot Connect to Wi-Fi
- ESP32 only supports **2.4 GHz Wi-Fi** (5 GHz networks will not appear or connect).
- Open Serial Monitor at `115200` baud, type `W`, and re-enter your 2.4 GHz SSID and password.

### Accessory Not Found in Apple Home
- Ensure your iPhone/iPad and ESP32 are on the **same local network / subnet** with mDNS (Bonjour) traffic allowed (some guest networks or AP isolation settings block mDNS).
- Check the Serial Monitor for HomeSpan status logs (`?` prints CLI help, `i` prints pairing/accessory info).
- If previously paired to another home, reset HomeSpan pairing via Serial CLI (`H` or `F` depending on whether you want to clear pairing only or full factory reset; check `?` in Serial Monitor).
