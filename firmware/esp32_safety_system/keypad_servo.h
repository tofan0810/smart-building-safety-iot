#ifndef KEYPAD_SERVO_H
#define KEYPAD_SERVO_H

// ============================================================================
// MODULE: keypad_servo.h (ID 3 - Phu trach: Nguyen Tien Cuong)
// Moi ham dam nhiem 1 chuc nang duy nhat, tach bach thanh 6 khoi logic.
// ============================================================================

#include <Arduino.h>
#include <Keypad.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "lcd_display.h"

// ============================================================================
// KHOI 0: PHAN CUNG & BIEN TRANG THAI
// Khai bao ma tran phim 4x4, doi tuong Servo SG90 va cac co/moc thoi gian.
// ============================================================================
static char _kpKeys[4][4] = {
  {'1','2','3','A'}, {'4','5','6','B'},
  {'7','8','9','C'}, {'*','0','#','D'}
};
static byte _kpRows[4] = { PIN_KEYPAD_R1, PIN_KEYPAD_R2, PIN_KEYPAD_R3, PIN_KEYPAD_R4 }; // 4 chan Hang Keypad
static byte _kpCols[4] = { PIN_KEYPAD_C1, PIN_KEYPAD_C2, PIN_KEYPAD_C3, PIN_KEYPAD_C4 }; // 4 chan Cot Keypad
static Keypad _keypad(makeKeymap(_kpKeys), _kpRows, _kpCols, 4, 4);                      // Doi tuong quet Keypad 4x4
static Servo  _doorServo;                                                                // Doi tuong dieu khien Servo SG90

static String _userPin   = DOOR_PIN_SECRET;   // Ma PIN nguoi dung 4 so (mac dinh "1234")
static String _masterPin = DOOR_MASTER_PIN;   // Ma Master PIN cuu ho (mac dinh "9999")
static String _inputPin  = "";                // Chuoi PIN nguoi dung dang bam do
static String _webMsg    = "San sang! (MQTT)";// Tin nhan moi nhat tu Web (ID 1)

static bool _doorOpen   = false;              // True khi chot cua dang o goc mo (90 do)
static bool _emergency  = false;              // True khi dang mo khan cap do Gas/Nhiet cao
static bool _locked     = false;              // True khi ban phim dang bi khoa 30s
static bool _typing     = false;              // True khi nguoi dung dang nhap PIN
static int  _wrongCount = 0;                  // So lan nhap sai PIN lien tiep

static unsigned long _openMs    = 0;          // Moc thoi gian bat dau mo cua bang PIN
static unsigned long _lockMs    = 0;          // Moc thoi gian bat dau khoa ban phim 30s
static unsigned long _lastKeyMs = 0;          // Moc thoi gian cua lan bam phim gan nhat
static unsigned long _fbUntilMs = 0;          // Moc het han thong bao tam tren LCD (0 = khong hien)

// ============================================================================
// KHOI 1: DIEU KHIEN SERVO SG90
// Khoi tao PWM va quay chot cua giua goc khoa (0 do) va goc mo (90 do).
// ============================================================================

// Khoi tao Servo SG90 ve goc khoa 0 do (goi 1 lan trong setup)
void doorInit(const String& userPin = DOOR_PIN_SECRET, const String& masterPin = DOOR_MASTER_PIN) {
  _userPin   = userPin;                        // Nap ma USER_PIN tu config.h
  _masterPin = masterPin;                      // Nap ma MASTER_PIN tu config.h
  ESP32PWM::allocateTimer(0);                  // Cap phat timer PWM so 0 cho ESP32Servo
  _doorServo.setPeriodHertz(50);               // Tan so PWM chuan 50 Hz cho RC Servo
  _doorServo.write(SERVO_LOCK_ANGLE);          // Dat goc 0 do truoc khi attach de tranh giat
  _doorServo.attach(PIN_SERVO, 500, 2400);     // Gan chan GPIO 13 voi dai xung 500..2400 us
}

// Quay Servo den goc mo cua (90 do)
void doorOpen() {
  if (_doorOpen) return;                       // Da mo san thi bo qua
  _doorServo.write(SERVO_UNLOCK_ANGLE);        // Xuat xung quay Servo 90 do
  _doorOpen = true;                            // Cap nhat trang thai cua dang mo
}

// Quay Servo ve goc khoa cua (0 do)
void doorClose() {
  if (!_doorOpen) return;                      // Da dong san thi bo qua
  _doorServo.write(SERVO_LOCK_ANGLE);          // Xuat xung quay Servo ve 0 do
  _doorOpen = false;                           // Cap nhat trang thai cua da khoa
}

// ============================================================================
// KHOI 2: QUAN LY UU TIEN MAN HINH LCD (DUNG CHUNG VOI ID 1)
// Bao ve man hinh Khan cap / Khoa phim / Nhap PIN khoi bi tin nhan Web ghi de.
// ============================================================================

// Kiem tra ID 3 co dang chiem man hinh LCD hay khong
bool doorIsControllingLcd() {
  return _emergency || _locked || _typing || (_fbUntilMs > 0);
}

