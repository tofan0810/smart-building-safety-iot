#ifndef GAS_SENSOR_H
#define GAS_SENSOR_H

#include <Arduino.h>
#include <MQUnifiedsensor.h>

// ============================================================================
// MODULE: GAS SENSOR MQ-2 (ID 2 - Chuan Datasheet voi thu vien MQUnifiedsensor)
// Ban chat vat ly:
//   1. Doc ADC 12-bit (0..4095) tren GPIO 34 (ADC1) -> dien ap Vout (0..3.3V)
//   2. Tinh dien tro cam bien Rs tu cau phan ap: Rs = ((Vcc - Vout) / Vout) * RL
//   3. Tinh nong do khi LPG theo duong cong Log-Log datasheet MQ-2:
//      PPM = a * (Rs / R0)^b   (LPG: a = 574.25, b = -2.222, RatioCleanAir = 9.83)
// ============================================================================

#define MQ2_BOARD               "ESP-32"
#define MQ2_VOLTAGE_RES         3.3     // Dien ap tham chieu ADC ESP32 (3.3V)
#define MQ2_ADC_BIT_RES         12      // Do phan giai ADC 12-bit (0..4095)
#define MQ2_TYPE                "MQ-2"
#define MQ2_RATIO_CLEAN_AIR     9.83    // Ti so Rs/R0 trong khong khi sach (Datasheet MQ-2)
#ifndef MQ2_RL_KOHM
  #define MQ2_RL_KOHM           10.0    // Dien tro tai RL = 10 kOhm tren module MQ-2 (mac dinh neu config.h chua khai bao)
#endif
#ifndef MQ2_R0_DEFAULT
  #define MQ2_R0_DEFAULT        3.94    // Gia tri R0 da hieu chuan trong khong khi sach (kOhm)
#endif
#ifndef MQ2_MAX_PPM
  #define MQ2_MAX_PPM           1000    // Gioi han tran thang do Gas (ppm)
#endif

static MQUnifiedsensor* _mq2 = nullptr;

// Khoi tao cam bien MQ-2 voi thu vien MQUnifiedsensor
void gasInit(int adcPin) {
  pinMode(adcPin, INPUT);
  analogReadResolution(MQ2_ADC_BIT_RES);

  _mq2 = new MQUnifiedsensor(MQ2_BOARD, MQ2_VOLTAGE_RES, MQ2_ADC_BIT_RES, adcPin, MQ2_TYPE);
  _mq2->setRegressionMethod(1);  // _PPM = a * (Rs/R0)^b
  _mq2->setA(574.25);            // He so a cho khi LPG (Datasheet MQ-2)
  _mq2->setB(-2.222);            // He so b cho khi LPG (Datasheet MQ-2)
  _mq2->setRL(MQ2_RL_KOHM);
  _mq2->init();
  _mq2->setR0(MQ2_R0_DEFAULT);

  Serial.print("[MQ-2] Khoi tao MQUnifiedsensor thanh cong! R0 = ");
  Serial.println(MQ2_R0_DEFAULT);
}

// Ham tuy chon: Hieu chuan lai R0 trong khong khi sach (dung cho mach that ngoai doi)
void gasCalibrateCleanAir() {
  if (!_mq2) return;
  float calcR0 = 0;
  for (int i = 0; i < 10; i++) {
    _mq2->update();
    calcR0 += _mq2->calibrate(MQ2_RATIO_CLEAN_AIR);
    delay(100);
  }
  float r0 = calcR0 / 10.0;
  if (!isinf(r0) && r0 > 0) {
    _mq2->setR0(r0);
    Serial.print("[MQ-2] Hieu chuan R0 moi (khong khi sach): ");
    Serial.println(r0);
  }
}

// Doc nong do khi Gas (don vi: ppm) bang cong thuc Rs/R0 cua MQUnifiedsensor
int gasReadPpm() {
  if (!_mq2) return 0;
  _mq2->update();
  float ppm = _mq2->readSensor();

  if (isnan(ppm) || isinf(ppm) || ppm < 0) {
    ppm = 0;
  }
  // Gioi han 0..MQ2_MAX_PPM de khop thang do dong ho kim tren Web Dashboard
  return constrain((int)round(ppm), 0, MQ2_MAX_PPM);
}

#endif // GAS_SENSOR_H
