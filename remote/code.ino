#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <ESP32Servo.h>
#include <DHT.h>

// ====================== NGƯỠNG CẢNH BÁO AN TOÀN ======================
const float GAS_THRESHOLD_PPM  = 400.0;  // Ngưỡng nguy hiểm khí Gas (> 400 ppm)
const float TEMP_THRESHOLD_C   = 45.0;   // Ngưỡng cảnh báo nhiệt độ (> 45 °C)

// ====================== CẢM BIẾN NHIỆT ĐỘ DHT (ID 4 - Chân P4) ======================
#define DHTPIN  4       // Chân Signal (S / OUT / DATA) gắn vào P4 (GPIO 4)
#define DHTTYPE DHT11   // Đổi thành DHT22 nếu bạn dùng cảm biến vỏ trắng DHT22
DHT dht(DHTPIN, DHTTYPE);

unsigned long lastTempRead = 0;
float currentTemp = 0.0;
float currentHum  = 0.0;
bool  dhtOk       = false;

// ====================== CHÂN PHẦN CỨNG ======================
const int BUZZER_PIN = 25;  // Còi báo Buzzer 5V (ID 5)
const int SERVO_PIN  = 13;  // Động cơ RC Servo 9G - dây tín hiệu màu vàng (ID 3)
const int GAS_PIN    = 34;  // Cảm biến khí Gas MQ-2 Analog ADC1_CH6 (ID 2)
const int I2C_SDA    = 21;  // Chân SDA màn hình LCD 1602 I2C (ID 1)
const int I2C_SCL    = 22;  // Chân SCL màn hình LCD 1602 I2C (ID 1)

// ====================== MÃ PIN & KHÓA CỬA (ID 3) ======================
String input_pin        = "";
const String USER_PIN   = "1234";  // Mã PIN bí mật 4 số
const String MASTER_PIN = "9999";  // Mã Master PIN cứu hộ khẩn cấp

int wrongPinCount = 0;
const int MAX_WRONG_ATTEMPTS = 3;
bool isKeypadLocked = false;
unsigned long keypadLockStartTime = 0;
const unsigned long KEYPAD_LOCK_DURATION = 30000; // Khóa tạm thời 30 giây khi sai 3 lần

// ====================== WIFI + MQTT ======================
const char* ssid     = "AI_FABLAB_2.4GHZ";
const char* password = "Fablab123";

const char* mqtt_server       = "broker.hivemq.com";
const int   mqtt_port         = 1883;

// Topics riêng của nhóm 1 (ID 1, 2, 4, 5) - tránh trùng trên public broker
const char* topic_sub_lcd     = "nhom1_24127252_24127337/lcd";     // ID 1: Nhận chuỗi văn bản hiển thị LCD
const char* topic_pub_gas     = "nhom1_24127252_24127337/gas";     // ID 2: Publish nồng độ khí Gas (ppm)
const char* topic_pub_temp    = "nhom1_24127252_24127337/temp";    // ID 4: Publish nhiệt độ môi trường (°C)
const char* topic_sub_buzzer  = "nhom1_24127252_24127337/buzzer";  // ID 5: Nhận lệnh Bật/Tắt còi Buzzer từ Web

WiFiClient   espClient;
PubSubClient client(espClient);

unsigned long lastMsg             = 0;
unsigned long lastMqttReconnect   = 0;
const unsigned long PUBLISH_INTERVAL = 2000; // Chu kỳ cập nhật 2 giây/lần

// ====== QUẢN LÝ HIỂN THỊ LCD & KEYPAD ======
unsigned long lastKeyTime = 0;
bool usingKeypad = false;
String lastWebLcdMessage = "Welcome Home!";

// ====================== KEYPAD 4x4 (ID 3) ======================
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {32, 33, 26, 27};
byte colPins[COLS] = {19, 18, 17, 16};

Keypad keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ====================== LCD 1602 I2C (ID 1) ======================
LiquidCrystal_I2C lcd(0x27, 16, 2);

void displayMessageOnLCD(String text) {
  lcd.clear();
  if (text.length() <= 16) {
    lcd.setCursor(0, 0);
    lcd.print(text);
  } else {
    lcd.setCursor(0, 0);
    lcd.print(text.substring(0, 16));
    lcd.setCursor(0, 1);
    lcd.print(text.substring(16, 32));
  }
}

// ====================== ĐỘNG CƠ RC SERVO 9G SG90 180° (ID 3) ======================
Servo doorServo;
bool isDoorOpen      = false;
bool isEmergencyOpen = false;
unsigned long doorOpenTime = 0;
const unsigned long DOOR_AUTO_CLOSE_DELAY = 5000; // Sau 5 giây tự quay về 0° khóa lại

