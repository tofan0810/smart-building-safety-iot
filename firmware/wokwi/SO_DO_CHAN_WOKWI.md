# 📌 SƠ ĐỒ QUY HOẠCH CHÂN THIẾT KẾ (WOKWI — ESP32 DEVKIT C V4)

> **Dự án:** Hệ thống Giám sát An toàn Khu vực Tòa nhà Thông minh (Smart Building Safety System)  
> **Môn học:** Vật lý cho Công nghệ Thông tin (`PHY00007`) — Nhóm 01  
> **Phạm vi:** Đầy đủ 6 thiết bị ngoại vi (ID 1, 2, 3, 4, 5) + Breadboard chia nguồn + Điện trở kéo $4.7\text{k}\Omega$.

---

## 0. Đoạn Khai Báo Chân Copy Thẳng Vào Code `.ino` (hoặc `pins.h`)

```cpp
// --- 1. Man hinh LCD 1602 (I2C - dia chi 0x27) ---
#define PIN_I2C_SDA     21    // Noi vao chan SDA cua LCD 1602
#define PIN_I2C_SCL     22    // Noi vao chan SCL cua LCD 1602

// --- 2. Cam bien khi Gas MQ-2 (Analog - ADC1) ---
#define PIN_MQ2_ADC     34    // Noi vao chan AOUT cua MQ-2

// --- 3. Cam bien nhiet do DS18B20 (1-Wire + tro keo 4.7k Ohm) ---
#define PIN_DS18B20     4     // Noi vao chan DQ (Data) cua DS18B20

// --- 4. Coi bao dong Buzzer 5V ---
#define PIN_BUZZER      25    // Noi vao chan duong (+) cua Buzzer

// --- 5. Dong co Servo SG90 (Chot cua) ---
#define PIN_SERVO       13    // Noi vao chan tin hieu PWM (day Cam/Vang) cua Servo

// --- 6. Ban phim ma tran Keypad 4x4 (8 chan) ---
// 4 chan Hang (R1, R2, R3, R4) - ben trai bo ESP32
#define PIN_KEYPAD_R1   32
#define PIN_KEYPAD_R2   33
#define PIN_KEYPAD_R3   26
#define PIN_KEYPAD_R4   27

// 4 chan Cot (C1, C2, C3, C4) - ben phai bo ESP32
#define PIN_KEYPAD_C1   19
#define PIN_KEYPAD_C2   18
#define PIN_KEYPAD_C3   17
#define PIN_KEYPAD_C4   16

// Mang khai bao cho thu vien <Keypad.h>:
byte rowPins[4] = {32, 33, 26, 27}; // R1, R2, R3, R4
byte colPins[4] = {19, 18, 17, 16}; // C1, C2, C3, C4
```

> **Lưu ý:** Các chân nguồn **`5V`**, **`3V3`** và **`GND`** là chân cấp điện cứng, **KHÔNG khai báo trong code `.ino`**. Chỉ khai báo **14 chân GPIO tín hiệu** ở trên!

---

## 1. Quy Ước Phân Phối Nguồn Trên Breadboard (`wokwi-breadboard-half`)

Để tránh sụt áp, nhiễu nguồn và quá áp chân tín hiệu, Breadboard được chia thành **2 đường nguồn độc lập dùng chung cực âm (Common Ground)**:

| Vị trí trên Breadboard | Điện áp | Kết nối từ ESP32 | Thiết bị sử dụng |
| :--- | :---: | :--- | :--- |
| **Thanh nguồn TRÊN (`tp` đỏ / `tn` xanh)** | **3.3V & GND** | `ESP32 3V3` $\to$ `tp.3`<br>`ESP32 GND.2` $\to$ `tn.3` | Gas MQ-2, DS18B20, Điện trở kéo $4.7\text{k}\Omega$, chân âm Buzzer |
| **Thanh nguồn DƯỚI (`bp` đỏ / `bn` xanh)** | **5V & GND** | `ESP32 5V` $\to$ `bp.3`<br>`ESP32 GND.1` $\to$ `bn.23` | Màn hình LCD 1602 (I2C), Động cơ Servo SG90 |
| **Cầu nối Mass chung (Common GND)** | **0V** | Nối thẳng `tn.2` $\leftrightarrow$ `bn.2` | Đảm bảo toàn bộ linh kiện 3.3V và 5V có cùng mốc điện thế `0V` |

---

## 2. Bảng Tổng Hợp Đấu Chân Toàn Bộ 6 Thiết Bị

