# KẾ HOẠCH PHÂN CHIA CHỨC NĂNG & CHIẾN LƯỢC ĐẠT ĐIỂM 10/10 VẤN ĐÁP
## ĐỒ ÁN MÔN VẬT LÝ CHO CÔNG NGHỆ THÔNG TIN (PHY00007) - HK1/2026-2027

---

## I. CÔNG THỨC TÍNH ĐIỂM & ĐỐI CHIẾU QUY CHẾ ĐỒ ÁN CUỐI KỲ

Theo văn bản **TCTA_QUY ĐỊNH ĐỒ ÁN CUỐI KỲ**:
$$\text{Điểm CK} = (\text{Điểm YCCB} + \text{Điểm YCNC} + \text{Điểm BC}) \times K$$

Trong đó:
* **Điểm YCCB (Yêu cầu căn bản):** Tối đa **5.0 điểm** (4.0 điểm chức năng luồng cá nhân + 1.0 điểm làm việc nhóm chung mã nguồn).
* **Điểm YCNC (Yêu cầu nâng cao):** Tối đa **4.0 điểm** (Mỗi yêu cầu chỉ do **ĐÚNG 1 SINH VIÊN** phụ trách; các thiết bị Input/Output phải **đôi một khác nhau**).
* **Điểm BC (Báo cáo cuối kỳ):** Tối đa **1.0 điểm** (Nhóm trưởng nộp đúng hạn).
* **Hệ số $K$ (Mức độ hiểu khi vấn đáp):** $0\% - 100\%$ (Cần nắm chắc bản chất code Arduino & flow Node-RED để $K = 100\%$).
* **Sản phẩm thật:** Được xem xét **cộng tối đa +1.0 điểm** vào tổng kết (bảo hiểm chắc chắn 10 điểm tuyệt đối).

---

## II. BẢNG KIỂM TRA ĐỘC LẬP CỦA THIẾT BỊ PHẦN CỨNG (ĐÔI MỘT KHÁC NHAU 100%)

Để không bị trừ điểm vi phạm quy chế phần cứng, toàn bộ thiết bị phần cứng được chốt như sau:

| Loại thiết bị | Tên thiết bị | Giao tiếp / Chuẩn nối | Mục đích sử dụng | Phân loại theo quy chế |
| :--- | :--- | :--- | :--- | :--- |
| **Input 1** | **Cảm biến khí Gas MQ-2** | Chân Analog (ADC) | Đo nồng độ rò rỉ khí gas / khói (ppm) | Luồng căn bản (Cường) |
| **Input 2** | **Bàn phím ma trận Keypad 4x4** | 8 chân GPIO ma trận | Nhập mã PIN mở cửa tại chỗ | Yêu cầu nâng cao #1 (Cường) |
| **Input 3** | **Cảm biến nhiệt độ DS18B20** | Chuẩn 1-Wire (GPIO) | Đo nhiệt độ phòng / trạm máy chủ (°C) | Yêu cầu nâng cao #2 (Toàn) |
| **Output 1** | **Màn hình LCD 1602 (kèm I2C)** | Chuẩn I2C (SDA/SCL) | Hiển thị thông báo, nồng độ, cảnh báo | Luồng căn bản (Toàn) |
| **Output 2** | **Động cơ RC Servo 9G** | Tín hiệu xung PWM | Đóng / mở then chốt cửa tự động | Yêu cầu nâng cao #1 (Cường) |
| **Output 3** | **Còi báo Buzzer 5V** | Chân Digital (HIGH/LOW)| Phát âm thanh báo động, cảnh báo PIN | Yêu cầu nâng cao #3 (Cường) |

> **Khẳng định:** 3 thiết bị Input và 3 thiết bị Output **hoàn toàn độc lập, đôi một khác nhau 100%**, đúng tuyệt đối yêu cầu mục B & C.1 & C.2 của Quy chế.

---

## III. BẢNG PHÂN CHIA CHỨC NĂNG CÂN BẰNG ĐIỂM (10 ĐIỂM CHO TỪNG BẠN)

### 1. Thành viên 1: NGUYỄN KHÁNH TOÀN (MSSV: 24127252 - Nhóm trưởng)

