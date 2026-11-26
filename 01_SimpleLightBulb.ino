#include "HomeSpan.h"
const int LED_PIN = 25;
const int POWER_BUTTON = 32;
const int SPEED_BUTTON = 27;
SpanCharacteristic *sleepSwitch = nullptr;
struct DEV_SmartFan : Service::LightBulb {
  SpanCharacteristic *power;
  SpanCharacteristic *brightness;
  bool sleepActive = false;
  unsigned long sleepStart = 0;
  DEV_SmartFan() : Service::LightBulb() {
    power = new Characteristic::On(0);
    brightness = new Characteristic::Brightness(40);
    brightness->setRange(20, 100, 20);
ledcAttach(LED_PIN, 5000, 8);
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
    if (sleepSwitch) sleepSwitch->setVal(0);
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
if (nextSpeed > 100) nextSpeed = 20;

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
    if (sleepActive && millis() - sleepStart >= 5000) {
      sleepActive = false;
      power->setVal(0);
  if (sleepSwitch) {
    sleepSwitch->setVal(0);
  }

  setOutput(false, brightness->getVal(), "SLEEP TIMER COMPLETE");
}
  }
};
DEV_SmartFan *fan;
struct DEV_BoostMode : Service::Switch {
  SpanCharacteristic *trigger;
  bool resetPending = false;
  unsigned long triggerTime = 0;
  DEV_BoostMode() : Service::Switch() {
    trigger = new Characteristic::On(0);
  }
  boolean update() override {
    if (trigger->getNewVal()) {
      fan->boost();
      resetPending = true;
      triggerTime = millis();
    }
    return true;
  }
  void loop() override {
    if (resetPending && millis() - triggerTime > 800) {
      trigger->setVal(0);
      resetPending = false;
    }
  }
};
struct DEV_SleepTimer : Service::Switch {
  SpanCharacteristic *trigger;
  DEV_SleepTimer() : Service::Switch() {
    trigger = new Characteristic::On(0);
    sleepSwitch = trigger;
  }
  boolean update() override {
    if (trigger->getNewVal()) {
      fan->startSleep();
    } else {
      fan->cancelSleep();
      Serial.println("SLEEP TIMER CANCELLED");
    }
    return true;
  }
};
bool oldPowerButton = HIGH;
bool oldSpeedButton = HIGH;
unsigned long lastPowerPress = 0;
unsigned long lastSpeedPress = 0;
void setup() {
  Serial.begin(115200);
  pinMode(POWER_BUTTON, INPUT_PULLUP);
  pinMode(SPEED_BUTTON, INPUT_PULLUP);
  homeSpan.begin(Category::Bridges, "HomeSpan Smart Fan Hub");
  new SpanAccessory();
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Manufacturer("Student Prototype");
  new Characteristic::Model("ESP32 HomeSpan Smart Fan Hub");
  new Characteristic::FirmwareRevision("4.0");
  new SpanAccessory();
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Name("SMART FAN");
  fan = new DEV_SmartFan();
  new SpanAccessory();
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Name("BOOST MODE");
  new DEV_BoostMode();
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
      millis() - lastPowerPress > 300) {
    lastPowerPress = millis();
    fan->localPower();
  }
  if (oldSpeedButton == HIGH && speedNow == LOW &&
      millis() - lastSpeedPress > 300) {
    lastSpeedPress = millis();
    fan->localSpeed();
  }
  oldPowerButton = powerNow;
  oldSpeedButton = speedNow;
}