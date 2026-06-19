#ifndef SYSTEM_STATES_H
#define SYSTEM_STATES_H

#include "config.h"
#include "pins.h"
#include "protocol.h"
#include "dht_safe.h"

DHTSafe dht(DHT_PIN, DHT11, 2000);

bool lampState = false;
bool coolerActive = false;
bool pidMode = false;
bool timerActive = false;
bool emergencyStop = false;
int fanSpeed = 1;

float currentTemp = 24.0;
float targetTemp = defaultTargetTemp;

unsigned long timerEndTime = 0;
unsigned long timerDuration = defaultTimerMinutes * 60000;

bool pumpOn = false;
bool fanLowOn = false;
bool fanHighOn = false;
unsigned long pumpStartTime = 0;
unsigned long pumpOffRequestTime = 0;

enum CoolerState {
  COOLER_IDLE,
  COOLER_STARTING_PUMP,
  COOLER_WAITING_FAN,
  COOLER_RUNNING,
  COOLER_STOPPING_FAN,
  COOLER_WAITING_PUMP_OFF
};
CoolerState coolerState = COOLER_IDLE;

const int MAX_LOG = 5;
String eventLog[MAX_LOG];
int logIndex = 0;

void addEvent(String event) {
  eventLog[logIndex] = event;
  logIndex = (logIndex + 1) % MAX_LOG;
  Serial.print("[EVENT] ");
  Serial.println(event);
}

void setLamp(bool on) {
  lampState = on;
  Serial.println(on ? CMD_LAMP_ON : CMD_LAMP_OFF);
  addEvent(on ? "Lamp ON" : "Lamp OFF");
}

void setPump(bool on) {
  if (emergencyStop && on) return;
  pumpOn = on;
  Serial.println(on ? CMD_PUMP_ON : CMD_PUMP_OFF);
}

void setFanLow(bool on) {
  if (emergencyStop && on) return;
  if (on == fanLowOn) return;
  fanLowOn = on;
  Serial.println(on ? CMD_FAN_LOW_ON : CMD_FAN_LOW_OFF);
  addEvent(on ? "Fan LOW ON" : "Fan LOW OFF");
}

void setFanHigh(bool on) {
  if (emergencyStop && on) return;
  if (on == fanHighOn) return;
  
  if (on && !fanLowOn) {
    setFanLow(true);
    delay(100);
  }
  
  fanHighOn = on;
  Serial.println(on ? CMD_FAN_HIGH_ON : CMD_FAN_HIGH_OFF);
  addEvent(on ? "Fan HIGH ON" : "Fan HIGH OFF");
}

void setFanSpeed(int speed) {
  if (speed < 0 || speed > 2) return;
  fanSpeed = speed;
  
  if (speed == 0) {
    setFanHigh(false);
    setFanLow(false);
  } else if (speed == 1) {
    setFanHigh(false);
    setFanLow(true);
  } else if (speed == 2) {
    setFanLow(true);
    setFanHigh(true);
  }
}

void emergencyStopAll() {
  emergencyStop = true;
  coolerActive = false;
  timerActive = false;
  setPump(false);
  setFanHigh(false);
  setFanLow(false);
  fanSpeed = 1;
  pidMode = false;
  Serial.println(CMD_EMERGENCY);
  addEvent("EMERGENCY STOP");
}

void resetFromEmergency() {
  emergencyStop = false;
  addEvent("Emergency released");
}

void requestCoolerOn() {
  if (emergencyStop) return;
  if (coolerActive) return;
  coolerActive = true;
  coolerState = COOLER_STARTING_PUMP;
  setPump(true);
  pumpStartTime = millis();
  addEvent("Cooler starting");
}

void requestCoolerOff() {
  if (!coolerActive) return;
  coolerActive = false;
  timerActive = false;
  coolerState = COOLER_STOPPING_FAN;
  setFanHigh(false);
  setFanLow(false);
  fanSpeed = 1;
  pumpOffRequestTime = millis() + pumpOffDelay;
  addEvent("Cooler stopping");
}

