#ifndef KEYPAD_SERVO_H
#define KEYPAD_SERVO_H

// ============================================================================
// MODULE: keypad_servo.h (ID 3 - Phu trach: Nguyen Tien Cuong)
// Ban phim Keypad 4x4 + Servo SG90: mo cua bang PIN/Master PIN, tu dong khoa
// sau 5s, khoa ban phim 30s khi sai 3 lan, mo khan cap khi Gas/Nhiet vuot nguong.
// ============================================================================

#include <Arduino.h>
#include <Keypad.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "lcd_display.h"

#ifndef DOOR_PIN_SECRET
  #define DOOR_PIN_SECRET         "1234"
#endif
#ifndef DOOR_MASTER_PIN
  #define DOOR_MASTER_PIN         "9999"
#endif
#ifndef DOOR_AUTO_CLOSE_MS
  #define DOOR_AUTO_CLOSE_MS      5000
#endif
#ifndef KEYPAD_MAX_WRONG_TRIES
  #define KEYPAD_MAX_WRONG_TRIES  3
#endif
#ifndef KEYPAD_LOCK_DURATION_MS
  #define KEYPAD_LOCK_DURATION_MS 30000
#endif
#ifndef KEYPAD_IDLE_TIMEOUT_MS
  #define KEYPAD_IDLE_TIMEOUT_MS  4000
#endif
#ifndef KEYPAD_FEEDBACK_MS
  #define KEYPAD_FEEDBACK_MS      1200
#endif
#ifndef SERVO_LOCK_ANGLE
  #define SERVO_LOCK_ANGLE        0
#endif
#ifndef SERVO_UNLOCK_ANGLE
  #define SERVO_UNLOCK_ANGLE      90
#endif

static char _kpKeys[4][4] = {
  {'1','2','3','A'}, {'4','5','6','B'},
  {'7','8','9','C'}, {'*','0','#','D'}
};
static byte _kpRowPins[4] = { PIN_KEYPAD_R1, PIN_KEYPAD_R2, PIN_KEYPAD_R3, PIN_KEYPAD_R4 };
static byte _kpColPins[4] = { PIN_KEYPAD_C1, PIN_KEYPAD_C2, PIN_KEYPAD_C3, PIN_KEYPAD_C4 };
static Keypad _keypad(makeKeymap(_kpKeys), _kpRowPins, _kpColPins, 4, 4);

static Servo _doorServo;
static String _userPin = DOOR_PIN_SECRET, _masterPin = DOOR_MASTER_PIN;
static String _inputPin = "", _webMsg = "San sang! (MQTT)";
static bool _doorOpen = false, _emergency = false, _locked = false, _typing = false;
static int _wrongCount = 0;
static unsigned long _openMs = 0, _lockMs = 0, _lastKeyMs = 0, _fbUntilMs = 0;

// Mo / dong chot cua Servo SG90
void doorOpen() {
  if (!_doorOpen) { _doorServo.write(SERVO_UNLOCK_ANGLE); _doorOpen = true; Serial.println("[DOOR] Mo cua (90 deg)"); }
}
void doorClose() {
  if (_doorOpen) { _doorServo.write(SERVO_LOCK_ANGLE); _doorOpen = false; Serial.println("[DOOR] Khoa cua (0 deg)"); }
}

// Kiem tra ID 3 co dang chiem LCD khong & luu tin nhan tu Web (ID 1)
bool doorIsControllingLcd() { return _emergency || _locked || _typing || (_fbUntilMs > 0); }
void doorSetWebMessage(const String& msg) {
  _webMsg = msg;
  if (!doorIsControllingLcd()) lcdShowMessage(_webMsg);
}

// Khoi tao Servo SG90 ve goc khoa 0 do (goi trong setup)
void doorInit(const String& userPin = DOOR_PIN_SECRET, const String& masterPin = DOOR_MASTER_PIN) {
  _userPin = userPin; _masterPin = masterPin;
  ESP32PWM::allocateTimer(0);
  _doorServo.setPeriodHertz(50);
  _doorServo.write(SERVO_LOCK_ANGLE);
  _doorServo.attach(PIN_SERVO, 500, 2400);
  Serial.println("[DOOR] Khoi tao Keypad 4x4 & Servo SG90 thanh cong");
}

