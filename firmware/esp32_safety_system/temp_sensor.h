#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H

#include <Arduino.h>
#include <DHT.h>
#include "pins.h"

// ============================================================================
// MODULE: TEMPERATURE SENSOR DHT11 (ID 4)
// Doc nhiet do moi truong qua chan GPIO 4 (PIN_DS18B20)
// ============================================================================

#ifndef DEVICE_DISCONNECTED_C
  #define DEVICE_DISCONNECTED_C -127.0
#endif

static DHT _dht(PIN_DS18B20, DHT11);

// Khoi tao cam bien nhiet do DHT11
void tempInit(int dataPin) {
  (void)dataPin;
  _dht.begin();
  Serial.println("[DHT11] Khoi tao cam bien nhiet do DHT11 thanh cong!");
}

// Doc nhiet do moi truong (don vi: do C). Tra ve -127.0 neu loi doc.
float tempReadCelsius() {
  float t = _dht.readTemperature();
  return isnan(t) ? DEVICE_DISCONNECTED_C : t;
}

#endif // TEMP_SENSOR_H
