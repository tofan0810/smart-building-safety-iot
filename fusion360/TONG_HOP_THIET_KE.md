# TỔNG HỢP THIẾT KẾ MÔ HÌNH 3D FUSION 360: HỆ THỐNG CỬA THÔNG MINH & HỘP CẢM BIẾN TRUNG TÂM

> **Môn học:** Vật lý cho Công nghệ Thông tin (`PHY00007`)  
> **Đề tài:** Hệ thống Quản lý Cửa thông minh & Cảnh báo An toàn Phòng ở (Smart Door & Room Safety IoT System)  
> **Nhóm thực hiện:** Nhóm 1  
> - **Nguyễn Khánh Toàn (`24127252`)** – Phụ trách ID 1, ID 4, ID 7, ID 8  
> - **Nguyễn Tiến Cường (`24127337`)** – Phụ trách ID 2, ID 3, ID 5, ID 6  
> **Tệp thiết kế 3D trên Fusion 360:** `THIẾT KẾ CỬA VÀ HỘP` (Đơn vị gốc trong Fusion API: `1 cm = 10 mm`)

---

## 1. TỔNG QUAN KIẾN TRÚC VẬT LÝ CỦA MÔ HÌNH 3D

Mô hình 3D trong dự án `THIẾT KẾ CỬA VÀ HỘP` mô phỏng chính xác không gian lắp đặt thực tế tại khu vực **cửa ra vào phòng ở**, được chia thành **2 mặt không gian** ngăn cách bởi bức tường (`Body6`) và **2 cụm kết cấu chính**:

1. **Mặt trước tường (`Y = 5.98 cm` – Khu vực hành lang bên ngoài cửa):**
   - Nơi người dùng tương tác trực tiếp trước khi vào phòng: bấm mật khẩu trên **Bàn phím số `Keypad`** và đọc thông báo trạng thái trên **Màn hình `LCD 1602`**.
2. **Mặt sau tường (`Y = 7.48 cm` – Khu vực bên trong phòng):**
   - Nơi bố trí các cơ cấu bảo mật và giám sát môi trường: **Cơ cấu chốt khóa tự động `RC Servo 9G`** nằm sát mép trong cánh cửa và **Hộp cảm biến trung tâm (`Body1` + `Component939:1`)** chứa vi điều khiển `ESP32`, cảm biến khí gas `MQ-2`, cảm biến nhiệt độ `DS18B20`, và còi báo động `Buzzer 5V`.
   - Việc đặt **Hộp điều khiển & cảm biến** và **Chốt khóa Servo** ở **mặt trong phòng** mang lại 2 ý nghĩa thực tiễn quan trọng:
     - **An ninh vật lý:** Kẻ gian đứng ngoài hành lang không thể cạy hộp điều khiển, cắt dây nguồn hay bẻ gãy chốt khóa Servo.
     - **Đo đạc chính xác môi trường trong phòng:** Cảm biến khí Gas `MQ-2` và nhiệt độ `DS18B20` đo trực tiếp bầu không khí bên trong phòng ở (nơi có nguy cơ rò rỉ khí đốt hoặc cháy nổ).

---

## 2. CHI TIẾT TỪNG THIẾT BỊ & KHỐI KẾT CẤU TRONG BẢN VẼ 3D

Bảng dưới đây liệt kê toàn bộ các đối tượng (`Bodies` & `Components`) đang hiển thị trong mô hình 3D, kích thước, tọa độ lắp đặt và vai trò vật lý – kỹ thuật của từng thiết bị theo đúng **8 chức năng (ID 1 – ID 8)** trong Proposal:

