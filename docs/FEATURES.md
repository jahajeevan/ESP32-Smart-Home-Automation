# Features Documentation

This document details every implemented feature in `src/SmartHomeFan.ino`, including exact state transitions, timings, and Serial log outputs.

> **Prototype Note:** All output features drive an **LED** on `GPIO 25` using 8-bit PWM to represent fan speed.

## 1. Power Control

- **HomeKit / Siri**: Toggling `SMART FAN` (`Characteristic::On`) in Apple Home invokes `DEV_SmartFan::update()`, cancels any active Sleep Timer, and sets the LED output ON or OFF at the current brightness level.
- **Physical Power Button (`GPIO 32`)**: Pressing the button pulls `GPIO 32` `LOW`, triggering `DEV_SmartFan::localPower()`. It cancels any active Sleep Timer, toggles `power` (`1 - power->getVal()`), and updates Apple Home immediately via `power->setVal(...)`.

## 2. Speed Control (5 Discrete Levels)

- **Characteristic**: `Characteristic::Brightness` initialized to `40` (`40%`), configured with `setRange(20, 100, 20)`.
- **Levels**: `20%` (Speed 1), `40%` (Speed 2), `60%` (Speed 3), `80%` (Speed 4), and `100%` (Speed 5).
- **PWM Mapping**: `map(level, 0, 100, 0, 255)` converts percentage to an 8-bit LEDC duty cycle (`51`, `102`, `153`, `204`, `255`) at `5000 Hz`.
- **Physical Speed Button (`GPIO 27`)**: Pressing the button invokes `DEV_SmartFan::localSpeed()`. It cancels any active Sleep Timer, increments `brightness` by `20%` (wrapping from `100%` back to `20%`), sets `power` to `ON` (`1`), and updates the LED output.

## 3. Boost Mode

- **Accessory**: `BOOST MODE` (`DEV_BoostMode`, inheriting `Service::Switch`).
- **Activation**: Turning `BOOST MODE` `ON` calls `fan->boost()`, which:
  1. Cancels any active Sleep Timer.
  2. Sets `power` to `1` (`ON`) and `brightness` to `100` (`100%`).
  3. Sets `GPIO 25` PWM duty to `255` (`100%`).
- **Auto-Reset (800 ms)**: `DEV_BoostMode::loop()` monitors `millis() - triggerTime > 800`. Once 800 ms elapses, it resets the `BOOST MODE` switch in HomeKit back to `0` (`OFF`) **without turning off the fan output**.

## 4. Sleep Timer (5-Second Demonstration)

- **Accessory**: `SLEEP TIMER` (`DEV_SleepTimer`, inheriting `Service::Switch`).
- **Activation**: Turning `SLEEP TIMER` `ON` calls `fan->startSleep()`:
  1. Ensures `power` is `1` (`ON`) and outputs the current brightness level.
  2. Sets `sleepActive = true` and records `sleepStart = millis()`.
- **Non-Blocking Expiration**: In `DEV_SmartFan::loop()`, when `sleepActive && millis() - sleepStart >= 5000`:
  1. Sets `sleepActive = false`.
  2. Sets `power` to `0` (`OFF`).
  3. Resets `sleepSwitch` (`SLEEP TIMER` in HomeKit) to `0` (`OFF`).
  4. Turns off the LED output (`ledcWrite(LED_PIN, 0)`).
- **Cancellation**: Manually turning `SLEEP TIMER` `OFF` in HomeKit, or interacting with `SMART FAN`, `BOOST MODE`, or either physical button, calls `cancelSleep()` and stops the timer.

## 5. Physical Controls & Debounce

- Both buttons use `INPUT_PULLUP` (idle `HIGH`, pressed `LOW`).
- `loop()` detects `HIGH -> LOW` transitions with a `300 ms` `millis()` cooldown (`lastPowerPress`, `lastSpeedPress`).

## 6. Siri Voice Control

- Supported through Apple Home once the bridge and accessories are paired. Commands map to `SMART FAN` (on/off, percentage), `BOOST MODE` (on), and `SLEEP TIMER` (on/off).
