#include <Arduino.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "config.h"

// Tabletop demonstration firmware only. Not suitable for railway operation.
Servo gateA, gateB;
enum class State : uint8_t { OPEN_IDLE, CLOSING, WAIT_SECOND, WAIT_CLEAR, OPENING, FAULT };
State state = State::OPEN_IDLE;

struct DebouncedInput {
  uint8_t pin; bool activeLow; bool rawActive = false; bool stableActive = false; uint32_t changedAt = 0;
  bool readActive() const { return digitalRead(pin) == (activeLow ? LOW : HIGH); }
  void begin() { pinMode(pin, INPUT); rawActive = stableActive = readActive(); changedAt = millis(); }
  void update(uint32_t now) {
    bool v = readActive();
    if (v != rawActive) { rawActive = v; changedAt = now; }
    if (rawActive != stableActive && (uint32_t)(now - changedAt) >= SENSOR_DEBOUNCE_MS) stableActive = rawActive;
  }
};
DebouncedInput sensorA{SENSOR_A_PIN, SENSOR_A_ACTIVE_LOW}, sensorB{SENSOR_B_PIN, SENSOR_B_ACTIVE_LOW};
int angleA = GATE_A_OPEN_DEG, angleB = GATE_B_OPEN_DEG;
int targetA = GATE_A_OPEN_DEG, targetB = GATE_B_OPEN_DEG;
uint32_t lastServoStep = 0, stateSince = 0, clearSince = 0, lastFaultAlert = 0;
bool faultAlertPending = false;
String faultReason;

void setState(State s, uint32_t now) { state = s; stateSince = now; }
void commandGates(bool closed) {
  targetA = closed ? GATE_A_CLOSED_DEG : GATE_A_OPEN_DEG;
  targetB = closed ? GATE_B_CLOSED_DEG : GATE_B_OPEN_DEG;
}
void startFault(const String &reason, uint32_t now) {
  faultReason = reason; commandGates(true); setState(State::FAULT, now);
  faultAlertPending = true; digitalWrite(BUZZER_PIN, HIGH);
  Serial.printf("FAULT: %s\n", reason.c_str());
}

// IFTTT Webhooks -> applet sends the email. Configure a valid CA cert before enabling.
bool sendFaultEmail() {
#if EMAIL_ALERTS_ENABLED
  if (!WiFi.isConnected() || strlen(IFTTT_WEBHOOK_KEY) == 0) return false;
  WiFiClientSecure client; client.setCACert(IFTTT_ROOT_CA); client.setTimeout(4000);
  if (!client.connect("maker.ifttt.com", 443)) return false;
  String body = String("{\"value1\":\"") + DEVICE_NAME + "\",\"value2\":\"" + faultReason + "\",\"value3\":\"Gates commanded closed; no position feedback\"}";
  String path = String("/trigger/") + IFTTT_EVENT_NAME + "/with/key/" + IFTTT_WEBHOOK_KEY;
  client.printf("POST %s HTTP/1.1\r\nHost: maker.ifttt.com\r\nContent-Type: application/json\r\nConnection: close\r\nContent-Length: %u\r\n\r\n%s", path.c_str(), (unsigned)body.length(), body.c_str());
  String response = client.readStringUntil('\n');
  client.stop();
  bool accepted = response.indexOf("200") >= 0 || response.indexOf("204") >= 0;
  Serial.printf("Email webhook HTTP response: %s", response.c_str());
  return accepted;
#else
  return false;
#endif
}

void tickServos(uint32_t now) {
  if ((uint32_t)(now - lastServoStep) < SERVO_STEP_INTERVAL_MS) return;
  lastServoStep = now;
  if (angleA < targetA) ++angleA; else if (angleA > targetA) --angleA;
  if (angleB < targetB) ++angleB; else if (angleB > targetB) --angleB;
  gateA.write(angleA); gateB.write(angleB);
  if (state == State::CLOSING && angleA == targetA && angleB == targetB) setState(State::WAIT_SECOND, now);
  if (state == State::OPENING && angleA == targetA && angleB == targetB) setState(State::OPEN_IDLE, now);
}

void setup() {
  Serial.begin(115200); pinMode(BUZZER_PIN, OUTPUT); digitalWrite(BUZZER_PIN, LOW);
  sensorA.begin(); sensorB.begin();
  gateA.setPeriodHertz(50); gateB.setPeriodHertz(50);
  gateA.attach(GATE_A_PIN, SERVO_MIN_US, SERVO_MAX_US); gateB.attach(GATE_B_PIN, SERVO_MIN_US, SERVO_MAX_US);
  gateA.write(angleA); gateB.write(angleB);
  WiFi.mode(WIFI_STA);
#if WIFI_ENABLED
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
#endif
  stateSince = millis();
  Serial.println("Crossing prototype only. Not railway-safe.");
  Serial.printf("Sensor polarity: A=%s, B=%s (LOW active by default).\n", SENSOR_A_ACTIVE_LOW ? "active-low" : "active-high", SENSOR_B_ACTIVE_LOW ? "active-low" : "active-high");
}

void loop() {
  uint32_t now = millis(); sensorA.update(now); sensorB.update(now); tickServos(now);
  // Either sensor can be first, so approach direction is not hard-coded.
  if (state == State::OPEN_IDLE && (sensorA.stableActive || sensorB.stableActive)) {
    commandGates(true); digitalWrite(BUZZER_PIN, HIGH); clearSince = 0;
    setState(State::CLOSING, now); Serial.println("Detection; closing both gates.");
  }
  if (state == State::WAIT_SECOND) {
    if (sensorA.stableActive && sensorB.stableActive) setState(State::WAIT_CLEAR, now);
    else if ((uint32_t)(now - stateSince) > PASSAGE_TIMEOUT_MS) startFault("Second sensor was not reached before timeout", now);
  }
  if (state == State::WAIT_CLEAR) {
    if (sensorA.stableActive || sensorB.stableActive) clearSince = 0;
    else if (clearSince == 0) clearSince = now;
    else if ((uint32_t)(now - clearSince) >= CLEAR_CONFIRM_MS) {
      digitalWrite(BUZZER_PIN, LOW); commandGates(false); setState(State::OPENING, now);
      Serial.println("Both sensors clear; opening after confirmation.");
    }
  }
  if (state == State::FAULT) {
    // Ambiguous sequence: keep gates commanded closed until reset/manual inspection.
    digitalWrite(BUZZER_PIN, ((now / 400) % 2) ? HIGH : LOW);
    if (faultAlertPending && (lastFaultAlert == 0 || (uint32_t)(now - lastFaultAlert) > ALERT_RETRY_MS)) {
      if (sendFaultEmail()) { lastFaultAlert = now; faultAlertPending = false; }
      else { lastFaultAlert = now; }
    }
  }
  delay(1);
}