| STT | Tên trong Fusion 360 | Tên thiết bị thực tế | Thuộc chức năng (ID) | Kích thước & Tọa độ Bounding Box (`cm`) | Ý nghĩa, Nguyên lý Vật lý & Lý do bố trí vị trí |
| :-- | :--- | :--- | :---: | :--- | :--- |
| **1** | `Body6` | **Khung tường ngăn cách** | Kết cấu nền | - Rộng: `310 mm` (`X: -19.42 .. 11.58`)<br>- Dày: `15 mm` (`Y: 5.98 .. 7.48`)<br>- Cao: `320 mm` (`Z: 0.52 .. 32.52`) | Đóng vai trò vách ngăn vật lý giữa hành lang bên ngoài (`Y < 5.98`) và không gian trong phòng (`Y > 7.48`). Trên tường được khoét ô cửa chính và **2 lỗ thông dây âm tường ($\varnothing 9\text{ mm}$)** giúp giấu kín toàn bộ dây tín hiệu nối từ mặt trước ra mặt sau. |
| **2** | `Component1:1` | **Cánh cửa gỗ & Tay nắm cửa** | Kết cấu cửa (ID 3) | - Rộng: `80 mm` (`X: -7.74 .. 0.26`)<br>- Cao: `180 mm` (`Z: 0.52 .. 18.52`) | Cánh cửa xoay quanh bản lề mép trái (`X = -7.74`), mép phải (`X = 0.26`) có tay nắm cửa và là nơi tiếp giáp với chốt gạt khóa của động cơ Servo. |
| **3** | `ESP32-CAM (1):1` | **Vi điều khiển trung tâm `ESP32` (NodeMCU)** | Bộ não trung tâm (ID 1 $\rightarrow$ ID 8) | - Đặt cố định bên trong lòng hộp `Body1`<br>- Tọa độ: `X: -12.63 .. -9.71`, `Y: 7.48 .. 9.39`, `Z: 10.67 .. 13.37` | **Trái tim của toàn hệ thống:**<br>- Thu thập dữ liệu Analog từ `MQ-2` (bộ ADC 12-bit) và dữ liệu số 1-Wire từ `DS18B20`.<br>- Quét ma trận phím `Keypad`, xuất xung điều rộng `PWM` điều khiển góc quay `Servo 9G`, xuất tín hiệu `I2C` ra `LCD 1602` và kích mức logic `HIGH/LOW` cho `Buzzer 5V`.<br>- Kết nối Wi-Fi truyền nhận gói tin thời gian thực qua giao thức **MQTT**, đẩy dữ liệu lịch sử lên **ThingSpeak Cloud** (ID 6, ID 7) và gọi **Telegram/Pushsafer API** (ID 8). |
| **4** | `LCD_I2C_1602:1` | **Màn hình `LCD 1602` + Module chuyển đổi `I2C` (`PCF8574`)** | **ID 1** (Output – Khánh Toàn) | - Rộng: `56 mm` (`X: -6.55 .. -0.95`)<br>- Cao: `25.2 mm` (`Z: 19.01 .. 21.53`)<br>- Gắn ở **mặt trước tường**, chính giữa phía trên đỉnh cửa | **Ý nghĩa:** Hiển thị lời nhắn từ chủ phòng gửi qua Web Dashboard (ví dụ: *"Đang ngủ, đừng gõ cửa"*, *"Giao hàng để trước cửa"*) và hiển thị trạng thái nhập mật khẩu (`Enter PIN`, `Door Opened`, `Locked 30s`).<br>**Giao tiếp:** Chuẩn nối tiếp đồng bộ **I2C** chỉ dùng 2 dây tín hiệu (`SDA`, `SCL`) và 2 dây nguồn (`VCC 5V`, `GND`), tiết kiệm chân GPIO cho ESP32. |
| **5** | `MQ2:1` | **Cảm biến khí Gas & Khói `MQ-2`** | **ID 2** (Input – Tiến Cường) & **ID 6, ID 8** | - Đường kính bầu lưới: $\approx 20\text{ mm}$<br>- Gắn bên trong hộp (`X: -14.80 .. -12.40`, `Z: 8.64 .. 10.64`), đầu cảm biến nhô qua lỗ tròn trái trên nắp hộp | **Nguyên lý vật lý:** Sử dụng lớp vật liệu bán dẫn $\text{SnO}_2$ được đốt nóng. Khi nồng độ khí dễ cháy (LPG, Propane, $\text{CH}_4$, khói) trong không khí tăng lên, độ dẫn điện của $\text{SnO}_2$ tăng làm thay đổi điện áp ngõ ra `A0`.<br>**Ý nghĩa:** Giám sát liên tục nguy cơ rò rỉ gas/khói trong phòng, hiển thị lên đồng hồ **Gauge** trên Web (ID 2), lưu lên **ThingSpeak** (ID 6) và tự động kích hoạt còi Buzzer + gửi cảnh báo khẩn cấp về điện thoại khi vượt ngưỡng `> 400 ppm` (ID 8). |
| **6** | `Keypad3x4:1` | **Bàn phím ma trận số `Keypad`** | **ID 3** (Input – Tiến Cường) | - Rộng: `24.4 mm` (`X: -10.49 .. -8.05`)<br>- Cao: `26.7 mm` (`Z: 12.24 .. 14.91`)<br>- Gắn ở **mặt trước tường**, ngang tầm tay bên trái cửa | **Nguyên lý vật lý:** Cấu tạo gồm các hàng (Rows) và cột (Columns) nối qua nút nhấn cơ học. `ESP32` thực hiện thuật toán **quét dòng – đọc cột (Row-Column Matrix Scanning)** kết hợp chống dội phím (Debounce) để xác định phím số người dùng vừa bấm.<br>**Ý nghĩa:** Cho phép nhập mật khẩu mở cửa, đổi mật khẩu, nhập **Master PIN cứu hộ** hoặc khóa bàn phím tạm thời nếu nhập sai quá 5 lần liên tiếp. |
| **7** | `Suporte Servo Motor:1` | **Động cơ `RC Servo 9G` (`SG90`) & Gá chốt khóa cửa** | **ID 3** (Output – Tiến Cường) | - Tọa độ: `X: -0.35 .. 1.56`, `Y: 6.45 .. 7.64`, `Z: 7.79 .. 11.39`<br>- Lắp ở **mặt sau tường/cửa**, sát mép phải cánh cửa | **Nguyên lý vật lý:** Động cơ một chiều kết hợp hộp giảm tốc và biến trở phản hồi vị trí góc. Góc quay của trục Servo ($0^\circ \rightarrow 180^\circ$) được điều khiển chính xác bằng độ rộng xung **PWM (Pulse Width Modulation)** chu kỳ $20\text{ ms}$ ($50\text{ Hz}$), độ rộng xung từ $0.5\text{ ms}$ đến $2.5\text{ ms}$.<br>**Ý nghĩa:** Khi mã PIN đúng, `ESP32` phát xung PWM quay tay gạt Servo một góc $90^\circ$ để rút chốt mở cửa, sau 5 giây tự động quay về $0^\circ$ để khóa chốt lại. |
| **8** | `DS18B20 Temperature Sensor...` | **Module cảm biến nhiệt độ số `DS18B20` (kèm trở kéo lên $4.7\text{ k}\Omega$)** | **ID 4** (Input – Khánh Toàn) & **ID 6, ID 7** | - Tọa độ: `X: -12.06 .. -10.86`, `Y: 7.50 .. 9.81`, `Z: 8.66 .. 10.89`<br>- Đặt chính giữa phần dưới hộp, đầu dò hướng thẳng ra lỗ chữ nhật mặt trước nắp hộp | **Nguyên lý vật lý:** Cảm biến nhiệt độ kỹ thuật số độ chính xác cao ($\pm 0.5^\circ\text{C}$ trong dải $-10^\circ\text{C} \rightarrow +85^\circ\text{C}$), truyền dữ liệu số 9–12 bit qua giao thức **1-Wire** chỉ trên 1 dây `DQ` duy nhất (có điện trở Pull-up $4.7\text{ k}\Omega$ tích hợp sẵn trên module).<br>**Ý nghĩa:** Đo nhiệt độ phòng theo thời gian thực để phát hiện sớm nguy cơ hỏa hoạn/nhiệt độ bất thường, hiển thị lên Web (ID 4) và vẽ biểu đồ lịch sử **Line Chart** từ ThingSpeak (ID 6, ID 7). |
| **9** | `Buzzer:1` | **Module Còi báo động `Active Buzzer 5V`** | **ID 5** (Output – Tiến Cường) | - Tọa độ: `X: -9.85 .. -8.45`, `Y: 7.45 .. 9.63`, `Z: 8.51 .. 10.61`<br>- Đặt góc dưới bên phải trong hộp, mặt loa áp sát lỗ tròn phải trên nắp hộp | **Nguyên lý vật lý:** Biến đổi năng lượng điện thành dao động cơ học của màng áp điện (Piezoelectric) ở tần số cộng hưởng âm thanh ($\approx 2.3\text{ kHz}$), tạo ra tiếng hú cường độ lớn ($\ge 85\text{ dB}$).<br>**Ý nghĩa:** Phát âm thanh cảnh báo tức thì tại chỗ khi phát hiện rò rỉ khí Gas vượt ngưỡng nguy hiểm hoặc khi người dùng bấm nút **Bật/Tắt còi khẩn cấp** từ xa trên giao diện Web (ID 5). |
| **10** | `Body1` & `Component939:1` | **Vỏ hộp cảm biến trung tâm (`Body1`) & Nắp hộp (`Component939:1`)** | Vỏ bảo vệ & Định tuyến cáp | - Rộng: `72.1 mm` (`X: -15.15 .. -7.94`)<br>- Sâu: `27.4 mm` (`Y: 7.18 .. 9.92`)<br>- Cao: `54.4 mm` (`Z: 7.97 .. 13.41`) | Bảo vệ bo mạch `ESP32` và các mối nối dây điện khỏi va đập/chập chạm, đồng thời cố định vị trí của 3 module (`MQ-2`, `DS18B20`, `Buzzer`) và định hình luồng đi dây điện qua các cổng kỹ thuật. |

