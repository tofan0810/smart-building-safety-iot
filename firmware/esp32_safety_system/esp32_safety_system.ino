/*
 * ============================================================================
 * DO AN VAT LY CHO CONG NGHE THONG TIN (PHY00007) - NHOM 01
 * De tai: He thong Giam sat An toan Khu vuc Toa nha Thong minh
 * Vai tro file nay: "Nhac truong" (Main) ket noi Wi-Fi, MQTT va dieu phoi cac module
 * Tien do hien tai: Chang 3 - Buoc 3D (LCD + Buzzer + Gas MQ-2 + Nhiet do DS18B20 + Auto Alarm)
 * ============================================================================
 */

// --- 1. NAP THU VIEN MANG & CAC MODULE CUA DU AN ---
#include <WiFi.h>               // Dieu khien chip Wi-Fi tich hop ben trong ESP32
#include <PubSubClient.h>       // Giao tiep MQTT (Publish / Subscribe)

// Uu tien nap file cau hinh ca nhan config.h; neu chua tao thi dung config.example.h
#if __has_include("config.h")
  #include "config.h"
#else
  #include "config.example.h"
#endif

#include "pins.h"               // Quy hoach chan GPIO (tach rieng Wokwi va ESP32-CAM)
#include "lcd_display.h"        // Module dieu khien man hinh LCD 1602 I2C (ID 1 - Toan)
#include "buzzer_alarm.h"       // Module dieu khien coi bao dong Buzzer (ID 5 - Toan)
#include "gas_sensor.h"         // Module doc cam bien khi Gas MQ-2 (ID 2 - Cuong)
#include "temp_sensor.h"        // Module doc cam bien nhiet do DS18B20 (ID 4 - Toan)
#include "keypad_servo.h"       // Module khoa cua Keypad 4x4 & Servo SG90 (ID 3 - Cuong)

// --- 2. KHOI TAO DOI TUONG MANG & BIEN THOI GIAN ---
WiFiClient espClient;           // Kenh ket noi mang TCP/IP qua Wi-Fi
PubSubClient client(espClient); // Client MQTT hoat dong tren kenh TCP espClient

#ifndef SENSOR_INTERVAL_MS
  #define SENSOR_INTERVAL_MS   2000   // Chu ky doc & gui du lieu cam bien (ms)
#endif
#ifndef TELEGRAM_COOLDOWN_MS
  #define TELEGRAM_COOLDOWN_MS 60000  // Thoi gian chong spam Telegram gui sang Node-RED (ms)
#endif

unsigned long lastSensorMillis = 0;
bool autoAlarmTriggered = false;               // Theo doi trang thai coi tu dong (ID 5)

/*
 * ============================================================================
 * HAM: mqttCallback
 * Nhiem vu: Tu dong duoc thu vien PubSubClient goi moi khi co goi tin moi
 *           tu MQTT Broker gui xuong cac topic da dang ky (subscribe).
 * ============================================================================
 */
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  // Chuyen mang byte tho nhan qua mang thanh chuoi ky tu String de xu ly
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  // In log ra Serial Monitor de kiem tra
  Serial.print("Nhan tu Web [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(msg);

  // Dieu phoi: Neu dung topic LCD (ID 1) -> luu & hien thi (uu tien Keypad/Emergency ID 3)
  if (String(topic) == TOPIC_LCD) {
    doorSetWebMessage(msg);
  }
  // Dieu phoi: Neu dung topic Buzzer (ID 5) -> goi module buzzer_alarm.h bat/tat coi
  else if (String(topic) == TOPIC_BUZZER) {
    buzzerHandleCommand(msg);
  }
}

/*
 * ============================================================================
 * HAM: reconnectMQTT
 * Nhiem vu: Tu dong ket noi lai MQTT Broker neu bi rot mang va dang ky lai topic.
 * ============================================================================
 */
void reconnectMQTT() {
  while (!client.connected()) {
    // Gan so ngau nhien vao Client ID de tranh trung lap tren Broker cong cong
    String clientId = String(MQTT_CLIENT_ID) + "_" + String(random(1000, 9999));

    Serial.print("Dang ket noi MQTT Broker...");
    if (client.connect(clientId.c_str())) {
      Serial.println(" Thanh cong!");
      client.subscribe(TOPIC_LCD);        // Dang ky nghe lenh hien thi LCD
      client.subscribe(TOPIC_BUZZER);     // Dang ky nghe lenh bat/tat coi Buzzer
    } else {
      Serial.print(" That bai, rc=");
      Serial.print(client.state());
      Serial.println(" -> Thu lai sau 2 giay...");
      delay(2000);
    }
  }
}

