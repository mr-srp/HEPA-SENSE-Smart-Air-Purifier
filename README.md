# HEPA-SENSE – Smart Air Purifier

## 1. Project Overview

HEPA-SENSE is a Smart Air Purifier prototype developed as part of the Electronics Product Development (EPD) project. The system uses an ESP32 microcontroller integrated with an optical dust sensor, OLED display, and blower-based filtration mechanism to monitor indicative dust levels and support indoor air purification.

## 2. Key Features

- Dust level monitoring using the Sharp GP2Y1010AU0F optical dust sensor.
- Real-time display of sensor readings and air quality categories on an OLED display.
- Blower operation controlled through a MOSFET driver circuit.
- Regulated power supply using an LM2596S buck converter.
- Compact PCB layout designed using KiCad.

## 3. Hardware Components

| Component | Description |
|---|---|
| ESP32-S3 Pro | Main microcontroller |
| Sharp GP2Y1010AU0F | Optical dust sensor |
| SSD1306 OLED | Display interface |
| IRLZ44N MOSFET | Blower driver |
| 12V Centrifugal Blower | Air circulation |
| Automotive Cabin Air Filter | Filtration element |
| LM2596S | DC-DC buck converter |

## 4. Hardware Design

The hardware design includes the circuit diagram and PCB layout developed using KiCad. The circuit integrates the ESP32, dust sensor, OLED display, blower driver and regulated power supply.

**PCB Design Note:** The PCB layout was designed and reviewed using KiCad. Physical PCB fabrication and PCB-based assembly were not carried out during the prototype development.

## 5. Firmware

The firmware is developed using the Arduino framework and handles:

- Dust sensor data acquisition.
- Sensor reading smoothing and processing.
- Air quality classification.
- OLED display updates.
- Blower operation through PWM control.

The firmware source code is available in the `Firmware` directory.

## 6. Tools and Technologies

- Arduino IDE
- ESP32-S3 Pro
- Embedded C/C++
- KiCad

## 7. Project Status

The HEPA-SENSE prototype was developed and tested as part of the Electronics Product Development project. The system operates locally using the ESP32 without requiring network connectivity.

## 8. Project Information

**Project Name:** HEPA-SENSE – Smart Air Purifier

**Project Category:** Electronics Product Development (EPD)

**Domain:** Embedded Systems and IoT
