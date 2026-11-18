#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <ESP32Servo.h>
#include <DHT.h>
#define SERVO_REST   10   // góc nghỉ (không kéo dây)
#define SERVO_PULL  35   // góc kéo cửa (căng dây)
// ====================== DHT11 ======================
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
unsigned long lastDHTRead = 0;
float currentTemp = 0;

// ====================== CHÂN PHẦN CỨNG ======================
const int BUZZER_PIN = 15;
const int SERVO_PIN  = 23;
const int GAS_PIN    = 36;  
const int LED_PIN    = 2;

// ====================== PASSWORD ======================
String input_password  = "";
String correct_password = "12";

// ====================== WIFI + MQTT ======================
const char* ssid     = "Loki";
const char* password = "1234loki";

const char* mqtt_server          = "broker.hivemq.com";
const int   mqtt_port            = 1883;
const char* mqtt_topic_sub_lcd   = "Nhom7HCMUS/esp32/lcd";
const char* mqtt_topic_sub_buzzer= "Nhom7HCMUS/esp32/buzzer";
const char* mqtt_topic_pub       = "Nhom7HCMUS/esp32";
const char* mqtt_topic_sub_led   = "Nhom7HCMUS/esp32/led";

WiFiClient   espClient;
PubSubClient client(espClient);

unsigned long lastMsg   = 0;
unsigned long interval  = 2000;   // gửi MQTT mỗi 2 giây

// ====== TIMER CHUYỂN CHẾ ĐỘ NHẬP TAY / MQTT ======
unsigned long lastKeyTime = 0;
bool usingKeypad = true;  // ưu tiên keypad trong 5 giây sau lần bấm cuối

// ====================== KEYPAD ======================
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {25, 26, 27, 14};
byte colPins[COLS] = {33, 32, 18, 19};

Keypad keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ====================== LCD I2C ======================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ====================== SERVO ======================
Servo doorServo;
bool isOpen = false;


void openDoor() {
  if (!isOpen) {
    //doorServo.attach(SERVO_PIN, 600, 2300);
    doorServo.attach(SERVO_PIN);

    doorServo.write(15);   // kéo cửa
    delay(200);
    doorServo.detach();
    isOpen = true;
  }
}



void closeDoor() {
  if (isOpen) {
   // doorServo.attach(SERVO_PIN, 600, 2300);
   doorServo.attach(SERVO_PIN);

    doorServo.write(195);   // nhả dây
    delay(220);                   // cho servo quay xong
    doorServo.detach();           // NGẮT khi đã đóng
    isOpen = false;
  }
}


unsigned long doorOpenTime = 0;

// ====================== MQ135 THAM SỐ ======================
const float ADC_VREF   = 3.3;
const float ADC_MAX    = 4095.0;
const float VCC_SENSOR = 5.0;   // MQ135 cấp 5V
const float RL_KOHM    = 1.0;   // mã 102 -> 1kΩ
const float R0_KOHM    = 10.0;  // R0 gần đúng, nên hiệu chuẩn lại
const float PPM_A      = 116.6020682;
const float PPM_B      = -2.769034857;

// Tính ppm từ giá trị ADC MQ135
float mq135_getPPM(int rawAdc) {
  if (rawAdc <= 0) rawAdc = 1;

  float v_adc   = (float)rawAdc * ADC_VREF / ADC_MAX; // Vout (V)
  if (v_adc <= 0) v_adc = 0.001;

  float Rs_kOhm = RL_KOHM * (VCC_SENSOR - v_adc) / v_adc;
  float ratio   = Rs_kOhm / R0_KOHM;

  float ppm = PPM_A * pow(ratio, PPM_B);
  if (ppm < 0) ppm = 0;
  return ppm;
}

// ====================== WIFI ======================
void setup_wifi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi ");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

