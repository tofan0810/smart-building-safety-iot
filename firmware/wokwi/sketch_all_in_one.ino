/*
 * ============================================================================
 * BAN GOP 1 FILE DE TEST NHANH TREN WOKWI (KHONG CAN UPLOAD FILE)
 * DO AN VAT LY CHO CNTT (PHY00007) - NHOM 01
 * Tien do: Chang 3 - Buoc 3D (LCD + Buzzer + Gas MQ-2 + DHT22/DHT11 + Auto Alarm)
 *
 * THU VIEN CAN THEM TRONG WOKWI (Library Manager / libraries.txt):
 *   - PubSubClient
 *   - LiquidCrystal I2C
 *   - MQUnifiedsensor
 *   - DHT sensor library
 *   - Keypad
 * (Servo dieu khien bang PWM LEDC co san cua ESP32, khong can thu vien)
 * ============================================================================
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <MQUnifiedsensor.h>
#include <DHT.h>
#include <Keypad.h>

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

// Xung PWM cho SG90: 50 Hz (chu ky 20000 us), 500 us = 0 deg, 2400 us = 180 deg
#define SERVO_LEDC_CHANNEL      8     // Tach timer khoi tone() cua coi (dung kenh thap)
#define SERVO_FREQ_HZ           50
#define SERVO_RES_BITS          14
#define SERVO_MIN_US            500
#define SERVO_MAX_US            2400

// --- 2. QUY HOACH CHAN GPIO (WOKWI ESP32 DEVKIT) ---
#define PIN_I2C_SDA     21
#define PIN_I2C_SCL     22
#define PIN_BUZZER      25
#define PIN_MQ2_ADC     34    // ADC1 (Input-Only, an toan khi bat Wi-Fi)
#define PIN_DHT         4     // Digital Single-Bus (Wokwi dung DHT22, mach that dung DHT11)
#define DHT_TYPE        DHT22 // Doi thanh DHT11 neu nap ra mach that
#define DEVICE_DISCONNECTED_C -127.0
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
DHT dht(PIN_DHT, DHT_TYPE);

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

// ==================== MODULE NHIET DO DHT22 / DHT11 (ID 4) ====================
void tempInit() {
  dht.begin();
}

float tempReadCelsius() {
  float t = dht.readTemperature();
  return isnan(t) ? DEVICE_DISCONNECTED_C : t;
}

// ==================== MODULE KEYPAD 4x4 & SERVO SG90 (ID 3) ====================
static char _kpKeys[4][4] = {
  {'1','2','3','A'}, {'4','5','6','B'},
  {'7','8','9','C'}, {'*','0','#','D'}
};
static byte _kpRowPins[4] = { PIN_KEYPAD_R1, PIN_KEYPAD_R2, PIN_KEYPAD_R3, PIN_KEYPAD_R4 };
static byte _kpColPins[4] = { PIN_KEYPAD_C1, PIN_KEYPAD_C2, PIN_KEYPAD_C3, PIN_KEYPAD_C4 };
static Keypad _keypad(makeKeymap(_kpKeys), _kpRowPins, _kpColPins, 4, 4);

static String _userPin = DOOR_PIN_SECRET, _masterPin = DOOR_MASTER_PIN;
static String _inputPin = "", _webMsg = "San sang! (MQTT)";
static bool _doorOpen = false, _emergency = false, _locked = false, _typing = false;
static int _wrongCount = 0;
static unsigned long _openMs = 0, _lockMs = 0, _lastKeyMs = 0, _fbUntilMs = 0;

// ledc API khac nhau giua ESP32 core 2.x va 3.x nen tach 2 nhanh
static void servoWrite(int angle) {
  uint32_t pulseUs = map(constrain(angle, 0, 180), 0, 180, SERVO_MIN_US, SERVO_MAX_US);
  uint32_t duty = (pulseUs * (1UL << SERVO_RES_BITS)) / (1000000UL / SERVO_FREQ_HZ);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_SERVO, duty);
#else
  ledcWrite(SERVO_LEDC_CHANNEL, duty);
#endif
}

static void servoInit() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttachChannel(PIN_SERVO, SERVO_FREQ_HZ, SERVO_RES_BITS, SERVO_LEDC_CHANNEL);
#else
  ledcSetup(SERVO_LEDC_CHANNEL, SERVO_FREQ_HZ, SERVO_RES_BITS);
  ledcAttachPin(PIN_SERVO, SERVO_LEDC_CHANNEL);
#endif
}

void doorOpen()  { if (!_doorOpen) { servoWrite(SERVO_UNLOCK_ANGLE); _doorOpen = true;  Serial.println("[DOOR] Mo cua (90 deg)"); } }
void doorClose() { if (_doorOpen)  { servoWrite(SERVO_LOCK_ANGLE);   _doorOpen = false; Serial.println("[DOOR] Khoa cua (0 deg)"); } }
bool doorIsControllingLcd() { return _emergency || _locked || _typing || (_fbUntilMs > 0); }
void doorSetWebMessage(const String& msg) { _webMsg = msg; if (!doorIsControllingLcd()) lcdShowMessage(_webMsg); }

void doorInit(const String& userPin = DOOR_PIN_SECRET, const String& masterPin = DOOR_MASTER_PIN) {
  _userPin = userPin; _masterPin = masterPin;
  servoInit();
  servoWrite(SERVO_LOCK_ANGLE);
}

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
    _emergency = false; doorClose();
    if (!_locked) lcdShowMessage(_webMsg);
    else lcdShowTwoLines("KEYPAD LOCKED!", "");  // Xoa man hinh EMERGENCY cu
  }
}

static bool _checkPin(unsigned long now) {
  bool lockedNow = false;
  if (_inputPin == _userPin || _inputPin == _masterPin) {
    _wrongCount = 0;
    lcdShowTwoLines((_inputPin == _masterPin) ? "MASTER PIN OK!" : "PIN Correct!", "Door Unlocked");
    doorOpen(); _openMs = now; _fbUntilMs = now + KEYPAD_FEEDBACK_MS;
  } else {
    _wrongCount++;
    String h = "Wrong PIN! (" + String(_wrongCount) + "/" + String(KEYPAD_MAX_WRONG_TRIES) + ")";
    if (_wrongCount >= KEYPAD_MAX_WRONG_TRIES) {
      _locked = true; _lockMs = now; _typing = false; _fbUntilMs = 0; lockedNow = true;
      lcdShowTwoLines(h, "Locked for " + String(KEYPAD_LOCK_DURATION_MS / 1000) + "s!");
    } else {
      lcdShowTwoLines(h, "Try again"); _fbUntilMs = now + KEYPAD_FEEDBACK_MS;
    }
  }
  _inputPin = "";
  return lockedNow;
}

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

  doorLoop();

  unsigned long now = millis();
  if (now - lastSensorMillis >= SENSOR_INTERVAL_MS) {
    lastSensorMillis = now;

    // 1. Doc & gui khi Gas MQ-2 (ID 2)
    int gasPpm = gasReadPpm();
    String gasPayload = "{\"gas\": " + String(gasPpm) + ", \"threshold\": " + String(GAS_THRESHOLD_PPM) + "}";
    client.publish(TOPIC_GAS, gasPayload.c_str());

    Serial.print("Gui len Web [");
    Serial.print(TOPIC_GAS);
    Serial.print("]: ");
    Serial.println(gasPayload);

    // 2. Doc & gui nhiet do DHT (ID 4)
    float tempC = tempReadCelsius();
    bool tempValid = (tempC != DEVICE_DISCONNECTED_C && tempC > -55.0);
    if (tempValid) {
      String tempPayload = "{\"temperature\": " + String(tempC, 1) + ", \"threshold\": " + String(TEMP_THRESHOLD_C, 1) + "}";
      client.publish(TOPIC_TEMP, tempPayload.c_str());

      Serial.print("Gui len Web [");
      Serial.print(TOPIC_TEMP);
      Serial.print("]: ");
      Serial.println(tempPayload);
    } else {
      Serial.println("[DHT] Loi doc nhiet do! Kiem tra day GPIO 4 / 3.3V / GND.");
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
