# Application Flow Diagram

This diagram shows the runtime execution flow of `SmartHomeFan.ino`, including HomeSpan polling, button debouncing, Boost Mode auto-reset (800 ms), and the non-blocking Sleep Timer (5000 ms).

```mermaid
flowchart TD
    Start(["setup(): Serial 115200, INPUT_PULLUP, homeSpan.begin()"]) --> LoopStart["loop(): homeSpan.poll()"]

    LoopStart --> CheckHomeKit{"HomeKit update()?"}
    CheckHomeKit -->|"SMART FAN"| UpdateFan["cancelSleep() -> setOutput(power, brightness)"]
    CheckHomeKit -->|"BOOST MODE ON"| TriggerBoost["fan->boost(): Power=ON, Brightness=100%, resetPending=true"]
    CheckHomeKit -->|"SLEEP TIMER ON"| StartSleep["fan->startSleep(): Power=ON, sleepActive=true, sleepStart=millis()"]
    CheckHomeKit -->|"SLEEP TIMER OFF"| CancelSleep["fan->cancelSleep(): sleepActive=false"]

    UpdateFan --> ServiceLoops
    TriggerBoost --> ServiceLoops
    StartSleep --> ServiceLoops
    CancelSleep --> ServiceLoops
    CheckHomeKit -->|"None"| ServiceLoops

    subgraph ServiceLoops["HomeSpan Service::loop() Checks"]
        CheckSleep{"sleepActive and >= 5000 ms?"}
        CheckSleep -->|"Yes"| ExpireSleep["sleepActive=false, Power=OFF, sleepSwitch=0, LED OFF"]
        CheckSleep -->|"No"| CheckBoost
        ExpireSleep --> CheckBoost

        CheckBoost{"resetPending and > 800 ms?"}
        CheckBoost -->|"Yes"| ResetBoost["trigger->setVal(0), resetPending=false (Fan stays ON)"]
        CheckBoost -->|"No"| CheckButtons
        ResetBoost --> CheckButtons
    end

    subgraph CheckButtons["Physical Button Polling (300 ms debounce)"]
        BtnPwr{"GPIO 32 falling edge?"}
        BtnPwr -->|"Yes"| LocalPwr["fan->localPower(): cancelSleep(), toggle Power"]
        BtnPwr -->|"No"| BtnSpd
        LocalPwr --> BtnSpd

        BtnSpd{"GPIO 27 falling edge?"}
        BtnSpd -->|"Yes"| LocalSpd["fan->localSpeed(): cancelSleep(), +20% (wrap 100->20), Power=ON"]
        BtnSpd -->|"No"| SaveState["Update oldPowerButton & oldSpeedButton"]
        LocalSpd --> SaveState
    end

    SaveState --> LoopStart
```