---

## 3. CHI TIẾT HỆ THỐNG LỖ CẢM BIẾN, CỔNG LUỒN DÂY ĐIỆN & LỖ XUYÊN TƯỜNG

Đây là phần thiết kế cơ khí quan trọng nhất được bổ sung và chuẩn hóa trong bản vẽ Fusion 360 để giải quyết bài toán thực tế: **Làm thế nào để các cảm biến tiếp xúc chuẩn xác với môi trường và toàn bộ dây điện đi ra/vào hộp một cách khoa học, thẩm mỹ, không bị cấn đứt dây?**

Hệ thống lỗ kỹ thuật trên mô hình bao gồm **3 nhóm (tổng cộng 8 vị trí khoét lỗ)**:

### 3.1. Nhóm 1: 3 Lỗ chức năng trên Mặt nắp hộp cảm biến (`Component939:1` – Mặt `Y = 9.84 cm`)

Mặt nắp hộp hướng vào bên trong phòng được thiết kế 3 cửa sổ chuyên biệt khớp từng milimet với vị trí các linh kiện bên trong:

1. **Lỗ tròn bên trái dưới ($\varnothing \approx 20\text{ mm}$, tâm tại `X = -13.6 cm, Z = 9.6 cm`):**
   - **Mục đích:** Cho phép phần bầu lưới kim loại (Stainless Steel Mesh) của cảm biến khí Gas **`MQ-2`** nhô hẳn ra ngoài mặt nắp hộp.
   - **Ý nghĩa vật lý:** Khí gas rò rỉ trong phòng có thể khuếch tán trực tiếp và tức thời vào buồng đốt $\text{SnO}_2$ của `MQ-2` mà không bị vỏ hộp cản trở, giảm thời gian trễ phát hiện rò rỉ xuống mức thấp nhất.
