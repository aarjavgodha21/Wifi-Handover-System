# ESP8266 Wi-Fi Handover & Beam Switching Simulator

This Arduino project simulates a cellular handover and beam-switching mechanism using an ESP8266 microcontroller and a 16x2 I2C LCD display. It monitors specific Wi-Fi SSIDs to represent different base stations (BS) and antenna beams, and dynamically switches between them based on Received Signal Strength Indicator (RSSI) levels.

## Features
- **Beam Space Switching (Level 1)**: Switches between different beams ("BmA", "BmB") within the same Base Station ("BS1") if the signal strength of the alternative beam exceeds the current one by a hysteresis margin.
- **Cell Handover (Level 2)**: Hands over connection completely to a different Base Station ("BS2") when its signal strength significantly outperforms the current base station.
- **Real-Time LCD Status Updates**: Displays scanning status, current active Base Station, active beam, and RSSI in decibels (dBm).

## Hardware Requirements
- ESP8266 Development Board (e.g., NodeMCU, Wemos D1 Mini)
- 16x2 LCD Display with I2C Module (Address typically `0x27`)
- Jumper wires

## Dependencies / Libraries
You will need the following libraries installed in your Arduino IDE:
- `Wire.h` (Built-in I2C library)
- `ESP8266WiFi.h` (Built-in for ESP8266 boards)
- `LiquidCrystal_I2C.h` (Can be installed via Arduino Library Manager)

## Configuration
Before uploading, you may want to modify the target SSID constants to match the networks/hotspots you are testing with:

```cpp
const char* BS1_BeamA = "Aarjav OnePlus 11"; // Represents Base Station 1, Beam A
const char* BS1_BeamB = "Archis iPhone";     // Represents Base Station 1, Beam B
const char* BS2_BeamA = "SRMIST";            // Represents Base Station 2
```

## How It Works
The system continuously scans the available Wi-Fi networks around it. It checks the RSSI of the specified SSIDs. A hysteresis constraint of `5` dB is enforced to prevent rapid, continuous Switching/Ping-Pong effects when signal strengths fluctuate near the same values.

1. Retrieves all network RSSI values.
2. Compares the two beams of BS1.
3. Compares the best signal of BS1 with BS2.
4. Executes beam switch or cell handover as logic implies.
5. Updates the 16x2 LCD with the newest connection parameters.
