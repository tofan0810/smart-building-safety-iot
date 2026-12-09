#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// HƯỚNG DẪN: Copy file này thành "config.h" cùng thư mục trước khi biên dịch.
// File "config.h" đã được đưa vào .gitignore để không bị lộ mật khẩu lên Git.
// ============================================================================

// Bỏ comment dòng dưới đây khi chạy giả lập trên Wokwi; comment lại khi nạp mạch thật
#define USE_WOKWI

// --- 1. Cấu hình Wi-Fi ---
#ifdef USE_WOKWI
  #define WIFI_SSID     "Wokwi-GUEST"
  #define WIFI_PASS     ""
#else
  #define WIFI_SSID     "TEN_WIFI_NHA_BAN"
  #define WIFI_PASS     "MAT_KHAU_WIFI"
#endif

// --- 2. Cấu hình MQTT Broker ---
#define MQTT_SERVER     "broker.hivemq.com"
#define MQTT_PORT       1883
#define MQTT_CLIENT_ID  "nhom1_esp32_safety_01"

// --- 3. Quy ước MQTT Topics ---
#define TOPIC_LCD       "nhom1_24127252_24127260/esp32/lcd"
#define TOPIC_GAS       "nhom1_24127252_24127260/esp32/gas"
#define TOPIC_TEMP      "nhom1_24127252_24127260/esp32/temp"
#define TOPIC_BUZZER    "nhom1_24127252_24127260/esp32/buzzer"
#define TOPIC_DOOR_CMD  "nhom1_24127252_24127260/esp32/door_cmd"
#define TOPIC_SECURITY  "nhom1_24127252_24127260/esp32/security"

// --- 4. Ngưỡng an toàn & Bảo mật cửa ---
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

#endif // CONFIG_H
