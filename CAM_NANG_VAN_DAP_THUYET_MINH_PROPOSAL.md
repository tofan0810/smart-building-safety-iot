# CẨM NANG VẤN ĐÁP THUYẾT MINH PROPOSAL ĐỒ ÁN (ĐIỂM 10/10)

## MÔN: VẬT LÝ CHO CÔNG NGHỆ THÔNG TIN (PHY00007) - HK1/2026-2027

**Đề tài:** Hệ thống Giám sát An toàn Khu vực Tòa nhà Thông minh (Smart Building Safety & Access System)**Nhóm thực hiện:** NHÓM 1

- **Nguyễn Khánh Toàn** (MSSV: 24127252) - Nhóm trưởng
- **Nguyễn Tiến Cường** (MSSV: 24127337) - Thành viên

---

## MỤC LỤC NHANH

1. [Checklist Chuẩn Bị Trước Khi Vào Phòng Vấn Đáp](#muc-1)
2. [Chiến Lược Phân Vai &amp; Quy Tắc Vàng Khi Trả Lời Thầy](#muc-2)
3. [Bộ Câu Hỏi 1: Tổng Quan Đồ Án &amp; Thiết Kế 3D (Hộp &amp; Cửa)](#muc-3)
4. [Bộ Câu Hỏi 2: Sơ Đồ Kiến Trúc Hệ Thống &amp; Luồng Dữ Liệu (Hình 7)](#muc-4)
5. [Bộ Câu Hỏi 3: Giao Diện Wireframe (Thầy Chỉ Từng Màn Hình / Vùng)](#muc-5)
6. [Bộ Câu Hỏi 4: Cơ Sở Dữ Liệu (Database &amp; Cấu Trúc Bảng Feeds)](#muc-6)
7. [Bộ Câu Hỏi 5: Vấn Đáp Riêng Từng Người (Căn Bản &amp; Nâng Cao)](#muc-7)
   - [Dành cho NGUYỄN KHÁNH TOÀN (24127252)](#muc-7-1)
   - [Dành cho NGUYỄN TIẾN CƯỜNG (24127337)](#muc-7-2)
8. [Bộ Câu Hỏi 6: Tính Năng Độc Đáo &#34;Ăn Điểm Tuyệt Đối&#34; (Failsafe &amp; Chống Dò Mã)](#muc-8)
9. [Bảng Tra Cứu Nhanh Chân Nối (Pinout) Phần Cứng ESP32](#muc-9)

---

## <a id="muc-1"></a>I. CHECKLIST CHUẨN BỊ TRƯỚC KHI VÀO PHÒNG VẤN ĐÁP

Trước khi thầy gọi nhóm vào hoặc ngồi xuống bàn vấn đáp, **mở sẵn ngay 3 cửa sổ sau trên màn hình laptop**:

1. **File Word/PDF Báo cáo Proposal (Bản hoàn thiện mới nhất):** [NHOM1_24127252_24127337_PROPOSAL.pdf](<file:///d:/Downloads/2026-27/VAT%20LY%20CHO%20CNTT/THUCHANH/%C4%90%E1%BB%92%20%C3%81N%20V%E1%BA%ACT%20L%C3%9D/N%E1%BB%98P/NHOM1_24127252_24127337_PROPOSAL.pdf>)
   - Cuộn sẵn tới **Mục lục** (Trang 2), **Mục 2.1 Thiết kế 3D** (Trang 6), **Mục 2.2 Wireframe** (Trang 10-11) và **Mục 2.3 Sơ đồ kiến trúc Hình 7** (Trang 13).
2. **Phần mềm Autodesk Fusion 360:**
   - Mở sẵn project 3D gồm mô hình **Hộp cảm biến** và **Cánh cửa thông minh**. Để sẵn ở chế độ góc nhìn phối cảnh 3D (Isometric View) để khi thầy hỏi là xoay chuột 360° cho thầy xem các góc cạnh.
3. **Cửa sổ Trình duyệt / Thư mục Ảnh Wireframe:**
   - Mở sẵn Hình 5 (Trang Dashboard chính) và Hình 6 (Trang Charts & Logs).

---

## <a id="muc-2"></a>II. CHIẾN LƯỢC PHÂN VAI & QUY TẮC VÀNG KHI TRẢ LỜI THẦY

* **Tác phong:** Trả lời tự tin, dõng dạc, bắt đầu bằng *"Dạ thưa thầy..."*.
* **Quy tắc "Của ai người nấy nói":**
  - Câu hỏi chung về dự án / thiết kế tổng thể / mục tiêu / báo cáo $\rightarrow$ **Toàn** (Nhóm trưởng) chủ động mở đầu, sau đó Cường bổ sung.
  - Câu hỏi về **LCD 1602 (ID 1), Cảm biến nhiệt độ DS18B20 (ID 4), Còi Buzzer 5V (ID 5), Telegram Push Notification (ID 8)** $\rightarrow$ **Toàn** trả lời 100%.
  - Câu hỏi về **Cảm biến khí Gas MQ-2 (ID 2), Keypad 4x4 & Servo 9G (ID 3), ThingSpeak HTTP POST Cloud (ID 6), ThingSpeak REST API Chart (ID 7)** $\rightarrow$ **Cường** trả lời 100%.
* **Bổ trợ:** Nếu bạn mình bị khựng 3-5 giây, bạn còn lại nhẹ nhàng đỡ lời: *"Dạ em xin phép bổ sung thêm ý của bạn là..."*. Tuyệt đối không ngắt lời hay cãi nhau trước mặt thầy.

---

## <a id="muc-3"></a>III. BỘ CÂU HỎI 1: TỔNG QUAN ĐỒ ÁN & THIẾT KẾ 3D (HỘP & CỬA)

### ❓ Câu 1: "Đồ án của nhóm làm về cái gì? Mục đích và ý nghĩa thực tế là gì?"

* **Trả lời:***"Dạ thưa thầy, đồ án của nhóm em là **Hệ thống Giám sát An toàn Khu vực Tòa nhà Thông minh**, kết hợp giữa vi điều khiển nhúng ESP32 và nền tảng quản trị Web Dashboard thời gian thực (Node-RED).Hệ thống giải quyết 3 bài toán cấp thiết trong thực tế:
  1. **Chủ động phòng chống cháy nổ & ngộ độc khí gas:** Giám sát liên tục khí gas (MQ-2) và nhiệt độ (DS18B20). Khi có sự cố rò rỉ gas (> 400 ppm) hoặc hỏa hoạn (> 45 °C), hệ thống tự động hú còi tại chỗ, gửi cảnh báo khẩn cấp tức thời về điện thoại qua Telegram Bot API và **tự động mở chốt cửa Servo 90° để cư dân bên trong thoát hiểm an toàn**.
  2. **Kiểm soát an ninh ra vào:** Khóa cửa điện tử điều khiển bằng mật mã qua bàn phím Keypad 4x4 và động cơ Servo 9G. Hệ thống hỗ trợ mã **Master PIN** cứu hộ và cơ chế **tự khóa bàn phím tạm thời 30 giây khi nhập sai 3 lần liên tiếp** để chống dò mã.
  3. **Giám sát & điều khiển trực quan từ xa:** Cho phép người dùng theo dõi chỉ số môi trường thời gian thực, xem biểu đồ đường đa trục 60 phút gần nhất từ đám mây ThingSpeak, bật/tắt còi và gửi thông báo hiển thị lên màn hình LCD từ xa qua trình duyệt Web."*

---

### ❓ Câu 2: "Mô hình 3D của các em thiết kế như thế nào? Bố trí các khối ra sao?"

* **Trả lời:***(Mở file Fusion 360 hoặc cuộn tới Hình 1 – Hình 4 trong file Word/PDF)**"Dạ thưa thầy, sản phẩm được chia thành **2 khối vật lý rõ ràng** để mô phỏng chính xác căn hộ/văn phòng thực tế:
  1. **Khối Hộp điều khiển trung tâm và cảm biến môi trường (Lắp ở mặt sau tường, bên trong phòng):** Là hộp kín bảo vệ bo mạch ESP32, cảm biến khí Gas MQ-2, cảm biến nhiệt độ DS18B20 và còi báo Buzzer 5V. Hộp có 3 cổng luồn cáp có vành cổ góp bảo vệ dây:
     - **Cổng đỉnh trên (Ø9mm):** Luồn 4 dây I2C đi lên màn hình LCD 1602.
     - **Cổng thành bên trái / mặt lưng sát cửa (Ø10mm):** Luồn cáp bẹ 8 dây của Bàn phím Keypad và 3 dây của Động cơ Servo (tổng 11 dây nên làm rộng Ø10mm).
     - **Cổng dưới đáy (Ø9mm):** Luồn dây cấp nguồn 5V DC cho bo mạch.
       *Lưu ý: Hộp cảm biến này gắn ở mặt sau tường nên chỉ quan sát thấy ở **Hình 4 (Mặt sau của cửa)**, mặt trước không nhìn thấy để đảm bảo an ninh và thẩm mỹ.*
  2. **Khối Cửa thông minh (Mặt trước và Mặt sau):**
     - **Mặt trước cửa (Bên ngoài phòng - Hình 3):** Bố trí màn hình LCD 1602 ở đỉnh trên để khách/cư dân nhìn thấy thông điệp; bên trái tay nắm cửa đặt Bàn phím ma trận Keypad 4x4 để người dùng bấm mã PIN mở cửa (dây đi qua 2 lỗ xuyên tường Ø9mm chìm vào trong).
     - **Mặt sau cánh cửa (Bên trong phòng - Hình 4):** Bố trí động cơ RC Servo 9G gắn then chốt cài để gạt khóa/mở cửa tự động."*

---

### ❓ Câu 3: "Thầy chỉ vào Hộp cảm biến: Vì sao các lỗ khoét trên nắp hộp lại có kích thước và hình dáng khác nhau?"

* **Trả lời:***"Dạ thưa thầy, các lỗ khoét trên nắp hộp được thiết kế chính xác theo thông số cơ khí của từng linh kiện:
  - **Lỗ tròn to bên trái (Ø20mm):** Vừa khít với đầu lưới thép bảo vệ của cảm biến khí Gas MQ-2, giúp buồng nung tiếp xúc trực tiếp với không khí trong phòng mà không bị cản trở bởi vỏ hộp.
  - **Lỗ chữ nhật ở giữa (14 x 17 mm):** Dành riêng cho cảm biến nhiệt độ DS18B20 đưa đầu đo ra ngoài để nhận diện đúng nhiệt độ môi trường, đồng thời tránh nhận nhiệt lượng tỏa ra từ chip ESP32 bên trong hộp.
  - **Lỗ tròn bên phải (Ø12mm) kèm khe thoát âm:** Đặt đồng trục với màng phát âm thanh của còi báo Buzzer 5V, giúp âm thanh cảnh báo phát ra vang to, rõ ràng nhất.
  - **Quy cách các cổng luồn cáp:** Cổng trên và đáy là **Ø9mm**, riêng cổng thành bên trái (mặt lưng sát cửa) làm rộng hơn là **Ø10mm** vì phải gom đồng thời 11 sợi dây của cả Keypad và Servo."*

---

### ❓ Câu 4 (CÂU HỎI XOÁY VỀ THẨM MỸ): "Ủa sao trên bản vẽ lại có lỗ xuyên tường? Sao không làm âm tường cho thẩm mỹ như nhà thật?"

* **Trả lời cực kỳ thông minh (chuẩn kỹ thuật điện nhẹ Smart Home):***"Dạ thưa thầy, trong thực tế thi công Smart Home dân dụng, nhóm thiết kế theo chuẩn **lắp đặt âm tường bán phần (Semi-Flush Mount)** rất thẩm mỹ:
  - **Toàn bộ dây cáp tín hiệu:** Chạy hoàn toàn bên trong **ống gen âm tường (PVC Conduit)** nối từ đế âm mặt trước cửa sang hộp bên trong, mặt tường được ốp **mặt nạ âm tường (Wall Faceplate with Rubber Grommet)** che kín phẳng lì, không để lộ dây điện.
  - **Về nguồn điện:** Bố trí một ổ cắm điện âm tường 220V cạnh hộp để cắm củ sạc Adapter 5V (hoặc cắm Pin sạc dự phòng Power Bank) luồn cáp USB qua cổng đáy vào **Mạch nguồn Mtiny Power Support** cấp nguồn kín và ổn định bên trong hộp.
  - **Tại sao hộp cảm biến không chôn kín mít trong bê tông:** Vì nếu chôn kín trong bê tông thì:
    1. Cảm biến khí gas và nhiệt độ bị bít kín, không 'ngửi' được gas rò rỉ trong phòng.
    2. Còi Buzzer bị nghẹt âm thanh, không hú to được.
    3. Tường bê tông dày sẽ cản sóng RF làm suy hao Wi-Fi của ESP32.
       Do đó, phương án chuẩn nhất là **đế âm tường + mặt ốp nổi có khe thông khí**, vừa thẩm mỹ tuyệt đối vừa đúng nguyên lý đo đạc cảm biến."*

---

### ❓ Câu 5: "Ủa cái mạch màu đỏ nhỏ nhỏ ở góc đáy hộp này là gì? Đấu nối và có tác dụng gì?"

* **Trả lời xuất sắc (Ghi điểm tuyệt đối về thiết kế điện nguồn thực tế):***"Dạ thưa thầy, đây là **Mạch cấp nguồn Mtiny Power Support (Support USB Power Bank)** do MakerLab sản xuất, được nhóm cố định ở góc đáy bên trong Hộp điều khiển:
  1. **Vị trí & Cơ cấu dây luồn:** Mạch đặt ngay sát **Cổng đáy Ø9mm** để đón cáp nguồn USB-C từ ngoài cắm vào. Việc đặt ở đáy hộp giúp trọng tâm hộp ổn định, dây cáp nguồn to và nặng buông thõng tự nhiên theo trọng lực, không làm giật méo hay đứt mối hàn các cảm biến phía trên.
  2. **Cách thức đấu nối chia tải:**
     - **Ngõ vào (Input):** Nhận nguồn 5VDC qua cổng USB-C (hoặc cổng Domino 6~24VDC).
     - **Ngõ ra (Output):** Cung cấp dòng tải lớn (5VDC lên tới 1500mA và 3.3VDC 700mA). Chân 5V nối sang chân VIN của ESP32, đồng thời chia nhánh nuôi Servo 9G, Còi Buzzer 5V, Cảm biến MQ-2 và LCD 1602. Tất cả nối chung chân cực âm (GND) theo nguyên tắc Common Ground.
  3. **Ưu điểm vượt trội (Tính năng cứu hộ giữ tải Power Bank):** Khác với các mạch nguồn thông thường, mạch Mtiny Power có tích hợp sẵn cơ chế **Keep-alive load**. Khi hệ thống chạy bằng Pin sạc dự phòng (Power Bank), mạch ngăn không cho sạc dự phòng tự ngắt sau 30 giây (do dòng nghỉ của vi điều khiển quá nhỏ), đảm bảo hệ thống an ninh hoạt động bền bỉ, liên tục 24/7 ngay cả khi tòa nhà mất điện lưới ạ!"*

---

## <a id="muc-4"></a>IV. BỘ CÂU HỎI 2: SƠ ĐỒ KIẾN TRÚC HỆ THỐNG & LUỒNG DỮ LIỆU (HÌNH 7)

*(Mở sẵn Hình 7 tại Mục 2.3 trong file Word/PDF)*

```
[Khối Ngoại Vi Bên Trái]     ──► [ESP32 Trung Tâm] ◄──► [Node-RED Web Backend]
 (Keypad, Servo, DS18B20,                                      │  (kết nối MQTT Broker trung gian)
  Buzzer, MQ-2, LCD 1602)                                      ├──► [ThingSpeak Cloud DB]
                                                               └──► [Web Dashboard & Smartphone]
```

### ❓ Câu 1: "Hãy trình bày tổng quan kiến trúc và luồng dữ liệu của 8 chức năng trên Hình 7?"

* **Trả lời:***"Dạ thưa thầy, hệ thống vận hành theo kiến trúc IoT 3 lớp khép kín:
  1. **Lớp thiết bị ngoại vi (Hardware Layer):** Gồm 3 thiết bị Input (Keypad, MQ-2, DS18B20) và 3 thiết bị Output (Servo, Buzzer, LCD), kết nối trực tiếp với ESP32 qua các chuẩn giao tiếp vật lý (I2C, 1-Wire, PWM, ADC, GPIO).
  2. **Lớp xử lý & điều phối trung tâm (Processing & Backend Layer):**
     - ESP32 đóng vai trò bộ điều khiển biên (Edge Controller).
     - Web Backend được xây dựng trên nền tảng **Node-RED (Web Backend & Logic Engine)**.
     - Dữ liệu giữa ESP32 và Node-RED được trao đổi qua giao thức MQTT rất nhanh và tin cậy theo cơ chế Publish / Subscribe.
  3. **Lớp lưu trữ & đầu cuối (Cloud & Client Layer):**
     - **ThingSpeak IoT Cloud:** Lưu trữ dữ liệu lịch sử cảm biến theo chuỗi thời gian (HTTP POST).
     - **Web Dashboard:** Hiển thị thời gian thực và cho phép quản trị viên điều khiển qua WebSocket / HTTP.
     - **Smartphone:** Nhận thông báo khẩn cấp tức thời (Push Notification) qua **Telegram Bot API**."*

---

### ❓ Câu 2: "Hãy nêu chi tiết từng luồng dữ liệu từ (1) đến (8)?"

|  Số luồng  | Tên chức năng                              | Chi tiết luồng đi (Nói dễ hiểu, tự nhiên khi vấn đáp)                                                                                                                                                                                                 |  Người phụ trách  |
| :-----------: | :-------------------------------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | :--------------------: |
| **(1)** | **Hiển thị LCD 1602 (I2C)**           | Người dùng gõ dòng chữ trên Web $\rightarrow$ Node-RED gửi qua mạng (MQTT) xuống ESP32 $\rightarrow$ ESP32 truyền chữ qua 2 dây (GPIO21, GPIO22) để hiện lên màn hình LCD trước cửa.                                                          |  **Toàn** (CB)  |
| **(2)** | **Cảm biến khí Gas MQ-2**            | Cảm biến ngửi khí gas và tạo ra mức điện áp tương ứng $\rightarrow$ ESP32 đo mức điện áp này (chân GPIO34) rồi đổi ra chỉ số nồng độ ppm $\rightarrow$ gửi lên Web để cập nhật đồng hồ đo (Xanh <200, Vàng 200-400, Đỏ >400). | **Cường** (CB) |
| **(3)** | **Keypad 4x4 & Servo 9G**               | **2 cách mở cửa:**<br>1. Bấm 4 số trên bàn phím $\rightarrow$ ESP32 kiểm tra đúng mật khẩu $\rightarrow$ điều khiển động cơ Servo quay 90° mở chốt, sau 5 giây tự khóa lại (nhập sai 3 lần tự khóa bàn phím 30 giây).<br>2. **Mở khẩn cấp:** Khi Gas > 400 ppm hoặc Nhiệt > 45 °C, ESP32 tự mở chốt Servo 90° ngay để thoát hiểm. | **Cường** (NC) |
| **(4)** | **Nhiệt độ DS18B20**                 | Cảm biến đo nhiệt độ phòng rồi gửi số liệu qua 1 dây dữ liệu (GPIO4) về ESP32 $\rightarrow$ ESP32 gửi lên Web để hiện lên thẻ nhiệt độ (Bình thường $\le$ 45 °C, Báo động > 45 °C).                                                  |  **Toàn** (NC)  |
| **(5)** | **Còi báo Buzzer 5V**                 | **2 cách kêu:** Bật hoặc tắt từ xa bằng nút công tắc trên Web **HOẶC** tự động hú còi tại chỗ (qua chân GPIO25) ngay khi phát hiện khí gas vượt mức an toàn (> 400 ppm) hoặc nhiệt độ > 45 °C.                                                                     | **Toàn** (NC) |
| **(6)** | **Ghi dữ liệu ThingSpeak**            | Cứ mỗi 60 giây, Node-RED gom 2 chỉ số Gas và Nhiệt độ $\rightarrow$ gửi lên máy chủ đám mây ThingSpeak để lưu lại làm dữ liệu lịch sử theo thời gian.                                                                                          | **Cường** (NC) |
| **(7)** | **Truy xuất ThingSpeak Line Chart**    | Trang Web (qua Node-RED) lấy về 60 mốc dữ liệu gần nhất (tương ứng 60 phút) từ ThingSpeak $\rightarrow$ vẽ thành biểu đồ đường để người dùng theo dõi sự thay đổi của Gas và Nhiệt độ.                                                   | **Cường** (NC) |
| **(8)** | **Cảnh báo khẩn cấp điện thoại** | Khi khí gas vượt ngưỡng nguy hiểm (> 400 ppm), hệ thống tự động nhắn tin khẩn cấp qua **Telegram** để báo động rung chuông ngay trên màn hình điện thoại của chủ nhà.                                                                   |  **Toàn** (NC)  |

---

### ❓ Câu 3 (CÂU HỎI BẪY): "Tại sao còi đã tự động hú khi gas vượt ngưỡng rồi, mà trên Web còn làm nút bật/tắt còi làm gì nữa?"

* **Trả lời xuất sắc:***"Dạ thưa thầy, nút bấm trên Web là **tính năng can thiệp thủ công (Manual Override)** cực kỳ quan trọng trong thực tế an ninh vì 4 lý do:
  1. **Tắt chuông khẩn cấp (Mute Alarm):** Khi còi đang tự động hú inh ỏi và người quản lý đã có mặt xử lý khóa van gas, còi hú to sẽ gây hoảng loạn. Người quản lý chỉ cần bấm TẮT trên Web để ngắt còi ngay mà không cần chạy lại tháo dây điện bo mạch.
  2. **Nút báo động khẩn cấp (Panic Button):** Khi có sự cố khác như trộm đột nhập hay chập điện ở góc phòng (khói chưa tới cảm biến), người quản trị bấm nút trên Web để hú còi báo động ngay cho toàn bộ cư dân.
  3. **Kiểm tra định kỳ (Maintenance Test):** Kỹ thuật viên bấm nút 1-2 giây trên Web để kiểm tra còi còn sống hay đứt dây, không cần xịt gas thật vào cảm biến.
  4. **Đáp ứng kỹ thuật IoT:** Tạo luồng điều khiển 2 chiều (Full Duplex) từ Web xuống phần cứng, đáp ứng trọn vẹn barem môn học."*

---

## <a id="muc-5"></a>V. BỘ CÂU HỎI 3: GIAO DIỆN WIREFRAME (THẦY CHỈ TỪNG MÀN HÌNH / VÙNG)

*(Mở sẵn Hình 5 Trang 10 và Hình 6 Trang 11 trong file Word/PDF)*

```
[TRANG 1: DASHBOARD CHÍNH - HÌNH 5]
┌────────────────────────────────────────────────────────┐
│  Vùng B: Gauge Khí Gas (ppm)    Vùng C: Card Nhiệt Độ  │
│  Vùng A: Text Input gửi tin nhắn lên màn hình LCD 1602 │
│  Vùng D: Nút gạt công tắc Bật/Tắt Còi Buzzer 5V        │
└────────────────────────────────────────────────────────┘

[TRANG 2: CHARTS & LOGS - HÌNH 6]
┌────────────────────────────────────────────────────────┐
│  Vùng E: Line Chart biểu đồ đa trục (ThingSpeak Cloud) │
│  Vùng F: Bảng Nhật ký sự cố & Cảnh báo Telegram Bot    │
└────────────────────────────────────────────────────────┘
```

### ❓ Thầy chỉ ngón tay vào từng vùng và hỏi: "Vùng này là gì? Thuộc ID chức năng nào? Dùng node gì trên Node-RED?"

* **Vùng A (Ô nhập tin nhắn LCD):**

  - *Chức năng:* Cho phép người quản trị gõ dòng chữ tùy ý (ví dụ: `Dang ngu, xin dung go cua!`) và bấm nút gửi ra màn hình LCD trước cửa.
  - *Tương ứng:* **ID 1** (Nguyễn Khánh Toàn).
  - *Node kỹ thuật:* Dùng node `ui_text_input` (hoặc `ui_form`) nối sang node `mqtt out` (topic `esp32/lcd`).
* **Vùng B (Đồng hồ đo Khí Gas):**

  - *Chức năng:* Hiển thị nồng độ khí gas thời gian thực (ppm). Có dải màu trực quan 3 mức: **Xanh** (< 200 ppm: An toàn), **Vàng** (200 – 400 ppm: Cảnh báo), **Đỏ** (> 400 ppm: Nguy hiểm). Giá trị số được đặt trong khung riêng bên trái kim để tránh đè nét kim.
  - *Tương ứng:* **ID 2** (Nguyễn Tiến Cường).
  - *Node kỹ thuật:* Dùng node `mqtt in` (topic `esp32/gas`) nối sang node `ui_gauge`.
* **Vùng C (Thẻ đo Nhiệt độ phòng):**

  - *Chức năng:* Hiển thị chỉ số nhiệt độ (°C) tức thời đo từ DS18B20 với font số to rõ ràng. Kèm dòng trạng thái: `Bình thường (≤ 45 °C)` hoặc `Cảnh báo nhiệt (> 45 °C)`.
  - *Tương ứng:* **ID 4** (Nguyễn Khánh Toàn).
  - *Node kỹ thuật:* Dùng node `mqtt in` (topic `esp32/temp`) nối sang node `ui_text` (Card widget).
* **Vùng D (Nút công tắc Bật/Tắt Còi):**

  - *Chức năng:* Nút gạt Switch Toggle kèm 2 nút nhấn cưỡng bức: `BẬT CÒI HÚ KHẨN CẤP (ON)` màu đỏ và `TẮT CÒI BÁO ĐỘNG TỪ XA (OFF)`.
  - *Tương ứng:* **ID 5** (Nguyễn Khánh Toàn).
  - *Node kỹ thuật:* Dùng node `ui_switch` nối sang node `mqtt out` (topic `esp32/buzzer`).
* **Vùng E (Biểu đồ đường Line Chart đa trục):**

  - *Chức năng:* Biểu đồ đường đa trục hiển thị dữ liệu lịch sử trong **60 phút gần nhất** (từ 19:45 đến 20:45, ứng với `results=60`), trực quan hóa đồng thời:
    + **Đường liền màu đỏ:** Nồng độ Khí Gas MQ-2 (ppm - Field 1).
    + **Đường nét đứt màu xanh:** Nhiệt độ DS18B20 (°C - Field 2).
  - *Tương ứng:* **ID 6 & ID 7** (Nguyễn Tiến Cường ghi lên Cloud và kéo về vẽ Web).
  - *Node kỹ thuật:* Dùng node `http request` (GET `feeds.json?results=60`) qua hàm xử lý `function` format mảng rồi đưa vào node `ui_chart`.
* **Vùng F (Bảng Nhật ký Cảnh báo An toàn):**

  - *Chức năng:* Bảng hiển thị danh sách các mốc thời gian xảy ra sự cố rò rỉ gas và trạng thái gửi tin nhắn Push Notification về ứng dụng Telegram thành công.
  - *Tương ứng:* **ID 8** (Nguyễn Khánh Toàn).
  - *Node kỹ thuật:* Dùng node `ui_table` lưu mảng sự kiện trong biến toàn cục `flow.get('alert_logs')`.

---

## <a id="muc-6"></a>VI. BỘ CÂU HỎI 4: CƠ SỞ DỮ LIỆU (DATABASE & CẤU TRÚC BẢNG FEEDS)

*(Đây là câu hỏi cốt lõi mà đề tài nào thầy cũng hỏi kỹ!)*

### ❓ Câu 1: "Database của các em là gì? Lưu ở đâu? Cấu trúc dữ liệu có những bảng/cột nào?"

* **Trả lời:**
  *"Dạ thưa thầy, hệ thống sử dụng **Cơ sở dữ liệu chuỗi thời gian đám mây (Cloud Time-Series Database)** của nền tảng **ThingSpeak IoT Cloud** (do hãng MathWorks phát triển).
  Dữ liệu được lưu trữ trong một **Channel**, cấu trúc bảng dữ liệu (`feeds`) gồm các trường thông tin cố định chuẩn quốc tế:

| Tên trường (Field) |       Kiểu dữ liệu       | Ý nghĩa                                                        | Ví dụ dữ liệu thực tế |
| :-------------------- | :-------------------------: | :--------------------------------------------------------------- | :-------------------------- |
| `entry_id`          | **INT** (Primary Key) | Khóa chính tự động tăng định danh từng bản ghi         | `101`, `102`, `103`   |
| `created_at`        |     **TIMESTAMP**     | Mốc thời gian ghi nhận dữ liệu theo chuẩn ISO 8601         | `2026-11-12T19:45:00Z`    |
| `field1`            |       **FLOAT**       | Giá trị đo nồng độ khí gas từ cảm biến MQ-2 (ppm)      | `185.4`, `450.0`        |
| `field2`            |       **FLOAT**       | Giá trị nhiệt độ môi trường từ cảm biến DS18B20 (°C) | `29.5`, `31.5`          |

---

### ❓ Câu 2: "Cơ chế Ghi (Write) và Đọc (Read) vào Database diễn ra như thế nào?"

* **Trả lời:**
  - **Ghi dữ liệu (Write - ID 6 do Cường phụ trách):**Định kỳ mỗi 60 giây, Node-RED dùng node `http request` gửi phương thức **HTTP POST** lên endpoint:`https://api.thingspeak.com/update?api_key=WRITE_KEY&field1=185.4&field2=29.5`Máy chủ ThingSpeak kiểm tra `api_key` hợp lệ, lưu vào cơ sở dữ liệu và trả về mã HTTP `200 OK` cùng số `entry_id` mới.
  - **Đọc dữ liệu (Read - ID 7 do Cường phụ trách):**
    Khi người dùng mở trang Lịch sử trên Web, Node-RED gửi **HTTP GET** lên endpoint:
    `https://api.thingspeak.com/channels/CHANNEL_ID/feeds.json?api_key=READ_KEY&results=60`
    Lấy đúng 60 bản ghi gần nhất (tương ứng 60 phút với chu kỳ ghi 60s). Máy chủ trả về chuỗi JSON chứa metadata của kênh và danh sách các bản ghi. Đoạn mã JavaScript trong node Function sẽ bóc tách mảng `feeds` để nạp dữ liệu vẽ biểu đồ đa trục `ui_chart`."*

---

### ❓ Câu 3: "Nếu thầy muốn lưu thêm tài khoản đăng nhập Admin/User thì lưu ở đâu?"

* **Trả lời mở rộng (ăn điểm 10):**
  *"Dạ thưa thầy, đối với bảng tài khoản người dùng, nhóm có thể lưu cục bộ trên file cấu hình JSON bảo mật của Node-RED hoặc kết nối Database đám mây **Supabase (PostgreSQL)** với bảng `users`:
  `users (id UUID PK, username VARCHAR, password_hash VARCHAR, role VARCHAR, created_at TIMESTAMP)`
  Mật khẩu được mã hóa băm bcrypt trước khi lưu để đảm bảo tuyệt đối an toàn thông tin."*

---

## <a id="muc-7"></a>VII. BỘ CÂU HỎI 5: VẤN ĐÁP RIÊNG TỪNG NGƯỜI (CĂN BẢN & NÂNG CAO)

---

### <a id="muc-7-1"></a>1. DÀNH CHO NGUYỄN KHÁNH TOÀN (24127252)

#### ❓ Thầy hỏi Toàn: "Yêu cầu căn bản của em là gì? Em dự định làm nó như thế nào?"

* **Trả lời:***"Dạ thưa thầy, yêu cầu căn bản của em là **ID 1: Điều khiển thiết bị Output Màn hình LCD 1602 qua giao tiếp I2C từ Web Dashboard**.
  - **Luồng xử lý:** `Web Frontend -> Web Backend (Node-RED) -> MQTT Broker -> ESP32 -> Màn hình LCD 1602`.
  - **Cách em triển khai:**
    1. **Trên Web (Node-RED):** Em tạo một ô nhập văn bản `ui_text_input`. Khi nhấn nút 'Gửi tin nhắn', chuỗi được đóng gói vào payload và đưa sang node `mqtt out` publish lên topic `esp32/lcd`.
    2. **Phía ESP32:** ESP32 kết nối Wi-Fi và subscribe topic `esp32/lcd` bằng thư viện `PubSubClient`.
    3. **Xuất ra phần cứng:** Trong hàm callback nhận tin nhắn, em tách chuỗi ký tự nhận được, dùng thư viện `LiquidCrystal_I2C` gọi lệnh `lcd.clear()`, `lcd.setCursor(0, 0)` in dòng 1 và `lcd.setCursor(0, 1)` in dòng 2. Màn hình giao tiếp với ESP32 chỉ tốn 2 chân I2C (SDA=GPIO21, SCL=GPIO22) qua module chuyển đổi PCF8574."*

#### ❓ Thầy hỏi Toàn: "Các yêu cầu nâng cao của em là gì? Trình bày cách làm từng cái?"

* **Trả lời:***"Dạ thưa thầy, em phụ trách **3 yêu cầu nâng cao** đạt trọn vẹn 4.0 điểm nâng cao:
  1. **ID 4 (1.5 điểm) - Cảm biến nhiệt độ DS18B20 (Input -> Web):**
     - Sử dụng chuẩn truyền thông số 1-Wire, chỉ cần 1 chân dữ liệu (GPIO4) nối với điện trở kéo 4.7kΩ lên nguồn 3.3V.
     - ESP32 dùng 2 thư viện `OneWire.h` và `DallasTemperature.h` để đọc giá trị nhiệt độ chính xác theo độ C.
     - ESP32 đóng gói JSON `{"temp": 29.5}` rồi publish lên topic `esp32/temp`. Node-RED nhận gói tin và đưa thẳng vào widget Card nhiệt độ trên Dashboard (trạng thái Bình thường khi $\le$ 45 °C, Cảnh báo khi > 45 °C).
  2. **ID 7 (1.5 điểm) - ThingSpeak REST API hiển thị biểu đồ Line Chart đa trục:**
     - Em cấu hình node `http request` trên Node-RED định kỳ hoặc khi bấm nút 'Tải lại' sẽ gửi HTTP GET `feeds.json?results=60` đến ThingSpeak Read API lấy 60 điểm dữ liệu (tương ứng 60 phút gần nhất).
     - Viết một node `function` JavaScript bóc tách mảng `feeds`, trực quan hóa đồng bộ cả nồng độ khí Gas (Field 1) và Nhiệt độ (Field 2) lên biểu đồ đường `ui_chart` đa trục.
  3. **ID 8 (1.0 điểm) - Thông báo khẩn cấp Push Notification qua Telegram Bot API:**
     - Em tạo một Telegram Bot bằng BotFather và lấy API Token cùng Chat ID của người quản trị.
     - Khi Node-RED phát hiện chỉ số nồng độ khí gas vượt 400 ppm, node function kích hoạt gửi HTTP POST đến endpoint `https://api.telegram.org/bot<TOKEN>/sendMessage` với nội dung tin nhắn cảnh báo rò rỉ khí gas kèm mốc thời gian chính xác. Ứng dụng Telegram trên smartphone sẽ lập tức đổ chuông rung màn hình cảnh báo."*

---

### <a id="muc-7-2"></a>2. DÀNH CHO NGUYỄN TIẾN CƯỜNG (24127337)

#### ❓ Thầy hỏi Cường: "Yêu cầu căn bản của em là gì? Em dự định làm nó như thế nào?"

* **Trả lời:***"Dạ thưa thầy, yêu cầu căn bản của em là **ID 2: Thu thập dữ liệu Cảm biến khí Gas MQ-2 (Input) hiển thị lên Web Dashboard**.
  - **Luồng xử lý:** `Cảm biến MQ-2 -> ESP32 -> MQTT Broker -> Web Backend -> Web Frontend`.
  - **Cách em triển khai:**
    1. **Phần cứng:** Cảm biến MQ-2 có chân Analog AO nối vào chân **ADC GPIO34 (hoặc GPIO35)** của ESP32.
    2. **Xử lý trên ESP32:** Cảm biến nung nóng dây đốt, khi gặp khí gas/khói thì độ dẫn điện tăng lên làm điện áp chân AO tăng. ESP32 dùng hàm `analogRead()` (độ phân giải 12-bit, thang 0-4095) để đọc điện áp, sau đó dùng công thức hàm mũ hiệu chuẩn chuyển đổi sang nồng độ ước lượng ppm.
    3. **Truyền tin:** ESP32 định kỳ mỗi 1 giây publish chuỗi JSON `{"gas": 185}` lên topic `esp32/gas`.
    4. **Hiển thị:** Node-RED nhận gói tin qua node `mqtt in` và đưa vào node `ui_gauge` với 3 dải màu Xanh (<200 ppm), Vàng (200-400 ppm) và Đỏ (>400 ppm)."*

#### ❓ Thầy hỏi Cường: "Các yêu cầu nâng cao của em là gì? Trình bày cách làm từng cái?"

* **Trả lời:***"Dạ thưa thầy, em phụ trách **3 yêu cầu nâng cao** đạt tổng 4.5 điểm (lấy trần 4.0 điểm tối đa):
  1. **ID 3 (1.5 điểm) - Bàn phím Keypad 4x4 (Input) & Động cơ RC Servo 9G (Output):**
     - **Keypad 4x4:** Nối 8 chân với các chân GPIO của ESP32. Sử dụng thư viện `Keypad.h` quét ma trận hàng/cột. Khi người dùng nhập đúng mã PIN (ví dụ: `1234`), ESP32 phát xung PWM điều khiển Servo quay 90° mở chốt cửa, giữ 5 giây rồi tự đóng lại. Nếu nhập sai 3 lần liên tiếp, hệ thống khóa bàn phím trong 30 giây.
     - **Cơ chế thoát hiểm khẩn cấp:** Ngay tại ESP32, nếu nhận thấy `gas > 400 ppm` hoặc `temp > 45 °C`, ESP32 tự động quay Servo 90° mở then cửa ngay lập tức để người bên trong thoát nạn.
  2. **ID 5 (1.5 điểm) - Còi báo Buzzer 5V (Output):**
     - Còi Buzzer 5V nối với chân Digital GPIO12.
     - Trên Node-RED có công tắc `ui_switch` publish lệnh `"ON"` hoặc `"OFF"` lên topic `esp32/buzzer`. ESP32 lắng nghe topic này để kích chân GPIO mức HIGH (kêu) hoặc LOW (tắt).
     - Đồng thời, ngay trong code nhúng của ESP32, nếu `gas_ppm > 400` thì còi sẽ tự động hú liên tục tại chỗ.
  3. **ID 6 (1.5 điểm) - Lưu trữ dữ liệu lên Cloud ThingSpeak theo thời gian:**
     - Trên Node-RED, em dùng node `inject` định kỳ kích hoạt mỗi 60 giây một lần.
     - Node-RED lấy giá trị biến lưu tạm của Gas và Nhiệt độ, dùng node `http request` gọi API ghi (Write API) gửi gói tin HTTP POST lên máy chủ `api.thingspeak.com` để lưu trữ dữ liệu chuỗi thời gian vào Field 1 (Gas) và Field 2 (Nhiệt độ)."*

---

## <a id="muc-8"></a>VIII. BỘ CÂU HỎI 6: TÍNH NĂNG ĐỘC ĐÁO "ĂN ĐIỂM TUYỆT ĐỐI"

*(Nếu thầy hỏi: "Nhóm có điểm gì sáng tạo hay khác biệt so với các đề tài khác không?")*

### 💡 3 Tính năng nâng cấp thông minh vượt trội của nhóm:

1. **Cơ chế Kịch bản Thoát hiểm Khẩn cấp (Emergency Fire Escape Failsafe):**

   * *Vấn đề thực tế:* Khi cháy hoặc rò rỉ gas ngạt thở, nếu cửa vẫn khóa chốt Servo thì người bên trong sẽ bị mắc kẹt, rất nguy hiểm đến tính mạng!
   * *Giải pháp của nhóm:* Ngay trong hàm `loop()` của ESP32, khi phát hiện `gas > 400 ppm` hoặc `temp > 45 °C`, hệ thống lập tức kích hoạt chuỗi hành động đồng thời:
     $\rightarrow$ Còi Buzzer hú vang dội.
     $\rightarrow$ **Servo tự động quay góc 90° để MỞ KHÓA THEN CỬA NGAY LẬP TỨC**, tạo lối thoát hiểm thông suốt cho cư dân và giữ mở cho đến khi chỉ số hạ an toàn.
     $\rightarrow$ Màn hình LCD in to dòng chữ: `"CANH BAO CHAY! - CUA DA MO"`.
2. **Chống dò mật mã bàn phím (Brute-Force Lockout):**

   * *Vấn đề thực tế:* Tránh kẻ gian đứng bấm mò mã PIN trên Keypad 4x4.
   * *Giải pháp của nhóm:* Nếu nhập sai mã PIN 3 lần liên tiếp:
     $\rightarrow$ Bàn phím tự động bị **vô hiệu hóa (khóa) trong vòng 30 giây** (sử dụng biến thời gian `millis()`, không dùng `delay` để tránh treo hệ thống).
     $\rightarrow$ Còi phát 3 tiếng bíp ngắn cảnh báo xua đuổi.
     $\rightarrow$ Bắn ngay một thông báo an ninh lên điện thoại: *"Phát hiện hành vi nhập sai mật mã 3 lần trước cửa!"*.
3. **Mã cứu hộ khẩn cấp Master PIN:**

   * Cung cấp một mã Master bí mật cố định (ví dụ `9999`) dùng cho ban quản lý tòa nhà hoặc đội cứu hỏa mở cửa trong trường hợp người dùng quên mật mã cá nhân.
4. **Nguồn cấp dự phòng không gián đoạn với Mạch Mtiny Power Support (UPS/Keep-Alive Power):**

   * *Vấn đề thực tế:* Khi cháy nhà hoặc sự cố chập điện, nguồn điện 220V của tòa nhà thường bị cúp cầu dao tự động (CB trip). Nếu cắm trực tiếp vi điều khiển vào Pin sạc dự phòng thông thường, sạc dự phòng sẽ tự động tắt sau 30 giây vì tưởng không có tải.
   * *Giải pháp của nhóm:* Sử dụng **Mạch Mtiny Power Support (Support USB Power Bank)** của MakerLab. Mạch này có tải nội giữ xung (Keep-alive load), giúp sạc dự phòng duy trì nguồn điện 5V/3.3V liên tục, đảm bảo toàn bộ hệ thống cảm biến, còi báo động, khóa cửa và Wi-Fi vẫn hoạt động bền bỉ, thông suốt ngay cả khi mất điện lưới tòa nhà!

---

## <a id="muc-9"></a>IX. BẢNG TRA CỨU NHANH CHÂN NỐI (PINOUT) PHẦN CỨNG ESP32

*(Học thuộc bảng này để khi thầy chỉ vào bo mạch hỏi chân nào nối đi đâu là trả lời trôi chảy ngay!)*

|     STT     | Thiết bị phần cứng                   |   Chuẩn giao tiếp   |    Chân trên linh kiện    |                                                                                               Chân GPIO kết nối trên ESP32                                                                                               | Ghi chú kỹ thuật                                                      |
| :---------: | :--------------------------------------- | :--------------------: | :---------------------------: | :--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------: | :----------------------------------------------------------------------- |
| **1** | **Cảm biến khí Gas MQ-2**       |      Analog (ADC)      |           Chân AO           |                                                                                                 **GPIO34 (ADC1_CH6)**                                                                                                 | Chân chỉ đọc Input, độ phân giải 12-bit (0 - 4095).              |
| **2** | **Cảm biến nhiệt độ DS18B20** |       1-Wire Bus       |        Chân Data (DQ)        |                                                                                                       **GPIO4**                                                                                                       | Bắt buộc có điện trở kéo **Pull-up 4.7kΩ** nối lên 3.3V. |
| **3** | **Màn hình LCD 1602**            |     I2C (PCF8574)     |           SDA, SCL           |                                                                                               **SDA: GPIO21SCL: GPIO22**                                                                                               | Chân I2C phần cứng mặc định của ESP32.                            |
| **4** | **Động cơ RC Servo 9G**         |  Tín hiệu xung PWM  |     Chân Dây Cam (PWM)     |                                                                                                       **GPIO13**                                                                                                       | Tần số 50Hz, góc quay 0° - 90°.                                     |
| **5** | **Còi báo Buzzer 5V**            |     Digital Output     |         Chân I/O (+)         |                                                                                                       **GPIO12**                                                                                                       | Xuất mức logic HIGH (kêu), LOW (ngắt).                               |
| **6** | **Bàn phím ma trận Keypad**     |      8 chân GPIO      | 4 Hàng (R1-R4)4 Cột (C1-C4) |                                                                                   **Hàng: GPIO19, 18, 5, 17Cột: GPIO16, 0, 2, 15**                                                                                   | Quét ma trận bằng thư viện `Keypad.h`.                            |
| **7** | **Mạch cấp nguồn hệ thống**   | DC 5V (USB-C / Domino) |      VCC (5V, 3.3V), GND      | **Mạch Mtiny Power Support** (cấp nguồn qua cổng USB-C 5VDC hỗ trợ sạc dự phòng hoặc Domino 6~24VDC, ra 5VDC tối đa 1500mA và 3.3VDC 700mA). Nối 5V và GND sang chân VIN/GND của ESP32 và các tải. | Cố định ở góc đáy hộp, nhận cáp USB từ Cổng đáy (Ø9mm).   |

### 💡 Giải Nghĩa Nhanh 5 Chuẩn Giao Tiếp Vật Lý (Dễ Hiểu Khi Thầy Hỏi Bản Chất)

| Chuẩn giao tiếp                            | Thiết bị dùng               | Bản chất vật lý & Ẩn dụ dễ nhớ                                                                                                                                                                                    |
| :------------------------------------------- | :----------------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| **GPIO** *(Digital I/O)*             | Còi Buzzer 5V, Keypad 4x4     | **Bật / Tắt như công tắc đèn:** Chỉ có 2 mức điện áp ($3.3\text{V}$ = `HIGH` / `1`, $0\text{V}$ = `LOW` / `0`).                                                                            |
| **ADC** *(Analog-to-Digital)*        | Cảm biến khí Gas MQ-2       | **Thước đo mực nước:** Đo mức điện áp biến thiên liên tục ($0\text{V} - 3.3\text{V}$) rồi lượng tử hóa thành số nguyên `0 - 4095` (12-bit).                                              |
| **PWM** *(Pulse Width Modulation)*   | Động cơ RC Servo 9G         | **Băm xung giữ nhịp 50Hz:** Bật/tắt điện cực nhanh (chu kỳ $20\text{ms}$). Độ rộng xung dương ($1.0\text{ms} \rightarrow 1.5\text{ms}$) quyết định góc quay $0^\circ \rightarrow 90^\circ$. |
| **1-Wire** *(One-Wire Bus)*          | Cảm biến nhiệt độ DS18B20 | **Bộ đàm 1 làn:** Truyền nhận dữ liệu số 2 chiều trên đúng 1 sợi dây `DQ` duy nhất (cần điện trở kéo `4.7kΩ` lên `3.3V`).                                                              |
| **I2C** *(Inter-Integrated Circuit)* | Màn hình LCD 1602 (PCF8574)  | **Đọc chính tả có nhịp trống:** Dùng 2 dây gồm `SCL` (phát xung nhịp đồng bộ) và `SDA` (truyền dữ liệu chữ).                                                                                |

---

## 🎯 LỜI KHUYÊN CUỐI CÙNG DÀNH CHO 2 BẠN

1. **Không nói *"Em không biết"***: Nếu gặp câu hỏi lạ, hãy bình tĩnh nói: *"Dạ theo kiến thức tìm hiểu của nhóm em thì vấn đề này có thể giải quyết theo hướng là..."*. Thầy cô luôn đánh giá rất cao tinh thần giải quyết vấn đề.
2. **Luôn bám sát File Báo cáo**: Mọi câu trả lời của nhóm đều đã được đồng bộ chuẩn chỉ trong file PDF [NHOM1_24127252_24127337_PROPOSAL.pdf](<file:///d:/Downloads/2026-27/VAT%20LY%20CHO%20CNTT/THUCHANH/%C4%90%E1%BB%92%20%C3%81N%20V%E1%BA%ACT%20L%C3%9D/N%E1%BB%98P/NHOM1_24127252_24127337_PROPOSAL.pdf>). Chỉ cần mở đúng mục và tự tin trình bày theo cẩm nang này là **chắc chắn đạt điểm 10 tuyệt đối!**