void updateCoolerStateMachine() {
  switch(coolerState) {
    case COOLER_STARTING_PUMP:
      if (millis() - pumpStartTime >= pumpToFanDelay) {
        coolerState = COOLER_WAITING_FAN;
      }
      break;
      
    case COOLER_WAITING_FAN:
      if (fanSpeed >= 1 && !fanLowOn) setFanLow(true);
      if (fanSpeed >= 2 && !fanHighOn) setFanHigh(true);
      if (fanLowOn) coolerState = COOLER_RUNNING;
      break;
      
    case COOLER_RUNNING:
      break;
      
    case COOLER_STOPPING_FAN:
      if (!fanLowOn && !fanHighOn) {
        coolerState = COOLER_WAITING_PUMP_OFF;
      }
      break;
      
    case COOLER_WAITING_PUMP_OFF:
      if (millis() >= pumpOffRequestTime) {
        setPump(false);
        coolerState = COOLER_IDLE;
        addEvent("Cooler fully OFF");
      }
      break;
      
    default: break;
  }
}

void updatePID() {
  if (!pidMode) return;
  if (timerActive) return;
  if (emergencyStop) return;
  
  currentTemp = dht.readTemperature();
  
  if (currentTemp < targetTemp - hysteresisBand) {
    if (coolerActive) requestCoolerOff();
    setFanSpeed(0);
  } else if (currentTemp > targetTemp + hysteresisBand) {
    if (!coolerActive) requestCoolerOn();
    if (currentTemp > targetTemp + 2.0) {
      setFanSpeed(2);
    } else {
      setFanSpeed(1);
    }
  } else {
    if (!coolerActive) requestCoolerOn();
    setFanSpeed(1);
  }
}

void startTimer() {
  if (!coolerActive) {
    addEvent("Timer not started - Cooler is OFF");
    return;
  }
  
  if (timerActive) {
    timerActive = false;
    Serial.println(CMD_TIMER_OFF);
    addEvent("Timer cancelled");
    return;
  }
  
  timerDuration = defaultTimerMinutes * 60000;
  timerActive = true;
  timerEndTime = millis() + timerDuration;
  Serial.println(CMD_TIMER_ON);
  addEvent("Timer started (" + String(defaultTimerMinutes) + " min)");
}

void startTimerWithMinutes(unsigned long minutes) {
  if (!coolerActive) {
    addEvent("Timer not started - Cooler is OFF");
    return;
  }
  
  if (timerActive) {
    timerActive = false;
    Serial.println(CMD_TIMER_OFF);
    addEvent("Previous timer cancelled");
  }
  
  timerDuration = minutes * 60000;
  timerActive = true;
  timerEndTime = millis() + timerDuration;
  Serial.println(CMD_TIMER_ON);
  addEvent("Timer started (" + String(minutes) + " min)");
}

void cancelTimer() {
  if (!timerActive) return;
  timerActive = false;
  Serial.println(CMD_TIMER_OFF);
  addEvent("Timer cancelled");
}

void updateTimer() {
  if (!timerActive) return;
  if (millis() >= timerEndTime) {
    timerActive = false;
    Serial.println(CMD_TIMER_OFF);
    requestCoolerOff();
    addEvent("Timer finished - Cooler OFF");
  }
}

unsigned long lastDebounceTime[5] = {0};
bool lastButtonState[5] = {HIGH, HIGH, HIGH, HIGH, HIGH};
bool buttonProcessed[5] = {false};

