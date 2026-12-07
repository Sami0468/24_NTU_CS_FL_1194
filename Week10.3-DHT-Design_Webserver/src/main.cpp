
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// 1. WIFI CONFIGURATION
// ==========================================

const char* ssid = "Wokwi-GUEST";
const char* password = "";


// ==========================================
// 2. DHT22 CONFIGURATION
// ==========================================

#define DHT_PIN 19
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);


// ==========================================
// 3. OLED CONFIGURATION
// ==========================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);


// ==========================================
// 4. WEB SERVER
// ==========================================

WebServer server(80);


// ==========================================
// 5. SENSOR VARIABLES
// ==========================================

float temperature = 0;
float humidity = 0;

bool sensorValid = false;

unsigned long previousMillis = 0;
const long interval = 2000;


// ==========================================
// 6. PROFESSIONAL WEB DASHBOARD
// ==========================================

const char INDEX_HTML[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="en">

<head>

<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>ESP32 IoT Monitor Pro</title>

<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>

<style>

@import url('https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700;800&display=swap');

:root {
    --bg: #080e1b;
    --panel: #111b2d;
    --text: #f1f5f9;
    --muted: #8795aa;
    --cyan: #22d3ee;
    --blue: #638bff;
    --green: #22c55e;
    --border: rgba(148,163,184,.13);
}

* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
}

body {
    font-family: Inter, sans-serif;
    background: var(--bg);
    color: var(--text);
    min-height: 100vh;
    padding: 30px;
}

.container {
    max-width: 1250px;
    margin: auto;
}

header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    flex-wrap: wrap;
    gap: 20px;
    margin-bottom: 35px;
}

.brand {
    display: flex;
    align-items: center;
    gap: 14px;
}

