<p align="center">
  <img src="assets/images/banner.jpg" alt="ESP32 Smart Home Automation Banner" width="100%">
</p>

<p align="center">
  <img src="assets/logo/logo.jpg" alt="ESP32 Smart Home Automation Logo" width="72">
</p>

# ESP32 Smart Home Automation

An embedded systems and IoT prototype built on the **ESP32** using **Arduino C++** and the **HomeSpan** library to expose a local **Apple HomeKit** bridge for smart fan control via the **Apple Home** app, **Siri** voice commands, and physical push buttons.

> **Prototype Scope:** The current hardware demonstration uses an **LED** (driven by 8-bit LEDC PWM on `GPIO 25` through a current-limiting resistor) to represent the fan output. No physical fan motor or motor driver circuitry is implemented in this revision.

[![Platform](https://img.shields.io/badge/Platform-ESP32-0F172A?style=flat-square&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![Framework](https://img.shields.io/badge/Framework-Arduino%20C%2B%2B-2563EB?style=flat-square&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![HomeKit](https://img.shields.io/badge/Apple%20HomeKit-HomeSpan-3B82F6?style=flat-square&logo=apple&logoColor=white)](https://github.com/HomeSpan/HomeSpan)
[![Core](https://img.shields.io/badge/ESP32%20Core-v3.x-1E293B?style=flat-square)](https://github.com/espressif/arduino-esp32)
[![License: MIT](https://img.shields.io/badge/License-MIT-0F172A?style=flat-square)](LICENSE)

---

## Project Description

**ESP32 Smart Home Automation** demonstrates bidirectional synchronization between Apple's HomeKit ecosystem and local physical hardware controls. Running directly on an ESP32 over local Wi-Fi, the firmware registers a HomeKit Bridge (`HomeSpan Smart Fan Hub`) containing three accessories—**SMART FAN**, **BOOST MODE**, and **SLEEP TIMER**—and keeps Apple HomeKit state synchronized with two physical `INPUT_PULLUP` push buttons.

---

## Feature Overview

| Feature | Control Interfaces | Implementation Summary |
|---|---|---|
| **Power Control** | Apple Home, Siri, Power Button (`GPIO 32`) | Toggles output ON/OFF and updates HomeKit `Characteristic::On`. |
| **5-Level Speed Control** | Apple Home, Siri, Speed Button (`GPIO 27`) | Uses `Characteristic::Brightness` (`20%`–`100%` in `20%` steps) mapped to 8-bit LEDC PWM (`0–255`) at `5 kHz`. |
| **Boost Mode** | Apple Home, Siri | Sets power `ON` and output to `100%`, then automatically resets the Boost switch after `800 ms` without turning off the fan. |
| **Sleep Timer** | Apple Home, Siri | Starts a non-blocking `millis()` timer (`5 seconds` demonstration duration) that turns off the output and resets the switch upon completion. |
| **Physical Controls** | Two momentary push buttons | `INPUT_PULLUP` falling-edge detection with `300 ms` software debounce; local actions cancel any active Sleep Timer. |

Detailed behavior is documented in [docs/FEATURES.md](docs/FEATURES.md).

---

## Hardware Overview

- **ESP32 Development Board** (3.3V logic)
- **LED Output** (fan-output prototype connected to `GPIO 25`)
- **Current-Limiting Resistor** (in series with the LED anode)
- **Two Momentary Push Buttons** (`GPIO 32` for Power, `GPIO 27` for Speed)
- **Jumper Wires** (and breadboard for prototyping)

See [docs/HARDWARE_SETUP.md](docs/HARDWARE_SETUP.md) for electrical principles, LED polarity, and 3.3V safety notes.

---

## System Architecture

```mermaid
flowchart LR
    subgraph Inputs["Control Interfaces"]
        AppleHome["Apple Home App"]
        Siri["Siri Voice Control"]
        BtnPwr["Power Button (GPIO 32)"]
        BtnSpd["Speed Button (GPIO 27)"]
    end

    subgraph ESP32["ESP32 (HomeSpan Smart Fan Hub)"]
        Fan["DEV_SmartFan (Service::LightBulb)"]
        Boost["DEV_BoostMode (Service::Switch)"]
        Sleep["DEV_SleepTimer (Service::Switch)"]
        LEDC["LEDC PWM (5 kHz, 8-bit, GPIO 25)"]
    end

    subgraph PrototypeOutput["Prototype Output"]
        Res["Current-Limiting Resistor"]
        LED["LED Output"]
    end

    AppleHome <-->|"Wi-Fi / HAP"| Fan
    AppleHome <-->|"Wi-Fi / HAP"| Boost
    AppleHome <-->|"Wi-Fi / HAP"| Sleep
    Siri <-->|"Apple Home"| AppleHome

    BtnPwr -->|"INPUT_PULLUP"| Fan
    BtnSpd -->|"INPUT_PULLUP"| Fan
    Boost -->|"boost()"| Fan
    Sleep -->|"startSleep() / cancelSleep()"| Fan
    Fan -->|"ledcWrite(25, duty)"| LEDC --> Res --> LED
```

Additional diagrams are available in [diagrams/system-architecture.md](diagrams/system-architecture.md) and [diagrams/application-flow.md](diagrams/application-flow.md).

---

## Circuit Connection Diagram

```mermaid
flowchart LR
    subgraph ESP32["ESP32 Board"]
        P25["GPIO 25 (PWM Out)"]
        P32["GPIO 32 (INPUT_PULLUP)"]
        P27["GPIO 27 (INPUT_PULLUP)"]
        GND["GND"]
    end

    P25 --> R["Current-Limiting Resistor"] --> LED["LED: Anode (+) to Cathode (-)"] --> GND
    P32 <--> SW1["Power Push Button"] --> GND
    P27 <--> SW2["Speed Push Button"] --> GND
```

For full wiring details, see [diagrams/hardware-connections.md](diagrams/hardware-connections.md).

---

## GPIO Pin Configuration

| Component | ESP32 GPIO | Mode | Active State | Notes |
|---|---|---|---|---|
| **LED Output (Fan Prototype)** | `GPIO 25` | `OUTPUT` (LEDC PWM) | Active `HIGH` (`0–255`) | Connect via current-limiting resistor to LED anode (+); cathode (-) to `GND`. |
| **Power Button** | `GPIO 32` | `INPUT_PULLUP` | Active `LOW` | Connect between `GPIO 32` and `GND`. |
| **Speed Button** | `GPIO 27` | `INPUT_PULLUP` | Active `LOW` | Connect between `GPIO 27` and `GND`. |
| **Ground** | `GND` | Common Reference | `0V` | Shared return for LED and both buttons. |

See [docs/PIN_CONFIGURATION.md](docs/PIN_CONFIGURATION.md) for pin selection notes.

---

## Software Architecture

The firmware in [src/SmartHomeFan.ino](src/SmartHomeFan.ino) is structured around three HomeSpan service classes:

- **`DEV_SmartFan` (`Service::LightBulb`)**: Owns `Characteristic::On` (`power`) and `Characteristic::Brightness` (`brightness`, range `20–100`, step `20`). Drives `GPIO 25` via `ledcAttach(LED_PIN, 5000, 8)` and `ledcWrite(LED_PIN, duty)`. Implements `update()` for HomeKit commands, `localPower()` and `localSpeed()` for physical buttons, `boost()`, `startSleep()`, `cancelSleep()`, and `loop()` for non-blocking Sleep Timer completion.
- **`DEV_BoostMode` (`Service::Switch`)**: Triggers `fan->boost()` when turned ON and schedules an `800 ms` `millis()` reset in `loop()`.
- **`DEV_SleepTimer` (`Service::Switch`)**: Links a shared `SpanCharacteristic *sleepSwitch` pointer so `DEV_SmartFan` can reset the HomeKit switch when the timer expires or is cancelled.

In `loop()`, `homeSpan.poll()` processes HomeKit network events and service `loop()` callbacks, followed by falling-edge (`HIGH -> LOW`) polling of `GPIO 32` and `GPIO 27` with a `300 ms` debounce interval.

Read the full class and lifecycle breakdown in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

---

## Apple HomeKit Integration

HomeSpan registers the ESP32 as a HomeKit Bridge (`Category::Bridges`, `"HomeSpan Smart Fan Hub"`) with four `SpanAccessory()` entries:

1. **Bridge Information** (`Manufacturer: "Student Prototype"`, `Model: "ESP32 HomeSpan Smart Fan Hub"`, `FirmwareRevision: "4.0"`)
2. **SMART FAN** (`Service::LightBulb` — used because the prototype controls an LED)
3. **BOOST MODE** (`Service::Switch`)
4. **SLEEP TIMER** (`Service::Switch`)

---

## Siri Voice Control

Once paired with Apple Home and assigned to a room, Siri can control the bridged accessories (subject to successful pairing and compatible Siri configuration on your Apple device):

- *"Hey Siri, turn on Smart Fan"*
- *"Hey Siri, set Smart Fan to 60 percent"*
- *"Hey Siri, turn on Boost Mode"*
- *"Hey Siri, turn on Sleep Timer"*
- *"Hey Siri, turn off Smart Fan"*

---

## Boost Mode

Turning **BOOST MODE** ON in Apple Home:
1. Cancels any active Sleep Timer.
2. Sets `SMART FAN` power to `ON` and brightness to `100%` (`duty = 255`).
3. Starts an `800 ms` non-blocking timer in `DEV_BoostMode::loop()`, after which the **BOOST MODE** switch automatically resets to `OFF` while the fan remains `ON` at `100%`.

---

## Sleep Timer

Turning **SLEEP TIMER** ON in Apple Home:
1. Turns `SMART FAN` `ON` at its current brightness level.
2. Sets `sleepActive = true` and records `sleepStart = millis()`.
3. After `5000 ms` (5-second demonstration duration), `DEV_SmartFan::loop()` turns `SMART FAN` `OFF`, resets `SLEEP TIMER` to `OFF` via `sleepSwitch`, and writes `0` to `GPIO 25`.

Any manual interaction (Apple Home, Boost Mode, or physical buttons) calls `cancelSleep()` to abort the timer cleanly.

---

## Physical Button Operation

- **Power Button (`GPIO 32`)**: Toggles `SMART FAN` between `ON` and `OFF`, cancels any active Sleep Timer, and syncs the new state to Apple Home.
- **Speed Button (`GPIO 27`)**: Cycles brightness through `20% -> 40% -> 60% -> 80% -> 100% -> 20%`, forces power `ON`, cancels any active Sleep Timer, and syncs to Apple Home.

---

## Installation & Configuration

### 1. Arduino IDE Configuration
- Install **ESP32 Arduino Core v3.x** (`v3.0.0` or newer, required for `ledcAttach` and pin-based `ledcWrite`).
- Install the **HomeSpan** library via **Tools > Manage Libraries...**.
- Select your ESP32 board and serial port, then flash [src/SmartHomeFan.ino](src/SmartHomeFan.ino) (or test wiring first with [examples/hardware-test/hardware-test.ino](examples/hardware-test/hardware-test.ino)).

### 2. HomeSpan Wi-Fi Setup
1. Open **Serial Monitor** at **115200 baud** (`Newline` or `Both NL & CR`).
2. Send `W` to start HomeSpan's Wi-Fi provisioning wizard.
3. Enter your **2.4 GHz Wi-Fi SSID** and **password** (stored in ESP32 NVS, never hardcoded).

### 3. Apple Home Pairing
1. Open the **Apple Home** app on an iOS/macOS device on the same local network.
2. Tap **+** → **Add Accessory** → **More options...** → **HomeSpan Smart Fan Hub**.
3. Enter your HomeSpan setup code (default `466-37-726` unless changed via HomeSpan CLI).

Full step-by-step instructions are in [docs/SOFTWARE_SETUP.md](docs/SOFTWARE_SETUP.md) and [docs/APPLE_HOME_SETUP.md](docs/APPLE_HOME_SETUP.md).

---

## Troubleshooting

Common issues (such as `ledcAttach` compilation errors on ESP32 Core v2.x, LED polarity, `INPUT_PULLUP` wiring, 2.4 GHz Wi-Fi requirements, and mDNS discovery) are covered in [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md).

---

## Project Limitations

- **LED Prototype Only**: Uses an LED on `GPIO 25` to simulate fan output; no physical fan motor or driver stage is present.
- **HomeKit Service Type**: Exposes `Service::LightBulb` rather than `Service::Fanv2` to match the LED prototype.
- **Fixed 5-Second Sleep Timer**: The sleep duration is hardcoded to `5000 ms` for demonstration purposes.
- **Basic Debounce**: Uses a `300 ms` falling-edge cooldown without full release-bounce state-machine filtering.
- **No Automated Compilation/Hardware Verification in Repo**: Firmware compilation and physical hardware testing must be performed locally with Arduino IDE and an ESP32 board.

---

## Future Improvements

- Replace the LED prototype with a properly driven DC or AC fan motor.
- Add dedicated motor driver circuitry (e.g., MOSFET/driver stage with flyback protection).
- Implement actual fan speed control and transition the HomeKit service to `Service::Fanv2`.
- Add temperature-based automation using an environmental sensor.
- Improve physical button debouncing with a full state-machine filter.
- Add configurable Sleep Timer durations (e.g., via HomeKit or HomeSpan custom characteristics).
- Expand HomeKit functionality and device state synchronization.

---

## Contributors

- **Jahajeevan V** — Project Author & Maintainer

Contributions are welcome! Please read [CONTRIBUTING.md](CONTRIBUTING.md) and [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) before submitting a pull request.

---

## License

This project is licensed under the **MIT License** — see [LICENSE](LICENSE) for details.
