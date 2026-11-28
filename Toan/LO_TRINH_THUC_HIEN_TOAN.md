# LỘ TRÌNH THỰC HIỆN ĐỒ ÁN THEO TỪNG CHẶNG (PHẦN CỦA TOÀN)

> **Phạm vi phụ trách:** ID 1 (LCD 1602 I2C), ID 4 (Cảm biến nhiệt độ DS18B20), ID 5 (Còi báo Buzzer 5V), ID 8 (Telegram Bot API).  
> **Mục tiêu:** Hoàn thiện toàn bộ phần mềm, Cloud, Node-RED Dashboard và giả lập Firmware trên Wokwi **trước khi có phần cứng thật**, đảm bảo khi ráp mạch chỉ cần nạp code và kiểm tra dây/nguồn.

---

## Chặng 1: Thiết lập "Bộ não" Backend & Cảnh báo Telegram (ID 8)
**Bản chất hệ thống:** `Sự cố vượt ngưỡng -> Node-RED (Logic Engine) -> HTTP POST -> Telegram Bot API -> Điện thoại`

### Việc cần làm
- [ ] **Tạo Telegram Bot:** Nhắn tin cho `@BotFather` trên Telegram dùng lệnh `/newbot`, lưu lại `Bot Token`.
- [ ] **Lấy `Chat ID`:** Nhắn tin cho bot vừa tạo hoặc dùng `@userinfobot` để lấy `Chat ID` cá nhân/nhóm.
- [ ] **Cài đặt Node-RED:** Cài Node.js và Node-RED trên máy tính (`npm install -g --unsafe-perm node-red`), cài thêm `node-red-dashboard`.
- [ ] **Dựng Flow Telegram (ID 8):**
  - Tạo node `inject` giả lập payload nồng độ Gas (ví dụ `450`).
  - Viết node `function` kiểm tra điều kiện `gas > 400` kèm **cơ chế Cooldown 60 giây** (lưu `context.set("lastAlert", now)`) để tránh spam tin nhắn liên tục.
  - Nối qua node `http request` (`POST` tới `https://api.telegram.org/bot<TOKEN>/sendMessage`).

### Tiêu chí hoàn thành Chặng 1
- Bấm nút `Inject` số `450` trên Node-RED $\to$ Điện thoại rung chuông nhận tin nhắn cảnh báo thật.
- Bấm liên tiếp trong vòng 60 giây $\to$ Không bị gửi lặp tin nhắn.

### 🎯 Câu hỏi vấn đáp phản xạ (Chặng 1)
> *Tại sao gửi cảnh báo về Telegram lại dùng giao thức HTTP POST (REST API) từ Node-RED chứ không bắt ESP32 gọi trực tiếp?*

---

## Chặng 2: Dựng Giao diện Web Dashboard & Kết nối MQTT (Vùng A, C, D, F)
**Bản chất hệ thống:** `Web Frontend (Node-RED Dashboard) <-> MQTT Broker <-> Thiết bị (ảo/thật)`

### Việc cần làm
- [ ] **Chọn MQTT Broker:** Dùng broker công cộng miễn phí để test (ví dụ: `broker.hivemq.com`, cổng `1883`).
- [ ] **Dựng Vùng A (ID 1 – LCD 1602):**
  - Thêm `ui_text_input` (ô nhập tin nhắn tối đa 32 ký tự) + nút gửi.
  - Nối vào node `mqtt out` publish lên topic `esp32/lcd`.
- [ ] **Dựng Vùng C (ID 4 – Nhiệt độ DS18B20):**
  - Thêm node `mqtt in` subscribe topic `esp32/temp`.
  - Hiển thị giá trị `°C` lên `ui_text` / `ui_gauge`, đổi trạng thái `BÌNH THƯỜNG` ($\le 45^\circ\text{C}$) hoặc `CẢNH BÁO` ($> 45^\circ\text{C}$).
- [ ] **Dựng Vùng D (ID 5 – Còi báo Buzzer):**
  - Thêm nút `ui_switch` (Bật/Tắt còi).
  - Nối vào `mqtt out` publish `"ON"` / `"OFF"` lên topic `esp32/buzzer`.