.logo {
    width: 52px;
    height: 52px;
    border-radius: 15px;
    background: linear-gradient(135deg,#0891b2,#6366f1);
    display: grid;
    place-items: center;
    font-size: 27px;
}

.brand h1 {
    font-size: 23px;
    font-weight: 800;
}

.brand p {
    color: var(--muted);
    font-size: 11px;
    margin-top: 5px;
}

.connection {
    display: flex;
    align-items: center;
    gap: 10px;
    background: var(--panel);
    border: 1px solid var(--border);
    padding: 12px 18px;
    border-radius: 30px;
    font-size: 12px;
    color: var(--muted);
}

.dot {
    width: 9px;
    height: 9px;
    border-radius: 50%;
    background: #ef4444;
}

.dot.online {
    background: var(--green);
    box-shadow: 0 0 12px var(--green);
}

.welcome {
    margin-bottom: 25px;
}

.welcome h2 {
    font-size: 25px;
    margin-bottom: 8px;
}

.welcome p {
    color: var(--muted);
    font-size: 13px;
}

.cards {
    display: grid;
    grid-template-columns: repeat(2,minmax(0,1fr));
    gap: 22px;
    margin-bottom: 25px;
}

.card {
    background: linear-gradient(145deg,#111b2d,#0e1728);
    border: 1px solid var(--border);
    border-radius: 20px;
    padding: 25px;
    position: relative;
    overflow: hidden;
}

.card-heading {
    display: flex;
    justify-content: space-between;
    align-items: center;
}

.card-heading h3 {
    font-size: 15px;
}

.icon {
    width: 42px;
    height: 42px;
    display: grid;
    place-items: center;
    border-radius: 12px;
    font-size: 21px;
    background: #22d3ee16;
}

.gauge-area {
    display: flex;
    align-items: center;
    justify-content: center;
    padding: 28px 0 20px;
}

.gauge {
    width: 165px;
    height: 165px;
    border-radius: 50%;
    display: grid;
    place-items: center;
    background: conic-gradient(
        var(--gauge-color) var(--progress),
        #263449 0deg
    );
    position: relative;
    transition: background .5s;
}

.gauge::before {
    content: "";
    position: absolute;
    inset: 11px;
    background: #101a2b;
    border-radius: 50%;
}

.gauge-content {
    position: relative;
    text-align: center;
}

.gauge-value {
    font-size: 32px;
    font-weight: 800;
}

.gauge-unit {
    font-size: 14px;
    color: var(--muted);
}

.gauge-label {
    color: var(--muted);
    font-size: 10px;
    margin-top: 7px;
}

.card-footer {
    display: flex;
    justify-content: space-between;
    border-top: 1px solid var(--border);
    padding-top: 18px;
}

.footer-item span {
    display: block;
    font-size: 11px;
    color: var(--muted);
    margin-bottom: 7px;
}

.footer-item strong {
    font-size: 12px;
}

.bottom-grid {
    display: grid;
    grid-template-columns: 1.7fr 1fr;
    gap: 22px;
}

.panel {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 20px;
    padding: 24px;
    min-width: 0;
}

.panel-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    margin-bottom: 25px;
}

.panel-header h3 {
    font-size: 15px;
}

.live-label {
    color: var(--green);
    font-size: 11px;
    background: #22c55e15;
    padding: 7px 11px;
    border-radius: 20px;
}

.chart-box {
    height: 240px;
    position: relative;
}

.info-row {
    display: flex;
    justify-content: space-between;
    padding: 16px 0;
    border-bottom: 1px solid var(--border);
    font-size: 12px;
}

.info-row span {
    color: var(--muted);
}

.status-text {
    color: #f87171;
}

.status-text.online {
    color: var(--green);
}

.refresh-btn {
    margin-top: 20px;
    width: 100%;
    border: none;
    padding: 13px;
    border-radius: 11px;
    background: linear-gradient(90deg,#0891b2,#4f70ec);
    color: white;
    font-size: 13px;
    font-weight: 700;
    cursor: pointer;
}

.refresh-btn:hover {
    opacity: .85;
}

footer {
    text-align: center;
    color: var(--muted);
    font-size: 11px;
    padding: 30px 0 5px;
}

@media(max-width:800px) {
    .bottom-grid {
        grid-template-columns: 1fr;
    }
}

@media(max-width:550px) {
    body {
        padding: 15px;
    }

    .cards {
        grid-template-columns: 1fr;
    }

    .gauge {
        width: 145px;
        height: 145px;
    }

    .brand h1 {
        font-size: 19px;
    }
}

</style>
</head>

<body>

<div class="container">

<header>

    <div class="brand">

        <div class="logo">⌁</div>

        <div>
            <h1>IoT Monitor<span style="color:#22d3ee">.</span></h1>
            <p>ESP32 SMART ENVIRONMENT SYSTEM</p>
        </div>

    </div>

    <div class="connection">
        <div class="dot" id="connectionDot"></div>
        <span id="connectionText">Connecting...</span>
    </div>

</header>


<section class="welcome">

    <h2>Environmental Overview</h2>

    <p>
        Monitor your environment through real-time sensor measurements.
    </p>

</section>


<section class="cards">


<!-- TEMPERATURE CARD -->

<div class="card">

    <div class="card-heading">

        <h3>Temperature</h3>

        <div class="icon">🌡️</div>

    </div>

    <div class="gauge-area">

        <div class="gauge"
             id="tempGauge"
             style="--gauge-color:#22d3ee;--progress:0deg">

            <div class="gauge-content">

                <span class="gauge-value" id="temperature">--</span>
                <span class="gauge-unit">°C</span>

                <div class="gauge-label">
                    CURRENT TEMPERATURE
                </div>

            </div>

        </div>

    </div>

    <div class="card-footer">

        <div class="footer-item">
            <span>Sensor</span>
            <strong>DHT22</strong>
        </div>

        <div class="footer-item">
            <span>Unit</span>
            <strong>Celsius</strong>
        </div>

        <div class="footer-item">
            <span>Range</span>
            <strong>-40 to 80°C</strong>
        </div>

    </div>

</div>


<!-- HUMIDITY CARD -->

<div class="card">

    <div class="card-heading">

        <h3>Humidity</h3>

        <div class="icon">💧</div>

    </div>

    <div class="gauge-area">

        <div class="gauge"
             id="humidityGauge"
             style="--gauge-color:#638bff;--progress:0deg">

            <div class="gauge-content">

                <span class="gauge-value" id="humidity">--</span>
                <span class="gauge-unit">%</span>

                <div class="gauge-label">
                    AIR HUMIDITY
                </div>

            </div>

        </div>

    </div>

    <div class="card-footer">

        <div class="footer-item">
            <span>Sensor</span>
            <strong>DHT22</strong>
        </div>

        <div class="footer-item">
            <span>Unit</span>
            <strong>Percentage</strong>
        </div>

        <div class="footer-item">
            <span>Range</span>
            <strong>0 to 100%</strong>
        </div>

    </div>

</div>

</section>


<!-- ANALYTICS AND DEVICE INFORMATION -->

<section class="bottom-grid">

    <div class="panel">

        <div class="panel-header">

            <h3>Live Sensor Analytics</h3>

            <span class="live-label">● LIVE DATA</span>

        </div>

        <div class="chart-box">
            <canvas id="sensorChart"></canvas>
        </div>

    </div>


    <div class="panel">

        <div class="panel-header">

            <h3>Device Information</h3>

            <span>⚙️</span>

        </div>

        <div class="info-row">
            <span>Device</span>
            <strong>ESP32</strong>
        </div>

        <div class="info-row">
            <span>Sensor</span>
            <strong>DHT22</strong>
        </div>

        <div class="info-row">
            <span>Connection</span>
            <strong class="status-text" id="deviceStatus">Offline</strong>
        </div>

        <div class="info-row">
            <span>Last Updated</span>
            <strong id="lastUpdated">Never</strong>
        </div>

        <div class="info-row">
            <span>Data Interval</span>
            <strong>2 Seconds</strong>
        </div>

        <button class="refresh-btn" onclick="getSensorData()">
            ↻ Refresh Sensor Data
        </button>

    </div>

</section>


<footer>
    ESP32 IoT Monitor Pro · Powered by DHT22 Sensor
    <br><br>
    Real-Time Environmental Monitoring System
</footer>

</div>


<script>

// Chart Configuration

const sensorChart = new Chart(
    document.getElementById("sensorChart"),
    {
        type: "line",

        data: {
            labels: [],

            datasets: [

                {
                    label: "Temperature (°C)",
                    data: [],
                    borderColor: "#22d3ee",
                    backgroundColor: "rgba(34,211,238,.10)",
                    fill: true,
                    tension: 0.4
                },

                {
                    label: "Humidity (%)",
                    data: [],
                    borderColor: "#818cf8",
                    backgroundColor: "rgba(129,140,248,.08)",
                    fill: true,
                    tension: 0.4
                }

            ]
        },

        options: {
            responsive: true,
            maintainAspectRatio: false,

            plugins: {
                legend: {
                    labels: {
                        color: "#aab8cc",
                        usePointStyle: true
                    }
                }
            },

            scales: {
                x: {
                    ticks: { color: "#8795aa" },
                    grid: { color: "rgba(148,163,184,.08)" }
                },

                y: {
                    ticks: { color: "#8795aa" },
                    grid: { color: "rgba(148,163,184,.08)" }
                }
            }
        }
    }
);


// Gauge Update Function

function updateGauge(id, value, max) {

    let percentage = Math.max(
        0,
        Math.min(value / max, 1)
    );

    let degrees = percentage * 360;

    document.getElementById(id)
        .style.setProperty(
            "--progress",
            degrees + "deg"
        );
}


// Update Dashboard

function updateDashboard(temp, hum) {

    document.getElementById("temperature")
        .textContent = temp.toFixed(1);

    document.getElementById("humidity")
        .textContent = hum.toFixed(1);


    // Update gauges

    updateGauge("tempGauge", temp + 40, 120);

    updateGauge("humidityGauge", hum, 100);


    // Update timestamp

    document.getElementById("lastUpdated")
        .textContent = new Date().toLocaleTimeString();


    // Connection status

    document.getElementById("connectionDot")
        .classList.add("online");

    document.getElementById("connectionText")
        .textContent = "ESP32 Connected";

    document.getElementById("deviceStatus")
        .textContent = "Online";

    document.getElementById("deviceStatus")
        .classList.add("online");


    // Update chart

    sensorChart.data.labels.push(
        new Date().toLocaleTimeString()
    );

    sensorChart.data.datasets[0].data.push(temp);

    sensorChart.data.datasets[1].data.push(hum);


    // Keep last 15 readings

    if (sensorChart.data.labels.length > 15) {

        sensorChart.data.labels.shift();

        sensorChart.data.datasets.forEach(dataset => {
            dataset.data.shift();
        });

    }

    sensorChart.update();

}


// Fetch Real ESP32 Data

async function getSensorData() {

    try {

        const response = await fetch("/data", {
            cache: "no-store"
        });

        if (!response.ok) {
            throw new Error("Server response error");
        }

        const data = await response.json();

        const temp = Number(data.temperature);
        const hum = Number(data.humidity);

        if (
            !Number.isFinite(temp) ||
            !Number.isFinite(hum) ||
            temp < -40 || temp > 80 ||
            hum < 0 || hum > 100
        ) {
            throw new Error("Invalid sensor readings");
        }

        updateDashboard(temp, hum);

    }

    catch(error) {

        console.error(error);

        document.getElementById("connectionDot")
            .classList.remove("online");

        document.getElementById("connectionText")
            .textContent = "ESP32 Disconnected";

        document.getElementById("deviceStatus")
            .textContent = "Offline";

        document.getElementById("deviceStatus")
            .classList.remove("online");

    }

}


// Automatic Update Every 2 Seconds

getSensorData();

setInterval(getSensorData, 2000);

</script>

</body>
</html>

)rawliteral";


// ==========================================
// 7. READ DHT22 SENSOR
// ==========================================

void readSensor() {

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (!isnan(t) && !isnan(h)) {

        temperature = t;
        humidity = h;

        sensorValid = true;

        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.println(" C");

        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");

    }

    else {

        sensorValid = false;

        Serial.println("DHT22 Sensor Reading Failed!");

    }

}


// ==========================================
// 8. DISPLAY SENSOR DATA ON OLED
// ==========================================

void displayOLED() {

    display.clearDisplay();

    display.setTextSize(1);

    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);

    display.println("ESP32 IoT Monitor");

    display.println("----------------");

    display.setCursor(0, 25);

    if (sensorValid) {

        display.print("Temperature: ");
        display.print(temperature, 1);
        display.println(" C");

        display.println();

        display.print("Humidity: ");
        display.print(humidity, 1);
        display.println(" %");

    }

    else {

        display.println("Sensor Error!");

    }

    display.display();

}


