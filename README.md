# OVMS WifiConsole - PlatformIO Version

This is a PlatformIO conversion of the original Arduino IDE project for the OVMS WifiConsole.

## Overview

The OVMS WifiConsole is a wireless tuning console for OVMS v3 / Renault Twizy that supports loading profiles and changing the neutral/brake recuperation levels as well as the drive power level on the fly.

## Hardware Requirements

- LOLIN32 Lite or similar ESP32 development board
- OLED display 128x64 (SSD1306, I2C, configurable)
- Rotary Encoder 5-pin SW,GND, A, GND and B
- LiPo battery, e.g. 400 mAh (optional) see batteryMonitoringEnabled

## Software Requirements

- OVMS v3: https://github.com/openvehicles/Open-Vehicle-Monitoring-System-3
- OVMS script plugin WifiConsole.js needs to be installed (see extras folder)

## Libraries Used

The following libraries are automatically managed by PlatformIO:

- Adafruit SSD1306
- Adafruit GFX Library
- WiFi (ESP32 built-in)
- HTTPClient (ESP32 built-in)
- Preferences (ESP32 built-in)

## ESP32 Conversion

This version has been converted from the original ESP8266 version to run on ESP32. Key changes include:

- **Persistent Storage**: Uses ESP32 Preferences library instead of RTC memory
- **WiFi Libraries**: Uses ESP32 WiFi and HTTPClient libraries
- **ADC**: Configured for ESP32's 12-bit ADC with GPIO36 for battery monitoring
- **Deep Sleep**: Uses ESP32 deep sleep API

## Pin Configuration

Default pin assignments for LOLIN32 Lite:
- **Rotary Encoder A**: GPIO12 (Rotation)
- **Rotary Encoder B**: GPIO13 (Rotation)
- **Rotary Encoder SW**: GPIO14 (Switch/Button)
- **Battery Monitor**: GPIO36 (ADC1_CH0) - DISABLED by default
- **I2C SDA**: GPIO23 (custom)
- **I2C SCL**: GPIO19 (custom)

## Configuration

1. Edit `include/WifiConsole_config.h` to configure:
   - WiFi SSID and password for your OVMS module
   - OVMS host IP address (usually 192.168.4.1)
   - OVMS API key (usually the admin password)
   - Hardware pin assignments
   - Battery monitoring calibration (adjust vbatCalibration for ESP32's 12-bit ADC)
   - PINS

2. Install the OVMS script:
   - Copy `extras/WifiConsole.js` to `/store/scripts/lib/WifiConsole.js` on your OVMS module
   - Add `wificon = require("lib/WifiConsole");` to `/store/scripts/ovmsmain.js`
   - Execute `script reload` on OVMS console

## Build and Upload

```bash
# Build the project
pio run

# Upload to device
pio run --target upload

# Monitor serial output
pio device monitor
```

## Usage

- Push the rotary encoder knob to change pages
- Turn the rotary encoder to change values
- Pages:
  - 0: Profile selector
  - 1: Neutral recuperation level
  - 2: Brake recuperation level
  - 3: Drive power level

## Original Version

This project was originally developed by Michael Balzer:
- V1.0  2019-10-05
- V1.1  2020-01-02

## License

This is free software under GNU Lesser General Public License (LGPL)
https://www.gnu.org/licenses/lgpl.html