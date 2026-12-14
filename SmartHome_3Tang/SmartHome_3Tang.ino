#include <Arduino.h>
#include <DHT.h>
#include <WebServer.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_random.h>

#include "Config.h"
#include "Dashboard.h"

constexpr int RAIN_PIN = 4, LAUNDRY_PIN = 13, BUZZER_PIN = 14;
constexpr int SDA_PIN = 21, SCL_PIN = 22, TRIG_PIN = 23;
constexpr int BED_LED = 25, LIVING_LED = 26, GARAGE_LED = 27;
constexpr int DHT_PIN = 32, GARAGE_SERVO = 33, PIR_PIN = 35;
constexpr int ECHO_PIN = 36, GAS_PIN = 39;
constexpr uint8_t IO_ADDRESS = 0x20, IODIRA = 0x00, GPIOA = 0x12, OLATA = 0x14;
constexpr uint8_t LIVING_FAN = 0x01, BED_FAN = 0x02, FLAME_BIT = 0x04;
constexpr uint32_t STARTUP_MS = 60000; // Khóa đầu vào PIR/MQ-2 lúc khởi động demo.
constexpr uint32_t MOTION_HOLD_MS = 15000;

DHT dht(DHT_PIN, DHT11);
WebServer server(80);
char accessPassword[18];
const char* requestHeaders[] = {"X-STEM-Command"};
uint32_t startedAt, lastDht, lastRange, lastInputs, lastIoRetry;
uint32_t lastMotion, startedPlacing;
float temperature = NAN, humidity = NAN, distanceCm = NAN;
bool rainKnown, rain, gasReady, gas, pirReady, motion, sawMotion;
bool ioReady, flameKnown, flame, garageServoReady, laundryReady;
bool garageOpen, garagePositionSet, laundryIn, laundryPositionSet;
bool garageLightAuto = true, garageLightManual, garageLight, livingLight, bedLight;
uint8_t fanLatch;
uint8_t wetSamples, drySamples, nearSamples, clearSamples;

bool writeIo(uint8_t address, uint8_t value) {
  Wire.beginTransmission(IO_ADDRESS);
  Wire.write(address);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readIo(uint8_t &value) {
  Wire.beginTransmission(IO_ADDRESS);
  Wire.write(GPIOA);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(IO_ADDRESS, uint8_t(1)) != 1) return false;
  value = Wire.read();
  return true;
}

bool setActuator(int pin, int pulseUs) {
  return ledcWrite(pin, (uint32_t(pulseUs) * 16384 + 10000) / 20000);
}

bool moveLaundry(bool retract) {
  if (!laundryReady || (!retract && USE_RAIN && (!rainKnown || rain || wetSamples != 0))) return false;
  if (!setActuator(LAUNDRY_PIN, retract ? LAUNDRY_IN_US : LAUNDRY_OUT_US)) return false;
  laundryIn = retract;
  laundryPositionSet = true;
  return true;
}

bool moveGarage(bool open) {
  if (!garageServoReady || (!open && clearSamples < 3)) return false;
  if (!setActuator(GARAGE_SERVO, open ? GARAGE_OPEN_US : GARAGE_CLOSED_US)) return false;
  garageOpen = open;
  garagePositionSet = true;
  startedPlacing = millis();
  return true;
}

void sampleRange(uint32_t now) {
  if (!USE_GARAGE || now - lastRange < 120) return;
  lastRange = now;
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  const unsigned long pulse = pulseIn(ECHO_PIN, HIGH, 25000);
  const float cm = pulse / 58.0f;
  distanceCm = cm >= 2 && cm <= 400 ? cm : NAN;
  nearSamples = distanceCm <= GARAGE_OPEN_CM ? min(nearSamples + 1, 3) : 0;
  clearSamples = distanceCm >= GARAGE_CLEAR_CM ? min(clearSamples + 1, 3) : 0;
  if (nearSamples == 3 && (!garagePositionSet || !garageOpen)) moveGarage(true);
}