// Luu tin nhan tu Web (ID 1) va chi in ra LCD ngay neu ID 3 khong dung man hinh
void doorSetWebMessage(const String& msg) {
  _webMsg = msg;                               // Luon luu lai de khoi phuc sau khi nhap PIN xong
  if (!doorIsControllingLcd()) {
    lcdShowMessage(_webMsg);                   // LCD dang ranh -> hien thi ngay
  }
}

// ============================================================================
// KHOI 3: MO CUA KHAN CAP (UU TIEN AN TOAN CAO NHAT)
// Khi Gas > 400 ppm hoac Nhiet > 45 C -> mo cua 90 do va giu mo den khi an toan.
// ============================================================================

// Bat/tat trang thai mo cua khan cap theo nguong Gas va Nhiet do
void doorSetEmergency(bool gasDanger, bool tempDanger, int gasPpm, float tempC) {
  if (gasDanger || tempDanger) {
    if (_emergency) return;                    // Da o che do khan cap roi thi giu nguyen
    _emergency = true;                         // Bat co khan cap (chan tu dong dong cua 5s)
    _typing    = false;                        // Thoat che do nhap PIN
    _fbUntilMs = 0;                            // Huy thong bao tam
    _inputPin  = "";                           // Xoa ma PIN dang bam do
    doorOpen();                                // Mo cua ngay lap tuc (90 do)

    // Chon dong mo ta nguyen nhan nguy hiem cho dong 2 LCD
    String detail = (gasDanger && tempDanger) ? "GAS & HIGH TEMP"
                  : (gasDanger ? "GAS LEAK:" + String(gasPpm) + "ppm"
                               : "HIGH TEMP:" + String(tempC, 1) + "C");
    lcdShowTwoLines("! EMERGENCY !", detail);  // Hien thi canh bao khan cap
  } else if (_emergency) {
    _emergency = false;                        // Chi so da an toan -> tat co khan cap
    doorClose();                               // Tu dong khoa lai cua (0 do)
    if (!_locked) lcdShowMessage(_webMsg);     // Khoi phuc tin nhan Web neu khong dang bi khoa phim
  }
}

// ============================================================================
// KHOI 4: XAC THUC MA PIN (DUNG / SAI / KHOA 30 GIAY)
// So sanh PIN nguoi dung nhap voi USER_PIN & MASTER_PIN va xu ly sai 3 lan.
// ============================================================================

// Xu ly khi nhap dung USER_PIN hoac MASTER_PIN: mo cua va bat dau dem 5s
static void _unlockByPin(unsigned long now) {
  _wrongCount = 0;                             // Reset so lan nhap sai ve 0
  String title = (_inputPin == _masterPin) ? "MASTER PIN OK!" : "PIN Correct!";
  lcdShowTwoLines(title, "Door Unlocked");     // Bao mo cua thanh cong tren LCD
  doorOpen();                                  // Quay Servo 90 do mo chot
  _openMs    = now;                            // Luu moc gio de tu khoa sau 5s
  _fbUntilMs = now + KEYPAD_FEEDBACK_MS;       // Giu thong bao tren LCD trong 1.2s
}

// Xu ly khi nhap sai PIN: tang bo dem, khoa ban phim 30s neu sai du 3 lan
static void _handleWrongPin(unsigned long now) {
  _wrongCount++;                               // Tang so lan nhap sai lien tiep
  String title = "Wrong PIN! (" + String(_wrongCount) + "/" + String(KEYPAD_MAX_WRONG_TRIES) + ")";

  if (_wrongCount >= KEYPAD_MAX_WRONG_TRIES) {
    _locked    = true;                         // Kich hoat khoa ban phim 30s (chan ca MASTER_PIN)
    _lockMs    = now;                          // Luu moc bat dau khoa 30s
    _typing    = false;                        // Thoat che do nhap PIN
    _fbUntilMs = 0;                            // Giu nguyen man hinh khoa (khong tu xoa sau 1.2s)
    lcdShowTwoLines(title, "Locked for " + String(KEYPAD_LOCK_DURATION_MS / 1000) + "s!");
  } else {
    lcdShowTwoLines(title, "Try again");       // Con luot thu -> moi nhap lai
    _fbUntilMs = now + KEYPAD_FEEDBACK_MS;     // Hien thi thong bao loi trong 1.2s
  }
}

// Kiem tra ma PIN vua nhap va xoa bo dem sau khi kiem tra
static void _verifyPin(unsigned long now) {
  if (_inputPin == _userPin || _inputPin == _masterPin) {
    _unlockByPin(now);                         // Dung PIN -> mo cua
  } else {
    _handleWrongPin(now);                      // Sai PIN -> tang dem hoac khoa 30s
  }
  _inputPin = "";                              // Luon xoa bo dem PIN sau khi kiem tra
}

// ============================================================================
// KHOI 5: CAC BO DEM THOI GIAN KHONG CHAN (NON-BLOCKING MILLIS)
// Thay the hoan toan cho delay() de MQTT va cam bien luon chay muot.
// ============================================================================

