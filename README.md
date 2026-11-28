# 🛡️ HỆ THỐNG QUẢN LÝ AN TOÀN KHU VỰC TÒA NHÀ (SMART BUILDING SAFETY SYSTEM)

> **Môn học:** Vật lý cho Công nghệ thông tin (`PHY00007`) — Trường ĐH Khoa học Tự nhiên, ĐHQG-HCM**Giảng viên hướng dẫn:** ThS. Cao Xuân Nam – ThS. Đặng Hoài Thương**Nhóm thực hiện (Nhóm 01):**
>
> - **Nguyễn Khánh Toàn** (`24127252`) — *Nhóm trưởng*
> - **Nguyễn Tiến Cường** (`24127337`) — *Thành viên*

---

## 1. Tổng quan đề tài

**Smart Building Safety System** là hệ thống IoT giám sát an toàn và kiểm soát ra vào tự động theo mô hình khép kín hai chiều giữa **Phần cứng nhúng (ESP32-CAM)** và **Web Server (Node-RED)** thông qua giao thức **MQTT**:

- **Giám sát môi trường & phòng chống cháy nổ:** Đo nồng độ khí Gas/Khói (`MQ-2`) và nhiệt độ (`DS18B20`). Khi vượt ngưỡng nguy hiểm, hệ thống tự động hú còi (`Buzzer 5V`), mở chốt cửa thoát hiểm (`Servo SG90`), hiển thị cảnh báo lên `LCD 1602` và gửi thông báo khẩn cấp qua **Telegram / Pushsafer** & **Email**.
- **Kiểm soát an ninh ra vào:** Mở khóa cửa bằng mã PIN qua `Keypad`, tự động khóa chốt sau 5 giây, tích hợp cơ chế chống dò mã PIN (khóa bàn phím 60 giây khi nhập sai 3 lần) và phát hiện khuôn mặt qua Camera `OV2640` + `face-api.js`.
- **Quản trị thông minh trên Web & Cloud:** Lưu trữ lịch sử chuỗi thời gian lên **ThingSpeak**, trực quan hóa biểu đồ, xác thực người dùng qua **Supabase**, và tích hợp **Chatbot AI (Google Gemini)** truy vấn trạng thái tòa nhà theo thời gian thực.

---

## 2. Cấu trúc thư mục dự án

```text
ĐỒ ÁN VẬT LÝ/
├── .gitignore                                 # Chặn đẩy tài liệu nội bộ & file chứa API Key/Token
├── README.md                                  # Tài liệu tổng quan & lộ trình thực hiện dự án
├── CAM_NANG_VAN_DAP_THUYET_MINH_PROPOSAL.md   # Cẩm nang chuẩn bị bảo vệ Proposal
├── LƯU Ý THUYẾT MINH PROPOSAL.txt             # Các lưu ý quan trọng khi thuyết minh
├── firmware/                                  # Code nhúng ESP32 / ESP32-CAM & giả lập Wokwi
│   ├── esp32_safety_system/                   # Sketch Arduino chính (config.example.h, pins.h, ...)
│   └── wokwi/                                 # Cấu hình mạch ảo Wokwi (diagram.json)
├── node-red/                                  # Backup flows.json & danh sách palette Node-RED
├── cloud/                                     # Script Cloud (Supabase SQL, Google Apps Script)
├── fusion360/                                 # File CAD 3D (STEP/STL/3MF) & tài liệu thiết kế hộp
├── yêu cầu/                                   # Quy định đồ án cuối kỳ & yêu cầu thuyết minh
```

---

## 3. Phân công chức năng & Luồng xử lý (12 ID)

|      ID      | Thành phần / Dịch vụ                   |    Loại    | Phân loại Quy chế                               |  Người phụ trách  |
| :----------: | :----------------------------------------- | :----------: | :------------------------------------------------- | :-------------------: |
| **1** | **Màn hình LCD 1602 (I2C)**        |    Output    | Căn bản (Web $\to$ ESP32 $\to$ Output)       | Nguyễn Khánh Toàn |
| **2** | **Cảm biến khí Gas MQ-2**         |    Input    | Căn bản (Input $\to$ ESP32 $\to$ Web)        | Nguyễn Tiến Cường |
| **3** | **Keypad 4x4 & Servo SG90**          | Input/Output | Nâng cao #1 (Input $\to$ ESP32 $\to$ Output)  | Nguyễn Tiến Cường |
| **4** | **Cảm biến nhiệt độ DS18B20**   |    Input    | Nâng cao #2 (Input $\to$ ESP32 $\to$ Web)     | Nguyễn Khánh Toàn |
| **5** | **Còi báo Buzzer 5V**              |    Output    | Nâng cao #3 (Web $\to$ ESP32 $\to$ Output)    | Nguyễn Tiến Cường |
| **6** | **ThingSpeak Cloud (Ghi dữ liệu)** |    Cloud    | Nâng cao #4 (Lưu dữ liệu theo thời gian)      | Nguyễn Tiến Cường |
| **7** | **ThingSpeak API (Vẽ biểu đồ)**  |    Cloud    | Nâng cao #5 (Khai thác Cloud vẽ Chart)          | Nguyễn Khánh Toàn |
| **8** | **Pushsafer / Telegram Bot API**     | Notification | Nâng cao #6 (Thông báo đẩy nhanh)             | Nguyễn Tiến Cường |
| **9** | **Google Apps Script (Gmail)**       | Notification | Nâng cao #7 (Thông báo Email độc lập)        | Nguyễn Tiến Cường |
| **10** | **Google Gemini API**                |      AI      | Nâng cao #8 (Chatbot AI ngữ cảnh thực)         | Nguyễn Khánh Toàn |
| **11** | **Supabase (PostgreSQL)**            |   Database   | Nâng cao #9 (Đăng ký / Đăng nhập bảo mật) | Nguyễn Khánh Toàn |
| **12** | **OV2640 & face-api.js**             |  AI Vision  | Nâng cao #11 (Nhận diện khuôn mặt)            | Nguyễn Tiến Cường |

