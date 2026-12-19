# ESP32-S3 N16R8 WiFi Mapper

**Please don't forget that i'm not a developer nor an engineer. I'm just a curious dude trying to learn new things to have the future i yearn for.**

A portable Wi-Fi signal mapping and monitoring project built around the ESP32-S3 N16R8.

The project scans nearby Wi-Fi networks and displays their information on a 0.96" OLED screen. Using a rotary encoder, you can navigate detected networks, inspect their signal strength, and trigger manual or automatic scans.

**Developed by [sulfurpooper](https://github.com/sulfurpooper)**

---

## Project Preview

![Project Preview](https://raw.githubusercontent.com/sulfurpooper/esp32-s3-n16r8-wifi-mapper/main/images/IMG_0953.jpg)

*A portable ESP32-S3 Wi-Fi mapper.*

## Features

- **Wi-Fi Network Scanning:** Detects nearby Wi-Fi networks.
- **OLED Interface:** Displays network names, signal strength (RSSI), and channel information.
- **Rotary Encoder Navigation:** Browse detected networks using a physical rotary encoder.
- **Network Details:** Select a network to inspect its information.
- **Signal Strength Indicators:** Three LEDs provide a visual indication of signal quality.
- **Manual Scanning:** Trigger a new scan whenever you want.
- **Automatic Scanning:** Automatically refreshes network results every 20 seconds when enabled.

## Hardware

| Component | Description |
|---|---|
| ESP32-S3 N16R8 | Main microcontroller |
| 0.96" OLED | 128×64 I2C display |
| KY-040 | Rotary encoder module |
| Green LED | Strong signal indicator |
| Blue LED | Medium signal indicator |
| Red LED | Weak signal indicator |
| 220Ω resistors | LED current limiting |
| Breadboard and jumper wires | Prototyping and connections |

### Pin Configuration

| Component | ESP32-S3 GPIO |
|---|---:|
| OLED SDA | GPIO 8 |
| OLED SCL | GPIO 9 |
| Green LED | GPIO 11 |
| Blue LED | GPIO 12 |
| Red LED | GPIO 13 |
| Encoder CLK / S1 | GPIO 15 |
| Encoder DT / S2 | GPIO 16 |
| Encoder KEY | GPIO 17 |
| Encoder VCC | 3.3V |
| Encoder GND | GND |

## User Interface

Click the thumbnail to watch the Wi-Fi Mapper's network browser in action.

[![ESP32-S3 Wi-Fi Mapper Demo](https://img.youtube.com/vi/GjyiGEFbayU/hqdefault.jpg)](https://www.youtube.com/shorts/GjyiGEFbayU)

The interface allows you to:

1. Browse detected Wi-Fi networks.
2. Select a network to view its details.
3. Return to the network list.
4. Enable or disable automatic scanning.
5. Trigger a manual scan.

![Project Preview](https://raw.githubusercontent.com/sulfurpooper/esp32-s3-n16r8-wifi-mapper/main/images/IMG_0966.jpg)

## Signal Strength

The mapper uses RSSI (Received Signal Strength Indicator), measured in dBm, to estimate Wi-Fi signal strength.

RSSI values closer to zero generally indicate a stronger signal.

| RSSI | Approximate Quality |
|---|---|
| -30 to -50 dBm | Excellent |
| -51 to -60 dBm | Very Good |
| -61 to -70 dBm | Good |
| -71 to -80 dBm | Weak |
| -81 to -90 dBm | Very Weak |
| Below -90 dBm | Extremely Weak |

Actual signal quality depends on environmental conditions, interference, distance, and antenna characteristics.

## Software Requirements

- Arduino IDE
- ESP32 Arduino Core
- Adafruit GFX Library
- Adafruit SSD1306 Library

The following libraries are included with the ESP32 Arduino core:

- `WiFi.h`
- `Wire.h`

## Installation

1. Install the Arduino IDE.
2. Install the ESP32 board package.
3. Install the Adafruit GFX and Adafruit SSD1306 libraries.
4. Connect your ESP32-S3 to your computer.
5. Select the appropriate ESP32-S3 board and COM port.
6. Open the `.ino` sketch.
7. Upload the code.

## How It Works

The ESP32-S3 uses its built-in Wi-Fi hardware to perform passive network scanning.

Detected networks are stored temporarily in memory and displayed through the OLED interface.

The rotary encoder provides navigation, while the LEDs visually represent the selected network's signal strength.

Automatic scanning refreshes the results at regular intervals without requiring manual interaction.

## Project Status

**Version 1.0 — Working prototype**

The core functionality is implemented and operational.

Future improvements may include:

- Live RSSI graphs.
- Signal history tracking.
- Improved network information display.
- Better interface animations.
- Portable enclosure design.

[![ESP32-S3 Wi-Fi Mapper](https://img.youtube.com/vi/A-UyQChRqXo/hqdefault.jpg)](https://www.youtube.com/shorts/A-UyQChRqXo)

## Disclaimer

This project is intended for educational purposes and passive Wi-Fi monitoring.

It does not intentionally interfere with, disconnect, or disrupt wireless networks.

Only use network information responsibly and respect the privacy of others.

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.

---

**Built with curiosity and an ESP32-S3.**
