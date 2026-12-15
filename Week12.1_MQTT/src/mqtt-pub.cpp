#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// WiFi Configuration
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT Broker Configuration
const char* mqtt_server = "host.wokwi.internal";// Replace with laptop IP
const int mqtt_port = 1883;

// MQTT Topics
const char* topic_temp = "home/lab1/temp";
const char* topic_hum  = "home/lab1/hum";

// DHT22 Configuration
#define DHT_PIN 19
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// MQTT Objects
WiFiClient espClient;
PubSubClient mqtt(espClient);

void setup() {
  Serial.begin(115200);

  // Initialize DHT22
  dht.begin();

  // Connect WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  // Configure MQTT Broker
  mqtt.setServer(mqtt_server, mqtt_port);

  // Connect to MQTT Broker
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");

    if (mqtt.connect("ESP32_Publisher_01")) {
      Serial.println("Connected!");
    } else {
      Serial.print("Failed. State: ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void loop() {

  // Maintain MQTT connection
  if (!mqtt.connected()) {
    while (!mqtt.connected()) {
      mqtt.connect("ESP32_Publisher_01");
      delay(1000);
    }
  }

  mqtt.loop();

  // Read DHT22
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 reading failed!");
    delay(2000);
    return;
  }

  // Convert values into strings
  char tempString[10];
  char humString[10];

  dtostrf(temperature, 4, 1, tempString);
  dtostrf(humidity, 4, 1, humString);

  // Publish MQTT Messages
  mqtt.publish(topic_temp, tempString);
  mqtt.publish(topic_hum, humString);

  // Serial Monitor
  Serial.print("Temperature: ");
  Serial.println(tempString);

  Serial.print("Humidity: ");
  Serial.println(humString);

  Serial.println("----------------------");

  delay(5000);
}