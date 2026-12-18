# Smart Accident Detection System Using NodeMCU ESP8266 and KiwisIoT

## Project Overview

The Smart Accident Detection System is an IoT-based motion monitoring project developed using NodeMCU ESP8266 and MPU6050.

The system monitors acceleration and tilt changes to identify potential accident conditions. Red and green LEDs provide visual status indications, while KiwisIoT allows remote monitoring of sensor data.

## Features

- Real-time acceleration monitoring
- Tilt angle calculation
- Potential accident condition detection
- Red and green LED status indication
- Wi-Fi connectivity
- KiwisIoT cloud dashboard integration
- Low-cost hardware implementation

## Components Required

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| MPU6050 | 1 |
| Red LED | 1 |
| Green LED | 1 |
| 220Ω Resistor | 2 |
| Jumper Wires | Required |

## Circuit Connections

### MPU6050 Connections

| MPU6050 | NodeMCU ESP8266 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D2 |
| SCL | D1 |

### LED Connections

| Component | NodeMCU |
|---|---|
| Green LED (+) | D0 through 220Ω |
| Red LED (+) | D7 through 220Ω |
| LED (-) | GND |

## Required Libraries

Install the following libraries using Arduino IDE Library Manager:

1. Adafruit MPU6050
2. Adafruit Unified Sensor
3. KiwisIoT

The ESP8266WiFi and Wire libraries are included with the corresponding ESP8266 Arduino core.

## Installation and Setup

### 1. Clone the Repository

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
```

### 2. Open Arduino IDE

Open the project `.ino` file.

### 3. Install Libraries

Install the required libraries through Arduino IDE Library Manager.

### 4. Configure Wi-Fi

Update your network credentials:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

### 5. Configure KiwisIoT

Add your dashboard ID:

```cpp
const char* topic = "YOUR_DASHBOARD_ID";
```

### 6. Select Board

Select:

```text
NodeMCU 1.0 (ESP-12E Module)
```

Choose the correct COM port and upload the program.

## Working Principle

1. NodeMCU initializes the MPU6050 sensor.
2. MPU6050 measures acceleration and orientation.
3. NodeMCU calculates acceleration magnitude and tilt angle.
4. The readings are compared against configured thresholds.
5. The red LED indicates a potential accident condition.
6. The green LED indicates normal movement.
7. Sensor readings are transmitted to KiwisIoT.

## Accident Detection Logic

The prototype uses two configurable thresholds:

```cpp
#define IMPACT_THRESHOLD 24.0
#define TILT_THRESHOLD 60.0
```

When acceleration magnitude exceeds the impact threshold or tilt exceeds the tilt threshold, the accident alert is activated.

These values are experimental thresholds and must be calibrated for the intended setup. They are not validated real-world crash criteria.

## KiwisIoT Dashboard Configuration

Configure these channels in your dashboard:

| Channel | Data | Description |
|---|---|---|
| 0 | Accident Status | 0 = Normal, 1 = Alert |
| 1 | Acceleration | Acceleration magnitude in m/s² |
| 2 | Tilt Angle | Calculated tilt in degrees |

## Expected Output

### Normal Condition

- Green LED ON
- Red LED OFF
- Dashboard displays normal status.

### Potential Accident Condition

- Green LED OFF
- Red LED ON
- Dashboard displays accident alert.

## Applications

- Vehicle movement monitoring
- IoT-based safety demonstrations
- Motion detection experiments
- Embedded systems projects
- Student engineering projects

## Limitations

This project is an educational prototype. Acceleration and tilt thresholds can generate false alerts during normal vehicle movement. It cannot independently verify that an actual road accident has occurred.

## Future Improvements

- GPS-based accident location tracking
- GSM-based emergency notifications
- Additional impact detection methods
- Emergency contact notification
- Improved accident classification algorithms

## Repository Structure

```text
Smart-Accident-Detection-System/
│
├── Smart_Accident_Detection.ino
├── README.md
├── circuit-diagram/
│   └── connection-diagram.png
└── images/
    └── project-setup.jpg
```
Project Link:-https://www.hackster.io/prakatheesh2105/iot-based-accident-detection-system-use-esp8266-and-kiwisiot-4fda80

## Learn More

**KiwisIoT Platform:** https://kiwisiot.in/

**KiwisIoT Projects:** https://github.com/Kiwistron/KiwisIoT-Projects
