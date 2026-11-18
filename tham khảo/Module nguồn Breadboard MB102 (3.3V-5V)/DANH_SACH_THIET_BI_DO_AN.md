# DANH SÁCH 16 LINH KIỆN & THIẾT BỊ ĐỒ ÁN VẬT LÝ CHO CNTT
*(Cập nhật phương án sử dụng Module nguồn Breadboard MB102 thay thế Mtiny Power)*

---

## 1. Bảng tổng hợp 16 thiết bị phần cứng thực tế

| STT | Tên linh kiện / Thiết bị | Số lượng | Đơn giá tham khảo (VNĐ) | Thành tiền (VNĐ) | Chức năng trong đồ án |
| :---: | :--- | :---: | :---: | :---: | :--- |
| **1** | **Kit phát triển WiFi BLE ESP32-CAM (Ai-Thinker)** | 1 | 225.000 | 225.000 | Vi điều khiển trung tâm, kết nối WiFi, chụp ảnh/stream camera |
| **2** | **Đế nạp chương trình ESP32-CAM USB (CH340)** | 1 | 32.000 | 32.000 | Cắm ESP32-CAM vào để nạp code và debug từ máy tính |
| **3** | **Module nguồn Breadboard MB102 (3.3V / 5V)** | 1 | 20.000 | 20.000 | *(Thay thế Mtiny Power)* Hạ áp và cấp nguồn 5V/3.3V ổn định cho toàn mạch |
| **4** | **Bo mạch Breadboard MB102 (830 lỗ)** | 1 | 22.000 | 22.000 | Cắm cố định module nguồn MB102, chia các đường nguồn và cắm dây nối |
| **5** | **Động cơ RC Servo 9G SG90 (180°)** | 1 | 27.000 | 27.000 | Cơ cấu chấp hành đóng/mở chốt khóa cửa tự động |
| **6** | **Bàn phím ma trận phím mềm Keypad 4x4** | 1 | 12.000 | 12.000 | Nhập mật mã mở khóa cửa tại chỗ |
| **7** | **Màn hình LCD 1602 kèm mạch chuyển I2C** *(Hàn sẵn)* | 1 | 38.000 | 38.000 | Hiển thị thông báo trạng thái, nhiệt độ, mã nhập (tiết kiệm chân, chỉ dùng 2 chân SDA/SCL) |
| **8** | **Cảm biến khí Gas MQ-2** | 1 | 32.000 | 32.000 | Phát hiện rò rỉ khí gas, khói báo động cháy |
| **9** | **Cảm biến nhiệt độ DS18B20** | 1 | 32.000 | 32.000 | Đo nhiệt độ phòng/môi trường đưa lên Web chart |
| **10** | **Còi chip Buzzer 5V (Active Buzzer)** | 1 | 10.000 | 10.000 | Phát tiếng bíp khi bấm phím và hú còi khi có sự cố cháy/gas |
| **11** | **Điện trở 4.7kΩ (hoặc 10kΩ)** | 1 gói (5-10 con) | 2.000 | 2.000 | Trở kéo (Pull-up) bắt buộc cho chân Data của cảm biến DS18B20 |
| **12** | **Dây cắm Breadboard Đực - Đực (40 sợi, 20cm)** | 1 tép | 20.000 | 20.000 | Câu nguồn và nối chân giữa các rãnh trên Breadboard |
| **13** | **Dây cắm Breadboard Đực - Cái (40 sợi, 20cm)** | 1 tép | 23.000 | 23.000 | Nối từ Breadboard ra các cảm biến, Servo, LCD, Keypad |
| **14** | **Dây cắm Breadboard Cái - Cái (40 sợi, 20cm)** | 1 tép | 23.000 | 23.000 | Dự phòng nối giữa các module có chân cọc cắm |
| **15** | **Cáp nguồn cấp điện cho MB102** *(USB sang Jack DC 5.5mm hoặc củ nguồn 9V/12V)* | 1 | 25.000 | 25.000 | Cấp nguồn từ củ sạc/sạc dự phòng vào cổng DC của module MB102 |
| **16** | **Cáp USB kết nối máy tính (Type-C / Micro-USB)** | 1 | 30.000 | 30.000 | Cắm nối từ máy tính vào đế nạp để nạp code cho ESP32 |

> **Tổng chi phí dự kiến:** Khoảng **540.000 – 580.000 VNĐ**

---

## 2. Lý do thay đổi & Tối ưu so với danh sách cũ ban đầu

1. **Thay thế Mtiny Power bằng Module nguồn MB102:**
   - Dòng sản phẩm Mtiny Power của MakerLab đã chính thức ngừng kinh doanh.
   - Module MB102 là chuẩn quốc tế, có giá thành rẻ hơn (~20.000 VNĐ so với 55.000 VNĐ), luôn sẵn hàng 100% trên Hshop/Shopee và được hỗ trợ đầy đủ trên các phần mềm thiết kế mạch.
2. **Bổ sung Bo mạch Breadboard MB102 (830 lỗ):**
   - Danh sách cũ chưa có breadboard. Module nguồn MB102 bắt buộc phải có Breadboard để cắm cố định và phân phối nguồn 5V/3.3V/GND cho toàn bộ cảm biến.
3. **Bắt buộc dùng LCD 1602 kèm mạch chuyển I2C:**
   - ESP32-CAM bị hạn chế số chân GPIO do cụm camera đã chiếm dụng chân. Dùng module I2C giúp tiết kiệm chân tối đa (chỉ cần 2 chân SDA và SCL).
4. **Bổ sung điện trở 4.7kΩ:**
   - Cảm biến DS18B20 dùng giao tiếp 1-Wire, bắt buộc phải có điện trở kéo dương nguồn thì ESP32 mới đọc được tín hiệu nhiệt độ.
5. **Bổ sung dây cắm Đực - Đực:**
   - Cần thiết để câu các đường nguồn và rãnh tín hiệu trên Breadboard.

