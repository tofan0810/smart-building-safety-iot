# 🛡️ HỆ THỐNG GIÁM SÁT AN TOÀN TÒA NHÀ THÔNG MINH (SMART BUILDING SAFETY SYSTEM)

> **Môn học:** Vật lý cho Công nghệ thông tin (`PHY00007`) — Trường ĐH Khoa học Tự nhiên, ĐHQG-HCM
>
> **Giảng viên hướng dẫn:** TS. Cao Xuân Nam – ThS. Đặng Hoài Thương
>
> **Nhóm thực hiện (Nhóm 01):**
>
> - **Nguyễn Khánh Toàn** (`24127252`)
> - **Nguyễn Tiến Cường** (`24127337`)

<p align="center">
  <img src="images/hình%20sản%20phẩm.jpg" alt="Mô hình sản phẩm: LCD 1602, keypad 4x4, DHT11, MQ-2, còi và cửa thoát hiểm trên hộp carton" width="700">
  <br>
  <em>Mô hình sản phẩm thực tế</em>
</p>

---

## 1. Tổng quan đề tài

Hệ thống IoT giám sát an toàn và kiểm soát ra vào, liên kết hai chiều giữa **ESP32** và **Node-RED** qua giao thức **MQTT**:

- **Giám sát môi trường:** đo khí Gas (`MQ-2`) và nhiệt độ (`DHT11`) mỗi 2 giây. Khi Gas > 400 ppm hoặc nhiệt độ > 45 °C, ESP32 tự bật còi, mở cửa thoát hiểm (`Servo SG90`) và hiển thị cảnh báo trên `LCD 1602`; khi chỉ số an toàn trở lại thì tự tắt còi và khóa cửa.
- **Kiểm soát ra vào:** mở cửa bằng mã PIN trên `Keypad 4x4`, tự khóa sau 5 giây, khóa bàn phím 30 giây khi nhập sai 3 lần.
- **Điều khiển từ Web:** gửi tin nhắn (tối đa 32 ký tự) lên LCD, bật/tắt còi từ xa.
- **Cloud & thông báo:** ghi dữ liệu lên **ThingSpeak** mỗi 60 giây, vẽ lại biểu đồ lịch sử trên Dashboard, gửi cảnh báo qua **Telegram Bot** (giãn cách tối thiểu 60 giây).

---

## 2. Giao diện Web Dashboard

### Trang giám sát & điều khiển

![Dashboard: đồng hồ khí Gas, thẻ nhiệt độ, ô gửi tin nhắn LCD và điều khiển còi](<images/Hình%20dashboard.png>)

Gồm 4 vùng: đồng hồ khí Gas (ID 2), nhiệt độ phòng (ID 4), gửi tin nhắn lên LCD (ID 1) và điều khiển còi (ID 5).

### Trang biểu đồ & nhật ký cảnh báo

![Biểu đồ ThingSpeak khí Gas và nhiệt độ, bên dưới là bảng nhật ký cảnh báo](<images/Hình%20biểu%20đồ%20và%20nhật%20ký%20cảnh%20báo.png>)

Biểu đồ đọc 60 điểm gần nhất từ ThingSpeak (ID 6 & 7). Bảng nhật ký ghi lại từng cảnh báo đã gửi về điện thoại (ID 8).

> Ngưỡng nhiệt độ thấy trong ảnh là giá trị dùng khi thử nghiệm; giá trị mặc định trong cấu hình là 45 °C.

---

## 3. Phân công chức năng & Luồng xử lý (8 ID — theo Proposal)

|     ID     | Thành phần / Dịch vụ                       |    Loại    | Phân loại Quy chế                          |  Người phụ trách  |
| :---------: | :--------------------------------------------- | :----------: | :-------------------------------------------- | :-------------------: |
| **1** | **Màn hình LCD 1602 (I2C)**            |    Output    | Căn bản (Web → ESP32 → Output)            | Nguyễn Khánh Toàn |
| **2** | **Cảm biến khí Gas MQ-2**             |    Input    | Căn bản (Input → ESP32 → Web)             | Nguyễn Tiến Cường |
| **3** | **Keypad 4x4 & Servo SG90**              | Input/Output | Nâng cao #1 (Input → ESP32 → Output)       | Nguyễn Tiến Cường |
| **4** | **Cảm biến nhiệt độ DHT11**         |    Input    | Nâng cao #2 (Input → ESP32 → Web)          | Nguyễn Khánh Toàn |
| **5** | **Còi báo Buzzer 5V**                  |    Output    | Nâng cao #3 (Web → ESP32 → Output)         | Nguyễn Khánh Toàn |
| **6** | **ThingSpeak Cloud (ghi dữ liệu)**     |    Cloud    | Nâng cao #4 (Lưu dữ liệu theo thời gian) | Nguyễn Tiến Cường |
| **7** | **ThingSpeak REST API (vẽ biểu đồ)** |    Cloud    | Nâng cao #5 (Khai thác Cloud vẽ Chart)     | Nguyễn Tiến Cường |
| **8** | **Telegram Bot API**                     | Notification | Nâng cao #6 (Thông báo đẩy)              | Nguyễn Khánh Toàn |

---

## 4. Kiến trúc hệ thống

```text
[Cảm biến / Cơ cấu chấp hành] <--> [ESP32] <== MQTT (broker.hivemq.com) ==> [Node-RED] <--> [Dashboard / ThingSpeak / Telegram]
```