| STT | Hạng mục công việc | Mô tả kỹ thuật thực tế (Node-RED + Arduino) | Điểm quy định | Điểm thực nhận |
| :---: | :--- | :--- | :---: | :---: |
| **CB** | **Luồng căn bản (Web $\rightarrow$ ESP32 $\rightarrow$ Output)** | **Web FE $\rightarrow$ Web BE (Node-RED) $\rightarrow$ MQTT $\rightarrow$ ESP32 $\rightarrow$ Màn hình LCD 1602**:<br>- Nhập tin nhắn trên Web Dashboard, Node-RED gửi qua topic `esp32/lcd`.<br>- ESP32 nhận tin qua MQTT callback và in chữ ra 2 dòng màn hình LCD. | 4.0 | **4.0** |
| **TN** | **Điểm làm việc nhóm** | Tích hợp toàn bộ code chung project (chung flow Node-RED & sketch Arduino). | 1.0 | **1.0** |
| **NC #2** | **Luồng Input $\rightarrow$ Web FE** | **Cảm biến nhiệt độ DS18B20 $\rightarrow$ ESP32 $\rightarrow$ Web FE**:<br>- ESP32 đọc nhiệt độ qua thư viện `DallasTemperature` (1-Wire).<br>- Publish JSON lên topic `esp32/temp`.<br>- Node-RED nhận và hiển thị ngay lên đồng hồ Gauge trên Dashboard. | 1.5 | **1.5** |
| **NC #5** | **Khai thác Cloud hiển thị Chart** | **Lấy dữ liệu từ Cloud ThingSpeak về Web vẽ đồ thị Chart**:<br>- Node-RED dùng node `http request` (GET API ThingSpeak) lấy chuỗi dữ liệu lịch sử.<br>- Format dữ liệu và đưa vào node `ui_chart` vẽ biểu đồ biến thiên nhiệt độ. | 1.5 | **1.5** |
| **NC #8** | **Chatbot AI sinh văn bản tự nhiên** | **Chatbot AI Gemini API hỗ trợ truy vấn thông tin hệ thống**:<br>- Nhúng Google Gemini API vào Node-RED.<br>- Khi người dùng hỏi, Node-RED gán thêm dữ liệu ngữ cảnh (nhiệt độ hiện tại, trạng thái cửa) vào Prompt $\rightarrow$ AI trả lời tự nhiên. | 1.5 | **1.5** |
| **NC #9** | **Bảo mật hệ thống (Đăng nhập/Đăng ký)** | **Xác thực tài khoản người dùng lưu trong Database (Supabase PostgreSQL)**:<br>- Tạo bảng `users` trên Cloud Database Supabase.<br>- Node-RED tiếp nhận form đăng nhập/đăng ký, truy vấn qua REST API kiểm tra mật khẩu đã mã hóa trước khi cho phép vào Dashboard. | 1.5 | **1.5** |
| **BC** | **Báo cáo cuối kỳ** | Viết và hoàn thiện báo cáo đồ án, nộp đúng thời hạn quy định. | 1.0 | **1.0** |
| **TỔNG** | **TỔNG ĐIỂM CỦA NGUYỄN KHÁNH TOÀN** | **YCCB (5.0đ) + YCNC (Đạt trần 4.0đ / 6.0đ đăng ký) + BC (1.0đ)** | **10.0 / 10.0** | **10.0** |

---

### 2. Thành viên 2: NGUYỄN TIẾN CƯỜNG (MSSV: 24127337 - Thành viên)

