#ifndef PINS_H
#define PINS_H

// DHT11 on D4 (GPIO2) - needs 4.7k pull-up
#define DHT_PIN     2

// Buttons (INPUT_PULLUP - press = LOW)
#define BTN_LAMP    5   // D1
#define BTN_COOLER  0   // D3  
#define BTN_PID     12  // D6
#define BTN_TIMER   13  // D7
#define BTN_EMERGENCY 14 // D5

// LED indicator
#define LED_WIFI    16  // D0 (built-in LED on NodeMCU)

#endif
