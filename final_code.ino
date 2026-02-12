#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>

#define PIR_PIN   D5
#define RAIN_PIN  D6

const char* ssid = "DESKTOP-KABNMQI 6793";
const char* password = "5<v1J750";
const char* pushToken = "o.twzZTB1183gygBfTFa4iz3igDj0jlVNt";

unsigned long lastPush = 0;
const unsigned long cooldown = 1000; 

void sendPush(String message) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient https;

  if (https.begin(client, "https://api.pushbullet.com/v2/pushes")) {
    https.addHeader("Content-Type", "application/json");
    https.addHeader("Access-Token", pushToken);

    String payload = "{";
    payload += "\"type\":\"note\",";
    payload += "\"title\":\"Washroom Alert 🚨\",";
    payload += "\"body\":\"" + message + "\"";
    payload += "}";

    https.POST(payload);
    https.end();
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(RAIN_PIN, INPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void loop() {
  bool waterDetected = (digitalRead(RAIN_PIN) == LOW); 
  bool motionDetected = (digitalRead(PIR_PIN) == HIGH);

  if (waterDetected && millis() - lastPush > cooldown) {

    if (motionDetected) {
      sendPush("Water is leaking 🚿");
    } else {
      sendPush("Water is leaking the person is NOT IN  ⚠️");
    }

    lastPush = millis();
  }
}
