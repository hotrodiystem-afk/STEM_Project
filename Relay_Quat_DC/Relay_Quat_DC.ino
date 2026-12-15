#include <Arduino.h>

constexpr uint8_t BUTTON_PIN = 16;  // BUTTON 1 trên bo STEM
constexpr uint8_t RELAY_PIN = 23;   // Điều khiển IN1 qua transistor NPN
constexpr uint32_t DEBOUNCE_MS = 35;

bool fanOn = false;
int lastReading = HIGH;
int stableButton = HIGH;
uint32_t lastChange = 0;

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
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
      // HIGH làm transistor dẫn, kéo IN1 xuống LOW để đóng rơ-le.
      digitalWrite(RELAY_PIN, fanOn ? HIGH : LOW);
    }
  }
}