---

## 4. Kiến trúc hệ thống & Quy ước MQTT Topic

```text
[Cảm biến / Cơ cấu chấp hành] <---> [ESP32-CAM] <===(MQTT Broker)===> [Node-RED Backend] <---> [Web Dashboard / Cloud / AI]
```

| MQTT Topic               |    Hướng truyền    | Định dạng Payload ví dụ       | Chức năng                                                  |
| :----------------------- | :--------------------: | :--------------------------------- | :----------------------------------------------------------- |
| `nhom1/esp32/lcd`      | Node-RED $\to$ ESP32 | `"XIN CHAO QUY KHACH"`           | Hiển thị thông điệp lên LCD 1602 (tối đa 32 ký tự) |
| `nhom1/esp32/gas`      | ESP32 $\to$ Node-RED | `{"gas": 215}`                   | Gửi nồng độ khí Gas MQ-2 theo thời gian thực (ppm)    |
| `nhom1/esp32/temp`     | ESP32 $\to$ Node-RED | `{"temperature": 28.5}`          | Gửi nhiệt độ môi trường từ DS18B20 (°C)             |
| `nhom1/esp32/buzzer`   | Node-RED $\to$ ESP32 | `"ON"` / `"OFF"`               | Bật/tắt còi báo động từ xa                            |
| `nhom1/esp32/door_cmd` | Node-RED $\to$ ESP32 | `"UNLOCK"`                       | Mở cửa khẩn cấp / mở cửa từ xa                        |
| `nhom1/esp32/security` | ESP32 $\to$ Node-RED | `"WARNING: Nhap sai PIN 3 lan!"` | Cảnh báo an ninh khi bị dò mã PIN                       |

---

## 5. Lộ trình thực hiện theo từng Chặng (Coding Roadmap)

1. **Chặng 1 — Bộ não Backend (Node-RED) & Cảnh báo tức thời (Telegram / HTTP POST):**
   - Cài đặt Node.js, Node-RED, `node-red-dashboard`.
   - Hiểu bản chất Request-Response (HTTP REST API) và xây dựng cơ chế chống spam (Cooldown 60s).
2. **Chặng 2 — Giao tiếp thời gian thực MQTT & Giao diện Web Dashboard:**
   - Kết nối MQTT Broker (`broker.hivemq.com:1883`), hiểu cơ chế Publish/Subscribe.
   - Dựng các vùng giao diện trên Node-RED Dashboard (LCD input, Gauge nhiệt độ/gas, Switch còi, Nhật ký cảnh báo).
3. **Chặng 3 — Giả lập Phần cứng & Firmware ESP32 trên Wokwi:**
   - Lắp mạch ảo và giải phẫu từng dòng code cho LCD 1602 (I2C), DS18B20 (1-Wire + điện trở kéo 4.7k$\Omega$), MQ-2 (ADC), Keypad + Servo (PWM), Buzzer.
   - Kiểm thử luồng 2 chiều hoàn chỉnh trước khi nạp lên mạch thật.
4. **Chặng 4 — Tích hợp Cloud, AI & Bảo mật (ThingSpeak, Gemini, Supabase, Email):**
   - Lưu và đọc dữ liệu chuỗi thời gian trên ThingSpeak.
   - Tích hợp xác thực Supabase và Chatbot Gemini có ngữ cảnh hệ thống.
5. **Chặng 5 — Chuyển giao Phần cứng thật (ESP32-CAM) & Đóng gói 3D:**
   - Kiểm tra Pinout an toàn cho ESP32-CAM, cấp nguồn ổn định (chống Brownout Reset), lắp ráp vỏ hộp Foamex và diễn tập vấn đáp.
