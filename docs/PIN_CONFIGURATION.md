# Pin Configuration Reference

This document summarizes the ESP32 GPIO assignments defined in `src/SmartHomeFan.ino`.

## GPIO Mapping Table

| Component | ESP32 GPIO | Direction / Mode | Active State | Electrical Notes |
|---|---|---|---|---|
| **LED Output (Fan Prototype)** | `GPIO 25` | `OUTPUT` (LEDC PWM, 5 kHz, 8-bit) | Active `HIGH` (PWM `0–255`) | Connect anode (+) via current-limiting resistor; cathode (-) to `GND`. |
| **Power Button** | `GPIO 32` | `INPUT_PULLUP` | Active `LOW` (Pressed = `GND`) | Connect momentary switch between `GPIO 32` and `GND`. |
| **Speed Button** | `GPIO 27` | `INPUT_PULLUP` | Active `LOW` (Pressed = `GND`) | Connect momentary switch between `GPIO 27` and `GND`. |
| **Common Ground** | `GND` | Reference (`0V`) | — | Shared return for LED cathode and both push buttons. |

## Pin Selection Notes

- **`GPIO 25`**: Standard ESP32 output-capable pin supporting LEDC PWM hardware channels.
- **`GPIO 32` & `GPIO 27`**: Both support internal pull-up resistors (`INPUT_PULLUP`) and are safe for general digital input without interfering with ESP32 boot strapping modes (`GPIO 0`, `GPIO 2`, `GPIO 12`, `GPIO 15`).
- **3.3V Logic**: All GPIOs operate at 3.3V maximum. Do not apply 5V signals to any pin.
