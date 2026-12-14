# ESP32 Wi-Fi Web Server – Live Sensor Monitoring & LED Control

## Project Overview
This project demonstrates how to create a Wi-Fi-based web server using an ESP32 microcontroller. It hosts a web page that displays real-time temperature and humidity readings from a DHT22 sensor and allows users to control an LED remotely through a web browser.

The project combines embedded systems, Wi-Fi communication, sensor interfacing, and web-based device control.

## Objectives
- Create a web server using ESP32.
- Display live temperature and humidity values.
- Control an LED remotely through a web page.
- Establish wireless communication using Wi-Fi.
- Understand HTTP requests and client-server communication.

## Components Used
- ESP32 Development Board
- DHT22 Temperature and Humidity Sensor
- LED
- 220Ω Resistor
- Connecting Wires
- Wokwi Simulator

## Circuit Connections

| Component | ESP32 Pin |
|---|---|
| DHT22 VCC | 3.3V |
| DHT22 GND | GND |
| DHT22 DATA | GPIO 15 |
| LED Anode (+) | GPIO 2 through 220Ω resistor |
| LED Cathode (-) | GND |

## Software and Technologies
- Arduino IDE
- Embedded C/C++
- ESP32 Wi-Fi
- HTML and CSS
- JavaScript
- HTTP Web Server
- Wokwi Simulator

## Working Principle
1. The ESP32 connects to a Wi-Fi network.
2. The DHT22 sensor measures temperature and humidity.
3. The ESP32 hosts a web server.
4. Users access the webpage through a browser.
5. Live sensor values are updated automatically.
6. ON/OFF buttons send HTTP requests to control the LED remotely.

## Key Features
- Wireless web-based monitoring.
- Real-time temperature and humidity display.
- Remote LED ON/OFF control.
- Automatic webpage data refresh every 2 seconds.
- Simple and user-friendly web interface.

## How to Run
1. Open the project in Wokwi.
2. Add the ESP32, DHT22, LED and resistor.
3. Upload the Arduino code.
4. Start the simulation.
5. Open the Serial Monitor to check the Wi-Fi connection and IP address.
6. Access the web page using the ESP32 IP address on a physical network, or use Wokwi's Private IoT Gateway with port forwarding for browser access.

**Note:** Wokwi's public gateway does not provide direct incoming browser connections to the simulated ESP32. Use the Private IoT Gateway with port forwarding for browser-based access.

## Applications
- Smart home automation.
- IoT-based environmental monitoring.
- Wireless device control.
- Remote sensor monitoring systems.
- Industrial monitoring applications.

## Learning Outcomes
- ESP32 Wi-Fi configuration.
- Sensor interfacing with microcontrollers.
- Creating an HTTP web server.
- HTML, CSS and JavaScript integration.
- Remote control using HTTP requests.
- Understanding IoT communication.

## Conclusion
This project demonstrates how an ESP32 can act as a wireless web server to monitor environmental conditions and control external devices remotely. It provides a practical foundation for developing IoT-based smart automation systems.

#ESP32 #IoT #EmbeddedSystems #WebServer #WiFi #DHT22 #Arduino #Wokwi