| ID | Thiết bị | Linh kiện Wokwi | Chân thiết bị | Đấu tới (ESP32 / Breadboard) | Màu dây | Vai trò vật lý & Tín hiệu |
| :-: | :--- | :--- | :---: | :--- | :---: | :--- |
| **1** | **LCD 1602 (I2C)** | `wokwi-lcd1602` (`pins: i2c`) | `VCC`<br>`GND`<br>`SDA`<br>`SCL` | Breadboard `5V` (`bp.24`)<br>Breadboard `GND` (`bn.25`)<br>**`ESP32 GPIO 21`**<br>**`ESP32 GPIO 22`** | Đỏ<br>Đen<br>Xanh lá<br>Xanh dương | Nguồn nuôi LCD & đèn nền LED<br>Mass chung (0V)<br>Đường truyền dữ liệu nối tiếp I2C (địa chỉ `0x27`)<br>Xung nhịp đồng hồ đồng bộ I2C |
| **2** | **Cảm biến Gas MQ-2** | `wokwi-gas-sensor` | `VCC`<br>`GND`<br>`AOUT` | Breadboard `3.3V` (`tp.1`)<br>Breadboard `GND` (`tn.1`)<br>**`ESP32 GPIO 34`** | Đỏ<br>Đen<br>Cam | Cấp 3.3V trên Wokwi (không vượt ngưỡng ADC 3.3V)<br>Mass chung (0V)<br>Ngõ ra điện áp Analog $\to$ **ADC1** (12-bit: 0–4095) |
| **4** | **Nhiệt độ DS18B20** | `board-ds18b20` +<br>Điện trở `4.7kΩ` (`r1`) | `VCC`<br>`GND`<br>`DQ`<br>Trở `4.7kΩ` | Breadboard `3.3V` (`tp.22`)<br>Breadboard `GND` (`tn.22`)<br>`bb1:20t.a` $\to$ **`ESP32 GPIO 4`**<br>Nối giữa `bb1:20t.b` (`DQ`) và `tp.20` (`3.3V`) | Đỏ<br>Đen<br>Xanh ngọc<br>— | Nguồn nuôi cảm biến số<br>Mass chung (0V)<br>Bus truyền thông 1-Wire hai chiều<br>**Điện trở kéo lên (Pull-up)** giữ mức logic HIGH khi bus rảnh |
| **5** | **Còi Buzzer 5V** | `wokwi-buzzer` | `+` (chân `2`)<br>`-` (chân `1`) | **`ESP32 GPIO 25`**<br>Breadboard `GND` (`tn.6`) | Tím<br>Đen | Nhận xung tần số `2000Hz` (`tone()`) rung màng áp điện<br>Mass chung (0V) |
| **3** | **Servo SG90 (Chốt cửa)** | `wokwi-servo` | `V+` (Đỏ)<br>`GND` (Nâu)<br>`PWM` (Cam) | Breadboard `5V` (`bp.1`)<br>Breadboard `GND` (`bn.1`)<br>**`ESP32 GPIO 13`** | Đỏ<br>Đen<br>Vàng | Nguồn 5V nuôi motor giảm tốc<br>Mass chung (0V)<br>Xung PWM 50Hz (chu kỳ 20ms): `0°` khóa / `90°` mở |
| **3** | **Keypad 4x4** | `wokwi-membrane-keypad` | `R1` (Hàng 1)<br>`R2` (Hàng 2)<br>`R3` (Hàng 3)<br>`R4` (Hàng 4)<br>`C1` (Cột 1)<br>`C2` (Cột 2)<br>`C3` (Cột 3)<br>`C4` (Cột 4) | **`ESP32 GPIO 32`**<br>**`ESP32 GPIO 33`**<br>**`ESP32 GPIO 26`**<br>**`ESP32 GPIO 27`**<br>**`ESP32 GPIO 19`**<br>**`ESP32 GPIO 18`**<br>**`ESP32 GPIO 17`**<br>**`ESP32 GPIO 16`** | Tím nhạt<br>Tím nhạt<br>Tím nhạt<br>Tím nhạt<br>Vàng đậm<br>Vàng đậm<br>Vàng đậm<br>Vàng đậm | 4 chân xuất xung quét Hàng (nằm bên **trái** ESP32)<br><br><br><br>4 chân đọc tín hiệu Cột có `INPUT_PULLUP` (nằm bên **phải** ESP32) |

---

## 3. Sơ Đồ Soi Nhanh Hai Hàng Chân ESP32 DevKit C v4

```text
                       ┌───────────────────────┐
          3.3V (BB) ◄──┤ 3V3               GND ├──► GND (BB dưới)
                       │ EN                 23 │
                       │ VP (36)            22 ├──► LCD 1602 (SCL)
                       │ VN (39)            TX │
    Gas MQ-2 (AOUT) ──►│ 34                 RX │
                       │ 35                 21 ├──► LCD 1602 (SDA)
       Keypad R1    ◄──┤ 32                GND │
       Keypad R2    ◄──┤ 33                 19 ├──◄ Keypad C1
     Buzzer 5V (+)  ◄──┤ 25                 18 ├──◄ Keypad C2
       Keypad R3    ◄──┤ 26                  5 │  (Strapping - NÉ)
       Keypad R4    ◄──┤ 27                 17 ├──◄ Keypad C3
                       │ 14                 16 ├──◄ Keypad C4
    (Strapping - NÉ)   │ 12                  4 ◄──► DS18B20 (DQ + 4.7kΩ)
       GND (BB trên)◄──┤ GND                 0 │  (Strapping - NÉ)
    Servo SG90 (PWM)◄──┤ 13                  2 │  (Strapping - NÉ)
                       │ ...                15 │  (Strapping - NÉ)
           5V (BB)  ◄──┤ 5V                ... │
                       └───────────────────────┘
```

