# IoT-Based Automated Hydroponics Monitoring and Control System

![Hydroponic System](images/telegram_output.jpg)

## 📖 Overview
This project is an automated solution for hydroponic farming that eliminates the need for soil and optimizes resource usage. The system monitors key water parameters (pH, EC/TDS, Water Level) and automates the regulation of pumps to maintain ideal growing conditions. It utilizes the **Internet of Things (IoT)** to send real-time data and alerts to a **Telegram Bot** for remote monitoring.

## ✨ Features
* **Real-time Monitoring:** Continuously tracks pH, Nutrient Concentration (EC/TDS), and Water Levels.
* **Automated Control:** Automatically triggers specific pumps (Acid, Base, Nutrient, Water) based on sensor thresholds.
    * *pH Control:* Activates Acid or Base pumps to maintain pH.
    * *Nutrient Control:* Adds nutrients if TDS is low.
    * *Water Refill:* Refills the tank if the water level is low.
* **Remote Alerts:** Sends live status updates and alerts to a user via a Telegram Bot.

## 🛠️ Hardware Requirements
* **Microcontrollers:**
    * Arduino (Main Controller)
    * NodeMCU ESP8266 (WiFi & IoT Communication)
* **Sensors:**
    * pH Sensor (H-101 probe)
    * EC/TDS Sensor (Electrical Conductivity)
    * Ultrasonic Sensor (HC-SR04 for water level)
* **Actuators:**
    * 4x DC Water Pumps (Acid, Base, Nutrient, Water)
    * Relay Module
* **Power Supply:** 5V DC Supply

## 🔌 Circuit & Architecture
The system uses a Master-Slave architecture where the **Arduino** reads sensors and controls relays, sending processed data via SoftwareSerial to the **NodeMCU**, which handles internet connectivity.

**Pin Configuration:**
* **pH Sensor:** Analog Pin A0
* **TDS Sensor:** Analog Pin A1
* **Ultrasonic Sensor:** Trig (Pin 2), Echo (Pin 3)
* **Pumps:** Digital Pins 9, 10, 11, 12
* **Communication:** Arduino Pin 6/7 to NodeMCU.

## 💻 Software & Libraries
* **Arduino IDE**
* **Libraries Required:**
    * `SoftwareSerial.h`
    * `ESP8266WiFi.h`
    * `WiFiClientSecure.h`
    * `UniversalTelegramBot.h`

## 🚀 Installation & Setup
1.  **Arduino Setup:**
    * Upload `Arduino_Sensors_Pumps.ino` to the Arduino Board.
    * Ensure the pumps and sensors are connected according to the pin configuration.
2.  **NodeMCU Setup:**
    * Open `NodeMCU_Telegram.ino`.
    * **Important:** Update the `ssid`, `password`, and `BOT_TOKEN` with your own credentials.
    * Upload the code to the NodeMCU ESP8266.
3.  **Telegram Bot:**
    * Create a bot via BotFather on Telegram to get your API Token.
    * Get your Chat ID using `IDBot`.

## 👥 Contributors
* **Developer:** [@Arnab322](https://github.com/Arnab322) 
* **Developer:** [@salvipriya03](https://github.com/salvipriya03) 

## 📄 License
This project is open-source.