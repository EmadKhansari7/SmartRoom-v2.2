#ifndef DHT_SAFE_H
#define DHT_SAFE_H

#include <DHT.h>

class DHTSafe {
private:
  DHT* dht;
  float lastValidTemp;
  unsigned long lastReadTime;
  unsigned long readInterval;
  uint8_t failCount;
  
public:
  DHTSafe(uint8_t pin, uint8_t type, unsigned long interval = 2000) {
    dht = new DHT(pin, type);
    lastValidTemp = 24.0;
    lastReadTime = 0;
    readInterval = interval;
    failCount = 0;
  }
  
  void begin() {
    dht->begin();
    delay(100);
    float test = dht->readTemperature();
    if (!isnan(test)) lastValidTemp = test;
  }
  
  float readTemperature() {
    if (millis() - lastReadTime < readInterval) {
      return lastValidTemp;
    }
    lastReadTime = millis();
    
    float temp = dht->readTemperature();
    
    if (isnan(temp) || temp < -10 || temp > 85) {
      failCount++;
      if (failCount > 10) {
        lastValidTemp = 24.0;
      }
      return lastValidTemp;
    }
    
    failCount = 0;
    lastValidTemp = temp;
    return temp;
  }
  
  bool isHealthy() {
    return failCount < 5;
  }
};

#endif