void sampleInputs(uint32_t now) {
  if (now - lastInputs < 50) return;
  lastInputs = now;
  if (USE_RAIN) {
    const bool wet = digitalRead(RAIN_PIN) == RAIN_ACTIVE;
    wetSamples = wet ? min(wetSamples + 1, 5) : 0;
    drySamples = !wet ? min(drySamples + 1, 5) : 0;
    if (wetSamples == 5 || drySamples == 5) {
      rainKnown = true;
      rain = wetSamples == 5;
    }
    if (rainKnown && rain && (!laundryPositionSet || !laundryIn)) moveLaundry(true);
  }

  pirReady = USE_PIR && now - startedAt >= STARTUP_MS;
  gasReady = USE_GAS && now - startedAt >= STARTUP_MS;
  motion = pirReady && digitalRead(PIR_PIN) == HIGH;
  gas = gasReady && digitalRead(GAS_PIN) == GAS_ACTIVE;
  if (motion) {
    sawMotion = true;
    lastMotion = now;
  }

  if (USE_EXPANDER) {
    if (!ioReady && now - lastIoRetry >= 1000) {
      lastIoRetry = now;
      fanLatch = 0;
      ioReady = writeIo(OLATA, 0) && writeIo(IODIRA, 0xFC);
    }
    uint8_t port = 0;
    if (ioReady) ioReady = readIo(port);
    flameKnown = USE_FLAME && ioReady;
    flame = flameKnown && (bool(port & FLAME_BIT) == (FLAME_ACTIVE == HIGH));
  }

  garageLight = garageLightAuto ? sawMotion && now - lastMotion < MOTION_HOLD_MS : garageLightManual;
  digitalWrite(GARAGE_LED, garageLight);
  digitalWrite(BUZZER_PIN, (gas || flame) && (now / 250) % 2 == 0);
}

String sensorFlag(bool known, bool state) {
  return known ? (state ? "true" : "false") : "null";
}

String measurement(float value) {
  return isfinite(value) ? String(value, 1) : "null";
}

void sendState() {
  String body;
  body.reserve(650);
  body = "{";
  body += "\"temperature\":" + measurement(temperature);
  body += ",\"humidity\":" + measurement(humidity);
  body += ",\"distance\":" + measurement(distanceCm);
  body += ",\"rain\":" + sensorFlag(rainKnown, rain);
  body += ",\"motion\":" + sensorFlag(pirReady, motion);
  body += ",\"gas\":" + sensorFlag(gasReady, gas);
  body += ",\"flame\":" + sensorFlag(flameKnown, flame);
  body += ",\"garageOpen\":" + sensorFlag(garagePositionSet, garageOpen);
  body += ",\"laundryIn\":" + sensorFlag(laundryPositionSet, laundryIn);
  body += ",\"garageReady\":" + sensorFlag(true, garageServoReady);
  body += ",\"closeReady\":" + sensorFlag(true, garageServoReady && clearSamples >= 3 && millis() - lastRange < 300 && (!garagePositionSet || millis() - startedPlacing >= 750));
  body += ",\"laundryReady\":" + sensorFlag(true, laundryReady);
  body += ",\"extendReady\":" + sensorFlag(true, laundryReady && (!USE_RAIN || (rainKnown && !rain && wetSamples == 0)));
  body += ",\"garageAuto\":" + sensorFlag(true, garageLightAuto);
  body += ",\"garageLight\":" + sensorFlag(true, garageLight);
  body += ",\"livingLight\":" + sensorFlag(true, livingLight);
  body += ",\"bedLight\":" + sensorFlag(true, bedLight);
  body += ",\"livingFan\":" + sensorFlag(ioReady, fanLatch & LIVING_FAN);
  body += ",\"bedFan\":" + sensorFlag(ioReady, fanLatch & BED_FAN);
  body += "}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", body);
}

bool authorized() {
  if (server.authenticate("stem", accessPassword)) return true;
  server.requestAuthentication(DIGEST_AUTH, "DIY STEM");
  return false;
}

