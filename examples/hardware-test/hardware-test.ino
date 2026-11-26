/*
 * Hardware Verification Test Sketch
 * --------------------------------
 * Tests the ESP32 LED PWM output (GPIO 25) and physical push buttons
 * (GPIO 32 Power, GPIO 27 Speed) independently of HomeSpan and Wi-Fi.
 *
 * Requires ESP32 Arduino Core v3.x (uses ledcAttach / ledcWrite).
 */

constexpr int LED_PIN = 25;
constexpr int POWER_BUTTON = 32;
constexpr int SPEED_BUTTON = 27;

constexpr int PWM_FREQ_HZ = 5000;
constexpr int PWM_RESOLUTION_BITS = 8;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 300;

bool isOn = false;
int speedLevel = 40;  // 20, 40, 60, 80, 100

bool oldPowerButton = HIGH;
bool oldSpeedButton = HIGH;
unsigned long lastPowerPress = 0;
unsigned long lastSpeedPress = 0;

void applyOutput() {
  int duty = isOn ? map(speedLevel, 0, 100, 0, 255) : 0;
  ledcWrite(LED_PIN, duty);
  Serial.print("LED: ");
  Serial.print(isOn ? "ON" : "OFF");
  Serial.print(" | Level: ");
  Serial.print(speedLevel);
  Serial.print("% | PWM Duty: ");
  Serial.println(duty);
}

void setup() {
  Serial.begin(115200);
  pinMode(POWER_BUTTON, INPUT_PULLUP);
  pinMode(SPEED_BUTTON, INPUT_PULLUP);

  ledcAttach(LED_PIN, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
  ledcWrite(LED_PIN, 0);

  Serial.println("Hardware Test Ready.");
  Serial.println("Press GPIO 32 (Power) to toggle LED, GPIO 27 (Speed) to cycle 20%-100%.");
}

void loop() {
  bool powerNow = digitalRead(POWER_BUTTON);
  bool speedNow = digitalRead(SPEED_BUTTON);

  if (oldPowerButton == HIGH && powerNow == LOW &&
      millis() - lastPowerPress > BUTTON_DEBOUNCE_MS) {
    lastPowerPress = millis();
    isOn = !isOn;
    applyOutput();
  }

  if (oldSpeedButton == HIGH && speedNow == LOW &&
      millis() - lastSpeedPress > BUTTON_DEBOUNCE_MS) {
    lastSpeedPress = millis();
    speedLevel += 20;
    if (speedLevel > 100) {
      speedLevel = 20;
    }
    isOn = true;
    applyOutput();
  }

  oldPowerButton = powerNow;
  oldSpeedButton = speedNow;
}