// Mo cua khan cap khi Gas > 400 ppm hoac Nhiet > 45 C, dong lai khi an toan
void doorSetEmergency(bool gasDanger, bool tempDanger, int gasPpm, float tempC) {
  if (gasDanger || tempDanger) {
    if (!_emergency) {
      _emergency = true; _typing = false; _fbUntilMs = 0; _inputPin = "";
      doorOpen();
      String d = (gasDanger && tempDanger) ? "GAS & HIGH TEMP"
               : (gasDanger ? "GAS LEAK:" + String(gasPpm) + "ppm" : "HIGH TEMP:" + String(tempC, 1) + "C");
      lcdShowTwoLines("! EMERGENCY !", d);
    }
  } else if (_emergency) {
    _emergency = false;
    doorClose();
    if (!_locked) lcdShowMessage(_webMsg);
  }
}

// Kiem tra ma PIN vua nhap (tra ve true neu vua bi khoa 30s de gui TOPIC_SECURITY)
static bool _checkPin(unsigned long now) {
  bool lockedNow = false;
  if (_inputPin == _userPin || _inputPin == _masterPin) {
    _wrongCount = 0;
    lcdShowTwoLines((_inputPin == _masterPin) ? "MASTER PIN OK!" : "PIN Correct!", "Door Unlocked");
    doorOpen();
    _openMs = now; _fbUntilMs = now + KEYPAD_FEEDBACK_MS;
  } else {
    _wrongCount++;
    String h = "Wrong PIN! (" + String(_wrongCount) + "/" + String(KEYPAD_MAX_WRONG_TRIES) + ")";
    if (_wrongCount >= KEYPAD_MAX_WRONG_TRIES) {
      _locked = true; _lockMs = now; _typing = false; _fbUntilMs = 0; lockedNow = true;
      lcdShowTwoLines(h, "Locked for " + String(KEYPAD_LOCK_DURATION_MS / 1000) + "s!");
    } else {
      lcdShowTwoLines(h, "Try again");
      _fbUntilMs = now + KEYPAD_FEEDBACK_MS;
    }
  }
  _inputPin = "";
  return lockedNow;
}

// Vong lap khong chan (non-blocking) xu ly Keypad & tu dong khoa cua
bool doorLoop() {
  unsigned long now = millis();

  if (_doorOpen && !_emergency && (now - _openMs >= DOOR_AUTO_CLOSE_MS)) doorClose();
  if (_fbUntilMs > 0 && !_emergency && now >= _fbUntilMs) {
    _fbUntilMs = 0;
    if (!_locked) { lcdShowTwoLines(_typing ? "Enter PIN:" : _webMsg, ""); _lastKeyMs = now; }
  }
  if (_locked) {
    if (now - _lockMs >= KEYPAD_LOCK_DURATION_MS) {
      _locked = false; _wrongCount = 0; _inputPin = "";
      if (!_emergency) { lcdShowTwoLines("Keypad Unlocked", ""); _typing = false; _fbUntilMs = now + KEYPAD_FEEDBACK_MS; }
    } else if (_keypad.getKey() && !_emergency) {
      lcdShowTwoLines("KEYPAD LOCKED!", "Wait: " + String((KEYPAD_LOCK_DURATION_MS - (now - _lockMs)) / 1000) + "s");
    }
    return false;
  }
  if (_typing && _fbUntilMs == 0 && !_emergency && (now - _lastKeyMs > KEYPAD_IDLE_TIMEOUT_MS)) {
    _typing = false; _inputPin = ""; lcdShowMessage(_webMsg);
  }

  char key = _keypad.getKey();
  if (!key || _emergency) return false;
  _typing = true; _fbUntilMs = 0; _lastKeyMs = now;

  if (key == '*') { _inputPin = ""; lcdShowTwoLines("Enter PIN (4d):", ""); return false; }
  if (key == '#' || key == 'D') return (_inputPin.length() > 0) ? _checkPin(now) : false;
  if (key >= '0' && key <= '9') {
    if (_inputPin.length() < 4) _inputPin += key;
    String mask = ""; for (unsigned int i = 0; i < _inputPin.length(); i++) mask += "*";
    lcdShowTwoLines("Enter PIN:", mask);
    if (_inputPin.length() == 4) return _checkPin(now);
  }
  return false;
}

#endif // KEYPAD_SERVO_H
