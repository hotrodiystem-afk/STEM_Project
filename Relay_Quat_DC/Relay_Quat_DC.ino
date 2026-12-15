#include <Arduino.h>
#include <driver/gpio.h>

constexpr uint8_t BUTTON_PIN = 16;  // BUTTON 1 trên bo STEM, nhấn xuống GND.
constexpr uint8_t RELAY_PIN = 23;
constexpr bool RELAY_ACTIVE_LOW = true;  // true: nối thẳng IN1. false: qua NPN.
constexpr uint8_t RELAY_ON_LEVEL = RELAY_ACTIVE_LOW ? LOW : HIGH;
constexpr uint8_t RELAY_OFF_LEVEL = RELAY_ACTIVE_LOW ? HIGH : LOW;
constexpr uint32_t DEBOUNCE_MS = 35;

bool fanOn = false;
int lastReading = HIGH;
int stableButton = HIGH;
uint32_t lastChange = 0;

void setup() {
  // Nạp trước mức tắt vào GPIO rồi mới bật đầu ra, tránh xung ngắn khi setup().
  gpio_set_level(static_cast<gpio_num_t>(RELAY_PIN), RELAY_OFF_LEVEL);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  const uint32_t now = millis();
  const int reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {
    lastReading = reading;
    lastChange = now;
  }

  if (reading != stableButton && now - lastChange >= DEBOUNCE_MS) {
    stableButton = reading;
    if (stableButton == LOW) {
      fanOn = !fanOn;
      digitalWrite(RELAY_PIN, fanOn ? RELAY_ON_LEVEL : RELAY_OFF_LEVEL);
    }
  }
}
