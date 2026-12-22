# ESP32 IoT Monitor — DHT22 + OLED

A beginner embedded project built in the [Wokwi](https://wokwi.com) simulator.
An ESP32 reads temperature and humidity from a DHT22 sensor and displays the readings in real time on a 128×64 SSD1306 OLED screen, while also printing them to the Serial Monitor and triggering a high-temperature alert with hysteresis.

![Simulation](simulation.png)

## Overview
- **Microcontroller:** ESP32
- **Display:** SSD1306 0.96" OLED, 128×64, I2C address `0x3C`
- **Sensor:** DHT22 digital temperature & humidity sensor
- **Simulation:** Wokwi (no hardware needed to run)

## Features
- Real-time temperature (°C) and humidity (%) readings
- Fault-tolerant `isnan()` check for failed sensor readings (displays error instead of `nan`, keeps LED off)
- High-temperature alert with 2°C hysteresis (turns ON above 30.0°C, turns OFF at or below 28.0°C) using the onboard LED (`GPIO 2`) and `ALERT: HIGH TEMP!` OLED header
- Serial Monitor output at 115200 bps (`Temp: 24.0 C | Hum: 40.0 %`)
- 2-second sampling interval matching DHT22 hardware specifications (0.5 Hz max)

## Wiring / Pinout

| Peripheral | Pin | ESP32 Pin | Protocol | Description |
|---|---|---|---|---|
| SSD1306 | VCC | 3V3 | Power | 3.3V supply |
| SSD1306 | GND | GND | Ground | Common ground |
| SSD1306 | SCL | GPIO 22 | I2C Clock | I2C clock line |
| SSD1306 | SDA | GPIO 21 | I2C Data | I2C data line |
| DHT22 | VCC | 3V3 | Power | 3.3V supply |
| DHT22 | DATA | GPIO 15 | 1-Wire Digital | Sensor data |
| DHT22 | GND | GND | Ground | Common ground |
| Onboard LED | — | GPIO 2 | Digital Output | High-temp alarm indicator |

## Project Structure
```text
├── sketch.ino       # Main C++ firmware (setup & loop)
├── diagram.json     # Wokwi hardware schematic & wiring
├── libraries.txt    # Library dependencies for Wokwi
├── simulation.png   # Screenshot of running simulation
└── README.md        # Documentation