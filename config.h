#pragma once
// GPIO34/35 are input-only and have no internal pull-up/down resistors.
#define SENSOR_A_PIN 34
#define SENSOR_B_PIN 35
#define SENSOR_A_ACTIVE_LOW true
#define SENSOR_B_ACTIVE_LOW true
#define GATE_A_PIN 18
#define GATE_B_PIN 19
#define BUZZER_PIN 25

// Calibrate angles mechanically for your tabletop model before attaching linkages.
#define GATE_A_OPEN_DEG 90
#define GATE_A_CLOSED_DEG 0
#define GATE_B_OPEN_DEG 90
#define GATE_B_CLOSED_DEG 0
#define SERVO_MIN_US 500
#define SERVO_MAX_US 2400
#define SERVO_STEP_INTERVAL_MS 20
#define SENSOR_DEBOUNCE_MS 40
#define PASSAGE_TIMEOUT_MS 30000UL
#define CLEAR_CONFIRM_MS 1500UL

#define WIFI_ENABLED 1
#define WIFI_SSID "CHANGE_ME"
#define WIFI_PASSWORD "CHANGE_ME"
#define DEVICE_NAME "Crossing prototype"

// Enable only after adding a valid IFTTT Webhooks key and CA certificate.
#define EMAIL_ALERTS_ENABLED 0
#define IFTTT_EVENT_NAME "crossing_fault"
#define IFTTT_WEBHOOK_KEY ""
#define ALERT_RETRY_MS 60000UL
#define IFTTT_ROOT_CA ""
