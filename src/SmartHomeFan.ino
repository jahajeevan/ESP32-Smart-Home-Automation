#include "HomeSpan.h"

// Hardware pin assignments (ESP32)
constexpr int LED_PIN = 25;       // PWM output simulating fan motor speed via LED
constexpr int POWER_BUTTON = 32;  // Physical power toggle button (active LOW, INPUT_PULLUP)
constexpr int SPEED_BUTTON = 27;  // Physical speed cycle button (active LOW, INPUT_PULLUP)

// PWM configuration (ESP32 Arduino Core v3.x LEDC API)
constexpr int PWM_FREQ_HZ = 5000;
constexpr int PWM_RESOLUTION_BITS = 8;

// Timing constants (milliseconds)
constexpr unsigned long SLEEP_TIMER_MS = 5000;     // 5-second demonstration sleep timer
constexpr unsigned long BOOST_RESET_MS = 800;      // Auto-reset delay for Boost Mode switch
constexpr unsigned long BUTTON_DEBOUNCE_MS = 300;  // Software debounce interval

// Shared pointer to Sleep Timer characteristic so DEV_SmartFan can reset the switch
SpanCharacteristic *sleepSwitch = nullptr;

/**
 * Main smart fan service.
 * Represented as Service::LightBulb in HomeKit because the current hardware
 * prototype drives an LED via PWM (mapped to 20%-100% brightness levels).
 */
struct DEV_SmartFan : Service::LightBulb {
  SpanCharacteristic *power;
  SpanCharacteristic *brightness;

  bool sleepActive = false;
  unsigned long sleepStart = 0;

  DEV_SmartFan() : Service::LightBulb() {
    power = new Characteristic::On(0);
    brightness = new Characteristic::Brightness(40);
    brightness->setRange(20, 100, 20);  // 5 discrete speed steps: 20, 40, 60, 80, 100

    ledcAttach(LED_PIN, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
    ledcWrite(LED_PIN, 0);
  }

  void setOutput(bool isOn, int level, const char *source) {
    int duty = isOn ? map(level, 0, 100, 0, 255) : 0;
    ledcWrite(LED_PIN, duty);

    Serial.print(source);
    Serial.print(" -> FAN: ");
    Serial.print(isOn ? "ON" : "OFF");
    Serial.print(" | SPEED: ");
    Serial.println(isOn ? level / 20 : 0);
  }

  void cancelSleep() {
    sleepActive = false;
    if (sleepSwitch) {
      sleepSwitch->setVal(0);
    }
  }

  boolean update() override {
    bool newPower = power->getNewVal();
    int newBrightness = brightness->getNewVal();

    cancelSleep();
    setOutput(newPower, newBrightness, "HOME: SMART FAN");
    return true;
  }

  void localPower() {
    cancelSleep();
    power->setVal(1 - power->getVal());
    setOutput(power->getVal(), brightness->getVal(), "PHYSICAL POWER BUTTON");
  }

  void localSpeed() {
    cancelSleep();
    int nextSpeed = brightness->getVal() + 20;
    if (nextSpeed > 100) {
      nextSpeed = 20;
    }

    brightness->setVal(nextSpeed);
    power->setVal(1);
    setOutput(true, nextSpeed, "PHYSICAL SPEED BUTTON");
  }

  void boost() {
    cancelSleep();
    power->setVal(1);
    brightness->setVal(100);
    setOutput(true, 100, "BOOST MODE");
  }

  void startSleep() {
    power->setVal(1);
    sleepActive = true;
    sleepStart = millis();
    setOutput(true, brightness->getVal(), "SLEEP TIMER STARTED");
    Serial.println("LED will turn OFF after 5 seconds");
  }

  void loop() override {
    if (sleepActive && millis() - sleepStart >= SLEEP_TIMER_MS) {
      sleepActive = false;
      power->setVal(0);
      if (sleepSwitch) {
        sleepSwitch->setVal(0);
      }

      setOutput(false, brightness->getVal(), "SLEEP TIMER COMPLETE");
    }
  }
};

DEV_SmartFan *fan = nullptr;

/**
 * Momentary HomeKit switch that triggers 100% fan output (Boost Mode)
 * and automatically resets its switch state after 800 ms.
 */
struct DEV_BoostMode : Service::Switch {
  SpanCharacteristic *trigger;
  bool resetPending = false;
  unsigned long triggerTime = 0;

  DEV_BoostMode() : Service::Switch() {
    trigger = new Characteristic::On(0);
  }

  boolean update() override {
    if (trigger->getNewVal()) {
      if (fan) {
        fan->boost();
      }
      resetPending = true;
      triggerTime = millis();
    } else {
      resetPending = false;
    }
    return true;
  }

  void loop() override {
    if (resetPending && millis() - triggerTime > BOOST_RESET_MS) {
      trigger->setVal(0);
      resetPending = false;
    }
  }
};

/**
 * HomeKit switch that starts or cancels the non-blocking Sleep Timer.
 */
struct DEV_SleepTimer : Service::Switch {
  SpanCharacteristic *trigger;

  DEV_SleepTimer() : Service::Switch() {
    trigger = new Characteristic::On(0);
    sleepSwitch = trigger;
  }

  boolean update() override {
    if (trigger->getNewVal()) {
      if (fan) {
        fan->startSleep();
      }
    } else {
      if (fan) {
        fan->cancelSleep();
      }
      Serial.println("SLEEP TIMER CANCELLED");
    }
    return true;
  }
};

// Physical button state tracking
bool oldPowerButton = HIGH;
bool oldSpeedButton = HIGH;
unsigned long lastPowerPress = 0;
unsigned long lastSpeedPress = 0;

void setup() {
  Serial.begin(115200);

  pinMode(POWER_BUTTON, INPUT_PULLUP);
  pinMode(SPEED_BUTTON, INPUT_PULLUP);

  homeSpan.begin(Category::Bridges, "HomeSpan Smart Fan Hub");

  // Bridge Accessory
  new SpanAccessory();
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Manufacturer("Student Prototype");
  new Characteristic::Model("ESP32 HomeSpan Smart Fan Hub");
  new Characteristic::FirmwareRevision("4.0");

  // Smart Fan Accessory (LED prototype)
  new SpanAccessory();
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Name("SMART FAN");
  fan = new DEV_SmartFan();

  // Boost Mode Switch Accessory
  new SpanAccessory();
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Name("BOOST MODE");
  new DEV_BoostMode();

  // Sleep Timer Switch Accessory
  new SpanAccessory();
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Name("SLEEP TIMER");
  new DEV_SleepTimer();

  Serial.println("SMART HOME FAN HUB READY");
}

void loop() {
  homeSpan.poll();

  bool powerNow = digitalRead(POWER_BUTTON);
  bool speedNow = digitalRead(SPEED_BUTTON);

  if (oldPowerButton == HIGH && powerNow == LOW &&
      millis() - lastPowerPress > BUTTON_DEBOUNCE_MS) {
    lastPowerPress = millis();
    fan->localPower();
  }

  if (oldSpeedButton == HIGH && speedNow == LOW &&
      millis() - lastSpeedPress > BUTTON_DEBOUNCE_MS) {
    lastSpeedPress = millis();
    fan->localSpeed();
  }

  oldPowerButton = powerNow;
  oldSpeedButton = speedNow;
}