### Sơ đồ chân GPIO

| Thiết bị                         | Chân ESP32                    |
| :--------------------------------- | :----------------------------- |
| LCD 1602 I2C (địa chỉ `0x27`) | SDA `21`, SCL `22`         |
| MQ-2 (AOUT)                        | `34`                         |
| DHT11 (DATA)                       | `4`                          |
| Buzzer (passive, 2000 Hz)          | `25`                         |
| Servo SG90                         | `13`                         |
| Keypad 4x4 — hàng R1–R4         | `32`, `33`, `26`, `27` |
| Keypad 4x4 — cột C1–C4          | `19`, `18`, `17`, `16` |

### Quy ước MQTT Topic

Tiền tố chung: `nhom1_24127252_24127260/esp32/`

| Topic      |  Hướng truyền  | Payload ví dụ                                                           | Chức năng                   |
| :--------- | :---------------: | :------------------------------------------------------------------------ | :---------------------------- |
| `lcd`    | Node-RED → ESP32 | `XIN CHAO QUY KHACH`                                                    | Hiển thị tin nhắn lên LCD |
| `buzzer` | Node-RED → ESP32 | `ON` / `OFF`                                                          | Bật/tắt còi từ xa         |
| `gas`    | ESP32 → Node-RED | `{"gas": 215, "threshold": 400, "max_ppm": 1000, "cooldown_ms": 60000}` | Nồng độ khí Gas (ppm)     |
| `temp`   | ESP32 → Node-RED | `{"temperature": 28.5, "threshold": 45.0, "cooldown_ms": 60000}`        | Nhiệt độ (°C)             |

---

## 5. Hướng dẫn chạy

### Backend Node-RED

1. Cài Node.js và Node-RED, sau đó cài palette `@flowfuse/node-red-dashboard`.
2. Copy `.env.example` thành `.env`, điền token Telegram và API key ThingSpeak.
3. Mở PowerShell tại thư mục dự án và chạy `.\node-red\start.ps1`.
4. Import `node-red/flows.json`, bấm **Deploy**, rồi mở `http://localhost:1880/dashboard`.

### Firmware ESP32

1. Cài các thư viện Arduino: `PubSubClient`, `LiquidCrystal I2C`, `DHT sensor library`, `MQUnifiedsensor`, `Keypad`, `ESP32Servo`.
2. Copy `config.example.h` thành `config.h`. Với mạch thật, bỏ dòng `#define USE_WOKWI` và điền Wi-Fi; nên đổi mã PIN mặc định.
3. Biên dịch và nạp `firmware/esp32_safety_system/esp32_safety_system.ino`.
4. Khi khởi động, MQ-2 cần khoảng 60 giây làm nóng và hiệu chuẩn — giữ không khí quanh cảm biến sạch trong thời gian này.

---

## 6. Cấu trúc thư mục

```text
ĐỒ ÁN VẬT LÝ/
├── .env.example                      # Mẫu biến môi trường (Telegram, ThingSpeak)
├── .gitignore                        # Loại file bí mật & tài liệu nội bộ khỏi Git
├── README.md                         # Tài liệu tổng quan
├── LƯU Ý THUYẾT MINH PROPOSAL.txt    # Lưu ý khi thuyết minh
│
├── images/                           # Ảnh dùng trong README
│   ├── hình sản phẩm.jpg
│   ├── Hình dashboard.png
│   └── Hình biểu đồ và nhật ký cảnh báo.png
│
├── firmware/
│   ├── esp32_safety_system/          # Sketch Arduino chính
│   │   ├── esp32_safety_system.ino   # Wi-Fi, MQTT, setup(), loop(), tự động cảnh báo
│   │   ├── config.example.h          # Mẫu cấu hình (copy thành config.h)
│   │   ├── pins.h                    # Sơ đồ chân GPIO
│   │   ├── lcd_display.h             # ID 1 — LCD 1602
│   │   ├── gas_sensor.h              # ID 2 — MQ-2
│   │   ├── keypad_servo.h            # ID 3 — Keypad & Servo
│   │   ├── temp_sensor.h             # ID 4 — DHT11
│   │   ├── buzzer_alarm.h            # ID 5 — Buzzer
│   │   └── README.md
│   └── wokwi/                        # Mô phỏng trên Wokwi
│       ├── sketch_all_in_one.ino     # Sketch gộp một file
│       ├── diagram.json              # Sơ đồ mạch ảo
│       ├── libraries.txt             # Thư viện cần dùng
│       ├── SO_DO_CHAN_WOKWI.md       # Bảng nối chân
│       └── README.md
│
├── node-red/
│   ├── flows.json                    # Toàn bộ flow & Dashboard
│   ├── packages.txt                  # Palette cần cài
│   └── start.ps1                     # Nạp .env rồi chạy Node-RED
│
├── cloud/
│   └── README.md                     # Ghi chú dịch vụ cloud
│
├── fusion360/                        # Mô hình 3D linh kiện
│   ├── TONG_HOP_THIET_KE.md          # Tổng hợp thiết kế
│   ├── MQ-2 gas sensor/
│   ├── buzzer/
│   ├── ds18b20-temperature-sensor/
│   ├── esp32-cam/
│   ├── keypad-4x3/
│   ├── lcd-i2c-1602/
│   └── servo/
```