2. **Lỗ chữ nhật ở giữa dưới (`14 mm × 17 mm`, tại `X = -11.5 cm, Z = 9.4 cm`):**
   - **Mục đích:** Mở thông phần đầu dò nhiệt độ **`DS18B20`** với không khí bên ngoài hộp.
   - **Ý nghĩa vật lý (Chống nhiễu nhiệt nội bộ):** Trong quá trình hoạt động liên tục, chip Wi-Fi của `ESP32` và điện trở sấy bên trong cảm biến `MQ-2` tỏa ra một lượng nhiệt đáng kể làm không khí bên trong hộp nóng hơn bên ngoài từ $2^\circ\text{C} - 4^\circ\text{C}$. Việc khoét lỗ chữ nhật đưa đầu dò `DS18B20` hướng ra ngoài kèm các khe thoáng khí phía trên nắp hộp giúp đối lưu nhiệt tự nhiên, đảm bảo `DS18B20` đo đúng nhiệt độ thực của phòng ở.
3. **Lỗ tròn bên phải dưới ($\varnothing \approx 12\text{ mm}$, tâm tại `X = -9.15 cm, Z = 9.6 cm`) + Cụm khe thoát âm/thoáng khí phía trên:**
   - **Mục đích:** Đặt đồng trục chính xác với lỗ phát âm của còi **`Buzzer 5V`**.
   - **Ý nghĩa vật lý:** Giúp sóng âm tần số cao từ màng loa Buzzer truyền thẳng ra không gian phòng mà không bị suy hao biên độ (không bị nghẹt tiếng) bởi vách nhựa của nắp hộp.

