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

// --- 5. Cấu hình Cảm biến, Còi báo & Chu kỳ (Đồng bộ ESP32 & Node-RED) ---
// Cảm biến khí Gas MQ-2 (ID 2):
#define MQ2_RL_KOHM             10.0    // Điện trở tải RL trên mạch MQ-2 (kOhm), dùng tính Rs từ cầu phân áp
#define MQ2_R0_DEFAULT          3.94    // Điện trở chuẩn R0 của MQ-2 trong không khí sạch (kOhm) — hiệu chuẩn khi chạy mạch thật
#define MQ2_MAX_PPM             1000    // Giới hạn trần thang đo Gas (ppm), khớp vạch Max 1000 của đồng hồ Gauge trên Web (vạch màu tĩnh: 0 / 200 / 400 / 1000)

// Còi báo động Passive Buzzer (ID 5):
#define BUZZER_FREQ_HZ          2000    // Tần số xung vuông phát âm thanh (Hz) — Passive Buzzer cần xung 2000 Hz để màng thạch anh rung

// Chu kỳ lấy mẫu & chống spam Telegram (ID 8):
#define SENSOR_INTERVAL_MS      2000    // Chu kỳ đọc cảm biến & gửi gói tin MQTT (ms) — mặc định 2000 ms (2 giây)
#define TELEGRAM_COOLDOWN_MS    60000   // Thời gian giãn cách tối thiểu giữa 2 tin nhắn Telegram (ms) — gửi kèm MQTT để Node-RED đồng bộ chống spam (60 giây)

#endif // CONFIG_H
