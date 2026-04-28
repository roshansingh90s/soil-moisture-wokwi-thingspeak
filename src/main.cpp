#include <Arduino.h>
#include <WiFi.h>
#include "ThingSpeak.h"

const int SOIL_PIN = 34;

const char* WIFI_NAME = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

WiFiClient client;

unsigned long myChannelNumber = 3359351;
const char * myWriteAPIKey = "EPC67ZX73EMOFLJX";

unsigned long lastTime = 0;
unsigned long timerDelay = 15000;

void connectWiFi() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Connecting to WiFi");
    WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
      delay(1000);
      Serial.print(".");
    }
    Serial.println();
    Serial.println("WiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  connectWiFi();
}

void loop() {
  if (millis() - lastTime >= timerDelay) {
    connectWiFi();

    int sensorValue = analogRead(SOIL_PIN);
    int moisturePercent = 100 - ((sensorValue / 4095.0) * 100);

    Serial.print("Raw ADC Value: ");
    Serial.println(sensorValue);

    Serial.print("Soil Moisture: ");
    Serial.print(moisturePercent);
    Serial.println("%");

    ThingSpeak.setField(1, moisturePercent);

    int responseCode = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

    if (responseCode == 200) {
      Serial.println("Data uploaded to ThingSpeak successfully");
    } else {
      Serial.print("Upload failed, HTTP code: ");
      Serial.println(responseCode);
    }

    Serial.println("------------------------");
    lastTime = millis();
  }
}