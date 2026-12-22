# ESP32 IoT Monitor — DHT22 + OLED

A beginner embedded project built in the [Wokwi](https://wokwi.com) simulator.
An ESP32 reads temperature and humidity from a DHT22 sensor and displays the readings in real time on a 128×64 SSD1306 OLED screen, while also printing them to the Serial Monitor and triggering an alert when temperature exceeds 30°C.

## Overview
- **Microcontroller:** ESP32
- **Display:** SSD1306 0.96" OLED, 128×64, I2C address `0x3C`
- **Sensor:** DHT22 digital temperature & humidity sensor
- **Simulation:** Wokwi (no hardware needed to run)

## Features
- Real-time temperature (°C) and humidity (%) readings
- Fault-tolerant `isnan()` check for failed sensor readings (displays error instead of `nan`)
- High-temperature alert (> 30.0°C): turns on the onboard LED (`GPIO 2`) and displays `ALERT: HIGH TEMP!` on the OLED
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
├── sketch.ino       # Main C++ firmware (setup & loop)
├── diagram.json     # Wokwi hardware schematic & wiring
└── README.md        # Documentation


## How to Run

**Method 1: Web Simulation (no hardware)**
1. Import `sketch.ino` and `diagram.json` into Wokwi
2. Add `Adafruit SSD1306`, `Adafruit GFX Library`, and `DHT sensor library` via Library Manager
3. Click Start Simulation
4. Click the DHT22 module to adjust temperature/humidity sliders and test the > 30°C alert

**Method 2: Physical Hardware**
1. Open the project in Arduino IDE
2. Install: Adafruit SSD1306, Adafruit GFX Library, DHT sensor library
3. Wire the modules using the pinout table above
4. Select ESP32 Dev Module, choose your COM port, and upload

## How It Works
- `setup()` runs once at startup: starts Serial (115200), configures the onboard LED (`GPIO 2`), initializes the DHT22 sensor, and initializes the OLED. If the OLED fails to initialize, the program halts.
- `loop()` repeats every 2000 ms: reads temperature/humidity, guards against `NaN` errors, prints values to Serial, updates the high-temp alert (`GPIO 2` LED + OLED header), and redraws the OLED screen.

## What I Learned
- Difference between `setup()` (run once, initialization) and `loop()` (runs repeatedly)
- Why a sensor's DATA pin must connect to a GPIO (digital pulse signaling), and why sampling rate must respect hardware limits (2 s for DHT22)
- Defensive embedded programming using `isnan()` to handle intermittent sensor read failures
- I2C addressing: `0x3C` is the OLED's address on the I2C bus

## Future Improvements
- [x] Add LED alarm when temperature exceeds 30°C
- [x] Show warning message on OLED when threshold is exceeded
- [ ] Add °F display toggle