| STT | Hạng mục công việc | Mô tả kỹ thuật thực tế (Node-RED + Arduino) | Điểm quy định | Điểm thực nhận |
| :---: | :--- | :--- | :---: | :---: |
| **CB** | **Luồng căn bản (Input $\rightarrow$ ESP32 $\rightarrow$ Web)** | **Cảm biến khí Gas MQ-2 $\rightarrow$ ESP32 $\rightarrow$ Web BE $\rightarrow$ Web FE**:<br>- ESP32 đọc giá trị điện áp Analog A0, chuyển sang ppm.<br>- Publish JSON lên topic `esp32/gas`.<br>- Node-RED nhận gói tin và hiển thị real-time lên đồng hồ Gauge khí Gas. | 4.0 | **4.0** |
| **TN** | **Điểm làm việc nhóm** | Tích hợp toàn bộ code chung project (chung flow Node-RED & sketch Arduino). | 1.0 | **1.0** |
| **NC #1** | **Luồng Input $\rightarrow$ ESP32 $\rightarrow$ Output** | **Bàn phím Keypad 4x4 $\rightarrow$ ESP32 $\rightarrow$ Động cơ Servo 9G**:<br>- Quét mã PIN nhập từ Keypad bằng thư viện `Keypad.h`.<br>- Đúng mã PIN bí mật $\rightarrow$ Servo quay góc 90° mở chốt cửa, sau 5 giây tự quay về 0° đóng chốt. Sai mã thì không mở. | 1.5 | **1.5** |
| **NC #3** | **Luồng Web $\rightarrow$ ESP32 $\rightarrow$ Output** | **Web FE $\rightarrow$ Web BE $\rightarrow$ ESP32 $\rightarrow$ Còi báo Buzzer 5V**:<br>- Trên Web Dashboard có switch bật/tắt còi báo động khẩn cấp.<br>- Node-RED gửi lệnh qua topic `esp32/buzzer` $\rightarrow$ ESP32 điều khiển chân còi Buzzer kêu hoặc ngắt theo ý muốn. | 1.5 | **1.5** |
| **NC #4** | **Lưu dữ liệu lên Cloud theo thời gian** | **Lưu trữ dữ liệu cảm biến định kỳ lên ThingSpeak IoT Cloud**:<br>- Định kỳ mỗi 30–60 giây, Node-RED tự động tổng hợp chỉ số Gas (MQ-2) và Nhiệt độ (DS18B20) gửi HTTP POST lên ThingSpeak qua API Write Key. | 1.5 | **1.5** |
| **NC #6** | **Thông báo nhanh về điện thoại** | **Thông báo đẩy nhanh qua Telegram Bot / Pushsafer**:<br>- Khi nồng độ khí Gas vượt ngưỡng (ví dụ > 400 ppm) hoặc nhập sai mã PIN 3 lần, Node-RED kích hoạt node HTTP Request gọi API Telegram Bot gửi tin nhắn cảnh báo rung chuông về điện thoại ngay lập tức. | 1.0 | **1.0** |
| **NC #7** | **Thông báo khẩn cấp bằng Email** | **Gửi Email cảnh báo độc lập qua dịch vụ Gmail / Webhook**:<br>- Độc lập hoàn toàn với Telegram, Node-RED sử dụng node `e-mail` gửi thư điện tử chứa mốc thời gian và chi tiết sự cố rò rỉ khí gas đến hòm thư người quản lý. | 1.0 | **1.0** |
| **NC #11**| **Tích hợp AI phân tích người có sẵn** | **Nhận diện khuôn mặt người bằng Camera OV2640 & face-api.js**:<br>- Camera ESP32-CAM stream hình ảnh về Web; sử dụng thư viện `face-api.js` (hoặc model nhẹ tích hợp sẵn) phát hiện có người trước cửa và ghi lại mốc thời gian. | 1.0 | **1.0** |
| **BC** | **Báo cáo cuối kỳ** | Cùng tham gia hoàn thiện báo cáo và đóng gói sản phẩm. | 1.0 | **1.0** |
| **TỔNG** | **TỔNG ĐIỂM CỦA NGUYỄN TIẾN CƯỜNG** | **YCCB (5.0đ) + YCNC (Đạt trần 4.0đ / 7.5đ đăng ký) + BC (1.0đ)** | **10.0 / 10.0** | **10.0** |

---

## IV. CHI TIẾT 3 TÍNH NĂNG "CHẾ" THÊM ĐẲNG CẤP (ĐƠN GIẢN CODE - DỄ VẤN ĐÁP)

