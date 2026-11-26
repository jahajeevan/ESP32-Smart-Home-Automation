# System Architecture Diagram

This diagram illustrates the end-to-end architecture of the **ESP32 Smart Home Automation** prototype, from Apple Home / Siri and physical push buttons down to the HomeSpan bridge accessories and ESP32 hardware peripherals.

```mermaid
flowchart LR
    subgraph UserInterfaces["User Interfaces"]
        AppleHome["Apple Home App (iOS / macOS)"]
        Siri["Siri Voice Control"]
        BtnPower["Physical Power Button (GPIO 32)"]
        BtnSpeed["Physical Speed Button (GPIO 27)"]
    end

    subgraph ESP32["ESP32 Microcontroller"]
        subgraph HomeSpanBridge["HomeSpan Bridge: HomeSpan Smart Fan Hub"]
            AccBridge["Accessory 1: Bridge Info (Category::Bridges)"]
            AccFan["Accessory 2: SMART FAN (DEV_SmartFan / Service::LightBulb)"]
            AccBoost["Accessory 3: BOOST MODE (DEV_BoostMode / Service::Switch)"]
            AccSleep["Accessory 4: SLEEP TIMER (DEV_SleepTimer / Service::Switch)"]
        end

        LEDC["ESP32 LEDC PWM (5 kHz, 8-bit, GPIO 25)"]
        Poll["loop(): homeSpan.poll() + Button Debounce (300 ms)"]
    end

    subgraph OutputStage["Prototype Output Stage"]
        Resistor["Current-Limiting Resistor"]
        LED["LED Output (Fan Prototype)"]
    end

    AppleHome <-->|"Wi-Fi / HomeKit HAP"| HomeSpanBridge
    Siri <-->|"Apple Home Ecosystem"| AppleHome
    BtnPower -->|"INPUT_PULLUP (Active LOW)"| Poll
    BtnSpeed -->|"INPUT_PULLUP (Active LOW)"| Poll
    Poll -->|"localPower() / localSpeed()"| AccFan
    AccBoost -->|"boost()"| AccFan
    AccSleep -->|"startSleep() / cancelSleep()"| AccFan
    AccFan -->|"ledcWrite(25, duty)"| LEDC
    LEDC --> Resistor --> LED
```
