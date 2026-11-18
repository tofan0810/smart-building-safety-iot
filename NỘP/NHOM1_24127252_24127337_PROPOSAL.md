# TRƯỜNG ĐẠI HỌC KHOA HỌC TỰ NHIÊN - ĐẠI HỌC QUỐC GIA TP.HCM
## KHOA CÔNG NGHỆ THÔNG TIN

---

# BÁO CÁO THUYẾT MINH DỰ ÁN
## ĐỀ TÀI: HỆ THỐNG QUẢN LÝ AN TOÀN KHU VỰC TÒA NHÀ
### (SMART BUILDING SAFETY SYSTEM)

- **Môn học:** Vật lý cho Công nghệ thông tin
- **Mã môn học:** PHY00007
- **Giảng viên hướng dẫn:** ThS. Cao Xuân Nam – ThS. Đặng Hoài Thương
- **Mã số nhóm:** `NHÓM 01` *(hoặc điền STT nhóm chính thức trên link đăng ký)*
- **Danh sách thành viên thực hiện:**
  1. **Nguyễn Khánh Toàn** – MSSV: `24127252` *(Nhóm trưởng)*
  2. **Nguyễn Tiến Cường** – MSSV: `24127337` *(Thành viên)*

---

## MỤC LỤC
1. [Giới thiệu](#1-giới-thiệu)
   - 1.1. [Tổng quan sản phẩm & Ý nghĩa ứng dụng thực tế](#11-tổng-quan-sản-phẩm--ý-nghĩa-ứng-dụng-thực-tế)
   - 1.2. [Danh sách các chức năng có trong sản phẩm](#12-danh-sách-các-chức-năng-có-trong-sản-phẩm)
2. [Thiết kế](#2-thiết-kế)
   - 2.1. [Hình ảnh thiết kế hình dáng 3D của sản phẩm](#21-hình-ảnh-thiết-kế-hình-dáng-3d-của-sản-phẩm)
   - 2.2. [Hình ảnh Wireframe cho Website quản lý sản phẩm](#22-hình-ảnh-wireframe-cho-website-quản-lý-sản-phẩm)
   - 2.3. [Sơ đồ truyền và nhận dữ liệu giữa các thành phần trong hệ thống](#23-sơ-đồ-truyền-và-nhận-dữ-liệu-giữa-các-thành-phần-trong-hệ-thống)
3. [Triển khai](#3-triển-khai)
   - 3.1. [Danh sách linh kiện điện tử sử dụng trong sản phẩm](#31-danh-sách-linh-kiện-điện-tử-sử-dụng-trong-sản-phẩm)
   - 3.2. [Kế hoạch thực hiện](#32-kế-hoạch-thực-hiện)
4. [Tổng kết](#4-tổng-kết)
5. [Tài liệu tham khảo](#5-tài-liệu-tham-khảo)

---

## 1. Giới thiệu

### 1.1. Tổng quan sản phẩm & Ý nghĩa ứng dụng thực tế

#### a) Tổng quan sản phẩm
Trong xu thế phát triển của các công trình thông minh và kỷ nguyên Internet of Things (IoT), việc đảm bảo an toàn tính mạng, sức khỏe và tài sản cho cư dân trong các tòa nhà, căn hộ là mục tiêu tối quan trọng. **Hệ thống Quản lý An toàn Khu vực Tòa nhà** là giải pháp giám sát tự động khép kín, kết hợp chặt chẽ giữa phần cứng nhúng (Embedded Hardware) và phần mềm điều khiển trên nền Web thời gian thực.

Hệ thống ứng dụng vi điều khiển trung tâm **ESP32-CAM**, tích hợp mạng lưới cảm biến phát hiện hiểm họa môi trường (khí gas MQ-2, nhiệt độ DS18B20), module camera giám sát an ninh, cơ cấu khóa cửa tự động qua mật mã (bàn phím ma trận Keypad 4x4 và động cơ Servo 9G), còi báo động tại chỗ Buzzer, cùng màn hình LCD 1602 giao tiếp I2C. Toàn bộ thiết bị được kết nối Internet qua giao thức MQTT để đồng bộ dữ liệu hai chiều với Web Server (Node-RED Backend), lưu trữ đám mây (ThingSpeak Cloud), hỗ trợ xác thực người dùng (Supabase Database), phát cảnh báo tức thời đa kênh (Push Notification & Email) và ứng dụng trí tuệ nhân tạo (Chatbot AI Gemini, nhận diện khuôn mặt người bằng AI).

#### b) Ý nghĩa ứng dụng và tính cấp thiết trong thực tế
- **Phòng chống hiểm họa rò rỉ khí gas và cháy nổ:** Khí gas (LPG, Methane) rò rỉ là nguyên nhân hàng đầu dẫn đến các thảm họa cháy nổ thương tâm tại khu dân cư và tòa nhà. Với việc giám sát liên tục bằng cảm biến MQ-2 và cảm biến nhiệt độ DS18B20, hệ thống phát hiện sự cố ngay từ nồng độ thấp ban đầu, lập tức kích hoạt còi hú tại chỗ để người trong khu vực sơ tán, đồng thời gửi tin nhắn đẩy khẩn cấp lên điện thoại và email cho người quản lý xử lý kịp thời.
- **Tăng cường kiểm soát an ninh ra vào tự động:** Thay thế việc dùng chìa khóa cơ truyền thống vốn dễ sao chép hoặc đánh rơi, hệ thống cho phép người dùng mở khóa cửa an toàn bằng mã PIN qua bàn phím ma trận Keypad 4x4. Bên cạnh đó, camera AI tự động nhận diện sự xuất hiện của con người trước cửa và lưu vết mốc thời gian để hỗ trợ công tác truy vết an ninh.
- **Giám sát từ xa và tương tác thông minh qua Web:** Người dùng có thể theo dõi tình trạng an toàn của ngôi nhà ở bất kỳ đâu thông qua trình duyệt web; điều khiển bật/tắt còi cảnh báo, gửi thông điệp hiển thị lên màn hình LCD đón khách, xem biểu đồ diễn biến môi trường và trò chuyện với Chatbot AI để nắm bắt tình hình hệ thống nhanh chóng bằng ngôn ngữ tự nhiên.

---

### 1.2. Danh sách các chức năng có trong sản phẩm

#### A. Danh sách chức năng căn bản (Mỗi thành viên phụ trách 1 luồng riêng biệt theo C.1 Quy định đồ án)

Theo quy định đồ án cuối kỳ, nhóm có 2 sinh viên nên nhóm đăng ký thực hiện **2 luồng xử lý căn bản độc lập**, đảm bảo mỗi sinh viên phụ trách đúng 1 luồng và thiết bị Input/Output đôi một khác nhau:

| ID | Thông tin chức năng căn bản *(Tên thiết bị sử dụng)* | Mô tả luồng xử lý thiết bị *(Theo C.1 Quy định)* | Thành viên phụ trách |
| :---: | :--- | :--- | :---: |
| **1** | **Màn hình LCD 1602** *(kèm module I2C)*<br>*(Thiết bị Output)* | **Luồng Web (FE) → Web (BE) → Board ESP32 → Thiết bị Output:**<br>1. Người dùng nhập chuỗi văn bản thông điệp cần thông báo (tối đa 32 ký tự) tại ô nhập liệu trên giao diện Web Dashboard (Front-end).<br>2. Web Back-end (Node-RED) nhận chuỗi ký tự, đóng gói thông điệp và publish qua MQTT Broker theo topic `esp32/lcd`.<br>3. Board ESP32-CAM (đăng ký subscribe topic `esp32/lcd`) nhận gói tin qua mạng Wi-Fi bằng giao thức MQTT.<br>4. Vi điều khiển giải mã chuỗi và xuất lệnh qua giao tiếp I2C hiển thị thông điệp trực tiếp lên 2 dòng của màn hình LCD 1602. | **Nguyễn Khánh Toàn** |
| **2** | **Cảm biến khí Gas MQ-2**<br>*(Thiết bị Input)* | **Luồng Thiết bị Input → Board ESP32 → Web (BE) → Web (FE):**<br>1. Cảm biến MQ-2 liên tục thu nhận nồng độ khí gas trong không khí tại khu vực giám sát (tín hiệu Analog A0).<br>2. Board ESP32-CAM đọc giá trị điện áp tương tự qua ADC, chuyển đổi thành nồng độ khí gas thực tế (đơn vị ppm).<br>3. ESP32 đóng gói dữ liệu định dạng JSON kèm timestamp, publish qua giao thức MQTT đến MQTT Broker theo topic `esp32/gas`.<br>4. Web Back-end (Node-RED) subscribe nhận dữ liệu từ topic, xử lý dữ liệu và đẩy theo thời gian thực (real-time) lên Web Front-end để hiển thị trực quan trên đồng hồ đo Gauge/Card cảnh báo. | **Nguyễn Tiến Cường** |

> **Quy định đối chiếu:** 2 thiết bị Output (Màn hình LCD 1602) và Input (Cảm biến Gas MQ-2) hoàn toàn khác nhau, đáp ứng đúng 100% mục C.1 Quy định đồ án cuối kỳ cho nhóm 2 sinh viên.

---

#### B. Danh sách chức năng nâng cao (Đăng ký theo bảng mục C.2 Quy định đồ án)

Các chức năng nâng cao được phân bổ công bằng, hợp lý cho cả 2 thành viên: Toàn đảm nhiệm mảng Giao diện Web, Cảm biến Nhiệt độ, Trực quan hóa Biểu đồ, Chatbot AI và Bảo mật Database; Cường đảm nhiệm mảng Chốt khóa Servo, Bàn phím Keypad, Còi báo động, Lưu trữ Cloud ThingSpeak, Hệ thống cảnh báo Push/Email và Vision AI.

| ID | Thông tin chức năng nâng cao *(Tên thiết bị / Dịch vụ / DB)* | Mô tả luồng xử lý liên quan | Phân loại theo Quy định | Điểm tối đa | Thành viên phụ trách |
| :---: | :--- | :--- | :---: | :---: | :---: |
| **3** | **Bàn phím ma trận Keypad 4x4** *(Input)* & **Động cơ RC Servo 9G** *(Output)* | **Luồng Thiết bị Input → Board ESP32 → Thiết bị Output (Đóng/mở cửa tự động):**<br>1. Người dùng bấm mã PIN gồm 4 chữ số trên bàn phím Keypad 4x4 gắn tại cửa.<br>2. ESP32 đọc ma trận phím, lưu chuỗi số và so khớp với mã bí mật đã lưu trong bộ nhớ.<br>3. Nếu mã PIN chính xác, ESP32 xuất xung PWM điều khiển Động cơ Servo 9G quay góc 90° để rút chốt khóa, mở cửa cho phép vào. Sau thời gian chờ 5 giây, Servo tự động quay về 0° để đóng chốt khóa an toàn. Nếu nhập sai mã, chốt giữ nguyên vị trí khóa. | Yêu cầu NC #1 *(Input → Board → Output)* | 1.5 | **Nguyễn Tiến Cường** |
| **4** | **Cảm biến nhiệt độ DS18B20** *(Thiết bị Input)* | **Luồng Thiết bị Input → Board ESP32 → Web Frontend (Hiển thị nhiệt độ):**<br>1. Cảm biến DS18B20 đo nhiệt độ môi trường xung quanh theo chuẩn truyền thông 1-Wire.<br>2. ESP32 đọc giá trị nhiệt độ chính xác dạng số thập phân (°C), đóng gói bản tin JSON.<br>3. ESP32 publish bản tin qua giao thức MQTT đến MQTT Broker theo topic `esp32/temp`.<br>4. Web Back-end (Node-RED) phân tích dữ liệu và gửi ngay lên giao diện Web Front-end để hiển thị nhiệt độ tức thời dạng số và đồng hồ Gauge màu sắc trực quan. | Yêu cầu NC #2 *(Input → Web FE)* | 1.5 | **Nguyễn Khánh Toàn** |
| **5** | **Còi báo Buzzer 5V** *(Thiết bị Output)* | **Luồng Web (FE) → Web (BE) → Board ESP32 → Thiết bị Output (Điều khiển còi báo):**<br>1. Trên giao diện Web Dashboard, người dùng bấm nút switch hoặc button \"Bật còi báo động / Tắt còi báo động\".<br>2. Web Back-end (Node-RED) gửi thông điệp lệnh (`buzzer_on` hoặc `buzzer_off`) qua MQTT đến topic `esp32/buzzer`.<br>3. Board ESP32-CAM nhận lệnh điều khiển, xuất mức điện áp logic (HIGH/LOW) tại chân GPIO tương ứng để kích hoạt còi Buzzer phát âm thanh cảnh báo xua đuổi trộm hoặc tắt âm thanh từ xa. | Yêu cầu NC #3 *(Web FE → Board → Output)* | 1.5 | **Nguyễn Tiến Cường** |
| **6** | **Dịch vụ Cloud ThingSpeak** *(MathWorks IoT Cloud)* | **Lưu trữ dữ liệu cảm biến / lịch sử hoạt động lên Cloud theo thời gian:**<br>1. Định kỳ mỗi 60 giây, Web Back-end (Node-RED) thu thập gói dữ liệu gồm chỉ số nồng độ khí Gas (từ MQ-2) và Nhiệt độ (từ DS18B20).<br>2. Node-RED đóng gói bản tin và thực hiện HTTP POST request kèm API Write Key tới Cloud ThingSpeak.<br>3. ThingSpeak lưu trữ dữ liệu vào cơ sở dữ liệu chuỗi thời gian (time-series database) có timestamp chính xác, phục vụ phân tích dữ liệu lịch sử lâu dài. | Yêu cầu NC #4 *(Lưu Cloud theo thời gian)* | 1.5 | **Nguyễn Tiến Cường** |
| **7** | **Dịch vụ ThingSpeak REST API** *(Khai thác Cloud)* | **Lấy dữ liệu trên Cloud về và hiển thị lên Web dạng Chart:**<br>1. Tại giao diện mục \"Lịch sử dữ liệu\" trên Website, hệ thống gửi HTTP GET request đến ThingSpeak Read API để lấy danh sách các điểm dữ liệu lịch sử theo khoảng thời gian tùy chọn (theo giờ/ngày).<br>2. Dữ liệu trả về dạng JSON array được Web Back-end tiếp nhận và chuyển tiếp cho Front-end.<br>3. Web Front-end sử dụng thư viện đồ họa vẽ biểu đồ đường (Line Chart) biểu diễn trực quan xu hướng biến thiên nhiệt độ và khí gas theo trục thời gian. | Yêu cầu NC #5 *(Lấy dữ liệu Cloud hiển thị dạng Chart)* | 1.5 | **Nguyễn Khánh Toàn** |
| **8** | **Dịch vụ Pushsafer API** *(hoặc Telegram Push Bot)* | **Thông báo về điện thoại bằng THÔNG BÁO NHANH (Push Notification):**<br>1. Khi nồng độ khí Gas vượt ngưỡng cảnh báo an toàn (ví dụ > 400 ppm) hoặc nhiệt độ cao đột biến (> 50°C), Node-RED kích hoạt luồng xử lý sự kiện khẩn cấp.<br>2. Hệ thống gọi ngay Webhook/REST API của dịch vụ Pushsafer với payload chứa tiêu đề \"CẢNH BÁO NGUY HIỂM\", nội dung sự cố và mốc thời gian.<br>3. Dịch vụ Pushsafer phát thông báo đẩy tức thời (Push Notification) rung chuông khẩn cấp lên màn hình khóa điện thoại thông minh của chủ nhà ngay lập tức mà không cần mở ứng dụng. | Yêu cầu NC #6 *(Thông báo nhanh điện thoại)* | 1.0 | **Nguyễn Tiến Cường** |
| **9** | **Dịch vụ Google Apps Script Web App** *(Gmail Service)* | **Thông báo cho người dùng bằng EMAIL (độc lập với dịch vụ thông báo nhanh):**<br>1. Song song với việc gửi Push Notification khi có sự cố khí gas hay báo cháy, Node-RED tự động tổng hợp báo cáo chi tiết sự cố (bao gồm ID sự cố, thời điểm phát hiện, nồng độ ppm đỉnh, khuyến cáo an toàn).<br>2. Node-RED gửi HTTP POST request đến Web App xây dựng bằng Google Apps Script.<br>3. Google Apps Script kích hoạt dịch vụ MailApp gửi email cảnh báo tự động định dạng HTML chuyên nghiệp đến hòm thư điện tử cá nhân của ban quản lý tòa nhà và người dùng để lưu vết tài liệu. | Yêu cầu NC #7 *(Thông báo bằng Email độc lập)* | 1.0 | **Nguyễn Tiến Cường** |
| **10** | **Dịch vụ Google Gemini API** *(AI Sinh văn bản tự nhiên)* | **Chatbot truy vấn thông tin hệ thống bằng công cụ sinh văn bản trả lời tự nhiên:**<br>1. Người dùng nhập câu hỏi trò chuyện tại khung Chatbot trên Website (ví dụ: *\"Nhiệt độ phòng hiện tại có bình thường không?\", \"Có sự cố rò rỉ khí gas nào xảy ra trong ngày không?\"*).<br>2. Web Server tiếp nhận câu hỏi, tự động truy xuất các thông số trạng thái thời gian thực của hệ thống (nhiệt độ, ppm gas, tình trạng cửa, trạng thái buzzer) để bổ sung vào ngữ cảnh (Context) của Prompt.<br>3. Hệ thống gửi prompt tổng hợp đến Google Gemini API (LLM) và nhận văn bản trả lời tự nhiên, chính xác, sau đó hiển thị mượt mà trên khung chat cho người dùng. | Yêu cầu NC #8 *(Chatbot sinh văn bản tự nhiên)* | 1.5 | **Nguyễn Khánh Toàn** |
| **11** | **Cơ sở dữ liệu Supabase** *(PostgreSQL Cloud DB)* | **Bảo mật hệ thống (Đăng ký và Đăng nhập), tài khoản được lưu trong Database:**<br>1. Người dùng bắt buộc phải đăng nhập trước khi có quyền truy cập vào màn hình điều khiển hệ thống Web Dashboard.<br>2. Hệ thống hỗ trợ form Đăng ký tài khoản mới và Đăng nhập. Mật khẩu người dùng được băm (hash) bảo mật trước khi truyền lưu trữ.<br>3. Toàn bộ thông tin tài khoản, quyền truy cập (Admin/User), lịch sử đăng nhập được lưu trữ trong bảng Database của dịch vụ Supabase. Web Back-end giao tiếp qua REST API (GET kiểm tra đăng nhập, POST tạo tài khoản mới, PATCH chỉnh sửa thông tin người dùng). | Yêu cầu NC #9 *(Bảo mật, tài khoản lưu Database)* | 1.5 | **Nguyễn Khánh Toàn** |
| **12** | **Camera OV2640 & Thư viện AI face-api.js** *(Dịch vụ/thư viện AI có sẵn)* | **Tích hợp chức năng AI phân tích khi có người với dịch vụ có sẵn:**<br>1. Module Camera OV2640 trên Kit ESP32-CAM thu nhận hình ảnh khu vực cửa ra vào và phát stream về Web Dashboard.<br>2. Khung hình được nạp vào mô hình thị giác máy tính của thư viện AI face-api.js để phát hiện khuôn mặt người (Face Detection).<br>3. Khi xác định có khuôn mặt người trước cửa, hệ thống tự động ghi nhận sự kiện \"Phát hiện có người\", chụp lại ảnh lưu trữ và cập nhật mốc thời gian vào bảng Lịch sử phát hiện người của trang quản trị. | Yêu cầu NC #11 *(Tích hợp AI với thư viện có sẵn)* | 1.0 | **Nguyễn Tiến Cường** |

*(Ghi chú: Yêu cầu nâng cao số 10 - Tự code web không dùng Node-RED và số 12 - Tự xây dựng Captive Portal cấu hình Wi-Fi nhóm không đăng ký để tập trung tối ưu hóa các chức năng trọng tâm).*

---

## 2. Thiết kế

### 2.1. Hình ảnh thiết kế hình dáng 3D của sản phẩm

Mô hình sản phẩm thực tế được chia làm 2 khối vật lý rõ ràng:
1. **Hộp điều khiển trung tâm và cảm biến môi trường:** Hộp bảo vệ cách điện, chống bụi, chứa bo mạch xử lý ESP32-CAM, cảm biến MQ-2, cảm biến nhiệt DS18B20, màn hình LCD 1602 và còi báo Buzzer.
2. **Khối mô hình cửa thông minh:** Cánh cửa gắn bàn phím mã số Keypad 4x4 bên ngoài và động cơ RC Servo 9G kéo then chốt khóa bên trong.

#### a) Phối cảnh 3D bên ngoài sản phẩm
> 🖼️ **[CHỖ TRỐNG CHÈN ẢNH - HÌNH 1: THIẾT KẾ 3D HÌNH DÁNG BÊN NGOÀI SẢN PHẨM]**
> *(Gồm: Mặt trước trực diện, mặt sau, góc nghiêng của hộp điều khiển và cánh cửa)*
>
> *(Kéo thả ảnh hoặc điền đường dẫn ảnh tại đây: `![Mặt ngoài sản phẩm 3D](duong_dan_anh.png)`)*

#### b) Phối cảnh 3D bên trong sản phẩm
> 🖼️ **[CHỖ TRỐNG CHÈN ẢNH - HÌNH 2: THIẾT KẾ 3D KHOANG BÊN TRONG VÀ BỐ TRÍ LINH KIỆN]**
> *(Gồm: Mặt trong hộp chứa bo mạch ESP32, rãnh trượt chốt khóa servo, dây nối)*
>
> *(Kéo thả ảnh hoặc điền đường dẫn ảnh tại đây: `![Mặt trong sản phẩm 3D](duong_dan_anh.png)`)*

#### c) Bảng đánh dấu và ghi chú vị trí dự định đặt các linh kiện điện tử tương ứng với ID chức năng

| Vị trí đánh dấu trên bản vẽ | Tên linh kiện điện tử bố trí | Mô tả vị trí dự kiến lắp đặt cụ thể trên mô hình | Tương ứng ID chức năng |
| :---: | :--- | :--- | :---: |
| **Vị trí 1** | **Màn hình LCD 1602** *(kèm module I2C)* | Đặt tại khung khoét chính giữa mặt trước hộp điều khiển, hiển thị tin nhắn hướng dẫn và thông điệp. | **ID 1** |
| **Vị trí 2** | **Cảm biến khí Gas MQ-2** | Bố trí tại khe thông gió cạnh dưới hộp điều khiển để tiếp xúc nhanh nhất với luồng khí môi trường. | **ID 2** |
| **Vị trí 3** | **Bàn phím ma trận Keypad 4x4** | Dán cố định trên mặt trước cánh cửa, cạnh tay nắm cửa để thuận tiện nhập mã PIN mở khóa. | **ID 3** |
| **Vị trí 4** | **Động cơ RC Servo 9G** | Gắn cố định trên khung sau cánh cửa, gắn chốt then cài điều khiển đóng mở khóa cửa vật lý. | **ID 3** |
| **Vị trí 5** | **Cảm biến nhiệt độ DS18B20** | Đầu dò nhô ra ngoài qua lỗ thông hơi bên hông hộp để đo chính xác nhiệt độ môi trường. | **ID 4** |
| **Vị trí 6** | **Còi báo động Buzzer 5V** | Đặt sâu bên trong hộp, hướng loa ra các khe thoát âm để âm thanh còi hú vang to nhất khi có cháy/trộm. | **ID 5** |
| **Vị trí 7** | **Camera OV2640 (Kit ESP32-CAM)** | Gắn ở góc trên cùng của hộp điều khiển, hướng ống kính quan sát người đứng trước cửa. | **ID 12** |
| **Vị trí 8** | **Kit ESP32-CAM & Mạch nguồn MB-102** | Gá chắc chắn trên trụ đế gá bên trong hộp kín, kết nối dây điện an toàn, chống chập cháy. | **Phần cứng trung tâm** |

---

### 2.2. Hình ảnh Wireframe cho Website quản lý sản phẩm

Giao diện Website Dashboard được thiết kế khoa học, trực quan, hỗ trợ giám sát toàn diện và tương tác hai chiều với các thiết bị phần cứng. Tất cả các thành phần trên giao diện đều liên kết chặt chẽ với danh mục chức năng đã đăng ký.

#### a) Hình ảnh Wireframe các trang giao diện Web

> 🖼️ **[CHỖ TRỐNG CHÈN ẢNH - HÌNH 3: WIREFRAME GIAO DIỆN ĐĂNG NHẬP / ĐĂNG KÝ (LOGIN / REGISTER)]**
> *(Kéo thả ảnh Wireframe trang đăng nhập tài khoản tại đây)*

> 🖼️ **[CHỖ TRỐNG CHÈN ẢNH - HÌNH 4: WIREFRAME TRANG ĐIỀU KHIỂN CHÍNH (DASHBOARD TỔNG QUAN)]**
> *(Kéo thả ảnh Wireframe trang Dashboard chính tại đây)*

> 🖼️ **[CHỖ TRỐNG CHÈN ẢNH - HÌNH 5: WIREFRAME TRANG LỊCH SỬ DỮ LIỆU & BIỂU ĐỒ (CHARTS & LOGS)]**
> *(Kéo thả ảnh Wireframe biểu đồ nhiệt độ/khí gas và bảng lịch sử tại đây)*

> 🖼️ **[CHỖ TRỐNG CHÈN ẢNH - HÌNH 6: WIREFRAME KHUNG TRỢ LÝ ẢO CHATBOT AI]**
> *(Kéo thả ảnh Wireframe khung trò chuyện Chatbot tại đây)*

#### b) Bảng đánh dấu và ghi chú từng vùng trong thiết kế Website tương ứng với ID chức năng

| Vùng trên Wireframe | Thành phần giao diện (UI Components) | Ý nghĩa và tương tác chức năng | Tương ứng ID chức năng |
| :---: | :--- | :--- | :---: |
| **Vùng A** | **Form Xác thực Người dùng (Login / Register Card)** | Đăng ký, đăng nhập tài khoản; lưu trữ mật khẩu băm và phân quyền người dùng qua Supabase. | **ID 11** |
| **Vùng B** | **Khung Cấu hình Tin nhắn Màn hình LCD** | Ô Text Input cho phép người quản trị gõ dòng chữ tùy ý và nhấn nút \"Gửi tin nhắn\" lên LCD 1602. | **ID 1** |
| **Vùng C** | **Thẻ Đồng hồ đo Nồng độ Khí Gas (Gauge Card)** | Hiển thị nồng độ khí gas thời gian thực (ppm), tự đổi màu cảnh báo từ Xanh (<200) sang Đỏ (>400). | **ID 2** |
| **Vùng D** | **Thẻ hiển thị Nhiệt độ Môi trường (Temperature Card)** | Hiển thị chỉ số nhiệt độ (°C) tức thời đo được từ cảm biến DS18B20. | **ID 4** |
| **Vùng E** | **Nút công tắc Bật/Tắt Còi báo Buzzer (Toggle Button)** | Cho phép người dùng bấm nút bật/tắt còi cảnh báo hú còi xua trộm hoặc tắt chuông từ xa. | **ID 5** |
| **Vùng F** | **Biểu đồ chuỗi thời gian (Time-series Line Chart)** | Biểu đồ đường kéo dữ liệu từ ThingSpeak Cloud, trực quan hóa xu hướng biến thiên khí gas và nhiệt độ. | **ID 6, ID 7** |
| **Vùng G** | **Bảng Nhật ký Sự kiện An ninh (Security Event Log)** | Liệt kê mốc thời gian phát hiện người đến cửa, các lần mở khóa cửa và lịch sử gửi cảnh báo Push/Email. | **ID 8, ID 9, ID 12** |
| **Vùng H** | **Cửa sổ Hội thoại Chatbot AI (AI Assistant Chat)** | Khung chat tương tác trực tiếp với mô hình Google Gemini để hỏi đáp về trạng thái hoạt động của hệ thống. | **ID 10** |
| **Vùng I** | **Khung phát Video Camera & Nhận diện người** | Hiển thị luồng hình ảnh trực tiếp trước cửa; tích hợp bounding box nhận diện khuôn mặt người bằng AI. | **ID 12** |

---

### 2.3. Sơ đồ truyền và nhận dữ liệu giữa các thành phần trong hệ thống

Tất cả các luồng xử lý căn bản và nâng cao từ ID 1 đến ID 12 được quy hoạch thống nhất trên một sơ đồ luồng dữ liệu toàn diện:

#### a) Hình ảnh sơ đồ luồng dữ liệu hệ thống
> 🖼️ **[CHỖ TRỐNG CHÈN ẢNH - HÌNH 7: SƠ ĐỒ TRUYỀN NHẬN DỮ LIỆU TỔNG HỢP TOÀN HỆ THỐNG]**
> *(Kéo thả file ảnh sơ đồ dữ liệu hệ thống hoàn chỉnh vào đây)*

#### b) Sơ đồ kiến trúc luồng dữ liệu tổng thể (Mermaid Flowchart)

```mermaid
flowchart TD
    subgraph HARDWARE_LAYER [TẦNG THIẾT BỊ PHẦN CỨNG]
        subgraph INPUT_DEVICES [Thiết bị Input]
            MQ2[\"Cảm biến Khí Gas MQ-2\"]
            DS18B20[\"Cảm biến Nhiệt độ DS18B20\"]
            KEYPAD[\"Bàn phím ma trận Keypad 4x4\"]
            CAM[\"Camera OV2640\"]
        end

        ESP32[[\"Bo mạch trung tâm ESP32-CAM\"]]

        subgraph OUTPUT_DEVICES [Thiết bị Output]
            LCD[[\"Màn hình LCD 1602 (I2C)\"]]
            SERVO[[\"Động cơ Servo 9G (Khóa cửa)\"]]
            BUZZER[[\"Còi báo động Buzzer 5V\"]]
        end
    end

    subgraph NETWORK_BROKER [TẦNG TRUYỀN THÔNG INTERNET]
        MQTT((\"MQTT Broker<br>(HiveMQ / Mosquitto)\"))
    end

    subgraph BACKEND_SERVER [TẦNG MÁY CHỦ WEB BACKEND]
        NODERED[\"Node-RED Server Backend\"]
    end

    subgraph CLOUD_SERVICES [TẦNG DỊCH VỤ ĐÁM MÂY & AI]
        THINGSPEAK[([\"ThingSpeak IoT Cloud\"])]
        PUSHSAFERSVC[\"Pushsafer API\"]
        GMAILAPP[\"Google Apps Script (Gmail)\"]
        GEMINI[\"Google Gemini AI API\"]
        SUPABASE[([\"Supabase Database\"])]
        FACEAPI[\"Thư viện AI face-api.js\"]
    end

    subgraph FRONTEND_UI [TẦNG GIAO DIỆN NGƯỜI DÙNG WEB]
        DASHBOARD[\"Web Dashboard UI (Front-end)\"]
        MOBILEPHONE[\"Điện thoại thông minh người dùng\"]
        USEREMAIL[\"Hộp thư Email người dùng\"]
    end

    %% Luồng Căn bản
    DASHBOARD -->|\"(ID 1) Chuỗi ký tự tin nhắn\"| NODERED
    NODERED -->|\"(ID 1) MQTT Publish: esp32/lcd\"| MQTT
    MQTT -->|\"(ID 1) MQTT Subscribe\"| ESP32
    ESP32 -->|\"(ID 1) Giao tiếp I2C xuất text\"| LCD

    MQ2 -->|\"(ID 2) Điện áp Analog (ppm Gas)\"| ESP32
    ESP32 -->|\"(ID 2) MQTT Publish: esp32/gas\"| MQTT
    MQTT -->|\"(ID 2) MQTT Subscribe\"| NODERED
    NODERED -->|\"(ID 2) Real-time Data Push\"| DASHBOARD

    %% Luồng Nâng cao
    KEYPAD -->|\"(ID 3) Mã PIN 4 số bấm trực tiếp\"| ESP32
    ESP32 -->|\"(ID 3) Xuất xung PWM quay góc 90° mở cửa\"| SERVO

    DS18B20 -->|\"(ID 4) Giao thức 1-Wire (°C)\"| ESP32
    ESP32 -->|\"(ID 4) MQTT Publish: esp32/temp\"| MQTT
    MQTT -->|\"(ID 4) MQTT Subscribe\"| NODERED
    NODERED -->|\"(ID 4) Cập nhật chỉ số nhiệt độ lên FE\"| DASHBOARD

    DASHBOARD -->|\"(ID 5) Nút bấm Bật/Tắt còi báo\"| NODERED
    NODERED -->|\"(ID 5) MQTT Publish: esp32/buzzer\"| MQTT
    MQTT -->|\"(ID 5) MQTT Subscribe\"| ESP32
    ESP32 -->|\"(ID 5) Mức logic HIGH/LOW\"| BUZZER

    NODERED -->|\"(ID 6) HTTP POST định kỳ lưu Gas & Nhiệt độ\"| THINGSPEAK
    THINGSPEAK -->|\"(ID 7) HTTP GET chuỗi dữ liệu lịch sử\"| NODERED
    NODERED -->|\"(ID 7) Dữ liệu mảng JSON vẽ Line Chart\"| DASHBOARD

    NODERED -->|\"(ID 8) Webhook POST khi Gas > 400ppm\"| PUSHSAFERSVC
    PUSHSAFERSVC -->|\"(ID 8) Push Notification rung chuông\"| MOBILEPHONE

    NODERED -->|\"(ID 9) HTTP POST báo cáo sự cố khẩn cấp\"| GMAILAPP
    GMAILAPP -->|\"(ID 9) Gửi Email cảnh báo HTML\"| USEREMAIL

    DASHBOARD -->|\"(ID 10) Câu hỏi người dùng\"| NODERED
    NODERED -->|\"(ID 10) Prompt kèm Context tham số cảm biến\"| GEMINI
    GEMINI -->|\"(ID 10) Phản hồi văn bản tự nhiên thông minh\"| NODERED
    NODERED -->|\"(ID 10) Hiển thị câu trả lời lên khung Chat\"| DASHBOARD

    DASHBOARD <-->|\"(ID 11) Xác thực Login / Đăng ký qua REST API\"| SUPABASE

    CAM -->|\"(ID 12) Frame ảnh JPEG Stream\"| NODERED
    NODERED -->|\"(ID 12) Nạp frame vào thư viện AI\"| FACEAPI
    FACEAPI -->|\"(ID 12) Nhận diện khuôn mặt người & Ghi log\"| DASHBOARD
```

#### c) Bảng thuyết minh chi tiết dữ liệu truyền nhận trên mỗi luồng xử lý

| ID | Luồng xử lý | Điểm đích (Destination) | Định dạng & Nội dung dữ liệu | Giao thức truyền thông | Ghi chú kỹ thuật |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **1** | Web FE → Web BE → ESP32 → LCD | Màn hình LCD 1602 | Chuỗi ký tự ASCII (`string`, tối đa 32 ký tự) | HTTP/WebSocket, MQTT (`esp32/lcd`), I2C | Người dùng nhập văn bản hiển thị lên 2 hàng LCD. |
| **2** | Cảm biến MQ-2 → ESP32 → BE → Web FE | Thẻ đo khí Gas trên Web | Giá trị số nguyên/thực nồng độ gas (`float`, ppm) | Tín hiệu Analog ADC, MQTT (`esp32/gas`), WebSocket | ESP32 đọc điện áp, quy đổi ppm và đẩy lên Dashboard. |
| **3** | Keypad 4x4 → ESP32 → Servo 9G | Động cơ chốt khóa cửa | Chuỗi mã PIN số & Tín hiệu độ rộng xung PWM | Quét ma trận phím GPIO, Xung PWM tần số 50Hz | Nhập đúng mật khẩu, xoay góc 90° mở cửa trong 5s rồi đóng lại. |
| **4** | Cảm biến DS18B20 → ESP32 → BE → Web FE | Thẻ nhiệt độ trên Web | Giá trị nhiệt độ đo lường thực tế (`float`, °C) | Chuẩn giao tiếp số 1-Wire, MQTT (`esp32/temp`) | Gửi gói JSON `{"temperature": 28.5}` lên giao diện. |
| **5** | Web FE → Web BE → ESP32 → Buzzer | Còi báo động Buzzer 5V | Ký tự lệnh điều khiển (`"ON"` / `"OFF"`) & Điện áp 5V | HTTP POST, MQTT (`esp32/buzzer`), Mức logic GPIO | Xuất điện áp HIGH (5V) để bật còi hoặc LOW (0V) để ngắt còi. |
| **6** | Node-RED Backend → ThingSpeak Cloud | Cơ sở dữ liệu Cloud | Bản tin đa trường: `field1` (Temp), `field2` (Gas) | HTTPS POST request (REST API) | Cập nhật định kỳ 60 giây một lần kèm Write API Key. |
| **7** | ThingSpeak Cloud → Node-RED → Web FE | Biểu đồ đường Line Chart | Chuỗi JSON chứa mảng `created_at`, `field1`, `field2` | HTTPS GET request (REST API) | Kéo lịch sử dữ liệu và vẽ biểu đồ biến thiên trên web. |
| **8** | Node-RED Backend → Pushsafer Server → Mobile | Ứng dụng điện thoại | Payload thông báo khẩn cấp (Tiêu đề, tin nhắn, còi rung) | HTTPS POST request (Pushsafer API) | Kích hoạt cảnh báo rung chuông màn hình khóa khi gas vượt ngưỡng. |
| **9** | Node-RED Backend → Google Apps Script → Email | Hộp thư Email người dùng | Báo cáo chi tiết sự cố định dạng HTML | HTTPS POST request (Google Script Web App) | Tự động gửi email thông báo chi tiết sự cố an ninh. |
| **10** | Web FE ↔ Web BE ↔ Google Gemini AI API | Khung hội thoại Chatbot | Prompt câu hỏi kết hợp context tham số cảm biến thời gian thực | HTTPS POST request (REST API Gemini) | Chatbot trả lời câu hỏi của người dùng bằng ngôn ngữ tự nhiên. |
| **11** | Web FE ↔ Supabase Database Server | Bảng dữ liệu Users | Thông tin tài khoản, email, mật khẩu băm bảo mật | HTTPS REST API (Supabase Auth Client) | Xác thực danh tính người dùng trước khi cấp quyền điều khiển. |
| **12** | Camera OV2640 → ESP32 → face-api.js | Bảng lịch sử phát hiện người | Luồng video JPEG & Tọa độ nhận diện khuôn mặt | HTTP MJPEG stream & WebGL / TensorFlow.js | Tự động phát hiện khuôn mặt người và lưu nhật ký ra vào. |

---

## 3. Triển khai

### 3.1. Danh sách linh kiện điện tử sử dụng trong sản phẩm

Toàn bộ linh kiện phần cứng được lựa chọn từ các nhà cung cấp linh kiện uy tín, đảm bảo tính sẵn hàng thực tế, độ tương thích cao và chi phí tối ưu:

| STT | Tên linh kiện điện tử | Số lượng | Đơn giá *(VNĐ)* | Thành tiền *(VNĐ)* | Hình ảnh minh họa | Link tham khảo giá *(Hshop / Thế Giới IC)* | ID chức năng liên quan |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **1** | **Kit phát triển WiFi BLE ESP32 Camera (ESP32-CAM Ai-Thinker)** kèm module Camera OV2640 | 1 | 225.000 | 225.000 | > 🖼️ *[Ảnh ESP32-CAM]* | [hshop.vn/kit-esp32-cam](https://hshop.vn/kit-rf-thu-phat-wifi-ble-esp32-cam) | **Bo mạch trung tâm, ID 1, 2, 4, 5, 12** |
| **2** | **Đế nạp chương trình ESP32-CAM USB Programming Adapter** | 1 | 32.000 | 32.000 | > 🖼️ *[Ảnh Đế nạp]* | [hshop.vn/de-nap-esp32-cam](https://hshop.vn/de-nap-chuong-trinh-esp32-cam-usb-programming-adapter) | **Nạp chương trình & cấp nguồn USB** |
| **3** | **Động cơ RC Servo 9G 180° (SG90)** | 1 | 27.000 | 27.000 | > 🖼️ *[Ảnh Servo 9G]* | [hshop.vn/dong-co-rc-servo-9g](https://hshop.vn/dong-co-rc-servo-9g) | **ID 3 (Cơ cấu đóng mở chốt khóa cửa)** |
| **4** | **Bàn phím ma trận mềm Keypad 4x4** | 1 | 12.000 | 12.000 | > 🖼️ *[Ảnh Keypad 4x4]* | [hshop.vn/ban-phim-keypad-4x4](https://hshop.vn/ban-phim-ma-tran-mem-4x4) | **ID 3 (Bàn phím bấm mã PIN mở cửa)** |
| **5** | **Mạch còi báo động Buzzer 5V** | 1 | 10.000 | 10.000 | > 🖼️ *[Ảnh Buzzer 5V]* | [hshop.vn/mach-buzzer-5v](https://hshop.vn/mach-buzzer-5v) | **ID 5 (Còi báo động từ xa & báo cháy)** |
| **6** | **Cảm biến khí Gas MQ-2** *(phát hiện rò rỉ khí gas, khói)* | 1 | 32.000 | 32.000 | > 🖼️ *[Ảnh Cảm biến MQ-2]* | [hshop.vn/cam-bien-mq-139](https://hshop.vn/cam-bien-chat-luong-khong-khi-mq-139) | **ID 2 (Đo nồng độ khí gas)** |
| **7** | **Cảm biến nhiệt độ DS18B20** *(chuẩn 1-Wire)* | 1 | 32.000 | 32.000 | > 🖼️ *[Ảnh Cảm biến DS18B20]* | [hshop.vn/cam-bien-ds18b20](https://hshop.vn/cam-bien-nhiet-do-ds18b20-ic) | **ID 4 (Đo nhiệt độ môi trường)** |
| **8** | **Màn hình LCD 1602 (kèm Module chuyển đổi giao tiếp I2C)** | 1 | 28.000 | 28.000 | > 🖼️ *[Ảnh LCD 1602]* | [hshop.vn/lcd-1602-xanh-duong](https://hshop.vn/lcd-text-lcd1602-xanh-duong) | **ID 1 (Hiển thị tin nhắn cấu hình)** |
| **9** | **Mạch cấp nguồn Breadboard MB-102 (Ngõ ra 3.3V / 5V, có cổng USB & Jack DC)** *(thay thế cho dòng Mtiny)* | 1 | 25.000 | 25.000 | > 🖼️ *[Ảnh Mạch nguồn]* | [thegioiic.com/mach-nguon-mb102](https://www.thegioiic.com) | **Ổn định nguồn cấp 5V và 3.3V cho toàn mạch** |
| **10** | **Dây cắm test board Đực - Cái (tép 40 sợi 10cm/20cm)** | 1 | 23.000 | 23.000 | > 🖼️ *[Ảnh Dây Đực-Cái]* | [hshop.vn/day-cam-duc-cai](https://hshop.vn/day-camtest-board-duc-coi10cm40soi) | **Đấu nối tín hiệu module** |
| **11** | **Dây cắm test board Cái - Cái (tép 40 sợi 10cm/20cm)** | 1 | 23.000 | 23.000 | > 🖼️ *[Ảnh Dây Cái-Cái]* | [hshop.vn/day-cam-cai-cai](https://hshop.vn/day-camtest-board-coicoi10cm40soi) | **Đấu nối tín hiệu module** |
| **12** | **Cáp nạp dữ liệu & cấp nguồn USB Type-C** | 1 | 35.000 | 35.000 | > 🖼️ *[Ảnh Cáp USB-C]* | [hshop.vn/cap-usb-type-c](https://hshop.vn/cap-usb-type-c) | **Cấp nguồn 5V cho vi điều khiển** |
| **TỔNG** | **TỔNG CHI PHÍ PHẦN CỨNG DỰ KIẾN** | **12 món** | - | **504.000 VNĐ** | - | - | *(Năm trăm linh bốn nghìn đồng chẵn)* |

---

### 3.2. Kế hoạch thực hiện

#### a) Bảng kế hoạch thực hiện chức năng (theo mẫu chuẩn quy định)

Mỗi chức năng theo quy định đồ án chỉ được phân công cho đúng một thành viên phụ trách chính:

| ID Chức năng | Tên chức năng tóm tắt | Mốc thời gian thực hiện | Thành viên phụ trách chính |
| :---: | :--- | :---: | :---: |
| **ID 1** | Luồng Web (Front-end) → Board ESP32 → Màn hình LCD 1602 | 3 tuần *(Tuần 7 - Tuần 9)* | **Nguyễn Khánh Toàn** |
| **ID 2** | Luồng Cảm biến khí Gas MQ-2 → Board ESP32 → Web Dashboard | 3 tuần *(Tuần 7 - Tuần 9)* | **Nguyễn Tiến Cường** |
| **ID 3** | Khóa cửa thông minh: Keypad 4x4 → Board ESP32 → Servo 9G mở chốt | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Tiến Cường** |
| **ID 4** | Cảm biến nhiệt độ DS18B20 → Board ESP32 → Web Front-end | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Khánh Toàn** |
| **ID 5** | Điều khiển còi báo động từ xa: Web Front-end → Board ESP32 → Buzzer 5V | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Tiến Cường** |
| **ID 6** | Đẩy dữ liệu chuỗi thời gian khí Gas và Nhiệt độ lên ThingSpeak Cloud | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Tiến Cường** |
| **ID 7** | Lấy dữ liệu ThingSpeak REST API trực quan hóa dạng Line Chart trên Web | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Khánh Toàn** |
| **ID 8** | Tích hợp dịch vụ Pushsafer gửi thông báo nhanh (Push Notification) đến điện thoại | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Tiến Cường** |
| **ID 9** | Tích hợp Google Apps Script tự động gửi Email cảnh báo sự cố khẩn cấp | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Tiến Cường** |
| **ID 10** | Xây dựng Trợ lý ảo Chatbot tích hợp Google Gemini AI sinh văn bản tự nhiên | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Khánh Toàn** |
| **ID 11** | Xây dựng hệ thống bảo mật Đăng ký / Đăng nhập lưu tài khoản trên Supabase | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Khánh Toàn** |
| **ID 12** | Tích hợp Camera OV2640 & thư viện AI face-api.js nhận diện người | 2 tuần *(Tuần 8 - Tuần 9)* | **Nguyễn Tiến Cường** |

---

#### b) Bảng phân công công việc chi tiết theo tiến độ học kỳ (10 Tuần)

| Giai đoạn | Nội dung công việc chi tiết | Thành viên phụ trách | Thời hạn hoàn thành | Kết quả bàn giao (Deliverables) |
| :---: | :--- | :---: | :---: | :--- |
| **Tuần 1 - 2**<br>*(10/10 – 19/10)* | • Khảo sát các bài toán an toàn nhà ở thực tế.<br>• Họp nhóm đề xuất giải pháp IoT, phân tích ưu nhược điểm.<br>• Chốt đề tài \"Hệ thống Quản lý An toàn Tòa nhà\".<br>• Phân chia các luồng chức năng căn bản và nâng cao cho 2 thành viên. | Toàn, Cường | 19/10 | Ý tưởng và đề cương chi tiết của đề tài. |
| **Tuần 3 - 4**<br>*(20/10 – 02/11)* | • Nghiên cứu chi tiết giao thức truyền thông MQTT và cấu hình HiveMQ/Mosquitto.<br>• Tìm hiểu cách ghép nối chân GPIO và giao tiếp của ESP32-CAM.<br>• Khảo sát tài liệu kỹ thuật các cảm biến MQ-2, DS18B20, Servo 9G, Keypad 4x4, LCD.<br>• Lập danh mục linh kiện, dự toán kinh phí và chọn nhà cung ứng.<br>• Viết bản Thuyết minh dự án (Proposal). | Toàn, Cường | 02/11 | Báo cáo Thuyết minh dự án (PROPOSAL.pdf). |
| **Tuần 5 - 6**<br>*(03/11 – 16/11)* | • Đặt mua toàn bộ linh kiện điện tử phần cứng thực tế.<br>• Thiết kế mô hình 3D vỏ hộp cảm biến và cơ cấu cánh cửa mở tự động (Toàn).<br>• Thiết kế Wireframe giao diện Website quản trị trên máy tính (Toàn).<br>• Lập trình kiểm tra (test) độc lập từng module linh kiện rời rạc trên breadboard (Cường). | Toàn, Cường | 16/11 | Bộ linh kiện sẵn sàng; Bản vẽ 3D và Wireframe hoàn chỉnh. |
| **Tuần 7 - 8**<br>*(17/11 – 30/11)* | • Lập trình luồng cơ bản 1: Web FE → Node-RED → ESP32 → Màn hình LCD 1602 (Toàn).<br>• Lập trình luồng cơ bản 2: Cảm biến Gas MQ-2 → ESP32 → Node-RED Web (Cường).<br>• Dựng server Node-RED và kết nối thông suốt Broker MQTT. | Toàn, Cường | 30/11 | 2 luồng chức năng căn bản hoạt động trơn tru 100%. |
| **Tuần 9**<br>*(01/12 – 07/12)* | • Lập trình Keypad 4x4 điều khiển Servo 9G mở cửa (Cường - ID 3).<br>• Lập trình cảm biến DS18B20 hiển thị nhiệt độ lên web (Toàn - ID 4).<br>• Lập trình nút điều khiển còi Buzzer từ web (Cường - ID 5).<br>• Cấu hình đẩy dữ liệu lên ThingSpeak Cloud (Cường - ID 6) và vẽ biểu đồ Line Chart (Toàn - ID 7).<br>• Tích hợp thông báo đẩy Pushsafer và gửi Email Google Apps Script (Cường - ID 8, 9).<br>• Xây dựng Chatbot AI Gemini và xác thực bảo mật Database Supabase (Toàn - ID 10, 11).<br>• Nhúng thư viện AI face-api.js phát hiện người qua camera (Cường - ID 12).<br>• Gia công lắp ráp toàn bộ linh kiện vào mô hình hộp và cửa thực tế. | Toàn, Cường | 07/12 | Hệ thống hoàn thiện đầy đủ cả chức năng cơ bản và nâng cao; Mô hình vật lý hoàn chỉnh. |
| **Tuần 10**<br>*(08/12 – 14/12)* | • Kiểm thử toàn diện (stress test) sự ổn định của hệ thống khi chạy liên tục.<br>• Khắc phục các lỗi độ trễ truyền tin MQTT, căn chỉnh góc quay servo và độ nhạy cảm biến.<br>• Đóng gói mã nguồn chung vào 1 Git repository duy nhất.<br>• Viết Báo cáo hoàn thiện (Final Report) và chuẩn bị slide vấn đáp đồ án. | Toàn, Cường | 14/12 | Sản phẩm thực tế hoạt động hoàn hảo, sẵn sàng bảo vệ đồ án cuối kỳ. |

---

## 4. Tổng kết

Dựa trên bảng chức năng đã đăng ký ở Mục 1 và bảng phân công công việc cụ thể tại Mục 3.2, bảng tổng kết điểm số dự kiến cho từng thành viên trong nhóm được lập như sau:

| STT | Họ và tên thành viên | MSSV | Vai trò chính | Điểm chức năng cơ bản dự kiến | Điểm chức năng nâng cao dự kiến | Tổng điểm chức năng dự kiến |
| :---: | :--- | :---: | :--- | :---: | :---: | :---: |
| **1** | **Nguyễn Khánh Toàn** | `24127252` | Nhóm trưởng: Phụ trách luồng LCD, Nhiệt độ DS18B20, Line Chart Cloud, Chatbot AI Gemini, Database Supabase | **4.0 / 4.0** | **4.0 / 4.0** *(Thực tế đạt: 6.0)* | **8.0 / 8.0** |
| **2** | **Nguyễn Tiến Cường** | `24127337` | Thành viên: Phụ trách luồng Gas MQ-2, Keypad & Servo cửa, Còi Buzzer, ThingSpeak Cloud, Push Notification, Email khẩn, Vision AI | **4.0 / 4.0** | **4.0 / 4.0** *(Thực tế đạt: 7.5)* | **8.0 / 8.0** |

### Giải trình chi tiết cơ sở tính điểm của từng thành viên:

1. **Sinh viên Nguyễn Khánh Toàn (MSSV: 24127252):**
   - **Điểm chức năng cơ bản:** **4.0 điểm** (Phụ trách trọn vẹn Luồng ID 1: Web FE → Web BE → ESP32 → LCD 1602).
   - **Điểm chức năng nâng cao:**
     + Yêu cầu NC #2 (ID 4): Đọc nhiệt độ DS18B20 hiển thị lên Web FE = **1.5 điểm**.
     + Yêu cầu NC #5 (ID 7): Lấy dữ liệu trên Cloud về hiển thị lên Web dạng Line Chart = **1.5 điểm**.
     + Yêu cầu NC #8 (ID 10): Chatbot truy vấn hệ thống bằng công cụ sinh văn bản trả lời tự nhiên (Gemini AI API) = **1.5 điểm**.
     + Yêu cầu NC #9 (ID 11): Bảo mật hệ thống, tài khoản được lưu trong Database Supabase = **1.5 điểm**.
     + *Tổng điểm nâng cao tích lũy: $1.5 + 1.5 + 1.5 + 1.5 = 6.0\text{ điểm}$ (Quy đổi theo trần tối đa quy định: **4.0 điểm**).*
   - **Tổng điểm chức năng dự kiến:** $4.0\text{ (cơ bản)} + 4.0\text{ (nâng cao)} = \mathbf{8.0\text{ điểm}}$.

2. **Sinh viên Nguyễn Tiến Cường (MSSV: 24127337):**
   - **Điểm chức năng cơ bản:** **4.0 điểm** (Phụ trách trọn vẹn Luồng ID 2: Cảm biến Gas MQ-2 → ESP32 → Web BE → Web FE).
   - **Điểm chức năng nâng cao:**
     + Yêu cầu NC #1 (ID 3): Luồng Keypad 4x4 → ESP32 → Servo 9G mở chốt cửa = **1.5 điểm**.
     + Yêu cầu NC #3 (ID 5): Luồng Web FE → ESP32 → Còi Buzzer 5V phát báo động = **1.5 điểm**.
     + Yêu cầu NC #4 (ID 6): Lưu trữ dữ liệu cảm biến Gas và Nhiệt độ theo thời gian lên Cloud ThingSpeak = **1.5 điểm**.
     + Yêu cầu NC #6 (ID 8): Gửi thông báo khẩn cấp về điện thoại bằng Push Notification qua Pushsafer = **1.0 điểm**.
     + Yêu cầu NC #7 (ID 9): Gửi email cảnh báo độc lập qua Google Apps Script = **1.0 điểm**.
     + Yêu cầu NC #11 (ID 12): Tích hợp chức năng AI phát hiện người với thư viện sẵn có face-api.js qua Camera OV2640 = **1.0 điểm**.
     + *Tổng điểm nâng cao tích lũy: $1.5 + 1.5 + 1.5 + 1.0 + 1.0 + 1.0 = 7.5\text{ điểm}$ (Quy đổi theo trần tối đa quy định: **4.0 điểm**).*
   - **Tổng điểm chức năng dự kiến:** $4.0\text{ (cơ bản)} + 4.0\text{ (nâng cao)} = \mathbf{8.0\text{ điểm}}$.

> **Đánh giá tổng thể:** 
> - Cả 2 thành viên đều được phân công khối lượng công việc cân đối, bao quát toàn diện các công nghệ IoT hiện đại và đều đạt trọn vẹn điểm trần chức năng ($8.0/8.0\text{ điểm}$).
> - Dự án được triển khai trên **sản phẩm thật**, đáp ứng đầy đủ tiêu chí đóng gói gọn gàng trong hộp theo thiết kế 3D, hướng tới việc được Hội đồng chấm thi xem xét cộng thêm **tối đa 1.0 điểm sản phẩm thật**, cùng **1.0 điểm làm việc nhóm** (tích hợp chung mã nguồn trên cùng một repository) và **1.0 điểm báo cáo cuối kỳ**.

---

## 5. Tài liệu tham khảo

- [1] BanLinhKien.Vn, \"Top 10 Dự án Arduino HOT nhất 2023 - Tự học lập trình Arduino,\" *YouTube Video*, Oct. 17, 2023. [Trực tuyến]. Địa chỉ: [https://www.youtube.com/watch?v=8cOa-_QiLps](https://www.youtube.com/watch?v=8cOa-_QiLps)
- [2] M. Alam, \"Gas Leakage Detector with Email Alert Notification using ESP32,\" *How To Electronics*, Nov. 2023. [Trực tuyến]. Địa chỉ: [https://how2electronics.com/gas-leakage-detector-email-alert-notification-esp32/](https://how2electronics.com/gas-leakage-detector-email-alert-notification-esp32/)
- [3] ChipTalk global, \"Cài Model nhận diện vào ESP32 Camera,\" *YouTube Video*, June 02, 2025. [Trực tuyến]. Địa chỉ: [https://www.youtube.com/watch?v=wIkGdoewpoc](https://www.youtube.com/watch?v=wIkGdoewpoc)
- [4] Autodesk Community Gallery, \"Piezo Buzzer 3D CAD Model,\" *Autodesk Community*, 2023. [Trực tuyến]. Địa chỉ: [https://www.autodesk.com/community/gallery/project/45934/piezo-buzzer](https://www.autodesk.com/community/gallery/project/45934/piezo-buzzer)
- [5] Autodesk Community Gallery, \"Servo Motor SG90 3D CAD Model,\" *Autodesk Community*, 2023. [Trực tuyến]. Địa chỉ: [https://www.autodesk.com/community/gallery/project/136284/servo-motor-sg90](https://www.autodesk.com/community/gallery/project/136284/servo-motor-sg90)
- [6] Autodesk Community Gallery, \"DHT22 AM2302 Temperature Sensor 3D CAD Model,\" *Autodesk Community*, 2023. [Trực tuyến]. Địa chỉ: [https://www.autodesk.com/community/gallery/project/136738/dht22-am2302-temperature-sensor](https://www.autodesk.com/community/gallery/project/136738/dht22-am2302-temperature-sensor)
- [7] Autodesk Community Gallery, \"16x2 Character LCD Display 3D CAD Model,\" *Autodesk Community*, 2023. [Trực tuyến]. Địa chỉ: [https://www.autodesk.com/community/gallery/project/97255/16x2-character-lcd-display](https://www.autodesk.com/community/gallery/project/97255/16x2-character-lcd-display)

---
*Bản thuyết minh dự án được chuẩn hóa theo đúng Quy định Thuyết minh Dự án & Đồ án cuối kỳ môn Vật lý cho CNTT.*
