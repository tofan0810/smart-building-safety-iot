/*
 * ============================================================================
 * BAN GOP 1 FILE DE TEST NHANH TREN WOKWI (KHONG CAN UPLOAD FILE)
 * DO AN VAT LY CHO CNTT (PHY00007) - NHOM 01
 * Tien do: Chang 3 - Buoc 3D (LCD + Buzzer + Gas MQ-2 + DS18B20 + Auto Alarm)
 *
 * THU VIEN CAN THEM TRONG WOKWI (Library Manager / libraries.txt):
 *   - PubSubClient
 *   - LiquidCrystal I2C
 *   - MQUnifiedsensor
 *   - OneWire
 *   - DallasTemperature
 *   - Keypad
 *   - ESP32Servo
 * ============================================================================
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <MQUnifiedsensor.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Keypad.h>
#include <ESP32Servo.h>

// --- 1. CAU HINH WI-FI & MQTT (WOKWI) ---
#define WIFI_SSID       "Wokwi-GUEST"
#define WIFI_PASS       ""
#define MQTT_SERVER     "broker.hivemq.com"
#define MQTT_PORT       1883
#define MQTT_CLIENT_ID  "nhom1_esp32_safety_01"

// Quy uoc MQTT Topics (khop voi Node-RED)
#define TOPIC_LCD       "nhom1_24127252_24127260/esp32/lcd"
#define TOPIC_BUZZER    "nhom1_24127252_24127260/esp32/buzzer"
#define TOPIC_GAS       "nhom1_24127252_24127260/esp32/gas"
#define TOPIC_TEMP      "nhom1_24127252_24127260/esp32/temp"
#define TOPIC_SECURITY  "nhom1_24127252_24127260/esp32/security"

// Nguong canh bao an toan & Thong so khoa cua ID 3 (theo Proposal PDF)
#define GAS_THRESHOLD_PPM       400
#define TEMP_THRESHOLD_C        45.0
#define DOOR_PIN_SECRET         "1234"
#define DOOR_MASTER_PIN         "9999"
#define DOOR_AUTO_CLOSE_MS      5000
#define KEYPAD_MAX_WRONG_TRIES  3
#define KEYPAD_LOCK_DURATION_MS 30000
#define KEYPAD_IDLE_TIMEOUT_MS  4000
#define KEYPAD_FEEDBACK_MS      1200
#define SERVO_LOCK_ANGLE        0
#define SERVO_UNLOCK_ANGLE      90

// --- 2. QUY HOACH CHAN GPIO (WOKWI ESP32 DEVKIT) ---
#define PIN_I2C_SDA     21
#define PIN_I2C_SCL     22
#define PIN_BUZZER      25
#define PIN_MQ2_ADC     34    // ADC1 (Input-Only, an toan khi bat Wi-Fi)
#define PIN_DS18B20     4     // 1-Wire (bat buoc co dien tro keo len 4.7k Ohm)
#define PIN_SERVO       13    // PWM Servo SG90 (ID 3)
#define PIN_KEYPAD_R1   32
#define PIN_KEYPAD_R2   33
#define PIN_KEYPAD_R3   26
#define PIN_KEYPAD_R4   27
#define PIN_KEYPAD_C1   19
#define PIN_KEYPAD_C2   18
#define PIN_KEYPAD_C3   17
#define PIN_KEYPAD_C4   16

// --- 3. THONG SO DATASHEET CAM BIEN MQ-2 (KHI LPG) ---
#define MQ2_BOARD               "ESP-32"
#define MQ2_VOLTAGE_RES         3.3
#define MQ2_ADC_BIT_RES         12
#define MQ2_TYPE                "MQ-2"
#define MQ2_RL_KOHM             10.0
#define MQ2_R0_DEFAULT          3.94

// --- 4. DOI TUONG PHAN CUNG, MANG & THOI GIAN ---
LiquidCrystal_I2C lcd(0x27, 16, 2);
MQUnifiedsensor MQ2(MQ2_BOARD, MQ2_VOLTAGE_RES, MQ2_ADC_BIT_RES, PIN_MQ2_ADC, MQ2_TYPE);
OneWire oneWire(PIN_DS18B20);
DallasTemperature ds18b20(&oneWire);

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastSensorMillis = 0;
const unsigned long SENSOR_INTERVAL_MS = 2000;
bool autoAlarmTriggered = false;

// ==================== MODULE LCD 1602 (ID 1) ====================
void lcdInit(int sdaPin, int sclPin) {
  Wire.begin(sdaPin, sclPin);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Dang ket noi...");
}

void lcdShowMessage(const String& msg) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(msg.substring(0, 16));
  if (msg.length() > 16) {
    lcd.setCursor(0, 1);
    lcd.print(msg.substring(16, 32));
  }
}

void lcdShowTwoLines(const String& line1, const String& line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1.substring(0, 16));
  if (line2.length() > 0) {
    lcd.setCursor(0, 1);
    lcd.print(line2.substring(0, 16));
  }
}

// ==================== MODULE BUZZER (ID 5) ====================
void buzzerInit(int pin) {
  pinMode(pin, OUTPUT);
  noTone(pin);
}

void buzzerSetState(bool turnOn) {
  if (turnOn) {
    tone(PIN_BUZZER, 2000);
    Serial.println("[BUZZER] DA BAT COI BAO DONG (2000 Hz)");
  } else {
    noTone(PIN_BUZZER);
    Serial.println("[BUZZER] DA TAT COI BAO DONG");
  }
}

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

// ==================== MODULE GAS MQ-2 (ID 2 - MQUnifiedsensor) ====================
void gasInit() {
  pinMode(PIN_MQ2_ADC, INPUT);
  analogReadResolution(MQ2_ADC_BIT_RES);
  MQ2.setRegressionMethod(1);  // _PPM = a * (Rs/R0)^b
  MQ2.setA(574.25);
  MQ2.setB(-2.222);
  MQ2.setRL(MQ2_RL_KOHM);
  MQ2.init();
  MQ2.setR0(MQ2_R0_DEFAULT);
}

int gasReadPpm() {
  MQ2.update();
  float ppm = MQ2.readSensor();
  if (isnan(ppm) || isinf(ppm) || ppm < 0) ppm = 0;
  return constrain((int)round(ppm), 0, 1000);
}

// ==================== MODULE NHIET DO DS18B20 (ID 4) ====================
void tempInit() {
  ds18b20.begin();
  ds18b20.setResolution(12);   // Do phan giai 12-bit (±0.5°C)
}

float tempReadCelsius() {
  ds18b20.requestTemperatures();
  return ds18b20.getTempCByIndex(0);
}

// ==================== MODULE KEYPAD 4x4 & SERVO SG90 (ID 3) ====================
static String        _doorUserPin          = DOOR_PIN_SECRET;
static String        _doorMasterPin        = DOOR_MASTER_PIN;
static unsigned long _doorAutoCloseMs      = DOOR_AUTO_CLOSE_MS;
static int           _keypadMaxWrongTries  = KEYPAD_MAX_WRONG_TRIES;
static unsigned long _keypadLockDurationMs = KEYPAD_LOCK_DURATION_MS;
static unsigned long _keypadIdleTimeoutMs  = KEYPAD_IDLE_TIMEOUT_MS;
static unsigned long _keypadFeedbackMs     = KEYPAD_FEEDBACK_MS;
static int           _servoLockAngle       = SERVO_LOCK_ANGLE;
static int           _servoUnlockAngle     = SERVO_UNLOCK_ANGLE;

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

static Servo         _doorServo;
static bool          _isDoorOpen        = false;
static bool          _isEmergencyOpen   = false;
static unsigned long _doorOpenMs        = 0;
static String        _inputPin          = "";
static int           _wrongPinCount     = 0;
static bool          _isKeypadLocked    = false;
static unsigned long _keypadLockStartMs = 0;
static bool          _usingKeypad       = false;
static unsigned long _lastKeyMs         = 0;
static bool          _feedbackActive    = false;
static unsigned long _feedbackUntilMs   = 0;
static bool          _feedbackRestoreWeb = false;
static String        _lastWebLcdMessage = "San sang! (MQTT)";

void doorOpen() {
  if (!_isDoorOpen) {
    _doorServo.write(_servoUnlockAngle);
    _isDoorOpen = true;
    Serial.println("[SERVO 180] Mo chot cua (90 deg)");
  }
}

void doorClose() {
  if (_isDoorOpen) {
    _doorServo.write(_servoLockAngle);
    _isDoorOpen = false;
    Serial.println("[SERVO 180] Khoa chot cua (0 deg)");
  }
}

bool doorIsControllingLcd() {
  return _isEmergencyOpen || _isKeypadLocked || _usingKeypad || _feedbackActive;
}

void doorSetWebMessage(const String& msg) {
  _lastWebLcdMessage = msg;
  if (!doorIsControllingLcd()) {
    lcdShowMessage(_lastWebLcdMessage);
  }
}

void doorInit(const String& userPin = DOOR_PIN_SECRET, const String& masterPin = DOOR_MASTER_PIN) {
  _doorUserPin   = userPin;
  _doorMasterPin = masterPin;
  ESP32PWM::allocateTimer(0);
  _doorServo.setPeriodHertz(50);
  _doorServo.write(_servoLockAngle);
  _doorServo.attach(PIN_SERVO, 500, 2400);
  _isDoorOpen = false;
  Serial.println("[DOOR] Khoi tao Keypad 4x4 & Servo SG90 thanh cong!");
}

void doorSetEmergency(bool gasDanger, bool tempDanger, int gasPpm, float tempC) {
  if (gasDanger || tempDanger) {
    if (!_isEmergencyOpen) {
      _isEmergencyOpen = true;
      _feedbackActive  = false;
      _usingKeypad     = false;
      _inputPin        = "";
      doorOpen();
      String detail = (gasDanger && tempDanger) ? "GAS & HIGH TEMP"
                    : (gasDanger ? ("GAS LEAK:" + String(gasPpm) + "ppm")
                                 : ("HIGH TEMP:" + String(tempC, 1) + "C"));
      lcdShowTwoLines("! EMERGENCY !", detail);
      Serial.println("[EMERGENCY] Vuot nguong -> Mo cua khan cap (90 deg).");
    }
  } else if (_isEmergencyOpen) {
    _isEmergencyOpen = false;
    doorClose();
    if (_isKeypadLocked) {
      unsigned long elapsed = millis() - _keypadLockStartMs;
      int remainSec = (elapsed < _keypadLockDurationMs) ? (int)((_keypadLockDurationMs - elapsed) / 1000) : 0;
      lcdShowTwoLines("KEYPAD LOCKED!", "Wait: " + String(remainSec) + "s");
    } else {
      lcdShowMessage(_lastWebLcdMessage);
    }
    Serial.println("[SAFE] Chi so an toan -> Dong chot cua (0 deg).");
  }
}

bool doorLoop() {
  unsigned long now = millis();
  bool securityLockoutTriggered = false;

  if (_isDoorOpen && !_isEmergencyOpen && (now - _doorOpenMs >= _doorAutoCloseMs)) {
    doorClose();
  }

  if (_feedbackActive && !_isEmergencyOpen && (now >= _feedbackUntilMs)) {
    _feedbackActive = false;
    if (_feedbackRestoreWeb) {
      _feedbackRestoreWeb = false;
      _usingKeypad = false;
      lcdShowMessage(_lastWebLcdMessage);
    } else if (!_isKeypadLocked && _usingKeypad) {
      lcdShowTwoLines("Enter PIN:", "");
      _lastKeyMs = now;
    }
  }

  if (_isKeypadLocked) {
    unsigned long elapsed = now - _keypadLockStartMs;
    if (elapsed >= _keypadLockDurationMs) {
      _isKeypadLocked = false;
      _wrongPinCount  = 0;
      _inputPin       = "";
      if (!_isEmergencyOpen) {
        lcdShowTwoLines("Keypad Unlocked", "");
        _feedbackActive     = true;
        _feedbackRestoreWeb = true;
        _feedbackUntilMs    = now + _keypadFeedbackMs;
      }
      Serial.println("[SECURITY] Het 30s khoa -> Mo khoa ban phim.");
    } else {
      char lockedKey = _keypad.getKey();
      if (lockedKey && !_isEmergencyOpen) {
        int remainSec = (int)((_keypadLockDurationMs - elapsed) / 1000);
        lcdShowTwoLines("KEYPAD LOCKED!", "Wait: " + String(remainSec) + "s");
      }
      return false;
    }
  }

  if (_usingKeypad && !_feedbackActive && !_isKeypadLocked && !_isEmergencyOpen &&
      (now - _lastKeyMs > _keypadIdleTimeoutMs)) {
    _usingKeypad = false;
    _inputPin    = "";
    lcdShowMessage(_lastWebLcdMessage);
  }

  char key = _keypad.getKey();
  if (!key || _isEmergencyOpen) return false;

  _usingKeypad        = true;
  _feedbackActive     = false;
  _feedbackRestoreWeb = false;
  _lastKeyMs          = now;

  if (key == '*') {
    _inputPin = "";
    lcdShowTwoLines("Enter PIN (4d):", "");
    return false;
  }

  bool shouldCheckPin = false;
  if (key == '#' || key == 'D') {
    shouldCheckPin = (_inputPin.length() > 0);
  } else if (key >= '0' && key <= '9') {
    if (_inputPin.length() < 4) _inputPin += key;
    String masked = "";
    for (unsigned int i = 0; i < _inputPin.length(); i++) masked += "*";
    lcdShowTwoLines("Enter PIN:", masked);
    if (_inputPin.length() == 4) shouldCheckPin = true;
  }

  if (shouldCheckPin) {
    if (_inputPin == _doorUserPin || _inputPin == _doorMasterPin) {
      _wrongPinCount = 0;
      lcdShowTwoLines((_inputPin == _doorMasterPin) ? "MASTER PIN OK!" : "PIN Correct!", "Door Unlocked");
      doorOpen();
      _doorOpenMs         = now;
      _feedbackActive     = true;
      _feedbackRestoreWeb = false;
      _feedbackUntilMs    = now + _keypadFeedbackMs;
    } else {
      _wrongPinCount++;
      String header = "Wrong PIN! (" + String(_wrongPinCount) + "/" + String(_keypadMaxWrongTries) + ")";
      if (_wrongPinCount >= _keypadMaxWrongTries) {
        _isKeypadLocked          = true;
        _keypadLockStartMs       = now;
        _usingKeypad             = false;
        _feedbackActive          = false;
        securityLockoutTriggered = true;
        lcdShowTwoLines(header, "Locked for " + String(_keypadLockDurationMs / 1000) + "s!");
        Serial.println("[SECURITY] Nhap sai PIN 3 lan lien tiep! Khoa ban phim 30 giay.");
      } else {
        lcdShowTwoLines(header, "Try again");
        _feedbackActive     = true;
        _feedbackRestoreWeb = false;
        _feedbackUntilMs    = now + _keypadFeedbackMs;
      }
    }
    _inputPin = "";
  }

  return securityLockoutTriggered;
}

// ==================== DIEU PHOI MQTT ====================
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  Serial.print("Nhan tu Web [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(msg);

  if (String(topic) == TOPIC_LCD) {
    doorSetWebMessage(msg);
  } else if (String(topic) == TOPIC_BUZZER) {
    buzzerHandleCommand(msg);
  }
}

void reconnectMQTT() {
  while (!client.connected()) {
    String clientId = String(MQTT_CLIENT_ID) + "_" + String(random(1000, 9999));
    Serial.print("Dang ket noi MQTT Broker...");
    if (client.connect(clientId.c_str())) {
      Serial.println(" Thanh cong!");
      client.subscribe(TOPIC_LCD);
      client.subscribe(TOPIC_BUZZER);
    } else {
      Serial.print(" That bai, rc=");
      Serial.print(client.state());
      Serial.println(" -> Thu lai sau 2 giay...");
      delay(2000);
    }
  }
}

// ==================== SETUP & LOOP ====================
void setup() {
  Serial.begin(115200);

  lcdInit(PIN_I2C_SDA, PIN_I2C_SCL);
  buzzerInit(PIN_BUZZER);
  gasInit();
  tempInit();
  doorInit(DOOR_PIN_SECRET, DOOR_MASTER_PIN);

  Serial.print("Dang ket noi Wi-Fi: ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nDa ket noi Wi-Fi!");

  client.setServer(MQTT_SERVER, MQTT_PORT);
  client.setCallback(mqttCallback);

  doorSetWebMessage("San sang! (MQTT)");
}

void loop() {
  if (!client.connected()) {
    reconnectMQTT();
  }
  client.loop();

  if (doorLoop()) {
    client.publish(TOPIC_SECURITY, "WARNING: Nhap sai PIN 3 lan!");
  }

  unsigned long now = millis();
  if (now - lastSensorMillis >= SENSOR_INTERVAL_MS) {
    lastSensorMillis = now;

    // 1. Doc & gui khi Gas MQ-2 (ID 2)
    int gasPpm = gasReadPpm();
    String gasPayload = "{\"gas\": " + String(gasPpm) + "}";
    client.publish(TOPIC_GAS, gasPayload.c_str());

    Serial.print("Gui len Web [");
    Serial.print(TOPIC_GAS);
    Serial.print("]: ");
    Serial.println(gasPayload);

    // 2. Doc & gui nhiet do DS18B20 (ID 4)
    float tempC = tempReadCelsius();
    bool tempValid = (tempC != DEVICE_DISCONNECTED_C && tempC > -55.0);
    if (tempValid) {
      String tempPayload = "{\"temperature\": " + String(tempC, 1) + "}";
      client.publish(TOPIC_TEMP, tempPayload.c_str());

      Serial.print("Gui len Web [");
      Serial.print(TOPIC_TEMP);
      Serial.print("]: ");
      Serial.println(tempPayload);
    } else {
      Serial.println("[DS18B20] Loi doc nhiet do (-127C)! Kiem tra day DQ va tro keo 4.7k.");
    }

    // 3. Tu dong bat/tat coi Buzzer (ID 5) & mo cua khan cap (ID 3): Gas > 400 ppm HOAC Nhiet do > 45.0 C
    bool gasDanger = (gasPpm > GAS_THRESHOLD_PPM);
    bool tempDanger = (tempValid && tempC > TEMP_THRESHOLD_C);
    bool danger = gasDanger || tempDanger;
    doorSetEmergency(gasDanger, tempDanger, gasPpm, tempC);
    if (danger && !autoAlarmTriggered) {
      autoAlarmTriggered = true;
      buzzerSetState(true);
      Serial.println("[AUTO ALARM] Gas/Nhiet do vuot nguong -> TU DONG BAT COI!");
    } else if (!danger && autoAlarmTriggered) {
      autoAlarmTriggered = false;
      buzzerSetState(false);
      Serial.println("[AUTO ALARM] Chi so an toan -> TU DONG TAT COI.");
    }
  }
}