void handleButtons() {
  unsigned long now = millis();
  int pins[] = {BTN_LAMP, BTN_COOLER, BTN_PID, BTN_TIMER, BTN_EMERGENCY};
  
  for (int i = 0; i < 5; i++) {
    bool reading = digitalRead(pins[i]);
    
    if (reading != lastButtonState[i]) {
      lastDebounceTime[i] = now;
    }
    
    if ((now - lastDebounceTime[i]) > debounceDelay && reading == LOW && !buttonProcessed[i]) {
      buttonProcessed[i] = true;
      
      switch(i) {
        case 0:
          setLamp(!lampState);
          break;
          
        case 1:
          if (!pidMode && !timerActive) {
            if (coolerActive) {
              requestCoolerOff();
              if (timerActive) {
                timerActive = false;
                Serial.println(CMD_TIMER_OFF);
                addEvent("Timer auto-cancelled");
              }
            } else {
              requestCoolerOn();
            }
          }
          break;
          
        case 2:
          pidMode = !pidMode;
          Serial.println(pidMode ? CMD_PID_ON : CMD_PID_OFF);
          addEvent(pidMode ? "PID ON" : "PID OFF");
          if (!pidMode && coolerActive && !timerActive) {
            requestCoolerOff();
          }
          break;
          
        case 3:
          if (coolerActive) {
            if (timerActive) {
              cancelTimer();
            } else {
              startTimer();
            }
          } else {
            addEvent("Timer ignored - Cooler is OFF");
          }
          break;
          
        case 4:
          if (!emergencyStop) {
            emergencyStopAll();
          } else {
            resetFromEmergency();
          }
          break;
      }
    }
    
    if (reading == HIGH) {
      buttonProcessed[i] = false;
    }
    
    lastButtonState[i] = reading;
  }
}

void initSystem() {
  pinMode(BTN_LAMP, INPUT_PULLUP);
  pinMode(BTN_COOLER, INPUT_PULLUP);
  pinMode(BTN_PID, INPUT_PULLUP);
  pinMode(BTN_TIMER, INPUT_PULLUP);
  pinMode(BTN_EMERGENCY, INPUT_PULLUP);
  pinMode(LED_WIFI, OUTPUT);
  
  dht.begin();
  
  Serial.println(CMD_LAMP_OFF);
  Serial.println(CMD_PUMP_OFF);
  Serial.println(CMD_FAN_LOW_OFF);
  Serial.println(CMD_FAN_HIGH_OFF);
  Serial.println(CMD_PID_OFF);
  Serial.println(CMD_TIMER_OFF);
  
  fanSpeed = 1;
  
  delay(500);
  addEvent("System initialized");
}

String getSystemStatusJSON() {
  currentTemp = dht.readTemperature();
  
  String json = "{";
  json += "\"temp\":" + String(currentTemp) + ",";
  json += "\"targetTemp\":" + String(targetTemp) + ",";
  json += "\"lamp\":" + String(lampState ? "true" : "false") + ",";
  json += "\"cooler\":" + String(coolerActive ? "true" : "false") + ",";
  json += "\"pid\":" + String(pidMode ? "true" : "false") + ",";
  json += "\"timer\":" + String(timerActive ? "true" : "false") + ",";
  json += "\"emergency\":" + String(emergencyStop ? "true" : "false") + ",";
  json += "\"fanSpeed\":" + String(fanSpeed) + ",";
  
  if (timerActive) {
    long remaining = (timerEndTime - millis()) / 60000;
    if (remaining < 0) remaining = 0;
    json += "\"timerRemaining\":" + String(remaining) + ",";
  } else {
    json += "\"timerRemaining\":0,";
  }
  
  json += "\"logs\":[";
  for (int i = 0; i < MAX_LOG; i++) {
    int idx = (logIndex - 1 - i + MAX_LOG) % MAX_LOG;
    if (eventLog[idx] != "") {
      if (i > 0) json += ",";
      json += "\"" + eventLog[idx] + "\"";
    }
  }
  json += "],";
  
  json += "\"wifiRSSI\":" + String(WiFi.RSSI());
  json += "}";
  
  return json;
}

#endif
