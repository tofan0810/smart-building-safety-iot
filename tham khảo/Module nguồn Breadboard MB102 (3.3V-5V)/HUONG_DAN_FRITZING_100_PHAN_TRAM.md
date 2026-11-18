# HƯỚNG DẪN SỬ DỤNG FILE DỰ ÁN FRITZING (100% NGOÀI ĐỜI THỰC)

File dự án Fritzing hoàn chỉnh đã được đóng gói sẵn tại:
📁 **`d:\Downloads\2026-27\VAT LY CHO CNTT\THUCHANH\ĐỒ ÁN VẬT LÝ\tham khảo\Module nguồn Breadboard MB102 (3.3V-5V)\Mach_Do_An_ESP32_MB102.fzz`**

---

## 1. Cách mở dự án (Chỉ 1 thao tác):

1. Mở phần mềm **Fritzing** trên máy tính.
2. Vào **File** $\rightarrow$ chọn **Open...** (hoặc bấm đúp chuột trực tiếp vào file **`Mach_Do_An_ESP32_MB102.fzz`**).
3. **Kết quả:**
   - Dự án đã tích hợp sẵn **Breadboard 830 lỗ**, **Module nguồn MB102** và **Bo mạch ESP32-CAM kèm Đế nạp USB CH340**.
   - Toàn bộ file linh kiện mở rộng (`.fzpz`) đã được nhúng tự động bên trong, bạn **không cần phải import thủ công từng file nữa**.

---

## 2. Các linh kiện ngoại vi đã có sẵn trên thanh công cụ Fritzing:

Ở khung tìm kiếm linh kiện bên phải của Fritzing, bạn chỉ cần gõ tên để kéo thêm các module còn lại vào khung vẽ:
* **Keypad 4x4:** Gõ `keypad` $\rightarrow$ Kéo bàn phím ma trận 4x4 phím mềm ra.
* **Màn hình LCD 1602 (I2C):** Gõ `lcd` $\rightarrow$ Kéo màn hình LCD 1602 module I2C ra.
* **Động cơ Servo 9G:** Gõ `servo` $\rightarrow$ Kéo động cơ servo xanh SG90 ra.
* **Còi Buzzer:** Gõ `buzzer` $\rightarrow$ Kéo còi báo động ra.
* **Cảm biến Gas:** Gõ `gas sensor` hoặc `mq` $\rightarrow$ Kéo module cảm biến MQ ra.
* **Cảm biến nhiệt độ:** Gõ `DS18B20` hoặc `dht11` $\rightarrow$ Kéo cảm biến nhiệt độ ra.

---

## 3. Sơ đồ nối chân chi tiết (Khớp 100% với file `code.ino` của nhóm):

### A. Đường cấp nguồn chính:
* **Module nguồn MB102:** Cắm ngập vào 2 bên thanh nguồn của Breadboard. Cấp nguồn ngoài (Cáp USB/Adapter) vào Jack DC tròn của MB102.
* Rãnh đỏ phía trên: Nguồn **5VDC**.
* Rãnh xanh/đen phía trên: Nguồn **GND**.
* Nối chân **5V** và **GND** của ESP32-CAM vào 2 rãnh nguồn này.

### B. Kết nối các thiết bị ngoại vi vào ESP32:

| STT | Thiết bị | Chân trên thiết bị | Nối vào chân ESP32 / Nguồn Breadboard | Chức năng trong code |
| :---: | :--- | :--- | :--- | :--- |
| **1** | **Màn hình LCD 1602** | `VCC` / `GND`<br>`SDA`<br>`SCL` | Rãnh **5V** / Rãnh **GND** Breadboard<br>**GPIO 21**<br>**GPIO 22** | `Wire.begin(21, 22);`<br>Hiển thị tin nhắn và mật mã |
| **2** | **Bàn phím Keypad 4x4** | Hàng: `R1, R2, R3, R4`<br>Cột: `C1, C2, C3, C4` | **GPIO 25, 26, 27, 14**<br>**GPIO 33, 32, 18, 19** | Nhập mật mã mở cửa tại chỗ |
| **3** | **Động cơ Servo 9G** | `V+` (đỏ) / `GND` (nâu)<br>`PWM` (cam) | Rãnh **5V** / Rãnh **GND** Breadboard<br>**GPIO 23** | `const int SERVO_PIN = 23;`<br>Kéo chốt mở cửa |
| **4** | **Còi Buzzer 5V** | Chân dương (+)<br>Chân âm (-) | **GPIO 15**<br>Rãnh **GND** Breadboard | `const int BUZZER_PIN = 15;`<br>Kêu bíp và hú còi sự cố |
| **5** | **Cảm biến Gas MQ-2** | `VCC` / `GND`<br>`A0` (Analog Out) | Rãnh **5V** / Rãnh **GND** Breadboard<br>**GPIO 36** (chân VP) | `const int GAS_PIN = 36;`<br>Đọc nồng độ khí gas cảnh báo |
| **6** | **Cảm biến Nhiệt độ** | `VCC` / `GND`<br>`DATA` | Rãnh **3.3V** / Rãnh **GND** Breadboard<br>**GPIO 4** | `DHT dht(4, DHT11);`<br>Đo nhiệt độ môi trường |
| **7** | **Đèn LED Báo hiệu** | Anode (+)<br>Cathode (-) | **GPIO 2**<br>Qua trở 220Ω về rãnh **GND** | `const int LED_PIN = 2;`<br>Bật/tắt đèn từ xa qua Web |

---

## 4. Xuất ảnh độ phân giải cao để nộp báo cáo:

Sau khi kiểm tra các đường dây nối trong tab **Breadboard View**:
1. Vào menu **File** $\rightarrow$ **Export** $\rightarrow$ **as Image** $\rightarrow$ chọn **PNG...**
2. Lưu file ảnh với tên: `So_Do_Mach_Phan_Cung_Do_An.png`.
3. Chèn file ảnh này vào file Word báo cáo và Slide thuyết trình để có hình ảnh trực quan 100% ngoài đời thực.
