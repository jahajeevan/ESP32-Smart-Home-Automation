# Software & System Architecture

This document describes the architecture of `src/SmartHomeFan.ino` and how HomeSpan integrates the ESP32 hardware with the Apple HomeKit ecosystem.

## High-Level Design

The firmware exposes a **HomeSpan Bridge** (`"HomeSpan Smart Fan Hub"`) containing three functional child accessories:

1. **SMART FAN** (`DEV_SmartFan`, inheriting `Service::LightBulb`)
2. **BOOST MODE** (`DEV_BoostMode`, inheriting `Service::Switch`)
3. **SLEEP TIMER** (`DEV_SleepTimer`, inheriting `Service::Switch`)

> **Why `Service::LightBulb`?**  
> Because the current hardware prototype drives an **LED** rather than a physical fan motor, `DEV_SmartFan` inherits `Service::LightBulb` and maps `Characteristic::Brightness` (`20%`–`100%` in `20%` increments) to 8-bit LEDC PWM duty cycles.

## Class & Component Breakdown

```mermaid
classDiagram
    class DEV_SmartFan {
        +SpanCharacteristic* power
        +SpanCharacteristic* brightness
        +bool sleepActive
        +unsigned long sleepStart
        +DEV_SmartFan()
        +setOutput(bool isOn, int level, const char* source)
        +cancelSleep()
        +update() boolean
        +localPower()
        +localSpeed()
        +boost()
        +startSleep()
        +loop()
    }

    class DEV_BoostMode {
        +SpanCharacteristic* trigger
        +bool resetPending
        +unsigned long triggerTime
        +DEV_BoostMode()
        +update() boolean
        +loop()
    }

    class DEV_SleepTimer {
        +SpanCharacteristic* trigger
        +DEV_SleepTimer()
        +update() boolean
    }

    DEV_BoostMode --> DEV_SmartFan : "calls fan->boost()"
    DEV_SleepTimer --> DEV_SmartFan : "calls fan->startSleep() / cancelSleep()"
    DEV_SmartFan --> DEV_SleepTimer : "resets via sleepSwitch pointer"
```

### `DEV_SmartFan`
- **Characteristics:**
  - `Characteristic::On(0)`: Tracks power state (default `OFF`).
  - `Characteristic::Brightness(40)` with `setRange(20, 100, 20)`: Represents 5 discrete speed levels (`20%`, `40%`, `60%`, `80%`, `100%`), defaulting to `40%` (Speed 2).
- **LEDC PWM Output:**
  - Initialized in the constructor via `ledcAttach(LED_PIN, 5000, 8)` (5 kHz, 8-bit resolution `0–255`), then set to `0` (`ledcWrite(LED_PIN, 0)`).
  - `setOutput(bool isOn, int level, const char *source)` maps `0–100` to `0–255` when `isOn` is true, or writes `0` when false, and logs the event to `Serial`.
- **HomeKit Callback (`update()`):**
  - Invoked by HomeSpan whenever Apple Home or Siri changes `power` or `brightness`.
  - Cancels any active sleep timer (`cancelSleep()`) and applies the new state via `setOutput()`.
- **Local Physical Methods (`localPower()`, `localSpeed()`):**
  - Both cancel any active sleep timer first.
  - `localPower()` toggles `power` (`1 - power->getVal()`).
  - `localSpeed()` increments `brightness` by `20` (wrapping from `100` back to `20`) and forces `power` to `1` (`ON`).
- **Non-Blocking Sleep Timer (`loop()`):**
  - Checks `sleepActive && millis() - sleepStart >= 5000`.
  - When expired, sets `sleepActive = false`, sets `power` to `0`, resets `sleepSwitch` to `0` if non-null, and turns off the LED output.

### `DEV_BoostMode`
- Inherits `Service::Switch` with `Characteristic::On(0)`.
- When switched `ON` in HomeKit (`update()`), it calls `fan->boost()` (setting power `ON` and brightness `100%`), sets `resetPending = true`, and records `triggerTime = millis()`.
- In `loop()`, after `800 ms` (`millis() - triggerTime > 800`), it automatically resets `trigger->setVal(0)` and clears `resetPending`. The fan remains `ON` at `100%`.

### `DEV_SleepTimer`
- Inherits `Service::Switch` with `Characteristic::On(0)` and assigns the global `SpanCharacteristic *sleepSwitch` pointer so `DEV_SmartFan` can synchronize the switch back to `OFF` when the timer expires or is cancelled by another control.
- Turning it `ON` calls `fan->startSleep()`; turning it `OFF` calls `fan->cancelSleep()`.

## Arduino Lifecycle (`setup()` and `loop()`)

- **`setup()`**: Starts `Serial` at `115200` baud, configures `POWER_BUTTON` (`GPIO 32`) and `SPEED_BUTTON` (`GPIO 27`) as `INPUT_PULLUP`, initializes `homeSpan.begin(Category::Bridges, "HomeSpan Smart Fan Hub")`, and registers the Bridge, `SMART FAN`, `BOOST MODE`, and `SLEEP TIMER` accessories.
- **`loop()`**: Calls `homeSpan.poll()` on every iteration (which processes Wi-Fi/HAP traffic, `update()` callbacks, and each service's `loop()`), then polls both physical push buttons for a `HIGH -> LOW` falling edge with a `300 ms` `millis()` debounce guard.

## Code Quality & Engineering Review Notes

The original `01_SimpleLightBulb.ino` prototype was audited before creating `src/SmartHomeFan.ino`:

| Area | Observation in Original Sketch | Action in `src/SmartHomeFan.ino` |
|---|---|---|
| **ESP32 Core API** | Uses `ledcAttach(pin, freq, res)` and `ledcWrite(pin, duty)` | Preserved; documented **ESP32 Arduino Core v3.x** requirement. |
| **Pointer Safety** | `fan->boost()` / `fan->startSleep()` called without null check | Added `if (fan)` guards while preserving initialization order. |
| **Boost Switch State** | Manual OFF before 800 ms did not clear `resetPending` | Added `else { resetPending = false; }` in `DEV_BoostMode::update()`. |
| **Magic Numbers** | `5000`, `800`, `300`, `5000 Hz`, `8-bit` inline | Extracted to `constexpr` constants with identical values. |
| **Button Debounce** | Falling-edge check with `300 ms` cooldown; `old*Button` updates immediately | Preserved original behavior; improved state-machine debounce listed in roadmap. |