---

### 3.2. Nhóm 2: 3 Cổng luồn dây điện kèm Cổ góp bảo vệ cáp (Cable Collars) trên các thành bên của Hộp (`Body1`)

Để phân tách rõ ràng **dây nguồn** và **dây tín hiệu ngoại vi** theo đúng tiêu chuẩn thiết kế vỏ hộp điện tử công nghiệp, trên 3 thành bên (Trên, Phải, Dưới) của thân hộp `Body1` đã được thiết kế **3 cổng luồn dây tròn xuyên qua vách hộp**, bên ngoài mỗi lỗ đều có **vành cổ góp nổi (Boss/Collar dày `2 mm`, cao `2 mm`)** đóng vai trò như vòng đệm chống sắc cạnh (Grommet), giữ cố định bó dây và chống đứt ngầm khi kéo cáp:

| Ký hiệu cổng | Tên Feature / Sketch trong Fusion 360 | Vị trí trên Hộp `Body1` | Kích thước kỹ thuật | Các dây điện đi qua cổng này & Lộ trình chi tiết |
| :--- | :--- | :--- | :--- | :--- |
| **CỔNG SỐ 1**<br>*(Thành Trên)* | `Sketch_CongTren_LCD` | **Mặt đỉnh hộp**<br>(`X = -10.0 cm`,<br>`Y = 8.55 cm`,<br>`Z = 13.41 cm`) | - Lỗ thông trong: $\varnothing 9\text{ mm}$<br>- Vành cổ góp ngoài: $\varnothing 13\text{ mm}$, nhô cao `2 mm` | **Tuyến cáp tín hiệu I2C đi lên Màn hình `LCD 1602` (4 sợi):**<br>1. `VCC (5V)` – Dây đỏ<br>2. `GND` – Dây đen<br>3. `SDA (GPIO 21)` – Dây xanh lá<br>4. `SCL (GPIO 22)` – Dây vàng<br>$\rightarrow$ **Lộ trình:** Xuất phát từ hàng chân Header của `ESP32` (nằm sát đỉnh hộp), chui thẳng qua **Cổng số 1** đi dọc mặt sau tường lên cao độ `Z = 20.2 cm`, sau đó chui qua **Lỗ xuyên tường số 1** để cắm vào module I2C sau lưng màn hình `LCD 1602`. |
| **CỔNG SỐ 2**<br>*(Thành Phải)* | `Sketch_CongPhai_Cua` | **Mặt hông phải hộp** (hướng thẳng về phía cánh cửa)<br>(`X = -7.94 cm`,<br>`Y = 8.55 cm`,<br>`Z = 11.20 cm`) | - Lỗ thông trong: $\varnothing 10\text{ mm}$ *(lớn nhất vì chứa nhiều dây nhất)*<br>- Vành cổ góp ngoài: $\varnothing 14\text{ mm}$, nhô ra `2 mm` | **Tuyến cáp điều khiển Cửa thông minh (gồm 2 nhánh dây):**<br>- **Nhánh A – Cáp bẹ `Keypad` (7–8 sợi GPIO):** Từ chân GPIO của `ESP32` đi ra **Cổng số 2**, chui ngay vào **Lỗ xuyên tường số 2** (`X = -9.27 cm, Z = 13.6 cm`) nằm sát bên cạnh để nối thẳng vào mặt sau bàn phím `Keypad` ở mặt trước tường.<br>- **Nhánh B – Dây động cơ `RC Servo 9G` (3 sợi: `PWM - Cam`, `VCC 5V - Đỏ`, `GND - Nâu`):** Từ `ESP32` và bus nguồn 5V trong hộp đi ra **Cổng số 2**, chạy dọc theo mép trên khung cửa mặt sau sang vị trí `X = 0.26 cm, Z = 9.5 cm` để cấp nguồn và xung điều khiển cho chốt khóa `Servo 9G`. |
| **CỔNG SỐ 3**<br>*(Thành Dưới)* | `Sketch_CongDuoi_Nguon` | **Mặt đáy hộp**<br>(`X = -11.8 cm`,<br>`Y = 8.55 cm`,<br>`Z = 7.97 cm`) | - Lỗ thông trong: $\varnothing 9\text{ mm}$<br>- Vành cổ góp ngoài: $\varnothing 13\text{ mm}$, nhô xuống `2 mm` | **Tuyến cáp cấp nguồn chính 5V DC cho toàn hệ thống:**<br>- Bao gồm dây cáp **`USB Type-C` / Nguồn `5V - 2A`** (hoặc dây từ module nguồn `MB-102`) từ ổ cắm điện bên dưới đi thẳng từ dưới đáy hộp lên.<br>- **Lý do bố trí ở đáy hộp:** Dây nguồn có tiết diện lớn và nặng nhất; đưa dây nguồn vào từ đáy hộp giúp dây buông thõng tự nhiên theo chiều trọng lực, không gây lực kéo lệch hộp, đồng thời cách ly hoàn toàn đường nguồn dòng lớn với các đường tín hiệu nhạy cảm (`I2C`, `1-Wire`, `Keypad`) ở phía trên và bên phải. |