const int SERVO_LOCK_ANGLE   = 0;   // 0°: Đóng chốt khóa
const int SERVO_UNLOCK_ANGLE = 90;  // 90°: Mở chốt cửa

void initServo() {
  ESP32PWM::allocateTimer(0);
  doorServo.setPeriodHertz(50);
  doorServo.write(SERVO_LOCK_ANGLE);     // Đặt góc 0° trước khi attach để không bị giật
  doorServo.attach(SERVO_PIN, 500, 2400);
}

void setServoAngle(int angle) {
  doorServo.write(angle);
}

void openDoor() {
  if (!isDoorOpen) {
    setServoAngle(SERVO_UNLOCK_ANGLE);
    isDoorOpen = true;
    Serial.println("[SERVO 180°] Mở chốt cửa (90°)");
  }
}

void closeDoor() {
  if (isDoorOpen) {
    setServoAngle(SERVO_LOCK_ANGLE);
    isDoorOpen = false;
    Serial.println("[SERVO 180°] Khóa chốt cửa (0°)");
  }
}

// ====================== CÒI BÁO ĐỘNG BUZZER 5V (ID 5) ======================
bool manualBuzzerOn = false; // Trạng thái bật/tắt cưỡng bức từ Web Dashboard
bool autoBuzzerOn   = false; // Trạng thái tự kích hoạt khi rò rỉ gas (> 400 ppm)

void setBuzzerOutput(bool active) {
  if (active) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void updateBuzzerState() {
  setBuzzerOutput(manualBuzzerOn || autoBuzzerOn);
}

// ====================== CẢM BIẾN KHÍ GAS MQ-2 (ID 2) ======================
const float ADC_VREF   = 3.3;
const float ADC_MAX    = 4095.0;
const float VCC_SENSOR = 5.0;   // MQ-2 cấp nguồn 5V
const float RL_KOHM    = 5.0;   // Điện trở tải RL
const float R0_KOHM    = 10.0;  // Điện trở R0 trong không khí sạch
const float MQ2_PPM_A  = 574.25;
const float MQ2_PPM_B  = -2.222;

float mq2_getPPM(int rawAdc) {
  if (rawAdc <= 0) return 0.0;

  float v_adc = (float)rawAdc * ADC_VREF / ADC_MAX;
  if (v_adc <= 0.01) return 0.0;
  if (v_adc >= VCC_SENSOR) v_adc = VCC_SENSOR - 0.01;

  float Rs_kOhm = RL_KOHM * (VCC_SENSOR - v_adc) / v_adc;
  float ratio   = Rs_kOhm / R0_KOHM;
  if (ratio <= 0) return 0.0;

  float ppm = MQ2_PPM_A * pow(ratio, MQ2_PPM_B);
  if (ppm < 0) ppm = 0.0;
  if (ppm > 1000.0) ppm = 1000.0;
  return ppm;
}

// ====================== ĐỌC NHIỆT ĐỘ DHT (ID 4 - Chân P4) ======================
void readTemperature() {
  if (millis() - lastTempRead < 2000) return;
  lastTempRead = millis();

  float t = dht.readTemperature(); // Đọc nhiệt độ (°C)
  float h = dht.readHumidity();    // Đọc độ ẩm (%)

  if (!isnan(t)) {
    currentTemp = t;
    if (!isnan(h)) currentHum = h;
    dhtOk = true;
  } else {
    dhtOk = false;
  }
}

// ====================== WIFI (KHÔNG CHẶN / NON-BLOCKING) ======================
void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("[WIFI] Đang kết nối tới WiFi '");
  Serial.print(ssid);
  Serial.print("' (tối đa 5 giây) ");

  // Chỉ chờ tối đa 5 giây lúc khởi động; nếu chưa có WiFi vẫn chạy cảm biến bình thường!
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startAttempt < 5000)) {
    delay(300);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WIFI] Đã kết nối! IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\n[WIFI] Chưa tìm thấy WiFi '" + String(ssid) + "' -> Chạy chế độ Offline (vẫn đọc DHT & cảm biến bình thường, tự kết nối lại ngầm).");
  }
}

// ====================== MQTT CALLBACK ======================
void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();

  Serial.println("[MQTT] Sub (" + String(topic) + "): " + msg);

  // ---- ID 1: Hiển thị chuỗi văn bản lên màn hình LCD 1602 ----
  if (String(topic) == topic_sub_lcd) {
    lastWebLcdMessage = msg;
    if (!usingKeypad && !isKeypadLocked && !isEmergencyOpen) {
      displayMessageOnLCD(lastWebLcdMessage);
    }
  }

  // ---- ID 5: Điều khiển Còi báo Buzzer 5V từ Web Dashboard ----
  if (String(topic) == topic_sub_buzzer) {
    String cmd = msg;
    cmd.toLowerCase();
    if (cmd == "on" || cmd == "1" || cmd == "true" || cmd == "high" || cmd == "ring") {
      manualBuzzerOn = true;
    } else if (cmd == "off" || cmd == "0" || cmd == "false" || cmd == "low") {
      manualBuzzerOn = false;
      autoBuzzerOn   = false;
    }
    updateBuzzerState();
  }
}

