/***************************************************************************************************
 * OVMS WifiConsole Configuration
 */

#ifndef WIFICONSOLE_CONFIG_H
#define WIFICONSOLE_CONFIG_H

// OVMS Module Connection:
const char* wifiSSID            = "OVMS-Twizy";     // OVMS wifi network ID (normally AP network)
const char* wifiPassword        = ""; // OVMS wifi password
const char* ovmsHost            = "192.168.4.1";    // OVMS module IP address on Wifi network
const char *ovmsAPIKey          = ""; // OVMS command apikey, normally = admin password

// OVMS Tuning Defaults:
const int defaultRecupLevel     = 18;               // set to 21 for Twizy45

// User Interface:
const int sleepTimeout          = 30;               // enter sleep mode after n seconds
const int dimTimeout            = 5;                // dim display after n seconds
const int applyTimeout          = 8;                // apply config change after n 1/10 seconds
const int socTimeout            = 3;                // show SOC on boot for n seconds (button: push/hold)

const int maxButtons            = 10;               // max profile buttons allowed

// Battery Monitoring:
const bool batteryMonitoringEnabled = false;       // Set to false to disable battery monitoring
const int batteryPin            = 36;               // GPIO36 (ADC1_CH0) for battery voltage monitoring (LOLIN32 Lite compatible) needs a voltage divider
const float vbatCalibration     = 0.000805664f;     // ESP32 12-bit ADC calibration (adjust based on your setup)
const float vbatAlert           = 3.55f;            // display BATT LOW info below this voltage level
const float vbatLimit           = 3.45f;            // inhibit operation below this voltage level

// Hardware Pin Definitions:
const int encoderPinA = 14;
const int encoderPinB = 12;
const int encoderPinSW = 13;
const int displaySDA = 19;
const int displaySCL = 22;

// Display configuration:
const int displayWidth          = 128;              // Display width in pixels (128 for most common OLED)
const int displayHeight         = 64;               // Display height in pixels (64 for most common OLED)
const int displayPinReset       = -1;               // set if display RST is on separate IO pin
const int displayI2CAddress     = 0x3C;             // I2C address for SSD1306 display (usually 0x3C or 0x3D)

#endif // WIFICONSOLE_CONFIG_H