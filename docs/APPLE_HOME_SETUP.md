# Apple HomeKit & Siri Setup Guide

This document explains how to provision Wi-Fi credentials via HomeSpan, pair the ESP32 hub with the Apple Home app, and use Siri voice commands.

## How HomeSpan Integrates with Apple Home

HomeSpan implements Apple's HomeKit Accessory Protocol (HAP) directly on the ESP32 over local Wi-Fi—no cloud broker or third-party hub is required for local control.

In `src/SmartHomeFan.ino`:
- `homeSpan.begin(Category::Bridges, "HomeSpan Smart Fan Hub")` initializes the ESP32 as a HomeKit Bridge.
- Three bridged accessories appear in Apple Home once paired:
  1. **SMART FAN** (`Service::LightBulb` — controls LED power and 20%–100% PWM brightness)
  2. **BOOST MODE** (`Service::Switch` — triggers 100% output and auto-resets after 800 ms)
  3. **SLEEP TIMER** (`Service::Switch` — starts a 5-second non-blocking shutdown timer)

> **Security Note:** Never hardcode Wi-Fi SSIDs, passwords, or private HomeKit setup codes in source files. HomeSpan stores Wi-Fi credentials and pairing data securely in ESP32 NVS (Non-Volatile Storage) via its built-in CLI.

## Step 1: Configure Wi-Fi via HomeSpan Serial CLI

1. Connect the ESP32 to your computer via USB and open the **Serial Monitor** at **115200 baud** (with **Newline** or **Both NL & CR** line ending).
2. Type `W` and press Enter to launch HomeSpan's interactive Wi-Fi setup wizard.
3. Follow the prompts to enter your **2.4 GHz Wi-Fi SSID** and **password** (ESP32 supports 2.4 GHz Wi-Fi only).
4. Wait for HomeSpan to connect and print the device's IP address.

## Step 2: Setup Code Configuration

- By default, HomeSpan uses the standard default setup code `466-37-726` unless you customize it via the HomeSpan CLI (`S` command) or `homeSpan.setPairingCode(...)`.
- You can check or change the active setup code in the Serial Monitor using HomeSpan's built-in CLI commands (type `?` in Serial Monitor for the full command list).

## Step 3: Pair with Apple Home

1. Ensure your iPhone/iPad is connected to the **same 2.4 GHz / local network** as the ESP32.
2. Open the **Apple Home** app.
3. Tap **+** (top right) → **Add Accessory**.
4. Tap **More options...** (or scan a generated HomeSpan QR code if using one).
5. Select **HomeSpan Smart Fan Hub** when it appears.
6. Enter the **8-digit Setup Code** when prompted.
7. Follow the on-screen prompts to assign rooms and names for the bridge and its three accessories: **SMART FAN**, **BOOST MODE**, and **SLEEP TIMER**.

## Step 4: Siri Voice Control

Once paired and assigned to a room in Apple Home, Siri can control the accessories using their configured names (subject to Apple Home and Siri configuration on your Apple device):

- *"Hey Siri, turn on Smart Fan"*
- *"Hey Siri, set Smart Fan to 60 percent"*
- *"Hey Siri, turn on Boost Mode"*
- *"Hey Siri, turn on Sleep Timer"*
- *"Hey Siri, turn off Smart Fan"*
