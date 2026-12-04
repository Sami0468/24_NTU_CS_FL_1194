
#include <Arduino.h>
#include <WiFi.h>

// Mobile Hotspot Credentials
const char* WIFI_SSID = "O";
const char* WIFI_PASSWORD = "12345678910";

unsigned long lastReconnect = 0;

void printNetworkInfo() {

  Serial.println("\n==============================");
  Serial.println("WiFi Connected Successfully!");
  Serial.println("==============================");

  Serial.print("Connected WiFi: ");
  Serial.println(WiFi.SSID());

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());

  Serial.print("Subnet Mask: ");
  Serial.println(WiFi.subnetMask());

  Serial.print("Signal Strength: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");

  Serial.println("==============================");
}

void connectWiFi() {

  Serial.println("\nConnecting to Mobile Hotspot...");

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 40) {

    Serial.print(".");
    delay(500);
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {

    printNetworkInfo();

  } else {

    Serial.println("\nConnection Failed!");

    Serial.print("WiFi Status: ");
    Serial.println(WiFi.status());

    Serial.println("Check Hotspot Name and Password.");
  }
}

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println("\nESP32 Starting...");

  connectWiFi();
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {

    if (millis() - lastReconnect >= 10000) {

      Serial.println("\nWiFi Disconnected!");
      Serial.println("Trying to reconnect...");

      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

      lastReconnect = millis();
    }
  }

  delay(1000);
}