Thay vì làm phức tạp hóa code nhúng gây rủi ro lúc demo trước mặt thầy cô, cả 3 tính năng đều được hiện thực hóa bằng **vài dòng code logic `if/else` cực kỳ trong sáng** trên Arduino và cấu hình node trong Node-RED:

### 1. Tính năng 1: Cơ chế Mở cửa khẩn cấp / Cấp mã OTP tạm thời qua Web & Chatbot
* **Ý nghĩa:** Tránh trường hợp người dùng quên chìa khóa/PIN, hoặc muốn mở cửa từ xa cho người thân/cứu hộ mà không cần tiết lộ mã PIN chính.
* **Cách triển khai cực đơn giản:**
  * **Phía ESP32 (Cường phụ trách phần cứng Servo):** 
    Subscribe thêm một topic MQTT: `esp32/door_cmd`. Trong hàm callback MQTT, chỉ cần thêm 3 dòng code:
    ```cpp
    if (topic == "esp32/door_cmd" && message == "UNLOCK") {
        myServo.write(90);        // Mở chốt cửa
        delay(5000);              // Chờ 5 giây
        myServo.write(0);         // Đóng lại an toàn
    }
    ```
  * **Phía Web & Chatbot (Toàn phụ trách giao diện):**
    * *Cách 1 (Button trên Web):* Thêm một nút nhấn trên Dashboard Node-RED `[MỞ CỬA TỪ XA]`, khi bấm gửi payload `"UNLOCK"` vào topic `esp32/door_cmd`.
    * *Cách 2 (Qua Chatbot AI Gemini):* Khi người dùng chat *"Mở cửa giúp tôi"*, Chatbot xác thực quyền và Node-RED kích hoạt luồng publish lệnh `"UNLOCK"` xuống board.

---

### 2. Tính năng 2: Kịch bản phản ứng liên hoàn khi có hiểm họa (Emergency Failsafe Protocol)
* **Ý nghĩa thực tế cực lớn:** Khi có sự cố rò rỉ khí gas hoặc cháy nổ (nhiệt độ tăng cao), nếu cửa vẫn đóng khóa thì người bên trong sẽ bị mắc kẹt, ngạt khí. Hệ thống thông minh phải có cơ chế **"Tự động giải thoát" (Fire Escape Failsafe)**.
* **Cách triển khai liên kết giữa Toàn và Cường:**
  * **Tại ESP32 (Local Hardware Failsafe - Không phụ thuộc mạng):**
    Ngay trong hàm `loop()` của ESP32:
    ```cpp
    if (gas_ppm > 400 || temp_c > 50.0) {
        digitalWrite(BUZZER_PIN, HIGH);  // 1. Kích hoạt còi hú liên tục (Cường)
        myServo.write(90);               // 2. Tự động mở then cửa để thoát hiểm (Cường)
        lcd.clear();                     // 3. Màn hình LCD phát cảnh báo chữ to (Toàn)
        lcd.setCursor(0, 0); lcd.print("CANH BAO CHAY!");
        lcd.setCursor(0, 1); lcd.print("CUA DA DUOC MO!");
    }
    ```
  * **Tại Node-RED (Cường phụ trách cảnh báo đa kênh):**
    Bắt tín hiệu cảnh báo $\rightarrow$ Tự động bắn thông báo đẩy Telegram về điện thoại chủ nhà + gửi Email khẩn cấp.
* **Điểm ăn tiền khi vấn đáp:** Giảng viên sẽ cực kỳ ấn tượng vì nhóm không chỉ nối dây cơ học mà đã có **tư duy an toàn hệ thống (System Safety Engineering)**.

---

