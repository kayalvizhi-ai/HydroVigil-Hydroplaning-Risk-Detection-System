# HydroVigil – Hydroplaning Risk Detection System

## Overview
HydroVigil is an ESP32-based road safety prototype developed to identify potential water-related road hazards during rainy conditions. It uses rain and ultrasonic sensors to monitor environmental conditions and provides real-time alerts to improve driver awareness.

The system displays safety warnings through an OLED display and uses visual and audio indicators to communicate detected hazards.

## Problem Statement
Heavy rainfall can cause water accumulation on roads, increasing the risk of vehicle skidding and hydroplaning. Drivers may not always identify hazardous road conditions in advance.

## Proposed Solution
HydroVigil provides an electronic warning system that:
- Detects rainfall using a rain sensor.
- Monitors nearby objects and distance using an ultrasonic sensor.
- Processes sensor readings through an ESP32 microcontroller.
- Displays SAFE or WARNING messages on an OLED display.
- Activates LED and buzzer alerts when configured hazard conditions are detected.

## Hardware Components
- ESP32 Development Board
- Rain Sensor Module
- HC-SR04 Ultrasonic Sensor
-  OLED Display (128×64, I2C)
- Red LED
- Green LED
- Buzzer
- Connecting wires
- Breadboard
- USB power supply

## Software and Technologies
- Arduino IDE
- Embedded C/C++
- ESP32
- Sensor interfacing
- I2C communication
- Adafruit GFX Library
- Adafruit SSD1306 Library

## Working Principle
1. The rain sensor monitors rainfall conditions.
2. The ultrasonic sensor measures the distance to nearby objects.
3. The ESP32 reads and processes the sensor values.
4. The system evaluates the readings against programmed thresholds.
5. The OLED displays SAFE or WARNING based on the configured conditions.
6. LEDs and the buzzer provide additional alerts.

## Applications
- Smart road safety systems
- Rainy-weather road monitoring
- Waterlogging awareness
- Intelligent transportation systems
- IoT-based road monitoring prototypes

## Future Enhancements
- GPS-based hazard location tracking
- Wireless alerts through IoT
- Cloud-based road condition monitoring
- Mobile application integration
- Multiple sensor nodes for road coverage
- Machine learning-based risk assessment

## Project Status
Hardware prototype developed as part of a hardware hackathon project.

**Note:** HydroVigil is an experimental warning prototype. It does not directly measure tyre-road friction or certify whether a road is safe from hydroplaning.

## License
MIT License (if selected for this repository).
