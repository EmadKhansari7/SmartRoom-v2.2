#ifndef CONFIG_H
#define CONFIG_H

// WiFi Settings
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
bool useStaticIP = true;
IPAddress local_IP(192, 168, 1, 200);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);

// System Settings
float defaultTargetTemp = 24.0;
float minTargetTemp = 15.0;
float maxTargetTemp = 40.0;
float hysteresisBand = 0.5;

unsigned long defaultTimerMinutes = 60;
unsigned long maxTimerMinutes = 720;

// Relay Logic (LOW = ON for most relay modules)
#define RELAY_ON   LOW
#define RELAY_OFF  HIGH

// Cooler Timing (milliseconds)
unsigned long pumpToFanDelay = 60000;  // 60 seconds
unsigned long pumpOffDelay = 10000;    // 10 seconds

// Button Debounce
unsigned long debounceDelay = 50;

#endif
