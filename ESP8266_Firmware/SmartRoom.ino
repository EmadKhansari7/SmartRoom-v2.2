#include <ESP8266WiFi.h>
#include "config.h"
#include "pins.h"
#include "protocol.h"
#include "dht_safe.h"
#include "system_states.h"
#include "web_interface.h"

void connectWiFi() {
  if (useStaticIP) {
    WiFi.config(local_IP, gateway, subnet);
  }
  
  WiFi.begin(ssid, password);
  digitalWrite(LED_WIFI, LOW);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    attempts++;
    Serial.print(".");
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(LED_WIFI, HIGH);
    Serial.println("\n✅ WiFi connected");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    addEvent("WiFi connected - IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\n⚠️ WiFi failed - running offline mode");
    addEvent("⚠️ WiFi connection failed");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n\n=== SmartRoom v2.2 Starting ===");
  
  initSystem();
  connectWiFi();
  setupWebServer();
  
  addEvent("System ready - SmartRoom v2.2");
}

void loop() {
  handleWebClient();
  handleButtons();
  updatePID();
  updateCoolerStateMachine();
  updateTimer();
  
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  
  delay(10);
}