### 3. Tính năng 3: Chống dò mã PIN bàn phím (Brute-Force Lockout & Security Alert)
* **Ý nghĩa:** Tránh kẻ gian đứng thử từng mật khẩu trên bàn phím Keypad 4x4.
* **Cách triển khai trên ESP32 (Cường phụ trách Keypad):**
  * Khai báo biến đếm: `int wrong_count = 0;` và biến thời gian: `unsigned long lock_until = 0;`
  * Logic cực kỳ ngắn gọn:
    ```cpp
    if (millis() < lock_until) {
        // Đang trong thời gian phạt: không nhận bất kỳ phím nào
        return;
    }

    if (entered_pin == CORRECT_PIN) {
        wrong_count = 0;
        myServo.write(90); delay(5000); myServo.write(0);
    } else {
        wrong_count++;
        if (wrong_count >= 3) {
            lock_until = millis() + 60000; // Khóa bàn phím 60 giây
            wrong_count = 0;
            // Kêu còi tít tít 3 tiếng cảnh báo
            for(int i=0; i<3; i++) { 
                digitalWrite(BUZZER_PIN, HIGH); delay(200); 
                digitalWrite(BUZZER_PIN, LOW); delay(200); 
            }
            // Gửi cảnh báo xâm nhập về Node-RED qua MQTT
            client.publish("esp32/security", "WARNING: Nhap sai ma PIN 3 lan!");
        }
    }
    ```
  * Node-RED bắt topic `esp32/security` $\rightarrow$ Đẩy ngay tin nhắn Telegram: *"CẢNH BÁO: Phát hiện hành vi nhập sai mật mã 3 lần trước cửa nhà!"*.

---

## V. BỘ CÂU HỎI & KỊCH BẢN TRẢ LỜI VẤN ĐÁP ĐỂ ĐẠT HỆ SỐ K = 100%

### Dành cho NGUYỄN KHÁNH TOÀN:

* **Câu 1: "Em hãy giải thích rõ luồng dữ liệu từ lúc nhập chữ trên Web đến lúc hiện lên LCD 1602?"**
  * *Trả lời:* Dạ, trên Web Front-end (Node-RED Dashboard), em dùng node `ui_form` (hoặc `ui_text_input`) để người dùng nhập chuỗi. Khi bấm Submit, chuỗi được chuyển tới node `mqtt out` với topic `esp32/lcd`. Broker MQTT chuyển tiếp gói tin đến ESP32 đang kết nối Wi-Fi (đã subscribe topic này). Trong hàm callback `messageReceived()` trên ESP32, em bóc tách chuỗi ký tự nhận được, xóa màn hình cũ và gọi hàm thư viện `LiquidCrystal_I2C` với lệnh `lcd.setCursor(0, 0)` và `lcd.print(msg)` để đẩy dữ liệu ra 2 dòng qua giao thức I2C (chân SDA/SCL).

* **Câu 2: "Cảm biến nhiệt độ DS18B20 giao tiếp thế nào và gửi về Web ra sao?"**
  * *Trả lời:* Cảm biến DS18B20 sử dụng chuẩn truyền thông 1-Wire, chỉ cần 1 chân dữ liệu kéo điện trở 4.7kΩ lên nguồn 3.3V. Trên vi điều khiển, em dùng thư viện `OneWire` và `DallasTemperature`. Sau khi đọc được giá trị float (°C), em đóng gói thành JSON `{"temp": 28.5}` và publish lên topic `esp32/temp`. Node-RED dùng node `mqtt in` nhận dữ liệu, qua một hàm `JSON.parse` bóc tách thuộc tính `temp` rồi đưa trực tiếp vào node `ui_gauge` trên Dashboard để kim đo nhảy theo thời gian thực.

* **Câu 3: "Chatbot AI Gemini hoạt động ra sao trên nền Node-RED?"**
  * *Trả lời:* Em tận dụng node `http request` trong Node-RED để gọi REST API đến endpoint của Google Gemini (`gemini-1.5-flash`). Đặc biệt, để AI hiểu được ngữ cảnh phòng, trước khi gửi câu hỏi của người dùng, Node-RED sẽ lấy giá trị biến toàn cục `global.get('current_temp')` và `global.get('gas_status')` gộp vào system prompt (ví dụ: *"Bạn là trợ lý an toàn tòa nhà. Nhiệt độ hiện tại là 28°C, khí gas bình thường. Hãy trả lời câu hỏi sau của cư dân: ..."*). Nhờ vậy, câu trả lời của AI rất thông minh và bám sát tình trạng ngôi nhà.

---

### Dành cho NGUYỄN TIẾN CƯỜNG:

