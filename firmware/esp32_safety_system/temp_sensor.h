#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ============================================================================
// MODULE: TEMPERATURE SENSOR DS18B20 (ID 4 - Phu trach: Nguyen Khanh Toan)
// Ban chat vat ly: Su phu thuoc nhiet do cua dien ap tiep giap p-n.
// Giao tiep so chuan 1-Wire (Open-Drain) tren 1 day duy nhat DQ (GPIO 4),
// bat buoc co dien tro keo len 4.7 kOhm noi tu DQ len 3.3V.
// ============================================================================

static OneWire* _oneWire = nullptr;
static DallasTemperature* _ds18b20 = nullptr;

// Khoi tao bus 1-Wire va cam bien DS18B20
void tempInit(int dataPin) {
  _oneWire = new OneWire(dataPin);
  _ds18b20 = new DallasTemperature(_oneWire);
  _ds18b20->begin();
  _ds18b20->setResolution(12);  // Do phan giai 12-bit (±0.5°C theo Proposal)
  Serial.println("[DS18B20] Khoi tao cam bien nhiet do 1-Wire thanh cong!");
}

// Doc nhiet do moi truong (don vi: do C). Tra ve DEVICE_DISCONNECTED_C (-127.0) neu loi day.
float tempReadCelsius() {
  if (!_ds18b20) return DEVICE_DISCONNECTED_C;
  _ds18b20->requestTemperatures();
  return _ds18b20->getTempCByIndex(0);
}

#endif // TEMP_SENSOR_H