- [ ] **Dựng Vùng F (ID 8 – Nhật ký Cảnh báo An toàn):**
  - Dùng `ui_template` hoặc `ui_table` để lưu và hiển thị danh sách các lần vượt ngưỡng (Thời gian, Thông số, Mức độ, Trạng thái gửi Telegram).

### Tiêu chí hoàn thành Chặng 2
- Mở giao diện `http://localhost:1880/ui` thấy đầy đủ 4 vùng A, C, D, F hoạt động mượt mà khi test bằng các node `inject` giả lập.

### 🎯 Câu hỏi vấn đáp phản xạ (Chặng 2)
> *Tại sao giao tiếp giữa ESP32 và Node-RED lại chọn MQTT (Publish/Subscribe) thay vì HTTP?*

---

## Chặng 3: Giả lập Phần cứng & Test Code ESP32 trên Wokwi (ID 1, ID 4, ID 5)
**Bản chất vật lý & Tín hiệu:**
- **ID 1 (LCD 1602):** Giao tiếp nối tiếp 2 dây **I2C** (`SDA`, `SCL`) truyền dữ liệu số tới chip PCF8574.
- **ID 4 (DS18B20):** Hiện tượng phụ thuộc nhiệt độ của tiếp giáp p-n, truyền dữ liệu số qua chuẩn **1-Wire** (cần điện trở kéo lên $4.7\text{k}\Omega$).
- **ID 5 (Buzzer 5V):** Màng rung áp điện (Active Buzzer cấp mức `HIGH`/`LOW` hoặc Passive Buzzer cấp xung PWM).

### Việc cần làm
- [ ] Tạo project mới trên [wokwi.com](https://wokwi.com) chọn bo **ESP32**.
- [ ] Lắp mạch ảo gồm: `ESP32` + `LCD 1602 (I2C)` + `DS18B20` (kèm điện trở $4.7\text{k}\Omega$) + `Buzzer`.
- [ ] Viết code kết nối Wi-Fi `Wokwi-GUEST` và kết nối tới `broker.hivemq.com`.
- [ ] **Test ID 1:** Gõ chữ trên Node-RED Dashboard $\to$ Màn hình LCD ảo trên Wokwi hiển thị đúng 2 dòng (16 ký tự/dòng).
- [ ] **Test ID 4:** Kéo thanh trượt nhiệt độ của DS18B20 trên Wokwi $\to$ Web Dashboard trên máy cập nhật đúng số `°C` và đổi trạng thái khi vượt $45^\circ\text{C}$.
- [ ] **Test ID 5:** Bấm nút Bật/Tắt còi trên Web Dashboard $\to$ Còi ảo trên Wokwi kêu/tắt tương ứng; kéo nhiệt độ $> 45^\circ\text{C}$ $\to$ Còi tự động kêu.

### Tiêu chí hoàn thành Chặng 3
- Toàn bộ luồng **2 chiều** giữa **Wokwi (ESP32 ảo) $\leftrightarrow$ MQTT $\leftrightarrow$ Node-RED Dashboard $\leftrightarrow$ Telegram** chạy thông suốt không lỗi logic.

### 🎯 Câu hỏi vấn đáp phản xạ (Chặng 3)
> *Tại sao cảm biến DS18B20 bắt buộc phải có điện trở kéo lên $4.7\text{k}\Omega$ ở chân dữ liệu Data?*

---

## Chặng 4: Chuẩn bị Chuyển giao sang Phần cứng thật (ESP32-CAM)
**Mục tiêu:** Tránh cháy mạch, sụt nguồn hoặc nhầm chân khi nhận linh kiện thật.

### Việc cần làm
- [ ] **Đối chiếu sơ đồ chân (Pinout):** Kiểm tra lại các chân GPIO trên **ESP32-CAM Ai-Thinker** (tránh các chân dùng cho Camera/Flash/SD Card) và cập nhật lại `#define` trong code.
- [ ] **Kiểm tra nguồn cấp:** Đảm bảo cấp nguồn 5V ổn định qua mạch **Mtiny Power** (dùng chung `GND` cho toàn mạch) để tránh lỗi *Brownout Detector Reset* khi ESP32 bật Wi-Fi.
- [ ] **Đồng bộ với Cường:** Ghép code phần của Toàn (ID 1, 4, 5, 8) với phần của Cường (ID 2, 3, 6, 7) trước khi nạp lên mạch thật.