// Tu dong khoa cua sau 5 giay ke tu luc mo bang PIN (khong khoa khi khan cap)
static void _handleAutoClose(unsigned long now) {
  if (_doorOpen && !_emergency && (now - _openMs >= DOOR_AUTO_CLOSE_MS)) {
    doorClose();                               // Het 5s -> quay Servo ve 0 do
  }
}

// Ket thuc thong bao tam tren LCD sau 1.2s va chuyen ve man hinh tiep theo
static void _handleFeedbackTimeout(unsigned long now) {
  if (_fbUntilMs == 0 || _emergency || now < _fbUntilMs) return;
  _fbUntilMs = 0;                              // Tat co thong bao tam
  if (!_locked) {
    lcdShowTwoLines(_typing ? "Enter PIN:" : _webMsg, ""); // Quay ve moi nhap PIN hoac tin Web
    _lastKeyMs = now;                          // Dat lai moc cho 4s
  }
}

// Quay ve tin nhan Web sau 4 giay khong thao tac tren ban phim
static void _handleIdleTimeout(unsigned long now) {
  if (_typing && _fbUntilMs == 0 && !_emergency && (now - _lastKeyMs > KEYPAD_IDLE_TIMEOUT_MS)) {
    _typing   = false;                         // Thoat che do nhap PIN
    _inputPin = "";                            // Xoa ma PIN nhap do
    lcdShowMessage(_webMsg);                   // Khoi phuc tin nhan tu Web (ID 1)
  }
}

// Quan ly trang thai khoa ban phim 30s va hien so giay con lai khi co phim bam
static void _handleLockout(unsigned long now) {
  if (now - _lockMs >= KEYPAD_LOCK_DURATION_MS) {
    _locked     = false;                       // Het 30s -> mo khoa ban phim
    _wrongCount = 0;                           // Reset bo dem sai PIN
    _inputPin   = "";                          // Dam bao bo dem PIN rong
    if (!_emergency) {
      lcdShowTwoLines("Keypad Unlocked", "");  // Thong bao da mo khoa ban phim
      _typing    = false;                      // Sau 1.2s se quay ve tin nhan Web
      _fbUntilMs = now + KEYPAD_FEEDBACK_MS;
    }
  } else if (_keypad.getKey() && !_emergency) {
    int remain = (KEYPAD_LOCK_DURATION_MS - (now - _lockMs)) / 1000; // Tinh so giay con lai
    lcdShowTwoLines("KEYPAD LOCKED!", "Wait: " + String(remain) + "s");
  }
}

// ============================================================================
// KHOI 6: XU LY PHIM BAM & VONG LAP CHINH ID 3
// Doc phim tu ma tran 4x4 va dieu phoi tat ca cac khoi tren trong loop().
// ============================================================================

// Xu ly 1 phim bam tu Keypad: '*' xoa, '#'/'D' gui, '0'-'9' nhap ma PIN
static void _handleKeyPress(char key, unsigned long now) {
  _typing    = true;                           // Danh dau dang thao tac Keypad
  _fbUntilMs = 0;                              // Ngat ngay thong bao tam neu co
  _lastKeyMs = now;                            // Cap nhat thoi diem bam phim gan nhat

  if (key == '*') {
    _inputPin = "";                            // Phim '*': xoa nhanh ma PIN dang nhap
    lcdShowTwoLines("Enter PIN (4d):", "");
    return;
  }
  if (key == '#' || key == 'D') {
    if (_inputPin.length() > 0) _verifyPin(now); // Phim '#'/'D': xac nhan PIN (bo qua neu rong)
    return;
  }
  if (key >= '0' && key <= '9') {
    if (_inputPin.length() < 4) _inputPin += key; // Them chu so vao bo dem (toi da 4 so)
    lcdShowTwoLines("Enter PIN:", String("****").substring(0, _inputPin.length())); // Che PIN bang '*'
    if (_inputPin.length() == 4) _verifyPin(now); // Du 4 so -> tu dong kiem tra ngay
  }
}

// Vong lap chinh ID 3: dieu phoi cac ham nho theo thu tu uu tien (goi trong loop)
void doorLoop() {
  unsigned long now = millis();                // Lay moc thoi gian dung chung cho vong lap
  _handleAutoClose(now);                       // 1. Kiem tra tu dong khoa cua sau 5s
  _handleFeedbackTimeout(now);                 // 2. Kiem tra het han thong bao LCD 1.2s

  if (_locked) {
    _handleLockout(now);                       // 3. Neu dang khoa 30s -> chan moi phim & dem nguoc
    return;
  }

  _handleIdleTimeout(now);                     // 4. Neu khong bam phim 4s -> quay ve tin Web

  char key = _keypad.getKey();                 // 5. Quet phim bam moi tu Keypad 4x4
  if (key && !_emergency) {
    _handleKeyPress(key, now);                 // 6. Xu ly phim bam (bo qua khi dang khan cap)
  }
}

#endif // KEYPAD_SERVO_H
