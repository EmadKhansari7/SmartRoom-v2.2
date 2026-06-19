#include "pins.h"
#include "protocol.h"

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_LAMP, OUTPUT);
  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_FAN_LOW, OUTPUT);
  pinMode(RELAY_FAN_HIGH, OUTPUT);
  
  pinMode(LED_LAMP, OUTPUT);
  pinMode(LED_COOLER, OUTPUT);
  pinMode(LED_TIMER, OUTPUT);
  pinMode(LED_PID, OUTPUT);
  
  digitalWrite(RELAY_LAMP, RELAY_OFF);
  digitalWrite(RELAY_PUMP, RELAY_OFF);
  digitalWrite(RELAY_FAN_LOW, RELAY_OFF);
  digitalWrite(RELAY_FAN_HIGH, RELAY_OFF);
  
  digitalWrite(LED_LAMP, LOW);
  digitalWrite(LED_COOLER, LOW);
  digitalWrite(LED_TIMER, LOW);
  digitalWrite(LED_PID, LOW);
  
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PID, HIGH);
    delay(100);
    digitalWrite(LED_PID, LOW);
    delay(100);
  }
  
  Serial.println("ARDUINO READY");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd += '\n';
    
    if (cmd == CMD_LAMP_ON) {
      digitalWrite(RELAY_LAMP, RELAY_ON);
      digitalWrite(LED_LAMP, HIGH);
    } else if (cmd == CMD_LAMP_OFF) {
      digitalWrite(RELAY_LAMP, RELAY_OFF);
      digitalWrite(LED_LAMP, LOW);
    } else if (cmd == CMD_PUMP_ON) {
      digitalWrite(RELAY_PUMP, RELAY_ON);
      digitalWrite(LED_COOLER, HIGH);
    } else if (cmd == CMD_PUMP_OFF) {
      digitalWrite(RELAY_PUMP, RELAY_OFF);
      digitalWrite(LED_COOLER, LOW);
    } else if (cmd == CMD_FAN_LOW_ON) {
      digitalWrite(RELAY_FAN_LOW, RELAY_ON);
    } else if (cmd == CMD_FAN_LOW_OFF) {
      digitalWrite(RELAY_FAN_LOW, RELAY_OFF);
    } else if (cmd == CMD_FAN_HIGH_ON) {
      digitalWrite(RELAY_FAN_HIGH, RELAY_ON);
    } else if (cmd == CMD_FAN_HIGH_OFF) {
      digitalWrite(RELAY_FAN_HIGH, RELAY_OFF);
    } else if (cmd == CMD_PID_ON) {
      digitalWrite(LED_PID, HIGH);
    } else if (cmd == CMD_PID_OFF) {
      digitalWrite(LED_PID, LOW);
    } else if (cmd == CMD_TIMER_ON) {
      digitalWrite(LED_TIMER, HIGH);
    } else if (cmd == CMD_TIMER_OFF) {
      digitalWrite(LED_TIMER, LOW);
    } else if (cmd == CMD_EMERGENCY) {
      digitalWrite(RELAY_LAMP, RELAY_OFF);
      digitalWrite(RELAY_PUMP, RELAY_OFF);
      digitalWrite(RELAY_FAN_LOW, RELAY_OFF);
      digitalWrite(RELAY_FAN_HIGH, RELAY_OFF);
      digitalWrite(LED_LAMP, LOW);
      digitalWrite(LED_COOLER, LOW);
      digitalWrite(LED_TIMER, LOW);
      digitalWrite(LED_PID, LOW);
    }
  }
}
