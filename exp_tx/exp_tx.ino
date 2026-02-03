#include <esp_now.h>
#include <WiFi.h>

// Analog Pins
#define THROTTLE_PIN 34
#define YAW_PIN 35
#define PITCH_PIN 32
#define ROLL_PIN 33

// Switch Pin
#define SWITCH_PIN 26

// Receiver MAC Address (CHANGE THIS)
uint8_t receiverMAC[] = {0x24, 0x6F, 0x28, 0xAA, 0xBB, 0xCC};

typedef struct {
  int throttle;
  int yaw;
  int pitch;
  int roll;
  bool sw;
} ControlData;

ControlData data;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {}

void setup() {
  Serial.begin(115200);

  pinMode(SWITCH_PIN, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo;
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  esp_now_add_peer(&peerInfo);
}

void loop() {

  data.throttle = analogRead(THROTTLE_PIN);
  data.yaw = analogRead(YAW_PIN);
  data.pitch = analogRead(PITCH_PIN);
  data.roll = analogRead(ROLL_PIN);
  data.sw = digitalRead(SWITCH_PIN);

  esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));

  delay(20);   // ~50Hz update rate
}
