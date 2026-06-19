# SmartRoom v2.2

## Industrial Dual-MCU IoT Control System

A complete industrial-grade room and cooler control system built with **ESP8266** as the brain and **Arduino UNO** as the actuator. The system features a web interface, physical buttons, PID temperature control, timer automation, and relay-based actuator management.

---

## Features

- Real-time temperature monitoring with DHT11 sensor
- Lamp control via web or physical button
- Cooler management with sequential startup (Pump → 60s → Fan Low → Fan High)
- PID mode with hysteresis for automatic temperature regulation
- One-shot timer (1-720 minutes) with cancel option
- Emergency stop for instant shutdown
- Responsive web interface with dark/light mode
- Five physical buttons with debounce and edge detection
- Fan speed control (Off / Low / High)

---

## System Architecture

The system follows a strict separation of concerns:

| Component | Role |
|-----------|------|
| ESP8266 | Decision-making, web server, sensor reading, button handling |
| Arduino UNO | Stateless actuator - relay and LED control only |

Communication between the two boards is handled via a simple serial protocol.

---

## Wiring Guide

| ESP8266 (NodeMCU) | Arduino UNO |
|-------------------|-------------|
| DHT11 → D4 (GPIO2) | Lamp Relay → D8 |
| Lamp Button → D1 (GPIO5) | Pump Relay → D9 |
| Cooler Button → D3 (GPIO0) | Fan Low Relay → D6 |
| PID Button → D6 (GPIO12) | Fan High Relay → D7 |
| Timer Button → D7 (GPIO13) | Lamp LED → A1 |
| Emergency Button → D5 (GPIO14) | Cooler LED → A2 |
| TX → RX (Arduino) | Timer LED → A3 |
| RX → TX (Arduino) | PID LED → A0 |
| GND → GND (Arduino) | GND → GND (ESP) |

> Important: Use a 5V 2A power supply and connect common ground.

---

## Installation

### ESP8266 (NodeMCU)
1. Open `ESP8266_Firmware/SmartRoom.ino` in Arduino IDE
2. Select board: NodeMCU 1.0 (ESP-12E Module)
3. Update WiFi credentials in `config.h`
4. Upload

### Arduino UNO
1. Open `Arduino_Firmware/SmartRoom.ino` in Arduino IDE
2. Select board: Arduino Uno
3. Upload

---

## Physical Button Functions

| Button | Action |
|--------|--------|
| Lamp | Toggle lamp |
| Cooler | Toggle cooler (if PID/Timer inactive) |
| PID | Toggle PID mode |
| Timer | Start/Cancel timer (if cooler is ON) |
| Emergency | Emergency stop / Reset |

---

## Web Interface

Access the web interface at `http://[ESP-IP-ADDRESS]`

Features:
- Live temperature display with color bar
- Target temperature slider (15-40°C)
- One-click controls for all functions
- Timer modal with duration input
- Event log showing system activity
- WiFi signal strength indicator
- Dark/Light mode toggle

---

## Hardware Requirements

| Component | Quantity |
|-----------|----------|
| ESP8266 (NodeMCU) | 1 |
| Arduino UNO | 1 |
| DHT11 Sensor | 1 |
| 4-Channel Relay Module | 1 |
| Push Buttons | 5 |
| LEDs (5mm) | 4 |
| Resistors (220Ω) | 4 |
| Resistor (4.7kΩ) | 1 |
| 5V 2A Power Supply | 1 |
| Jumper Wires | ~30 |

---

## Troubleshooting

| Issue | Solution |
|-------|----------|
| DHT11 reads 0°C | Add 4.7kΩ pull-up resistor between VCC and DATA |
| Relays trigger on boot | All outputs are set LOW in setup() |
| Serial communication loss | Power cycle both boards |
| WiFi not connecting | Check credentials or use static IP |

---

## Gallery

| Overview | Internal Wiring |
|----------|-----------------|
| ![Overview](images/hardware_overview.jpg) | ![Internal Wiring](images/internal_wiring.jpg) |

| Components | Back Wiring |
|------------|-------------|
| ![Components](images/components.jpg) | ![Back Wiring](images/back_wiring.jpg) |

| Web Interface |
|---------------|
| ![Web Interface](images/web_interface.png) |

---

## License

MIT License - Free for personal and commercial use.

---

## Acknowledgments

Built for industrial IoT applications with a focus on reliability and simplicity.

---

**Star this project if you find it useful!**
