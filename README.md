# Smart Home IoT System

A comprehensive IoT-based smart home automation system built with ESP32 microcontroller, featuring real-time sensor monitoring, remote control capabilities, and automated safety features. This project was developed and presented at **Grambling State University's High School Day on November 1, 2025**, representing the Department of Computer Science and Digital Technologies.

[![ESP32](https://img.shields.io/badge/ESP32-Development-blue)](https://www.espressif.com/)
[![Arduino](https://img.shields.io/badge/Arduino-IDE-green)](https://www.arduino.cc/)
[![IoT](https://img.shields.io/badge/IoT-Smart%20Home-orange)](https://en.wikipedia.org/wiki/Internet_of_things)

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Hardware Components](#hardware-components)
- [Software Requirements](#software-requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Web Interface](#web-interface)
- [API Endpoints](#api-endpoints)
- [Project Details](#project-details)
- [Credits](#credits)
- [License](#license)

## Overview

This Smart Home IoT System demonstrates how embedded systems and IoT technologies can be integrated to create an automated home environment. The system provides real-time monitoring of environmental conditions, automated safety features, and remote control capabilities through a web-based interface.

## Features

- ** Environmental Monitoring**
  - Real-time temperature and humidity sensing using DHT11
  - Gas detection with MQ-4 sensor for methane detection
  - Visual display on 16x2 LCD screen

- **Access Control**
  - RFID-based door access system using MFRC522
  - Automatic door opening/closing with servo motor

- **Motion Detection**
  - PIR sensor for motion-based automation
  - Automatic LED activation on motion detection

- ** Remote Control**
  - WiFi-enabled web interface
  - Control LED, door, and buzzer remotely
  - Real-time sensor data visualization
  - Responsive dashboard accessible from any device

- **Safety Features**
  - Gas leak detection with automatic alarm
  - Buzzer notifications for various events
  - Visual and audio alerts

- **Interactive Features**
  - Button-controlled music playback
  - Multiple pre-programmed melodies
  - Manual control options

## 🔧 Hardware Components

| Component | Model/Type | Purpose |
|-----------|------------|---------|
| Microcontroller | ESP32 | Main processing unit and WiFi connectivity |
| Temperature/Humidity Sensor | DHT11 | Environmental monitoring |
| Gas Sensor | MQ-4 | Methane gas detection |
| RFID Module | MFRC522 (I2C) | Access control |
| Motion Sensor | PIR | Motion detection |
| Display | LCD 16x2 (I2C) | Real-time data display |
| Servo Motor | Standard Servo | Door control |
| Buzzer | Piezo Buzzer | Audio alerts and music |
| LED | Standard LED | Visual indicators |
| Button | Push Button | Manual control |

### Pin Configuration

- **Pin 5**: LED output
- **Pin 14**: PIR sensor input
- **Pin 18**: Servo motor control
- **Pin 23**: Buzzer output
- **Pin 25**: DHT11 sensor data
- **Pin 26**: Button input
- **Pin 32**: MQ-4 gas sensor analog input
- **I2C**: LCD display (0x27) and RFID module (0x28)

## Software Requirements

- **Arduino IDE** (version 1.8.x or later)
- **ESP32 Board Support** for Arduino IDE
- **Required Libraries**:
  - `WiFi.h` (ESP32 built-in)
  - `ESP32Servo.h`
  - `MFRC522_I2C.h`
  - `DHT.h`
  - `hd44780.h` (for LCD)
  - `Adafruit_Sensor.h`

### Installing ESP32 Board Support

1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add this URL to **Additional Board Manager URLs**:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for "ESP32" and install "esp32 by Espressif Systems"

### Installing Required Libraries

Install the following libraries via Arduino IDE Library Manager:

- **ESP32Servo** by Kevin Harrington
- **MFRC522_I2C** by GithubCommunity
- **DHT sensor library** by Adafruit
- **hd44780** by Bill Perry

## Installation

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/smartHome.git
   cd smartHome
   ```

2. **Open the project**
   - Open `smartHome.c` in Arduino IDE

3. **Configure WiFi credentials**
   - Update the `ssid` and `password` variables in the code:
   ```cpp
   const char* ssid = "WIFI_SSID";
   const char* password = "WIFI_PASSWORD";
   ```

4. **Select board and port**
   - Go to **Tools → Board → ESP32 Arduino → ESP32 Dev Module**
   - Select the correct COM port under **Tools → Port**

5. **Upload the code**
   - Click the **Upload** button in Arduino IDE
   - Wait for the upload to complete

6. **Monitor Serial output**
   - Open **Tools → Serial Monitor** (115200 baud)
   - Note the IP address displayed

## Usage

### Initial Setup

1. Power on the ESP32
2. Wait for WiFi connection (check Serial Monitor or LCD display)
3. Note the IP address shown on the LCD or Serial Monitor

### Web Interface

1. Open a web browser on any device connected to the same WiFi network
2. Navigate to the ESP32's IP address (e.g., `http://192.168.1.100`)
3. You'll see a responsive dashboard displaying:
   - Current temperature (°C)
   - Current humidity (%)
   - Gas sensor readings
   - Motion detection status
   - Control buttons for LED and door

### Control Features

- **LED Control**: Toggle LED on/off via web interface
- **Door Control**: Open/close door remotely
- **Music Playback**: Play pre-programmed melodies
- **Sensor Monitoring**: View real-time sensor data

### Local Controls

- **Button**: Press to play "Little Star" melody
- **RFID Card**: Present authorized card to open door
- **Motion Detection**: Automatic LED activation

## Project Structure

```
smartHome/
│
├── smartHome.c          # Main Arduino sketch
├── README.md            # Project documentation
└── .gitignore           # Git ignore file
```

## Web Interface

The system includes a modern, responsive web dashboard that:

- **Auto-refreshes** every 3 seconds with latest sensor data
- **Displays** temperature, humidity, gas levels, and motion status
- **Provides** control buttons for LED and door operations
- **Works** on desktop and mobile devices

### Dashboard Features

- Real-time sensor visualization
- Color-coded sensor cards
- Responsive design for mobile devices
- Easy-to-use control interface

##  API Endpoints

The system exposes the following HTTP endpoints:

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Main dashboard page |
| `/temperature_req` | GET | Get current temperature |
| `/humidity_req` | GET | Get current humidity |
| `/gas_req` | GET | Get gas sensor reading |
| `/PIR_req` | GET | Get motion sensor status |
| `/LED_on` | GET | Turn LED on |
| `/LED_off` | GET | Turn LED off |
| `/door_on` | GET | Open door |
| `/door_off` | GET | Close door |
| `/Music_01` | GET | Play "Little Star" |
| `/Music_02` | GET | Play "Jingle Bell" |
| `/Music_03` | GET | Play "Happy New Year" |
| `/Music_04` | GET | Play "Old MacDonald" |

## Project Details

- **Event**: Grambling State University High School Day 2025
- **Date**: November 1, 2025
- **Department**: Computer Science and Digital Technologies
- **University**: [Grambling State University](https://www.gram.edu/)
- **Project Type**: IoT & Embedded Systems Demonstration

### Project Presentation

This project was showcased to visiting high school students to demonstrate:
- Integration of hardware and software components
- Real-world applications of IoT technology
- Embedded systems programming
- Smart home automation concepts

## Credits

- **Developer**: Emmanuel Akwasi Opoku
- **Advisor**: Vasanth Iyer
- **Institution**: Grambling State University
- **Department**: Computer Science and Digital Technologies

### Acknowledgments

Special thanks to:
- Vasanth Iyer for guidance and support
- Grambling State University for providing the platform
- The Department of Computer Science and Digital Technologies

## Links

- **LinkedIn Post**: [View Project Presentation](https://www.linkedin.com/feed/update/urn:li:activity:7394486653953773568/)
- **Grambling State University**: [Official Website](https://www.gram.edu/)

## License

This project is open source and available for educational purposes. Feel free to use, modify, and distribute for learning and demonstration purposes.

## Contributing

Contributions, issues, and feature requests are welcome! Feel free to check the [issues page](https://github.com/emmanuelakwasi/smartHome/issues).

## 📧 Contact

For questions or inquiries about this project, please reach out via LinkedIn.

---

*Demonstrating the power of IoT and embedded systems in creating smart, automated solutions.*

