ESP32 Web Dashboard

An ESP32 that hosts its own web page. The page shows live temperature and humidity from a DHT22 sensor and provides an on/off switch for an LED. Any device on the same Wi-Fi network can open it in a browser, with no app to install.

Features
Live temperature and humidity, refreshed every 2 seconds
Toggle switch that turns the LED on and off
Mobile-friendly layout
JSON API for reading status and controlling the LED from other code
Hardware
Part	Notes
ESP32 development board	Any common board with Wi-Fi
DHT22 temperature and humidity sensor	Data pin to GPIO 4
10k resistor	Pull-up between DATA and 3.3V (many breakout boards include one)
LED	Onboard LED on GPIO 2, or an external LED with a 220–330Ω resistor
Jumper wires	
Wiring
DHT22 pin	ESP32 pin
VCC	3.3V
GND	GND
DATA	GPIO 4 (with 10k pull-up to 3.3V)
Software setup
Install the Arduino IDE and add the ESP32 board package through the Boards Manager.
In the Library Manager, install:
DHT sensor library by Adafruit
Adafruit Unified Sensor (installed as a dependency)
Open esp32_dashboard.ino.
Set your Wi-Fi credentials:
cpp
const char* WIFI_SSID = "YOUR_SSID";
const char* WIFI_PASS = "YOUR_PASSWORD";
Select your board (for example, "ESP32 Dev Module") and the correct port.
Upload the sketch.
Open the Serial Monitor at 115200 baud and note the IP address printed after the Wi-Fi connects.
Open http://<ESP32_IP>/ in a browser on the same network.
Usage
Temperature and humidity update automatically. A -- means the sensor has not yet returned a valid reading.
LED switch turns the LED on or off. The switch reflects the actual LED state, so it stays correct if you reload the page.
API
Method	Path	Description	Response
GET	/	Dashboard web page	HTML
GET	/api/status	Current sensor values and LED state	{"temperature": 23.4, "humidity": 51.2, "led": true, "uptime": 1234}
POST	/api/led/toggle	Toggles the LED	Same JSON as /api/status

Sensor values are null if no valid reading is available. Example commands:

bash
curl http://<ESP32_IP>/api/status
curl -X POST http://<ESP32_IP>/api/led/toggle
Files
esp32_dashboard.ino: the sketch. It runs the web server, reads the sensor, and controls the LED. The dashboard HTML is embedded in it as a string.
index.html: the same dashboard page as a standalone file, for editing and previewing. It fetches live data only when served from the ESP32, so opening it from disk will show placeholder values.
Customizing
Different LED pin: change LED_PIN.
Different sensor pin or type: change DHT_PIN or DHT_TYPE.
Faster or slower updates: change READ_INTERVAL_MS in the sketch and the setInterval value in the page.
Another sensor: add a global variable, read it in readSensor(), add a field to handleStatus(), and add a matching card in the HTML.
Troubleshooting
Temperature or humidity shows --: check the DHT22 wiring and the pull-up resistor, and confirm the sensor is powered at 3.3V.
Page does not load: confirm your computer and the ESP32 are on the same network, and check the IP address in the Serial Monitor.
Wi-Fi fails to connect: verify the SSID and password. The ESP32 supports 2.4 GHz networks only.
Compile error about DHT: make sure both the DHT sensor library and Adafruit Unified Sensor are installed.
