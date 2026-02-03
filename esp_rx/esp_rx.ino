#include <esp_now.h>
#include <WiFi.h>

// Output Pins
#define THROTTLE_OUT 4
#define YAW_OUT 19
#define PITCH_OUT 18
#define ROLL_OUT 22
#define SWITCH_OUT 2

// Buzzer
#define BUZZER_PIN 26

// PWM Setup
#define PWM_FREQ 50
#define PWM_RES 16

#define CH_THROTTLE 0
#define CH_YAW 1
#define CH_PITCH 2
#define CH_ROLL 3

unsigned long lastSignalTime = 0;
#define SIGNAL_TIMEOUT 1000   // 1 second

typedef struct {
  int throttle;
  int yaw;
  int pitch;
  int roll;
  bool sw;
} ControlData;

ControlData data;

void writePWM(int channel, int value) {
  // Map ADC (0-4095) to PWM duty
  int pwm = map(value, 0, 4095, 2000, 8000);
  ledcWrite(channel, pwm);
}

void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&data, incomingData, sizeof(data));

  lastSignalTime = millis();

  writePWM(CH_THROTTLE, data.throttle);
  writePWM(CH_YAW, data.yaw);
  writePWM(CH_PITCH, data.pitch);
  writePWM(CH_ROLL, data.roll);

  digitalWrite(SWITCH_OUT, data.sw);
}

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SWITCH_OUT, OUTPUT);

  WiFi.mode(WIFI_STA);

  // PWM Setup
  ledcSetup(CH_THROTTLE, PWM_FREQ, PWM_RES);
  ledcAttachPin(THROTTLE_OUT, CH_THROTTLE);

  ledcSetup(CH_YAW, PWM_FREQ, PWM_RES);
  ledcAttachPin(YAW_OUT, CH_YAW);

  ledcSetup(CH_PITCH, PWM_FREQ, PWM_RES);
  ledcAttachPin(PITCH_OUT, CH_PITCH);

  ledcSetup(CH_ROLL, PWM_FREQ, PWM_RES);
  ledcAttachPin(ROLL_OUT, CH_ROLL);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {

  // Failsafe Check
  if (millis() - lastSignalTime > SIGNAL_TIMEOUT) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}