/*
 * ============================================================================
 * HAM: setup
 * Nhiem vu: Chay 1 lan duy nhat khi bat dien hoac Reset ESP32.
 * ============================================================================
 */
void setup() {
  Serial.begin(115200);                   // Mo cong Serial Monitor (115200 bps)

  // 1. Khoi tao cac module phan cung
  lcdInit(PIN_I2C_SDA, PIN_I2C_SCL);
  buzzerInit(PIN_BUZZER);
  gasInit(PIN_MQ2_ADC);
  tempInit(PIN_DS18B20);
  doorInit(DOOR_PIN_SECRET, DOOR_MASTER_PIN);

  // 2. Ket noi Wi-Fi
  Serial.print("Dang ket noi Wi-Fi: ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nDa ket noi Wi-Fi!");

  // 3. Cau hinh may chu MQTT Broker & gan ham nhan tin nhan tu dong
  client.setServer(MQTT_SERVER, MQTT_PORT);
  client.setCallback(mqttCallback);

  // 4. Bao san sang tren man hinh LCD
  doorSetWebMessage("San sang! (MQTT)");
}

/*
 * ============================================================================
 * HAM: loop
 * Nhiem vu: Vong lap chinh chay lien tuc suot thoi gian he thong hoat dong.
 * ============================================================================
 */
void loop() {
  // Kiem tra duy tri ket noi MQTT
  if (!client.connected()) {
    reconnectMQTT();
  }

  // BAT BUOC: Duy tri goi tin keep-alive va lang nghe lenh moi tu Broker
  client.loop();

  // Xu ly ban phim Keypad 4x4 & chot cua Servo SG90 (ID 3 - non-blocking)
  if (doorLoop()) {
    client.publish(TOPIC_SECURITY, "WARNING: Nhap sai PIN 3 lan!");
  }

  // Doc & gui du lieu cam bien dinh ky moi 2 giay (khong dung delay de tranh treo MQTT)
  unsigned long now = millis();
  if (now - lastSensorMillis >= SENSOR_INTERVAL_MS) {
    lastSensorMillis = now;

    // 1. Doc & gui khi Gas MQ-2 (ID 2)
    int gasPpm = gasReadPpm();
    String gasPayload = "{\"gas\": " + String(gasPpm)
                      + ", \"threshold\": " + String(GAS_THRESHOLD_PPM)
                      + ", \"max_ppm\": " + String(MQ2_MAX_PPM)
                      + ", \"cooldown_ms\": " + String(TELEGRAM_COOLDOWN_MS) + "}";
    client.publish(TOPIC_GAS, gasPayload.c_str());

    Serial.print("Gui len Web [");
    Serial.print(TOPIC_GAS);
    Serial.print("]: ");
    Serial.println(gasPayload);

    // 2. Doc & gui nhiet do DHT11 (ID 4)
    float tempC = tempReadCelsius();
    bool tempValid = (tempC != DEVICE_DISCONNECTED_C && tempC > -55.0);
    if (tempValid) {
      String tempPayload = "{\"temperature\": " + String(tempC, 1)
                         + ", \"threshold\": " + String(TEMP_THRESHOLD_C, 1)
                         + ", \"cooldown_ms\": " + String(TELEGRAM_COOLDOWN_MS) + "}";
      client.publish(TOPIC_TEMP, tempPayload.c_str());

      Serial.print("Gui len Web [");
      Serial.print(TOPIC_TEMP);
      Serial.print("]: ");
      Serial.println(tempPayload);
    } else {
      Serial.println("[DHT11] Loi doc nhiet do! Kiem tra day GPIO 4 / 3.3V / GND.");
    }

    // 3. Logic tu dong bat/tat coi Buzzer (ID 5) & mo cua khan cap (ID 3): Gas > 400 ppm HOAC Nhiet do > 45.0 C
    bool gasDanger = (gasPpm > GAS_THRESHOLD_PPM);
    bool tempDanger = (tempValid && tempC > TEMP_THRESHOLD_C);
    bool danger = gasDanger || tempDanger;
    doorSetEmergency(gasDanger, tempDanger, gasPpm, tempC);
    if (danger && !autoAlarmTriggered) {
      autoAlarmTriggered = true;
      buzzerSetState(true);
      Serial.println("[AUTO ALARM] Phat hien nguy hiem (Gas/Nhiet do vuot nguong) -> TU DONG BAT COI!");
    } else if (!danger && autoAlarmTriggered) {
      autoAlarmTriggered = false;
      buzzerSetState(false);
      Serial.println("[AUTO ALARM] Chi so tro ve an toan -> TU DONG TAT COI.");
    }
  }
}
