# Arduino-Based IoT Projects

## Overview

This repository contains six practical projects developed as part of the **Computing Things (5COM2004)** coursework for the Bachelor of Computer Science programme.

The projects use the **Arduino Uno R3** microcontroller to explore different concepts in the Internet of Things (IoT), embedded systems, sensor integration, data processing, security and power management.

Each task demonstrates a different application of Arduino programming and hardware interaction.

## Projects Included

### 1. Automatic Lighting System (CW1)

An automatic lighting system that uses a Light Dependent Resistor (LDR) to detect the surrounding light level.

**Main features:**
- Reads ambient light levels using an LDR sensor.
- Converts analogue readings into voltage values.
- Automatically turns an LED ON when the environment is dark.
- Turns the LED OFF when sufficient light is detected.
- Displays sensor readings and light conditions through the Serial Monitor.

**Hardware:** Arduino Uno R3, LDR sensor, LED and resistors.

### 2. Real-Time Data Processing (CW2)

A temperature monitoring system that uses a DHT22 sensor to collect and analyse temperature readings.

**Main features:**
- Collects temperature readings every second.
- Stores ten temperature readings in an array.
- Calculates minimum temperature.
- Calculates maximum temperature.
- Calculates average temperature.
- Calculates standard deviation.
- Displays the results through the Serial Monitor.

**Hardware:** Arduino Uno R3 and DHT22 temperature sensor.

**Library:** DHT Sensor Library.

### 3. Controls and Dashboard (CW3)

An LDR-based LED control program that demonstrates sensor input and automatic output control.

**Main features:**
- Reads light intensity through an LDR sensor.
- Displays analogue sensor readings in the Serial Monitor.
- Turns the LED ON when the light level is below a defined threshold.
- Turns the LED OFF when the light level is above the threshold.

**Hardware:** Arduino Uno R3, LDR sensor and LED.

### 4. Password Security Using SHA-256 (CW4)

A demonstration of password security concepts using the SHA-256 cryptographic hashing algorithm.

**Main features:**
- Initialises the SHA-256 hashing algorithm.
- Processes an input string.
- Generates a 256-bit hash value.
- Displays the resulting hash in hexadecimal format through the Serial Monitor.

**Hardware:** Arduino Uno R3.

**Library:** Arduino SHA-256 library.

### 5. Power Saving Using Deep Sleep (CW5)

A power-saving implementation that explores the Arduino's low-power sleep mode and interrupt-based wake-up functionality.

**Main features:**
- Uses the Power-Down sleep mode.
- Reduces power consumption while the system is sleeping.
- Uses an external interrupt for wake-up.
- Detects short touches and longer touches.
- Executes different actions depending on the touch duration.
- Returns to sleep after a defined awake period.

**Hardware:** Arduino Uno R3 and jumper wire.

**Libraries:** AVR Sleep and AVR Power libraries.

### 6. Intrusion Detection System (CW6)

A basic motion-based detection system using a Passive Infrared (PIR) sensor and an RGB LED.

**Main features:**
- Detects movement using a PIR sensor.
- Uses an Interrupt Service Routine (ISR) to respond to motion.
- Generates a random RGB colour when motion is detected.
- Displays the generated RGB values through the Serial Monitor.
- Keeps the RGB LED ON for ten seconds.
- Automatically switches the LED OFF after the specified period.

**Hardware:** Arduino Uno R3, PIR motion sensor and RGB LED.

---

## Technologies and Tools

- Arduino Uno R3
- Arduino IDE
- Embedded C/C++ (Arduino programming)
- Sensors and electronic components
- Serial Monitor
- SHA-256 hashing algorithm
- Interrupt-based programming
- Real-time data processing
- Low-power embedded systems

## Repository Structure

```text
Arduino-IoT-Projects/
│
├── CW1_AutomaticLighting/
│   └── CW1_AutomaticLighting.ino
│
├── CW2/
│   └── CW2.ino
│
├── CW3_ControlsDashboard/
│   └── CW3_ControlsDashboard.ino
│
├── CW4/
│   └── CW4.ino
│
├── CW5_PowerSaving/
│   └── CW5_PowerSaving.ino
│
├── CW6/
│   └── CW6.ino
│
├── 5COM2004_CT_Project_SCSJ2400312.pdf
│
└── README.md
```

## Requirements

To run these projects, you will need:

1. Arduino IDE installed on your computer.
2. Arduino Uno R3 board.
3. The hardware components specified for each task.
4. The required libraries for the DHT22 sensor and SHA-256 implementation.

## How to Run

1. Clone or download this repository.
2. Open the required project folder.
3. Open the corresponding `.ino` file using Arduino IDE.
4. Connect the Arduino Uno R3 to your computer.
5. Assemble the circuit according to the hardware requirements.
6. Install any required libraries.
7. Select Arduino Uno as the board in Arduino IDE.
8. Select the correct communication port.
9. Upload the code to the Arduino board.
10. Open the Serial Monitor to view the output where applicable.

## Learning Outcomes

Through these six practical exercises, this project provided experience in:

- Understanding the fundamentals of IoT and embedded systems.
- Interfacing sensors and electronic components with Arduino.
- Reading and processing real-time sensor data.
- Performing basic statistical calculations.
- Implementing cryptographic hashing.
- Understanding interrupts and low-power programming.
- Developing basic motion detection systems.
- Controlling electronic outputs using sensor information.

## Contributors

**Meriem Boudebza** BSc Computer Science (AI), SEGi University / University of Hertfordshire
**Ayesha Shakoor**

Bachelor of Computer Science  
Computing Things (5COM2004)

## Academic Project

This repository contains coursework developed for educational and learning purposes.