---

### 3.3. Nhóm 3: 2 Lỗ thông dây âm tường xuyên qua Bức tường (`Body6` – `Sketch_2LoXuyenTuong`)

Do bức tường `Body6` ngăn cách mặt trước (`Y = 5.98 cm`) và mặt sau (`Y = 7.48 cm`), nếu không có lỗ xuyên tường thì dây điện từ hộp cảm biến (mặt sau) muốn nối ra màn hình `LCD 1602` và bàn phím `Keypad` (mặt trước) sẽ phải vòng qua khe cửa rất mất thẩm mỹ và dễ bị kẹp đứt khi đóng/mở cửa. Vì vậy, thiết kế đã đục **2 lỗ tròn xuyên suốt chiều dày `15 mm` của tường (`Y: 5.98 .. 7.48 cm`)**:

1. **Lỗ xuyên tường số 1 – Sau lưng `LCD 1602` (`X = -6.0 cm, Z = 20.2 cm`, đường kính $\varnothing 9\text{ mm}$):**
   - Nằm ngay phía sau cụm chân cắm `GND - VCC - SDA - SCL` (bên trái mặt lưng module I2C của màn hình LCD).
   - Khi nhìn từ mặt trước cửa, thân màn hình `LCD 1602` che khuất hoàn toàn lỗ này (thiết kế giấu dây âm tường 100%).