// Kết nối lại MQTT Broker (Không làm treo vòng lặp đọc cảm biến)
void checkMqttConnection() {
  if (WiFi.status() != WL_CONNECTED) return; // Chỉ kết nối MQTT khi đã có WiFi
  if (client.connected()) return;

  if (millis() - lastMqttReconnect < 5000) return; // Thử lại mỗi 5 giây
  lastMqttReconnect = millis();

  Serial.print("[MQTT] Connecting to broker...");
  String cid = "ESP32-SmartBuilding-" + String(random(0xffff), HEX);
  if (client.connect(cid.c_str())) {
    Serial.println("Connected!");
    client.subscribe(topic_sub_lcd);
    client.subscribe(topic_sub_buzzer);
  } else {
    Serial.print("Failed, rc=");
    Serial.println(client.state());
  }
}

// ====================== XỬ LÝ BÀN PHÍM KEYPAD 4x4 (ID 3) ======================
void handleKeypad() {
  if (isKeypadLocked) {
    unsigned long elapsed = millis() - keypadLockStartTime;
    if (elapsed >= KEYPAD_LOCK_DURATION) {
      isKeypadLocked = false;
      wrongPinCount  = 0;
      input_pin      = "";
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Keypad Unlocked");
      delay(1000);
      displayMessageOnLCD(lastWebLcdMessage);
    } else {
      char k = keypad.getKey();
      if (k) {
        int remainSec = (KEYPAD_LOCK_DURATION - elapsed) / 1000;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("KEYPAD LOCKED!");
        lcd.setCursor(0, 1);
        lcd.print("Wait: " + String(remainSec) + "s");
      }
      return;
    }
  }

  char key = keypad.getKey();
  if (!key) return;

  usingKeypad = true;
  lastKeyTime = millis();
  Serial.print("[KEYPAD] Key pressed: ");
  Serial.println(key);

  if (key == '*') {
    input_pin = "";
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Enter PIN (4d):");
    return;
  }

  bool shouldCheckPin = false;
  if (key == '#' || key == 'D') {
    shouldCheckPin = (input_pin.length() > 0);
  } else if (key >= '0' && key <= '9') {
    if (input_pin.length() < 4) {
      input_pin += key;
    }
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Enter PIN:");
    lcd.setCursor(0, 1);
    String masked = "";
    for (unsigned int i = 0; i < input_pin.length(); i++) masked += "*";
    lcd.print(masked);

    if (input_pin.length() == 4) {
      delay(300);
      shouldCheckPin = true;
    }
  }

  if (shouldCheckPin) {
    lcd.clear();
    if (input_pin == USER_PIN || input_pin == MASTER_PIN) {
      wrongPinCount = 0;
      lcd.setCursor(0, 0);
      if (input_pin == MASTER_PIN) {
        lcd.print("MASTER PIN OK!");
      } else {
        lcd.print("PIN Correct!");
      }
      lcd.setCursor(0, 1);
      lcd.print("Door Unlocked");

      openDoor();
      doorOpenTime = millis();
    } else {
      wrongPinCount++;
      lcd.setCursor(0, 0);
      lcd.print("Wrong PIN! (" + String(wrongPinCount) + "/3)");

      if (wrongPinCount >= MAX_WRONG_ATTEMPTS) {
        isKeypadLocked      = true;
        keypadLockStartTime = millis();
        lcd.setCursor(0, 1);
        lcd.print("Locked for 30s!");
        Serial.println("[SECURITY] Nhập sai 3 lần liên tiếp! Khóa bàn phím 30 giây.");
      } else {
        lcd.setCursor(0, 1);
        lcd.print("Try again");
      }
    }

    input_pin = "";
    delay(1200);

    if (!isKeypadLocked) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter PIN:");
    }
  }
}

// ====================== SETUP ======================
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n==========================================");
  Serial.println(" HỆ THỐNG GIÁM SÁT AN TOÀN TÒA NHÀ ESP32 ");
  Serial.println("==========================================");

  // Cấu hình Buzzer (ID 5)
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Đưa Servo 180° về góc đóng cửa 0° ban đầu (ID 3)
  initServo();
  isDoorOpen = false;

  // Khởi tạo LCD 1602 I2C (ID 1)
  Wire.begin(I2C_SDA, I2C_SCL);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Building");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  // Khởi tạo cảm biến nhiệt độ DHT trên chân P4 (GPIO 4)
  dht.begin();
  Serial.println("[DHT] Đã khởi tạo cảm biến DHT tại chân P4 (GPIO 4).");

  // Kết nối WiFi & MQTT Broker
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  displayMessageOnLCD(lastWebLcdMessage);
}

