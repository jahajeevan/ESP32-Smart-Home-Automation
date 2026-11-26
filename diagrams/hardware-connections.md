# Hardware Connections Diagram

This diagram details the electrical connections between the ESP32 development board, the LED output prototype, and the two `INPUT_PULLUP` push buttons.

> **Note:** The current prototype uses an LED with a current-limiting resistor on `GPIO 25` to represent the fan output. No physical fan motor or motor driver is connected in this revision.

```mermaid
flowchart LR
    subgraph ESP32["ESP32 Development Board"]
        GPIO25["GPIO 25 (PWM Output)"]
        GPIO32["GPIO 32 (INPUT_PULLUP)"]
        GPIO27["GPIO 27 (INPUT_PULLUP)"]
        GND["GND (Common Ground)"]
    end

    subgraph OutputCircuit["LED Prototype Output"]
        R1["Current-Limiting Resistor"]
        LED["LED: Anode (+) -> Cathode (-)"]
    end

    subgraph Buttons["Physical Controls"]
        SW1["Power Button (Momentary Push Button)"]
        SW2["Speed Button (Momentary Push Button)"]
    end

    GPIO25 -->|"PWM Signal (0-3.3V)"| R1
    R1 -->|"Anode (+)"| LED
    LED -->|"Cathode (-)"| GND

    GPIO32 <-->|"Internal Pull-up to 3.3V"| SW1
    SW1 -->|"Pressed = LOW"| GND

    GPIO27 <-->|"Internal Pull-up to 3.3V"| SW2
    SW2 -->|"Pressed = LOW"| GND
```
