#ifndef BUZZER_ALARM_H
#define BUZZER_ALARM_H

#include <Arduino.h>

// ============================================================================
// MODULE: BUZZER ALARM (ID 5 - Dieu khien coi bao dong tu xa & tu dong)
// Ban chat vat ly: Passive Buzzer dung hieu ung ap dien (Piezoelectric).
// Can cap xung vuong tan so am thanh (2000 Hz) qua ham tone() de mang thach anh
// co gian lien tuc tao song am.
// ============================================================================

static int _buzzerPin = -1;
static bool _buzzerActive = false;

// Khoi tao chan GPIO cho coi Buzzer
void buzzerInit(int pin) {
  _buzzerPin = pin;
  pinMode(_buzzerPin, OUTPUT);
  noTone(_buzzerPin);
  _buzzerActive = false;
}

// Bat hoac tat coi bao dong
void buzzerSetState(bool turnOn) {
  if (_buzzerPin < 0) return;

  _buzzerActive = turnOn;
  if (turnOn) {
    tone(_buzzerPin, 2000);   // Phat xung vuong 2000 Hz -> coi hu
    Serial.println("[BUZZER] DA BAT COI BAO DONG (2000 Hz)");
  } else {
    noTone(_buzzerPin);       // Ngat xung -> mang thach anh dung yen -> tat coi
    Serial.println("[BUZZER] DA TAT COI BAO DONG");
  }
}

// Xu ly lenh chuoi ("ON" / "OFF") nhan tu MQTT Topic
void buzzerHandleCommand(const String& cmd) {
  String c = cmd;
  c.trim();
  c.toUpperCase();

  if (c == "ON" || c == "1") {
    buzzerSetState(true);
  } else if (c == "OFF" || c == "0") {
    buzzerSetState(false);
  }
}

#endif // BUZZER_ALARM_H
