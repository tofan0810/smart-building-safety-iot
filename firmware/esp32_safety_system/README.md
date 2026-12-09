# Firmware ESP32 — Smart Building Safety System (Nhóm 01)

Thư mục này chứa toàn bộ mã nguồn nhúng C++ (Arduino Framework) cho hệ thống giám sát an toàn tòa nhà, được tổ chức theo mô hình **tách module theo từng thiết bị phần cứng** để hai thành viên (**Toàn & Cường**) làm việc song song trên Git không bị xung đột và dễ dàng bảo vệ vấn đáp.

---

## 1. Cấu trúc thư mục & Phân công Module

```text
firmware/esp32_safety_system/
├── esp32_safety_system.ino   # Nhạc trưởng: kết nối Wi-Fi/MQTT, setup(), loop(), xử lý Failsafe
├── config.example.h          # Cấu hình mẫu: Wi-Fi, MQTT Broker, Topics, Ngưỡng an toàn
├── pins.h                    # Quy hoạch chân GPIO (tách riêng chế độ Wokwi và ESP32-CAM thật)
├── lcd_display.h             # (Toàn  - ID 1) lcdInit(), lcdShowMessage(msg) — LCD 1602 I2C
├── temp_sensor.h             # (Toàn  - ID 4) tempInit(), readTemperature() — DS18B20 1-Wire
├── gas_sensor.h              # (Cường - ID 2) gasInit(), readGasPPM() — MQ-2 Analog ADC
├── buzzer_alarm.h            # (Toàn  - ID 5) buzzerInit(), buzzerSetState(state) — Buzzer 5V
└── keypad_servo.h            # (Cường - ID 3) doorInit(), doorLoop() — Keypad + Servo + Khóa 30s
```

### Trạng thái triển khai từng file

| File                        | Chức năng / ID                                      |  Người phụ trách  |         Trạng thái         |
| :-------------------------- | :---------------------------------------------------- | :-------------------: | :--------------------------: |
| `esp32_safety_system.ino` | Main điều phối Wi-Fi, MQTT & Failsafe              |       Nhóm 01       |     Đã có (Bước 3A)     |
| `config.example.h`        | Mẫu cấu hình Wi-Fi, MQTT, ngưỡng                 |       Nhóm 01       |           Đã có           |
| `pins.h`                  | Quy hoạch chân GPIO (`USE_WOKWI` / `ESP32-CAM`) |       Nhóm 01       |           Đã có           |
| `lcd_display.h`           | ID 1 — Màn hình LCD 1602 (I2C)                     | Nguyễn Khánh Toàn |      Đã hoàn thiện      |
| `temp_sensor.h`           | ID 4 — Cảm biến nhiệt độ DS18B20                | Nguyễn Khánh Toàn |      Đã hoàn thiện      |
| `gas_sensor.h`            | ID 2 — Cảm biến khí Gas MQ-2                      | Nguyễn Tiến Cường |      Đã hoàn thiện      |
| `buzzer_alarm.h`          | ID 5 — Còi báo động Buzzer 5V                    | Nguyễn Khánh Toàn |      Đã hoàn thiện      |
| `keypad_servo.h`          | ID 3 — Keypad 4x4 & Servo SG90                       | Nguyễn Tiến Cường | Đang triển khai (`cuong`) |

---

## 2. Hướng dẫn sử dụng & Chạy thử

### Bảo mật cấu hình (`config.h`)

- Khi chạy giả lập trên **Wokwi**: File `.ino` tự động nạp `config.example.h` (`Wokwi-GUEST`, `broker.hivemq.com`).
- Khi nạp lên **mạch thật (ESP32-CAM)**: Copy `config.example.h` thành `config.h`, bỏ dòng `#define USE_WOKWI` và điền tên/mật khẩu Wi-Fi thật. File `config.h` đã được ẩn trong `.gitignore` nên không bị lộ lên GitHub.

### Thư viện Arduino cần cài đặt

- `PubSubClient` *(by Nick O'Leary)* — Giao tiếp MQTT
- `LiquidCrystal I2C` *(by Frank de Brabander)* — Màn hình LCD 1602 I2C
- `OneWire` & `DallasTemperature` — Cảm biến nhiệt độ DS18B20 *(dùng từ Bước 3B)*
- `Keypad` & `ESP32Servo` — Khóa cửa Keypad & Servo SG90 *(dùng cho ID 3)*