2. **Lỗ xuyên tường số 2 – Sau lưng bàn phím `Keypad` (`X = -9.27 cm, Z = 13.6 cm`, đường kính $\varnothing 9\text{ mm}$):**
   - Nằm ngay chính giữa mặt lưng của `Keypad3x4:1` và nằm ngay sát phía trên bên trái của Hộp cảm biến `Body1`.
   - Cáp bẹ từ lưng bàn phím `Keypad` đi thẳng qua lỗ xuyên tường này ra mặt sau rồi uốn nhẹ vào **Cổng số 2 (Thành phải hộp)** với chiều dài đường dây lộ ra ngoài chưa tới `3 cm`.

---

## 4. SƠ ĐỒ TỔNG THỂ LUỒNG ĐI DÂY ĐIỆN & GIAO TIẾP PHẦN CỨNG

Sơ đồ dưới đây minh họa toàn bộ đường đi của dây điện bên trong hộp, qua 3 cổng trên thành hộp và 2 lỗ xuyên tường:

```mermaid
flowchart LR
    subgraph MAT_TRUOC["MẶT TRƯỚC TƯỜNG (Ngoài hành lang - Y = 5.98 cm)"]
        LCD["Màn hình LCD 1602 I2C<br/>(ID 1 - Hiển thị thông báo)"]
        KP["Bàn phím số Keypad<br/>(ID 3 - Nhập mã PIN)"]
    end

    subgraph TUONG["BỨC TƯỜNG (Body6 - Dày 15 mm)"]
        HOLE_LCD(("Lỗ xuyên tường #1<br/>Ø9mm sau lưng LCD<br/>(X=-6.0, Z=20.2)"))
        HOLE_KP(("Lỗ xuyên tường #2<br/>Ø9mm sau lưng Keypad<br/>(X=-9.27, Z=13.6)"))
    end

    subgraph MAT_SAU["MẶT SAU TƯỜNG (Trong phòng - Y = 7.48 cm)"]
        SERVO["Động cơ RC Servo 9G<br/>(ID 3 - Gạt chốt khóa cửa)"]
        POWER["Nguồn điện 5V DC<br/>(Adapter / USB / MB-102)"]

        subgraph HOP_CAM_BIEN["HỘP CẢM BIẾN TRUNG TÂM (Body1 + Nắp Component939:1)"]
            ESP["Vi điều khiển trung tâm ESP32<br/>(Wi-Fi / MQTT / ThingSpeak / Telegram)"]
            
            subgraph NOI_BO_HOP["Kết nối nội bộ trong hộp (Dây ngắn < 5cm)"]
                MQ2["Cảm biến Gas MQ-2 (ID 2)<br/>--> Lỗ tròn Trái Ø20mm trên nắp"]
                DS18["Cảm biến Nhiệt độ DS18B20 (ID 4)<br/>--> Lỗ chữ nhật Giữa 14x17mm trên nắp"]
                BUZ["Còi báo động Buzzer 5V (ID 5)<br/>--> Lỗ tròn Phải Ø12mm trên nắp"]
            end

            PORT_TOP(["CỔNG SỐ 1 - Thành Trên Hộp<br/>Ø9mm (Vành cổ góp Ø13mm)<br/>(X=-10.0, Z=13.41)"])
            PORT_RIGHT(["CỔNG SỐ 2 - Thành Phải Hộp<br/>Ø10mm (Vành cổ góp Ø14mm)<br/>(X=-7.94, Z=11.20)"])
            PORT_BOTTOM(["CỔNG SỐ 3 - Thành Dưới Đáy Hộp<br/>Ø9mm (Vành cổ góp Ø13mm)<br/>(X=-11.8, Z=7.97)"])
        end
    end

    %% Luồng dây nội bộ trong hộp
    MQ2 -- "3 dây (VCC, GND, A0 - Analog)" --> ESP
    DS18 -- "3 dây (VCC, GND, DQ - 1-Wire)" --> ESP
    ESP -- "2 dây (GPIO, GND)" --> BUZ

    %% Cổng 1: Lên LCD
    ESP -- "4 dây I2C (VCC, GND, SDA, SCL)" --> PORT_TOP
    PORT_TOP -- "Đi dọc mặt sau tường lên trên" --> HOLE_LCD
    HOLE_LCD -- "Xuyên qua tường ra mặt trước" --> LCD

    %% Cổng 2: Sang Keypad và Servo
    KP -- "Cáp bẹ 8 sợi" --> HOLE_KP
    HOLE_KP -- "Xuyên tường ra mặt sau" --> PORT_RIGHT
    PORT_RIGHT -- "Vào chân GPIO" --> ESP
    ESP -- "3 dây Servo (PWM, 5V, GND)" --> PORT_RIGHT
    PORT_RIGHT -- "Đi ngang sang mép phải cửa" --> SERVO

    %% Cổng 3: Nguồn từ dưới lên
    POWER -- "Cáp nguồn 5V chính" --> PORT_BOTTOM
    PORT_BOTTOM -- "Cấp nguồn 5V & GND chung" --> ESP
```

