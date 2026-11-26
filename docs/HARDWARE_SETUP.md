# Hardware Setup Guide

This guide covers the physical components, wiring principles, and safety considerations for building the **ESP32 Smart Home Automation** prototype.

> **Important Scope Note:** The current hardware demonstration uses an **LED** with a current-limiting resistor to represent the fan output. No physical fan motor or motor driver circuitry is included in this revision.

## Bill of Materials

| Quantity | Component | Notes |
|---|---|---|
| 1 | ESP32 Development Board | Any standard 3.3V ESP32 dev board with GPIO 25, 27, 32 exposed |
| 1 | Standard LED | Represents the fan output via PWM brightness |
| 1 | Current-Limiting Resistor | Required in series with the LED (e.g., 220 Ω – 330 Ω for 3.3V logic) |
| 2 | Momentary Push Buttons | Tactile switches for Power and Speed control |
| — | Jumper Wires & Breadboard | For prototyping connections |

## Electrical Wiring & Principles

### 1. LED Output (`GPIO 25`)
- **Anode (+)**: The longer leg of the LED (or flat-opposite side) connects to `GPIO 25` **through a current-limiting resistor**.
- **Cathode (-)**: The shorter leg (flat side of the LED rim) connects to **GND**.
- **Why the resistor is required**: ESP32 GPIO pins operate at **3.3V** and have limited output current capability. Connecting an LED directly between a GPIO pin and `GND` without a resistor can draw excessive current and damage the LED or the ESP32 pin driver.

### 2. Physical Push Buttons (`GPIO 32` & `GPIO 27`)
Both buttons are configured in firmware with `pinMode(..., INPUT_PULLUP)`:
- When **not pressed**, the ESP32's internal pull-up resistor holds the pin at `HIGH` (`3.3V`).
- When **pressed**, the button shorts the GPIO pin to `GND`, pulling it `LOW` (`0V`).
- **Wiring each button**: Connect one side of the momentary switch to the target GPIO (`GPIO 32` for Power, `GPIO 27` for Speed) and the opposite switched terminal to `GND`. No external pull-up or pull-down resistors are required.

### 3. Voltage & Safety Guidelines
- **3.3V Logic Only**: ESP32 GPIOs are **not 5V tolerant**. Never apply 5V directly to `GPIO 25`, `GPIO 27`, or `GPIO 32`.
- **Common Ground**: Ensure the LED cathode and both push-button return paths share the same `GND` reference on the ESP32 board.
- **No Inductive Loads on GPIO**: Do not connect a DC fan motor directly to `GPIO 25`. Driving a real motor requires a dedicated transistor/MOSFET or motor driver stage with flyback protection (see the Future Improvements roadmap in [README.md](../README.md)).

## Pre-HomeKit Hardware Verification

Before configuring Wi-Fi or pairing with Apple Home, you can verify your wiring using [examples/hardware-test/hardware-test.ino](../examples/hardware-test/hardware-test.ino). It tests `GPIO 25` PWM dimming and both buttons over `Serial` at `115200` baud without requiring HomeSpan.
