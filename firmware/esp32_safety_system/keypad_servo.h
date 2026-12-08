#ifndef KEYPAD_SERVO_H
#define KEYPAD_SERVO_H

/*
 * ============================================================================
 * MODULE: keypad_servo.h (ID 3 - Phu trach: Nguyen Tien Cuong)
 * Nhiem vu: Dieu khien ban phim ma tran Keypad 4x4 va dong co Servo SG90 180 do
 *   - Kiem tra ma PIN 4 so (USER_PIN / MASTER_PIN) -> quay Servo 90 do mo cua
 *     sau DOOR_AUTO_CLOSE_MS (5 giay) tu dong quay ve 0 do khoa chot
 *   - Chong do ma PIN: nhap sai lien tiep 3 lan -> khoa ban phim 30 giay
 *     (chan ca MASTER_PIN) va tra co bao main publish TOPIC_SECURITY
 *   - Uu tien an toan: khi Gas > 400 ppm hoac Nhiet do > 45.0 C -> tu dong mo
 *     cua khan cap 90 do va giu mo cho den khi chi so ve muc an toan
 *   - Khong dung delay() (dung millis()) de tranh treo MQTT va cam bien
 * ============================================================================
 */

#include <Arduino.h>
#include <Keypad.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "lcd_display.h"

// --- Gia tri du phong neu file config.h cu chua khai bao du thong so ID 3 ---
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

// --- Bien thong so runtime (nap tu config.h, san sang chinh tu Web sau nay) ---
static String        _doorUserPin          = DOOR_PIN_SECRET;         // Ma PIN 4 so thong thuong
static String        _doorMasterPin        = DOOR_MASTER_PIN;         // Ma Master PIN cuu ho khan cap
static unsigned long _doorAutoCloseMs      = DOOR_AUTO_CLOSE_MS;      // Thoi gian tu dong khoa lai sau khi mo cua (ms)
static int           _keypadMaxWrongTries  = KEYPAD_MAX_WRONG_TRIES;  // So lan nhap sai toi da truoc khi khoa ban phim
static unsigned long _keypadLockDurationMs = KEYPAD_LOCK_DURATION_MS; // Thoi gian khoa ban phim tam thoi (ms)
static unsigned long _keypadIdleTimeoutMs  = KEYPAD_IDLE_TIMEOUT_MS;  // Thoi gian cho khong bam phim de quay ve tin Web (ms)
static unsigned long _keypadFeedbackMs     = KEYPAD_FEEDBACK_MS;      // Thoi gian hien thi thong bao tam tren LCD (ms)
static int           _servoLockAngle       = SERVO_LOCK_ANGLE;        // Goc Servo dong chot khoa (0 do)
static int           _servoUnlockAngle     = SERVO_UNLOCK_ANGLE;      // Goc Servo mo chot cua (90 do)