---

## 5. TÓM TẮT KỊCH BẢN TRẢ LỜI VẤN ĐÁP KHI GIẢNG VIÊN HỎI VỀ MÔ HÌNH 3D

Khi thầy/cô kiểm tra bản vẽ 3D `THIẾT KẾ CỬA VÀ HỘP` và đặt câu hỏi, nhóm có thể trình bày ngắn gọn, mạch lạc theo 3 ý chính sau:

1. **Về sự đồng bộ giữa Bản vẽ 3D và Đề cương (Proposal):**
   - Mô hình 3D đã được tinh gọn chuẩn xác 100% theo **8 chức năng (ID 1 đến ID 8)** trong bản Proposal chính thức, chỉ giữ lại đúng 6 thiết bị phần cứng (`ESP32`, `LCD 1602 I2C`, `MQ-2`, `Keypad`, `RC Servo 9G`, `DS18B20`, `Buzzer 5V`) và đã loại bỏ hoàn toàn các cụm chi tiết dư thừa không sử dụng (như cụm Camera AI cũ ở trên đỉnh tường).
2. **Về bố cục mặt trước – mặt sau nắp hộp cảm biến (`Component939:1`):**
   - Ba linh kiện `MQ-2` (trái), `DS18B20` (giữa) và `Buzzer` (phải) có dây nối nội bộ trực tiếp vào `ESP32` ngay bên trong lòng hộp nên không cần đưa dây ra ngoài. Mặt trước nắp hộp được khoét 3 cửa sổ riêng biệt khớp với từng thiết bị để **lấy mẫu khí gas nhanh nhất (`MQ-2`)**, **đo nhiệt độ phòng không bị nhiễu nhiệt bởi ESP32 (`DS18B20`)**, và **phát âm thanh báo động lớn nhất (`Buzzer`)**.
3. **Về hệ thống lỗ luồn dây điện ra/vào hộp (`Body1`) và xuyên tường (`Body6`):**
   - Nhóm đã thiết kế **3 cổng luồn dây có vành cổ góp bảo vệ cáp (Cable Collars)** phân chia theo đúng hướng đi thực tế của từng loại dây:
     - **Cổng trên ($\varnothing 9\text{ mm}$):** Cho 4 dây `I2C` đi thẳng lên màn hình `LCD 1602`, đâm qua **Lỗ xuyên tường #1** ngay sau lưng LCD.
     - **Cổng phải ($\varnothing 10\text{ mm}$):** Hướng về phía cửa, gom chung cáp bẹ của `Keypad` (chui qua **Lỗ xuyên tường #2** sau lưng bàn phím) và 3 dây điều khiển động cơ `Servo 9G` ở chốt cửa.
     - **Cổng dưới đáy ($\varnothing 9\text{ mm}$):** Dành riêng cho dây cáp nguồn `5V` đi từ ổ điện bên dưới lên, đảm bảo an toàn điện, chống nhiễu tín hiệu và gọn gàng khi lắp đặt thực tế.
