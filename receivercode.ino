#include <ESP8266WiFi.h>
extern "C" {
  #include <espnow.h>
}

typedef struct message {
  int value;
} message;

int receivedValues[10];
int receiveCount = 0;

void onReceive(uint8_t *mac, uint8_t *data, uint8_t len) {
  if (receiveCount < 10) {
    message incoming;
    memcpy(&incoming, data, sizeof(incoming));

    receivedValues[receiveCount] = incoming.value;

    Serial.print("Received ");
    Serial.print(receiveCount);
    Serial.print(": ");
    Serial.println(incoming.value);

    receiveCount++;

    if (receiveCount == 10) {
      Serial.println("---- ALL VALUES RECEIVED ----");
      for (int i = 0; i < 10; i++) {
        Serial.print("Value ");
        Serial.print(i);
        Serial.print(": ");
        Serial.println(receivedValues[i]);
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(onReceive);

  Serial.println("Receiver ready");
}

void loop() {}