// ====================== LOOP ======================
void loop() {
  // Kiểm tra kết nối MQTT (không chặn vòng lặp nếu mất WiFi)
  checkMqttConnection();
  if (client.connected()) {
    client.loop();
  }

  // 1. Xử lý bàn phím ma trận Keypad 4x4 (ID 3)
  handleKeypad();

  // 2. Đọc nhiệt độ môi trường từ cảm biến DHT (ID 4)
  readTemperature();

  // 3. Tự động đóng chốt cửa sau 5 giây
  if (isDoorOpen && !isEmergencyOpen && (millis() - doorOpenTime >= DOOR_AUTO_CLOSE_DELAY)) {
    closeDoor();
  }

  // 4. Sau 4 giây không thao tác phím -> quay về hiển thị tin nhắn từ Web (ID 1)
  if (usingKeypad && !isKeypadLocked && (millis() - lastKeyTime > 4000)) {
    usingKeypad = false;
    input_pin   = "";
    if (!isEmergencyOpen) {
      displayMessageOnLCD(lastWebLcdMessage);
    }
  }

  // 5. Định kỳ mỗi 2 giây: Đọc cảm biến, kiểm tra ngưỡng an toàn, in Serial Monitor và gửi MQTT
  unsigned long now = millis();
  if (now - lastMsg >= PUBLISH_INTERVAL) {
    lastMsg = now;

    int   rawAdc = analogRead(GAS_PIN);
    float gasPpm = mq2_getPPM(rawAdc);

    // Kiểm tra ngưỡng nguy hiểm: Khí Gas > 400 ppm hoặc Nhiệt độ > 45 °C
    bool gasDanger  = (gasPpm > GAS_THRESHOLD_PPM);
    bool tempDanger = (dhtOk && currentTemp > TEMP_THRESHOLD_C);

    // ID 5: Tự động kích hoạt còi Buzzer khi rò rỉ khí Gas (> 400 ppm) hoặc quá nhiệt (> 45 °C)
    autoBuzzerOn = (gasDanger || tempDanger);
    updateBuzzerState();

    // ID 3: Khi khí Gas > 400 ppm hoặc nhiệt độ > 45 °C -> mở chốt cửa khẩn cấp 90°
    if (gasDanger || tempDanger) {
      if (!isEmergencyOpen) {
        isEmergencyOpen = true;
        openDoor();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("! EMERGENCY !");
        lcd.setCursor(0, 1);
        if (gasDanger && tempDanger) {
          lcd.print("GAS & HIGH TEMP");
        } else if (gasDanger) {
          lcd.print("GAS LEAK: " + String((int)gasPpm) + "ppm");
        } else {
          lcd.print("HIGH TEMP: " + String(currentTemp, 1) + "C");
        }
        Serial.println("[EMERGENCY] Vượt ngưỡng an toàn! Tự động mở chốt cửa khẩn cấp (90°).");
      }
    } else {
      if (isEmergencyOpen) {
        isEmergencyOpen = false;
        closeDoor();
        displayMessageOnLCD(lastWebLcdMessage);
        Serial.println("[SAFE] Chỉ số về dưới ngưỡng an toàn. Đóng lại chốt cửa (0°).");
      }
    }

    // Nếu đã kết nối MQTT thì gửi dữ liệu lên esp32/gas và esp32/temp
    if (client.connected()) {
      String gasPayload  = String(gasPpm, 1);
      String tempPayload = String(currentTemp, 1);
      client.publish(topic_pub_gas, gasPayload.c_str());
      client.publish(topic_pub_temp, tempPayload.c_str());
    }

    // In rõ ràng ra Serial Monitor mỗi 2 giây
    Serial.print("[SENSOR] Nhiệt độ DHT (P4): ");
    if (dhtOk) {
      Serial.print(currentTemp, 1);
      Serial.print(" °C (Độ ẩm: ");
      Serial.print(currentHum, 0);
      Serial.print("%)");
    } else {
      Serial.print("LỖI ĐỌC DHT (Kiểm tra lại dây P4/3.3V/GND hoặc loại DHT11/DHT22)");
    }
    Serial.print(" | Gas MQ-2: ");
    Serial.print(gasPpm, 1);
    Serial.print(" ppm (raw=");
    Serial.print(rawAdc);
    Serial.print(") | Cửa: ");
    Serial.println(isDoorOpen ? "OPEN (90°)" : "LOCKED (0°)");
  }
}