void handleCommand() {
  if (!authorized()) return;
  if (server.header("X-STEM-Command") != "1") {
    server.send(403, "text/plain", "Forbidden");
    return;
  }
  const String target = server.arg("target");
  const String value = server.arg("value");
  const bool on = value == "on";
  if (target == "garageLight" && (on || value == "off" || value == "auto")) {
    garageLightAuto = value == "auto";
    garageLightManual = on;
  } else if (target == "livingLight" && (on || value == "off")) {
    digitalWrite(LIVING_LED, livingLight = on);
  } else if (target == "bedLight" && (on || value == "off")) {
    digitalWrite(BED_LED, bedLight = on);
  } else if ((target == "livingFan" || target == "bedFan") && (on || value == "off")) {
    const uint8_t mask = target == "livingFan" ? LIVING_FAN : BED_FAN;
    const uint8_t next = on ? fanLatch | mask : fanLatch & ~mask;
    if (!ioReady || !writeIo(OLATA, next)) {
      ioReady = false;
      server.send(503, "text/plain", "MCP23017 unavailable");
      return;
    }
    fanLatch = next;
  } else if (target == "laundry" && (value == "retract" || value == "extend")) {
    if (!moveLaundry(value == "retract")) {
      server.send(409, "text/plain", "Laundry unavailable or rain detected");
      return;
    }
  } else if (target == "garage" && (value == "open" || value == "close")) {
    if ((value == "close" && (millis() - lastRange >= 300 || (garagePositionSet && millis() - startedPlacing < 750))) || !moveGarage(value == "open")) {
      server.send(409, "text/plain", "Garage unavailable or distance not clear");
      return;
    }
  } else {
    server.send(400, "text/plain", "Invalid command");
    return;
  }
  server.send(204);
}

void setup() {
  Serial.begin(115200);
  startedAt = millis();
  for (const int pin : {GARAGE_LED, LIVING_LED, BED_LED, BUZZER_PIN, TRIG_PIN}) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  for (const int pin : {RAIN_PIN, PIR_PIN, ECHO_PIN, GAS_PIN}) pinMode(pin, INPUT);
  dht.begin();
  if (USE_EXPANDER) {
    Wire.begin(SDA_PIN, SCL_PIN, 100000);
    Wire.setTimeOut(25);
  }
  laundryReady = ledcAttach(LAUNDRY_PIN, 50, 14);
  garageServoReady = USE_GARAGE && ledcAttach(GARAGE_SERVO, 50, 14);

  snprintf(accessPassword, sizeof(accessPassword), "DIY-%08lx", (unsigned long)esp_random());
  WiFi.mode(WIFI_SSID[0] ? WIFI_AP_STA : WIFI_AP);
  const bool accessPoint = WiFi.softAP("DIY-STEM-Nha3Tang", accessPassword);
  Serial.printf("Web user: stem | Password: %s\n", accessPassword);
  if (accessPoint) Serial.printf("AP: DIY-STEM-Nha3Tang | http://%s\n", WiFi.softAPIP().toString().c_str());
  else Serial.println("WiFi AP startup failed");
  if (WIFI_SSID[0]) {
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
  server.collectHeaders(requestHeaders, 1);
  server.on("/", HTTP_GET, []() {
    if (authorized()) server.send_P(200, "text/html; charset=utf-8", DASHBOARD);
  });
  server.on("/api/state", HTTP_GET, []() { if (authorized()) sendState(); });
  server.on("/api/camera", HTTP_GET, []() { if (authorized()) server.send(200, "text/plain", CAMERA_URL); });
  server.on("/api/control", HTTP_POST, handleCommand);
  server.begin();
}

void loop() {
  const uint32_t now = millis();
  if (now - lastDht >= 2500) {
    lastDht = now;
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
  }
  static bool lanAnnounced = false;
  const bool lanConnected = WIFI_SSID[0] && WiFi.status() == WL_CONNECTED;
  if (lanConnected && !lanAnnounced) Serial.printf("LAN: http://%s\n", WiFi.localIP().toString().c_str());
  lanAnnounced = lanConnected;
  sampleRange(now);
  sampleInputs(now);
  server.handleClient();
}