// ==========================================
// 9. MAIN WEBPAGE HANDLER
// ==========================================

void handleRoot() {

    server.send_P(
        200,
        "text/html",
        INDEX_HTML
    );

}


// ==========================================
// 10. SENSOR JSON API
// ==========================================

void handleData() {

    if (!sensorValid) {

        server.send(
            503,
            "application/json",
            "{\"error\":\"Sensor reading unavailable\"}"
        );

        return;

    }

    String json = "{";

    json += "\"temperature\":";
    json += String(temperature, 1);

    json += ",";

    json += "\"humidity\":";
    json += String(humidity, 1);

    json += "}";

    server.send(
        200,
        "application/json",
        json
    );

}


// ==========================================
// 11. SETUP
// ==========================================

void setup() {

    Serial.begin(115200);


    // Initialize DHT22

    dht.begin();


    // Initialize I2C

    Wire.begin(21, 22);


    // Initialize OLED

    if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C
    )) {

        Serial.println("OLED initialization failed!");

        while (true) {
            delay(1000);
        }

    }


    // OLED Startup Message

    display.clearDisplay();

    display.setTextSize(1);

    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);

    display.println("ESP32 IoT Monitor");

    display.println("Initializing...");

    display.display();


    // Connect WiFi

    WiFi.mode(WIFI_STA);

    WiFi.begin(ssid, password, 6);

    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED) {

        delay(500);

        Serial.print(".");

    }


    Serial.println();

    Serial.println("WiFi Connected!");

    Serial.print("IP Address: ");

    Serial.println(WiFi.localIP());


    // Register Web Routes

    server.on("/", handleRoot);

    server.on("/data", HTTP_GET, handleData);


    // Start Web Server

    server.begin();

    Serial.println("Web Server Started!");


    // Initial Sensor Reading

    readSensor();

    displayOLED();

    previousMillis = millis();

}


// ==========================================
// 12. MAIN LOOP
// ==========================================

void loop() {

    // Handle Browser Requests

    server.handleClient();


    // Update Sensor Every 2 Seconds

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {

        previousMillis = currentMillis;

        readSensor();

        displayOLED();

    }

}
