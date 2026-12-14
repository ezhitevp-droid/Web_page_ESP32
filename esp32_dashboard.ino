/*
  ESP32 Web Dashboard
  - Serves a web page at http://<ESP32_IP>/
  - Shows live temperature and humidity from a DHT22 sensor
  - Toggles an LED from the web page

  Libraries (install via Arduino Library Manager):
  - DHT sensor library (Adafruit)
  - Adafruit Unified Sensor

  Wiring:
  - DHT22 VCC -> 3.3V, GND -> GND, DATA -> GPIO 4 (with 10k pull-up to 3.3V)
  - LED on GPIO 2 (onboard LED on many boards). For an external LED, use a
    resistor (220-330 ohm) in series.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// ---------- User settings ----------
const char* WIFI_SSID = "YOUR_SSID";
const char* WIFI_PASS = "YOUR_PASSWORD";

const int LED_PIN = 2;
const int DHT_PIN = 4;
#define DHT_TYPE DHT22
const unsigned long READ_INTERVAL_MS = 2000;

// ---------- Globals ----------
DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

bool ledState = false;
float lastTemp = NAN;
float lastHum = NAN;
unsigned long lastReadMs = 0;

// ---------- Web page ----------
const char INDEX_HTML[] = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 Dashboard</title>
<style>
  body { font-family: system-ui, sans-serif; background: #f4f6f8; margin: 0; padding: 20px; text-align: center; color: #222; }
  h1 { margin-bottom: 8px; }
  .card { background: #fff; border-radius: 12px; padding: 20px; margin: 12px auto; max-width: 360px; box-shadow: 0 2px 8px rgba(0,0,0,0.1); }
  .label { color: #666; font-size: 0.9em; text-transform: uppercase; letter-spacing: 0.05em; }
  .value { font-size: 2.6em; font-weight: 600; margin-top: 6px; }
  button { font-size: 1.1em; padding: 12px 32px; border: none; border-radius: 8px; cursor: pointer; color: #fff; margin-top: 8px; }
  .switch { position: relative; display: inline-block; width: 70px; height: 38px; }
  .switch input { opacity: 0; width: 0; height: 0; }
  .slider { position: absolute; cursor: pointer; inset: 0; background: #bbb; border-radius: 38px; transition: 0.3s; }
  .slider:before { content: ""; position: absolute; height: 30px; width: 30px; left: 4px; top: 4px; background: #fff; border-radius: 50%; transition: 0.3s; }
  input:checked + .slider { background: #2e7d32; }
  input:checked + .slider:before { transform: translateX(32px); }
  #ledText { display: block; margin-top: 10px; font-size: 1.2em; color: #444; }
  #status { color: #999; font-size: 0.85em; margin-top: 16px; }
</style>
</head>
<body>
  <h1>ESP32 Dashboard</h1>

  <div class="card">
    <div class="label">Temperature</div>
    <div class="value"><span id="temp">--</span> &deg;C</div>
  </div>

  <div class="card">
    <div class="label">Humidity</div>
    <div class="value"><span id="hum">--</span> %</div>
  </div>

  <div class="card">
    <div class="label">LED</div>
    <label class="switch">
      <input type="checkbox" id="led" onchange="toggleLed()">
      <span class="slider"></span>
    </label>
    <span id="ledText">off</span>
  </div>

  <div id="status">Connecting...</div>

<script>
  function setLed(on) {
    document.getElementById('led').checked = on;
    document.getElementById('ledText').textContent = on ? 'on' : 'off';
  }

  async function refresh() {
    try {
      const r = await fetch('/api/status', { cache: 'no-store' });
      const d = await r.json();
      document.getElementById('temp').textContent = d.temperature === null ? '--' : d.temperature.toFixed(1);
      document.getElementById('hum').textContent  = d.humidity === null ? '--' : d.humidity.toFixed(1);
      setLed(d.led);
      document.getElementById('status').textContent = 'Updated ' + new Date().toLocaleTimeString();
    } catch (e) {
      document.getElementById('status').textContent = 'Connection lost, retrying...';
    }
  }

  async function toggleLed() {
    try {
      const r = await fetch('/api/led/toggle', { method: 'POST' });
      const d = await r.json();
      setLed(d.led);
    } catch (e) {
      document.getElementById('status').textContent = 'Toggle failed';
    }
  }

  refresh();
  setInterval(refresh, 2000);
</script>
</body>
</html>
)rawliteral";

// ---------- Handlers ----------
void handleRoot() {
  server.send(200, "text/html", INDEX_HTML);
}

void handleStatus() {
  String json = "{";
  json += "\"temperature\":";
  json += isnan(lastTemp) ? "null" : String(lastTemp, 1);
  json += ",\"humidity\":";
  json += isnan(lastHum) ? "null" : String(lastHum, 1);
  json += ",\"led\":";
  json += ledState ? "true" : "false";
  json += ",\"uptime\":";
  json += String(millis() / 1000);
  json += "}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  handleStatus();  // reply with the new state
}

void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

// ---------- Sensor ----------
void readSensor() {
  unsigned long now = millis();
  if (now - lastReadMs < READ_INTERVAL_MS) return;
  lastReadMs = now;

  float h = dht.readHumidity();
  float t = dht.readTemperature();  // Celsius

  // DHT sometimes returns NaN on a bad read; keep the last good value in that case
  if (!isnan(h)) lastHum = h;
  if (!isnan(t)) lastTemp = t;
}

// ---------- Setup / loop ----------
void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected. Open http://");
  Serial.print(WiFi.localIP());
  Serial.println("/ in your browser");

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/led/toggle", HTTP_POST, handleToggle);
  server.onNotFound(handleNotFound);
  server.begin();
}

void loop() {
  server.handleClient();
  readSensor();
}
