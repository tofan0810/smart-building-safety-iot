/*
 * ============================================================================
 * DO AN VAT LY CHO CONG NGHE THONG TIN (PHY00007) - NHOM 01
 * De tai: He thong Giam sat An toan Khu vuc Toa nha Thong minh
 * Vai tro file nay: "Nhac truong" (Main) ket noi Wi-Fi, MQTT va dieu phoi cac module
 * Tien do hien tai: Chang 3 - Buoc 3A (Wi-Fi + MQTT + Module lcd_display.h)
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

// --- 2. KHOI TAO DOI TUONG MANG ---
WiFiClient espClient;           // Kenh ket noi mang TCP/IP qua Wi-Fi
PubSubClient client(espClient); // Client MQTT hoat dong tren kenh TCP espClient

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

  // Dieu phoi: Neu dung topic LCD (ID 1) -> goi module lcd_display.h hien thi
  if (String(topic) == TOPIC_LCD) {
    lcdShowMessage(msg);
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

  // 1. Khoi tao module man hinh LCD 1602 (goi tu lcd_display.h)
  lcdInit(PIN_I2C_SDA, PIN_I2C_SCL);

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
  lcdShowMessage("San sang! (MQTT)");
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
}