// ====================== MQTT CALLBACK ======================
void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

  // ---- LCD từ Node-RED ----
  if (String(topic) == mqtt_topic_sub_lcd) {
    if (!usingKeypad) {        // chỉ hiển thị khi không dùng keypad
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("MESSAGE:");
      lcd.setCursor(0, 1);
      lcd.print(msg);
    }
  }

  // ---- Buzzer từ Node-RED ----
  if (String(topic) == mqtt_topic_sub_buzzer) {
    if (msg == "ring") {
      tone(BUZZER_PIN, 2000);
    } else if (msg == "off") {
      noTone(BUZZER_PIN);
      } 
    }

  if (String(topic) == mqtt_topic_sub_led) {
      if (msg == "led_on") {
        digitalWrite(LED_PIN, HIGH);
      } else if (msg == "led_off") {
        digitalWrite(LED_PIN, LOW);
      }
  }

}

// Kết nối lại MQTT nếu mất
void reconnect() {
  while (!client.connected()) {
    Serial.print("MQTT...");
    String cid = "ESP32-" + String(random(0xffff), HEX);

    if (client.connect(cid.c_str())) {
      Serial.println("OK");
      client.subscribe(mqtt_topic_sub_lcd);
      client.subscribe(mqtt_topic_sub_buzzer);
      client.subscribe(mqtt_topic_sub_led);

    } else {
      Serial.print("Failed rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

// ====================== DHT11 ======================
void readTemperature() {
  if (millis() - lastDHTRead < 2000) return;  // 2s/lần
  lastDHTRead = millis();

  float t = dht.readTemperature();
  if (!isnan(t)) {
    currentTemp = t;
  }
}

// ====================== SETUP ======================
void setup() {
  Serial.begin(115200);

  // LCD
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Starting...");
  delay(500);
  lcd.clear();
  lcd.print("Enter Password");

  // WiFi + MQTT
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);


  // DHT11
  dht.begin();
}

// ====================== LOOP ======================
void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  // ======= Đọc phím keypad =======
  char key = keypad.getKey();
  if (key) {
    usingKeypad = true;
    lastKeyTime = millis();

    Serial.println(key);

    if (key == 'D') {    // phím Enter
   
      lcd.clear();
      if (input_password == correct_password) {
        lcd.print("Correct!");
        openDoor();
        doorOpenTime = millis(); 
      } else {
        lcd.print("Wrong!");
        closeDoor();
      }
      delay(1000);
      lcd.clear();
      lcd.print("Enter Password");
      input_password = "";
    } else {
      input_password += key;
      lcd.clear();
      lcd.print("Password:");
      lcd.setCursor(0, 1);
      lcd.print(input_password);
    }
  }

  if (isOpen && (millis() - doorOpenTime >= 5000)) {
  closeDoor();
  }


  // Sau 5s không bấm phím -> cho phép LCD hiển thị từ MQTT
  if (usingKeypad && (millis() - lastKeyTime > 5000)) {
    usingKeypad = false;
    lcd.clear();
    lcd.print("MQTT mode...");
  }

  // ======= Gửi MQ135 + nhiệt độ lên MQTT mỗi 2s =======
  unsigned long now = millis();
  if (now - lastMsg > interval) {
    lastMsg = now;
    int   raw      = analogRead(GAS_PIN);
    float voltage  = raw * (ADC_VREF / ADC_MAX);
    float ppm      = mq135_getPPM(raw);
    if (ppm >= 2000) {
      tone(BUZZER_PIN, 2000,2000);
    }
    
    String payload =
      "{\"ppm\":" + String(ppm) +
      ",\"temperature\":" + String(currentTemp) +
      "}";

    client.publish(mqtt_topic_pub, payload.c_str());

    // Debug
    Serial.print("MQ135 raw=");
    Serial.print(raw);
    Serial.print(" V=");
    Serial.print(voltage, 3);
    Serial.print(" PPM~");
    Serial.println(ppm, 1);
  }
 // Cập nhật nhiệt độ
  readTemperature();

  
}