// --- Cau hinh phan cung ban phim ma tran Keypad 4x4 (chan lay tu pins.h) ---
static const byte _KP_ROWS = 4;
static const byte _KP_COLS = 4;
static char _kpKeys[_KP_ROWS][_KP_COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
static byte _kpRowPins[_KP_ROWS] = { PIN_KEYPAD_R1, PIN_KEYPAD_R2, PIN_KEYPAD_R3, PIN_KEYPAD_R4 };
static byte _kpColPins[_KP_COLS] = { PIN_KEYPAD_C1, PIN_KEYPAD_C2, PIN_KEYPAD_C3, PIN_KEYPAD_C4 };
static Keypad _keypad(makeKeymap(_kpKeys), _kpRowPins, _kpColPins, _KP_ROWS, _KP_COLS);

// --- Doi tuong Servo va cac bien trang thai khong chan (non-blocking) ---
static Servo         _doorServo;                                      // Doi tuong dieu khien Servo SG90
static bool          _isDoorOpen        = false;                      // True khi chot cua dang o goc mo 90 do
static bool          _isEmergencyOpen   = false;                      // True khi dang mo khan cap do Gas hoac Nhiet do cao
static unsigned long _doorOpenMs        = 0;                          // Moc thoi gian bat dau mo cua bang PIN

static String        _inputPin          = "";                         // Chuoi ma PIN nguoi dung dang nhap (0 den 4 ky tu)
static int           _wrongPinCount     = 0;                          // Dem so lan nhap sai PIN lien tiep
static bool          _isKeypadLocked    = false;                      // True khi ban phim dang bi khoa 30 giay
static unsigned long _keypadLockStartMs = 0;                          // Moc thoi gian bat dau khoa ban phim

static bool          _usingKeypad       = false;                      // True khi nguoi dung dang thao tac tren ban phim
static unsigned long _lastKeyMs         = 0;                          // Moc thoi gian cua lan bam phim gan nhat
static bool          _feedbackActive    = false;                      // True khi dang hien thi thong bao tam tren LCD
static unsigned long _feedbackUntilMs   = 0;                          // Moc thoi gian ket thuc hien thi thong bao tam
static bool          _feedbackRestoreWeb = false;                     // True de khoi phuc tin nhan Web sau khi het thong bao tam

static String        _lastWebLcdMessage = "San sang! (MQTT)";         // Luu tin nhan moi nhat nhan tu Web (ID 1)

/*
 * ============================================================================
 * CAC HAM SETTER RUNTIME (San sang de cap nhat thong so tu Web/MQTT sau nay)
 * ============================================================================
 */

// Cap nhat ma USER_PIN 4 so luc dang chay (bo qua neu khong du 4 ky tu)
void doorSetUserPin(const String& pin)       { if (pin.length() == 4) _doorUserPin = pin; }

// Cap nhat ma MASTER_PIN 4 so luc dang chay (bo qua neu khong du 4 ky tu)
void doorSetMasterPin(const String& pin)     { if (pin.length() == 4) _doorMasterPin = pin; }

// Cap nhat thoi gian tu dong dong cua tinh bang ms (toi thieu 1000 ms)
void doorSetAutoCloseMs(unsigned long ms)    { if (ms >= 1000) _doorAutoCloseMs = ms; }

// Cap nhat thoi gian khoa ban phim khi sai 3 lan tinh bang ms (toi thieu 5000 ms)
void doorSetLockDurationMs(unsigned long ms) { if (ms >= 5000) _keypadLockDurationMs = ms; }

// Cap nhat so lan nhap sai toi da truoc khi khoa ban phim (toi thieu 1)
void doorSetMaxWrongTries(int maxTries)      { if (maxTries >= 1) _keypadMaxWrongTries = maxTries; }

/*
 * ============================================================================
 * HAM: doorOpen
 * Nhiem vu: Quay dong co Servo SG90 sang goc mo cua (90 do) neu cua dang dong
 *           cap nhat trang thai va in log ra Serial Monitor
 * ============================================================================
 */
void doorOpen() {
  if (!_isDoorOpen) {
    _doorServo.write(_servoUnlockAngle);  // Phat xung PWM quay Servo den goc 90 do (mo chot)
    _isDoorOpen = true;
    Serial.println("[SERVO 180] Mo chot cua (90 deg)");
  }
}

/*
 * ============================================================================
 * HAM: doorClose
 * Nhiem vu: Quay dong co Servo SG90 ve goc khoa cua (0 do) neu cua dang mo
 *           cap nhat trang thai va in log ra Serial Monitor
 * ============================================================================
 */
void doorClose() {
  if (_isDoorOpen) {
    _doorServo.write(_servoLockAngle);    // Phat xung PWM quay Servo ve goc 0 do (dong chot)
    _isDoorOpen = false;
    Serial.println("[SERVO 180] Khoa chot cua (0 deg)");
  }
}

/*
 * ============================================================================
 * HAM: doorIsOpen
 * Nhiem vu: Tra ve trang thai hien tai cua chot cua (true neu dang mo 90 do)
 * ============================================================================
 */
bool doorIsOpen() {
  return _isDoorOpen;
}

/*
 * ============================================================================
 * HAM: doorIsControllingLcd
 * Nhiem vu: Kiem tra ID 3 co dang chiem quyen uu tien hien thi LCD hay khong
 *           (Khan cap hoac Khoa ban phim hoac Dang nhap PIN hoac Thong bao tam)
 * Tra ve: true neu tin nhan tu Web (ID 1) can cho chua ghi de len LCD
 * ============================================================================
 */
bool doorIsControllingLcd() {
  return _isEmergencyOpen || _isKeypadLocked || _usingKeypad || _feedbackActive;
}

/*
 * ============================================================================
 * HAM: doorSetWebMessage
 * Nhiem vu: Luu tin nhan moi nhat tu Web MQTT (ID 1) va chi hien thi ngay len
 *           LCD neu ID 3 khong dang hien thi man hinh uu tien cao hon
 * Tham so:
 *   - msg: Chuoi van ban nhan tu TOPIC_LCD (toi da 32 ky tu)
 * ============================================================================
 */
void doorSetWebMessage(const String& msg) {
  _lastWebLcdMessage = msg;               // Luon luu lai de hien thi khi het khan cap hoac het nhap PIN
  if (!doorIsControllingLcd()) {
    lcdShowMessage(_lastWebLcdMessage);   // Khong co man hinh uu tien -> cap nhat LCD ngay
  }
}

/*
 * ============================================================================
 * HAM: doorInit
 * Nhiem vu: Khoi tao xung PWM cho Servo SG90 va dua chot cua ve goc khoa 0 do
 *           Goi 1 lan duy nhat ben trong ham setup()
 * Tham so:
 *   - userPin:   Ma PIN nguoi dung 4 so ban dau (mac dinh lay tu DOOR_PIN_SECRET)
 *   - masterPin: Ma Master PIN cuu ho ban dau (mac dinh lay tu DOOR_MASTER_PIN)
 * ============================================================================
 */
void doorInit(const String& userPin = DOOR_PIN_SECRET, const String& masterPin = DOOR_MASTER_PIN) {
  _doorUserPin   = userPin;
  _doorMasterPin = masterPin;

  ESP32PWM::allocateTimer(0);             // Cap phat bo dinh thoi PWM so 0 cho thu vien ESP32Servo
  _doorServo.setPeriodHertz(50);          // Tan so chuan 50 Hz cho dong co RC Servo (chu ky 20 ms)
  _doorServo.write(_servoLockAngle);      // Dat san goc 0 do truoc khi attach de tranh Servo bi giat luc khoi dong
  _doorServo.attach(PIN_SERVO, 500, 2400);// Gan chan GPIO 13 voi dai xung SG90 (500 us = 0 do va 2400 us = 180 do)
  _isDoorOpen = false;

  Serial.println("[DOOR] Khoi tao Keypad 4x4 & Servo SG90 thanh cong (Trang thai: LOCKED 0 deg)");
}

/*
 * ============================================================================
 * HAM: doorSetEmergency
 * Nhiem vu: Xu ly che do mo cua khan cap khi Gas > 400 ppm hoac Nhiet > 45.0 C
 *           Tu dong mo chot 90 do va giu mo cho den khi moi truong an toan
 * Tham so:
 *   - gasDanger:  true neu nong do khi Gas vuot GAS_THRESHOLD_PPM
 *   - tempDanger: true neu nhiet do DS18B20 hop le va vuot TEMP_THRESHOLD_C
 *   - gasPpm:     Gia tri nong do khi Gas hien tai (ppm) de in len LCD
 *   - tempC:      Gia tri nhiet do hien tai (do C) de in len LCD
 * ============================================================================
 */
void doorSetEmergency(bool gasDanger, bool tempDanger, int gasPpm, float tempC) {
  if (gasDanger || tempDanger) {
    // Chi kich hoat 1 lan khi moi phat hien vuot nguong nguy hiem
    if (!_isEmergencyOpen) {
      _isEmergencyOpen = true;
      _feedbackActive  = false;           // Huy bo dem thong bao tam cua Keypad
      _usingKeypad     = false;           // Thoat che do dang nhap PIN
      _inputPin        = "";              // Xoa ma PIN dang nhap do dang
      doorOpen();                         // Bat buoc quay Servo 90 do mo cua thoat hiem ngay lap tuc

      // Tao dong mo ta nguyen nhan ngan gon (toi da 16 ky tu) cho dong 2 LCD
      String detail;
      if (gasDanger && tempDanger) {
        detail = "GAS & HIGH TEMP";
      } else if (gasDanger) {
        detail = "GAS LEAK:" + String(gasPpm) + "ppm";
      } else {
        detail = "HIGH TEMP:" + String(tempC, 1) + "C";
      }
      lcdShowTwoLines("! EMERGENCY !", detail);
      Serial.println("[EMERGENCY] Vuot nguong an toan -> Tu dong mo chot cua khan cap (90 deg)");
    }
  } else {
    // Khi ca Gas va Nhiet do deu ve muc an toan -> tu dong khoa cua lai
    if (_isEmergencyOpen) {
      _isEmergencyOpen = false;
      doorClose();                        // Quay Servo ve goc 0 do khoa cua

      // Neu ban phim van dang trong thoi gian khoa 30s thi hien lai man hinh khoa
      if (_isKeypadLocked) {
        unsigned long elapsed = millis() - _keypadLockStartMs;
        int remainSec = (elapsed < _keypadLockDurationMs) ? (int)((_keypadLockDurationMs - elapsed) / 1000) : 0;
        lcdShowTwoLines("KEYPAD LOCKED!", "Wait: " + String(remainSec) + "s");
      } else {
        lcdShowMessage(_lastWebLcdMessage);
      }
      Serial.println("[SAFE] Chi so ve muc an toan -> Dong chot cua (0 deg)");
    }
  }
}

/*
 * ============================================================================
 * HAM: doorLoop
 * Nhiem vu: May trang thai khong chan (non-blocking) chay lien tuc trong loop()
 *           Xu ly tu dong dong cua sau 5s, het han thong bao LCD, khoa ban phim
 *           30s, khoi phuc LCD sau 4s khong bam phim va quet ma PIN Keypad 4x4
 * Tra ve: true DUNG 1 LAN tai thoi diem nhap sai PIN 3 lan lien tiep de file
 *         main gui canh bao len TOPIC_SECURITY qua MQTT
 * ============================================================================
 */
bool doorLoop() {
  unsigned long now = millis();           // Lay moc thoi gian hien tai dung chung cho toan bo vong lap
  bool securityLockoutTriggered = false;

  // 1. Tu dong khoa cua sau 5 giay ke tu luc mo bang PIN (KHONG dong neu dang khan cap)
  if (_isDoorOpen && !_isEmergencyOpen && (now - _doorOpenMs >= _doorAutoCloseMs)) {
    doorClose();
  }

  // 2. Xu ly het han thong bao tam tren LCD bang millis() (thay the hoan toan cho delay())
  if (_feedbackActive && !_isEmergencyOpen && (now >= _feedbackUntilMs)) {
    _feedbackActive = false;
    if (_feedbackRestoreWeb) {
      // Khoi phuc tin nhan Web sau khi thong bao "Keypad Unlocked" ket thuc
      _feedbackRestoreWeb = false;
      _usingKeypad = false;
      lcdShowMessage(_lastWebLcdMessage);
    } else if (!_isKeypadLocked && _usingKeypad) {
      // Quay ve man hinh moi nhap PIN va dat lai bo dem cho 4 giay
      lcdShowTwoLines("Enter PIN:", "");
      _lastKeyMs = now;
    }
  }

  // 3. Quan ly trang thai khoa ban phim 30 giay (van dem nguoc chinh xac ca khi dang khan cap)
  if (_isKeypadLocked) {
    unsigned long elapsed = now - _keypadLockStartMs;
    if (elapsed >= _keypadLockDurationMs) {
      // Het 30 giay -> mo khoa ban phim va reset bo dem so lan nhap sai
      _isKeypadLocked = false;
      _wrongPinCount  = 0;
      _inputPin       = "";
      if (!_isEmergencyOpen) {
        lcdShowTwoLines("Keypad Unlocked", "");
        _feedbackActive     = true;
        _feedbackRestoreWeb = true;
        _feedbackUntilMs    = now + _keypadFeedbackMs;
      }
      Serial.println("[SECURITY] Het 30s khoa -> Mo khoa ban phim tro lai");
    } else {
      // Trong luc khoa 30s: chan moi phim bam (ke ca MASTER_PIN) va hien so giay con lai
      char lockedKey = _keypad.getKey();
      if (lockedKey && !_isEmergencyOpen) {
        int remainSec = (int)((_keypadLockDurationMs - elapsed) / 1000);
        lcdShowTwoLines("KEYPAD LOCKED!", "Wait: " + String(remainSec) + "s");
      }
      return false;
    }
  }

  // 4. Sau 4 giay khong bam phim -> xoa ma PIN dang nhap do va quay ve tin nhan Web (ID 1)
  if (_usingKeypad && !_feedbackActive && !_isKeypadLocked && !_isEmergencyOpen &&
      (now - _lastKeyMs > _keypadIdleTimeoutMs)) {
    _usingKeypad = false;
    _inputPin    = "";
    lcdShowMessage(_lastWebLcdMessage);
  }

  // 5. Quet phim bam moi tu ban phim ma tran Keypad 4x4
  char key = _keypad.getKey();
  if (!key) return false;

  // Khi dang khan cap thi cua da mo san 90 do -> giu nguyen man hinh ! EMERGENCY !
  if (_isEmergencyOpen) return false;

  // Danh dau nguoi dung dang su dung Keypad va reset cac bo dem thoi gian cho
  _usingKeypad        = true;
  _feedbackActive     = false;
  _feedbackRestoreWeb = false;
  _lastKeyMs          = now;

  Serial.print("[KEYPAD] Phim bam: ");
  Serial.println(key);

  // Phim '*' dung de xoa nhanh ma PIN dang nhap
  if (key == '*') {
    _inputPin = "";
    lcdShowTwoLines("Enter PIN (4d):", "");
    return false;
  }

  // Xac dinh thoi diem kiem tra ma PIN (khi bam '#' / 'D' hoac khi nhap du 4 chu so)
  bool shouldCheckPin = false;
  if (key == '#' || key == 'D') {
    shouldCheckPin = (_inputPin.length() > 0);  // Bo qua neu chua nhap so nao de tranh tinh la sai PIN
  } else if (key >= '0' && key <= '9') {
    if (_inputPin.length() < 4) {
      _inputPin += key;
    }

    // Tao chuoi dau sao ("*", "**", "***", "****") de che ma PIN tren man hinh LCD
    String masked = "";
    for (unsigned int i = 0; i < _inputPin.length(); i++) {
      masked += "*";
    }
    lcdShowTwoLines("Enter PIN:", masked);

    // Tu dong kiem tra ngay khi nguoi dung nhap du 4 chu so
    if (_inputPin.length() == 4) {
      shouldCheckPin = true;
    }
  }

  // 6. So sanh ma PIN vua nhap voi USER_PIN va MASTER_PIN
  if (shouldCheckPin) {
    if (_inputPin == _doorUserPin || _inputPin == _doorMasterPin) {
      _wrongPinCount = 0;                 // Nhap dung -> reset so lan sai ve 0
      if (_inputPin == _doorMasterPin) {
        lcdShowTwoLines("MASTER PIN OK!", "Door Unlocked");
      } else {
        lcdShowTwoLines("PIN Correct!", "Door Unlocked");
      }
      doorOpen();                         // Quay Servo 90 do mo cua
      _doorOpenMs         = now;          // Bat dau dem nguoc 5 giay tu dong dong cua
      _feedbackActive     = true;
      _feedbackRestoreWeb = false;
      _feedbackUntilMs    = now + _keypadFeedbackMs;
    } else {
      _wrongPinCount++;                   // Nhap sai -> tang bo dem so lan sai lien tiep
      String header = "Wrong PIN! (" + String(_wrongPinCount) + "/" + String(_keypadMaxWrongTries) + ")";
      if (_wrongPinCount >= _keypadMaxWrongTries) {
        // Sai 3 lan lien tiep -> khoa ban phim 30 giay va bat co bao main gui TOPIC_SECURITY
        _isKeypadLocked          = true;
        _keypadLockStartMs       = now;
        _usingKeypad             = false;
        _feedbackActive          = false;
        securityLockoutTriggered = true;
        lcdShowTwoLines(header, "Locked for " + String(_keypadLockDurationMs / 1000) + "s!");
        Serial.println("[SECURITY] Nhap sai PIN 3 lan lien tiep -> Khoa ban phim 30 giay");
      } else {
        lcdShowTwoLines(header, "Try again");
        _feedbackActive     = true;
        _feedbackRestoreWeb = false;
        _feedbackUntilMs    = now + _keypadFeedbackMs;
      }
    }
    _inputPin = "";                       // Luon xoa bo dem ma PIN sau khi kiem tra xong
  }

  return securityLockoutTriggered;
}

#endif // KEYPAD_SERVO_H
