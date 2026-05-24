#include <ESP8266WiFi.h>
#include <espnow.h>
#include <SoftwareSerial.h>

SoftwareSerial sim800(D7, D8); // RX, TX

// Receiver MAC
uint8_t receiverMAC[] = {0x68, 0xC6, 0x3A, 0xF2, 0xB8, 0x17};

String smsText = "";

void onReceive(uint8_t *mac, uint8_t *incomingData, uint8_t len) {
  char message[20];
  memcpy(message, incomingData, len);
  message[len] = '\0';

  Serial.print("Reply from Receiver: ");
  Serial.println(message);
}

void setup() {

  Serial.begin(115200);
  sim800.begin(9600);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);

  esp_now_add_peer(receiverMAC, ESP_NOW_ROLE_COMBO, 1, NULL, 0);

  esp_now_register_recv_cb(onReceive);

  delay(1000);

  sim800.println("AT");
  delay(1000);

  sim800.println("AT+CMGF=1"); // SMS text mode
  delay(1000);

  sim800.println("AT+CNMI=2,2,0,0,0"); // Auto receive SMS
}

void loop() {

  if (sim800.available()) {

    char c = sim800.read();
    smsText += c;

    if (c == '\n') {

      if (smsText.indexOf("MOVE AWAY") != -1) {

        char command[] = "MOVE AWAY";

        esp_now_send(receiverMAC, (uint8_t *)command, strlen(command));

        Serial.println("Command Sent via ESP-NOW");
      }

      smsText = "";
    }
  }
}