* **Câu 1: "Cảm biến khí Gas MQ-2 đọc dữ liệu như thế nào và cảnh báo ra sao?"**
  * *Trả lời:* Cảm biến MQ-2 trả về điện áp tương tự (Analog) biến thiên theo nồng độ khí gas/khói trong không khí. ESP32 dùng kênh ADC (hàm `analogRead()`) để đọc giá trị số từ 0 - 4095, sau đó tính toán ra nồng độ ppm ước lượng. Định kỳ mỗi giây, nếu nồng độ vượt ngưỡng an toàn (ví dụ > 400 ppm), hệ thống kích hoạt kịch bản khẩn cấp: bật còi Buzzer tại chỗ, mở chốt Servo để thoát hiểm và publish gói tin cảnh báo lên MQTT broker để Web kích hoạt gửi tin nhắn Telegram và Email.

* **Câu 2: "Em điều khiển Động cơ Servo qua Keypad và xử lý chống dò mã như thế nào?"**
  * *Trả lời:* Em dùng thư viện `Keypad.h` quét ma trận 4x4 qua 8 chân GPIO. Khi người dùng bấm 4 ký tự, hệ thống so sánh với mã PIN lưu trong biến. Nếu đúng, em dùng thư viện `ESP32Servo` phát xung PWM điều khiển góc quay 90° để rút then cửa, delay 5 giây rồi trả về 0° để khóa lại. Nếu nhập sai, em tăng biến đếm `wrong_count`. Khi sai 3 lần liên tiếp, em lưu mốc thời gian `lock_until = millis() + 60000` để vô hiệu hóa bàn phím trong 1 phút, phát còi kêu ngắt quãng 3 tiếng và publish thông báo an ninh lên broker MQTT để kích hoạt thông báo nhanh về điện thoại của chủ nhà.

* **Câu 3: "Dịch vụ ThingSpeak và Push Notification hoạt động như thế nào?"**
  * *Trả lời:* Trên Node-RED, em dùng node `inject` định kỳ 60 giây kích hoạt lấy thông số khí gas và nhiệt độ hiện tại, sau đó dùng node `http request` phương thức GET/POST truyền kèm API Write Key tới `api.thingspeak.com` để lưu vào Field 1 và Field 2 dưới dạng cơ sở dữ liệu chuỗi thời gian (time-series). Đối với Push Notification, em tạo một Telegram Bot qua BotFather; khi có sự kiện gas rò rỉ hoặc mã PIN bị dò, Node-RED gọi API `https://api.telegram.org/bot<token>/sendMessage` truyền `chat_id` và nội dung thông báo, điện thoại của em cài app Telegram sẽ lập tức đổ chuông thông báo ngay cả khi màn hình đang tắt.

---

## VI. BẢNG TỔNG HỢP KIỂM TRA ĐỐI CHIẾU CUỐI CÙNG

| Tiêu chuẩn đánh giá | Hiện trạng thiết kế của nhóm | Kết luận |
| :--- | :--- | :---: |
| **Số lượng thành viên** | 2 sinh viên (Nguyễn Khánh Toàn & Nguyễn Tiến Cường) | Đạt chuẩn |
| **Độ độc lập Input/Output** | 3 Input (MQ-2, Keypad, DS18B20) $\neq$ 3 Output (LCD, Servo, Buzzer) | Đạt 100% |
| **Phân chia YCNC** | Mỗi yêu cầu gắn đích danh đúng 1 sinh viên phụ trách | Không trùng lặp |
| **Khung web điều khiển** | Hoàn toàn chạy trên **Node-RED Dashboard** (không code tay) | Đạt chuẩn |
| **Khả năng đạt 10 điểm** | Cả 2 sinh viên đều tích lũy đủ 5.0đ CB + 4.0đ NC (max) + 1.0đ BC = **10.0đ** | **10 / 10 Điểm** |
| **Sản phẩm đóng gói** | Có hộp đựng bảo vệ + mô hình cửa servo thẩm mỹ (+1.0đ cộng) | Đảm bảo tuyệt đối |
| **3 tính năng nâng cấp** | Mở từ xa/OTP, Chế độ thoát hiểm Failsafe, Chống dò PIN | Độc đáo, tránh copy 100% |