---

## 4. Lý Do Vật Lý Của Việc Chọn Chân (Phục Vụ Vấn Đáp)

1. **Tại sao Gas MQ-2 bắt buộc cắm vào `GPIO 34` (ADC1)?**
   - Bên trong ESP32 có 2 bộ chuyển đổi tương tự sang số: **ADC1** (`GPIO 32–39`) và **ADC2** (`GPIO 0, 2, 4, 12–15, 25–27`).
   - Khi bật Wi-Fi để gửi dữ liệu MQTT, phần cứng Wi-Fi của ESP32 **chiếm dụng độc quyền bộ ADC2**, khiến `analogRead()` trên các chân ADC2 bị lỗi hoặc trả về giá trị rác. Do đó bắt buộc dùng **ADC1 (`GPIO 34`)**.
   - Ngoài ra, `GPIO 34` là chân **Input-Only** (chỉ đọc, không xuất tín hiệu được) nên dùng để đọc cảm biến là tối ưu nhất, nhường các chân 2 chiều quý giá cho Keypad/Buzzer/Servo.

2. **Tại sao DS18B20 bắt buộc phải có điện trở kéo lên $4.7\text{k}\Omega$ từ `DQ` lên `3.3V`?**
   - Chuẩn giao tiếp **1-Wire** hoạt động theo cơ chế cực thu hở (**Open-Drain**): cả ESP32 và DS18B20 chỉ có khả năng kéo đường dây xuống mức `LOW` (`0V`), không tự đẩy lên `HIGH` (`3.3V`).
   - Nếu thiếu điện trở kéo lên $4.7\text{k}\Omega$, đường dây bị thả nổi (floating), tín hiệu không thể hồi phục về mức `HIGH` $\to$ ESP32 sẽ đọc ra giá trị lỗi kinh điển **`-127°C`**.

3. **Tại sao tránh các chân `0, 2, 5, 12, 15`?**
   - Đây là các **Strapping Pins** quyết định chế độ khởi động (Boot mode) và điện áp cấp cho bộ nhớ Flash khi ESP32 vừa bật nguồn. Nếu thiết bị ngoại vi kéo sai mức logic trên các chân này (đặc biệt là `GPIO 12` bị kéo lên mức cao), ESP32 sẽ không khởi động được hoặc bị lỗi nạp code.

4. **Lưu ý sống còn khi chuyển từ Wokwi sang Phần cứng thật (ESP32-CAM):**
   - **Nguồn cấp:** Trên mạch thật, **tuyệt đối không lấy nguồn 5V từ chân máy tính/ESP32 để nuôi trực tiếp Servo + MQ-2 + LCD**, vì dòng khởi động của Servo và cuộn nung (Heater) của MQ-2 dễ gây sụt áp làm ESP32 bị **Brownout Detector Reset**. Phải cấp nguồn ổn định qua **mạch nguồn ngoài Mtiny Power / MB102 (5V – 1.5A)** và nối chung dây `GND`.
   - **Ngõ ra MQ-2:** Trên mạch thật, cảm biến MQ-2 chạy nguồn `5V` nên ngõ ra `AOUT` có thể lên tới `5V` $\to$ cần qua **mạch cầu phân áp** (ví dụ $R_1 = 1\text{k}\Omega, R_2 = 2\text{k}\Omega$) để hạ xuống tối đa $\approx 3.3\text{V}$ bảo vệ chân ADC của ESP32.

---

## 5. Ánh Xạ Thiết Bị Với MQTT Topic (Node-RED Dashboard)

| Thiết bị | Hướng truyền | MQTT Topic | Ví dụ Payload |
| :--- | :---: | :--- | :--- |
| **LCD 1602 (ID 1)** | Node-RED $\to$ ESP32 | `nhom1_24127252_24127260/esp32/lcd` | `"XIN CHAO QUY KHACH"` |
| **Gas MQ-2 (ID 2)** | ESP32 $\to$ Node-RED | `nhom1_24127252_24127260/esp32/gas` | `{"gas": 450}` |
| **DS18B20 (ID 4)** | ESP32 $\to$ Node-RED | `nhom1_24127252_24127260/esp32/temp` | `{"temperature": 31.5}` |
| **Buzzer 5V (ID 5)** | Node-RED $\to$ ESP32 | `nhom1_24127252_24127260/esp32/buzzer` | `"ON"` / `"OFF"` |
| **Servo SG90 (ID 3)** | Node-RED $\to$ ESP32 | `nhom1_24127252_24127260/esp32/door_cmd` | `"UNLOCK"` |
| **Keypad 4x4 (ID 3)** | ESP32 $\to$ Node-RED | `nhom1_24127252_24127260/esp32/security` | `"WARNING: Nhap sai PIN 3 lan! Khoa ban phim 60s"` |
