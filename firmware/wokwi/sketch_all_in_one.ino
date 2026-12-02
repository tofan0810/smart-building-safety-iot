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
 * ============================================================================
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <MQUnifiedsensor.h>
#include <OneWire.h>
#include <DallasTemperature.h>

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

// Nguong canh bao an toan (theo Proposal PDF)
#define GAS_THRESHOLD_PPM   400
#define TEMP_THRESHOLD_C    45.0

// --- 2. QUY HOACH CHAN GPIO (WOKWI ESP32 DEVKIT) ---
#define PIN_I2C_SDA     21
#define PIN_I2C_SCL     22
#define PIN_BUZZER      25
#define PIN_MQ2_ADC     34    // ADC1 (Input-Only, an toan khi bat Wi-Fi)
#define PIN_DS18B20     4     // 1-Wire (bat buoc co dien tro keo len 4.7k Ohm)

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
    lcdShowMessage(msg);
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

  lcdShowMessage("San sang! (MQTT)");
}

void loop() {
  if (!client.connected()) {
    reconnectMQTT();
  }
  client.loop();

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

    // 3. Tu dong bat/tat coi Buzzer (ID 5): Gas > 400 ppm HOAC Nhiet do > 45.0 C
    bool danger = (gasPpm > GAS_THRESHOLD_PPM) || (tempValid && tempC > TEMP_THRESHOLD_C);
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
