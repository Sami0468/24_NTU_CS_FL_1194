#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi Configuration
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT Broker
const char* mqtt_server = "host.wokwi.internal";
const int mqtt_port = 1883;

// MQTT Topics
const char* topic_temp = "home/lab1/temp";
const char* topic_hum  = "home/lab1/hum";

// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

// MQTT Objects
WiFiClient espClient;
PubSubClient mqtt(espClient);

// Sensor values
String temperature = "--";
String humidity = "--";

// Display Function
void updateDisplay() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(10, 0);
  display.println("MQTT IoT MONITOR");

  display.drawLine(0, 14, 128, 14, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(5, 23);
  display.print("Temperature:");

  display.setTextSize(2);
  display.setCursor(5, 34);
  display.print(temperature);
  display.print(" C");

  display.setTextSize(1);
  display.setCursor(5, 54);
  display.print("Humidity: ");
  display.print(humidity);
  display.print(" %");

  display.display();
}

// MQTT Callback
void callback(char* topic, byte* payload, unsigned int length) {

  String message = "";

  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Topic: ");
  Serial.println(topic);

  Serial.print("Message: ");
  Serial.println(message);

  if (strcmp(topic, topic_temp) == 0) {
    temperature = message;
  }

  if (strcmp(topic, topic_hum) == 0) {
    humidity = message;
  }

  updateDisplay();
}

// WiFi Connection
void connectWiFi() {

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

// MQTT Connection
void connectMQTT() {

  while (!mqtt.connected()) {

    Serial.print("Connecting to MQTT...");

    if (mqtt.connect("ESP32_Subscriber_01")) {

      Serial.println("Connected!");

      mqtt.subscribe(topic_temp);
      mqtt.subscribe(topic_hum);

      Serial.println("Subscribed to topics!");

    } else {

      Serial.print("Failed. State: ");
      Serial.println(mqtt.state());

      delay(2000);
    }
  }
}

void setup() {

  Serial.begin(115200);

  // Initialize OLED
  Wire.begin(21, 22);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {

    Serial.println("OLED initialization failed!");
    while (true);
  }

  updateDisplay();

  // Connect WiFi
  connectWiFi();

  // Configure MQTT
  mqtt.setServer(mqtt_server, mqtt_port);
  mqtt.setCallback(callback);

  // Connect MQTT
  connectMQTT();
}

void loop() {

  if (!mqtt.connected()) {
    connectMQTT();
  }

  // Process incoming MQTT messages
  mqtt.loop();
}