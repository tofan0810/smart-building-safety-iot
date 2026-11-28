# TỔNG HỢP THIẾT KẾ 3D: HỘP CỬA THÔNG MINH & HỘP CẢM BIẾN

> **Môn:** Vật lý cho CNTT (`PHY00007`) · **Đề tài:** Smart Door & Room Safety IoT · **Nhóm 1:** Nguyễn Khánh Toàn (`24127252`), Nguyễn Tiến Cường (`24127337`)
> **File Fusion 360:** `THIẾT KẾ CỬA VÀ HỘP` · **Đơn vị trong tài liệu: cm** (tọa độ theo trục X ngang, Y sâu, Z cao)

---

## 1. Tổng quan

Mô hình là **một hộp kín bằng tấm foamex dày 0.5 cm**, kích thước ngoài **26 × 15 × 25.5 cm** (rộng × sâu × cao).

- **Mặt trước (Y = 5.98):** cửa, bàn phím `Keypad`, màn hình `LCD 1602`. Đây là nơi người dùng tương tác.
- **Bên trong hộp (Y > 6.48):** servo khóa cửa và hộp cảm biến trung tâm (`ESP32`, `MQ-2`, `DS18B20`, `Buzzer`).
- Đặt điện tử ở bên trong giúp người ngoài không cạy được hộp hay cắt dây, và cảm biến đo đúng không khí trong hộp.

---

## 2. Hộp foamex (6 tấm, dày 0.5 cm)

| Tấm                                      | Kích thước (cm) | Vị trí                                         | Ghi chú                                                                                                          |
| :---------------------------------------- | :----------------: | :----------------------------------------------- | :---------------------------------------------------------------------------------------------------------------- |
| **Mặt trước** (`Foamex_Truoc`) |      26 × 25      | X −19.42…6.58 · Y 5.98…6.48 · Z 0.52…25.52 | Khoét ô cửa 6.5 × 17.5 (X −7.24…−0.74); khe LCD 4.4 × 0.8 (Z 19.8…20.6); 2 lỗ xuyên Ø0.9 (xem mục 4) |
| **Đáy**                           |      26 × 15      | Y 5.98…20.98 · Z 0.02…0.52                    | Cửa đứng trên đáy                                                                                           |
| **Mặt sau**                        |      26 × 25      | Y 20.48…20.98                                   |                                                                                                                   |
| **Vách trái / phải**             |      14 × 25      | X −19.42…−18.92 / 6.08…6.58                  | Vách phải có 3 khe hút khí 4 × 0.4 (Y 9…13; Z 2.5, 3.5, 4.5)                                               |
| **Nắp**                            |      25 × 14      | Z 25.02…25.52                                   | 3 khe thoát khí 4 × 0.4 (Y 6.8…10.8; X −10.1, −8.9, −7.7)                                                  |

**Vì sao khe hút thấp, khe thoát cao:** nhiệt từ cuộn sấy MQ-2 và ESP32 làm không khí nóng bốc lên, đối lưu tự nhiên hút khí mới vào từ khe thấp. Khí/khói tới cảm biến nhanh hơn và `DS18B20` ít bị nhiễu nhiệt.

---

## 3. Thiết bị bên trong và bên ngoài

| Thiết bị                                        | Kích thước (cm) | Vị trí (X · Y · Z)                              | Chức năng (ID)                                                                                 |
| :------------------------------------------------ | :----------------: | :-------------------------------------------------- | :----------------------------------------------------------------------------------------------- |
| **Cánh cửa** (`Component1`)             | 8.0 × 0.5 × 18.0 | X −7.74…0.26 · Y 5.48…5.98 · Z 0.52…18.52     | Tấm áp mặt trước, tay nắm bên trái, mở ra ngoài (ID 3)                                 |
| **Keypad 3×4**                             | 2.4 × 0.9 × 2.7 | X −10.49…−8.05 · Y 5.47…6.36 · Z 12.24…14.91 | Nhập PIN, quét ma trận hàng–cột (ID 3)                                                     |
| **LCD 1602 I2C**                            | 5.6 × 1.1 × 2.5 | X −6.55…−0.95 · Y 4.96…6.04 · Z 19.01…21.53  | Hiển thị lời nhắn, trạng thái (ID 1)                                                       |
| **Servo SG90** (`Suporte Servo`)          | 1.9 × 0.6 × 3.6 | X −0.26…1.64 · Y 6.65…7.20 · Z 7.80…11.40     | Khóa/nhả cửa, PWM 50 Hz, 0°→90° (ID 3)                                                     |
| **Hộp cảm biến** (`Body1`)             | 7.2 × 2.7 × 5.4 | X −15.15…−7.94 · Y 6.18…8.92 · Z 7.97…13.41  | Vỏ bảo vệ `ESP32` và 3 module                                                              |
| **Nắp hộp cảm biến** (`Component939`) | 6.9 × 0.5 × 5.1 | X −14.97…−8.06 · Y 8.87…9.32 · Z 8.13…13.24  | Mặt có cửa sổ cho `MQ-2`, `DS18B20`, `Buzzer`                                          |
| **ESP32-CAM** (bên trong `Body1`)        | 1.9 × 1.2 × 2.8 | X −10.9…−9.0 · Y 7.0…8.2 · Z 8.4…11.2        | Vi điều khiển trung tâm (Wi-Fi, MQTT, ThingSpeak, Telegram)                                  |
| **MQ-2**                                    | 1.6 × 1.5 × 2.4 | X −9.7…−8.1 · Y 8.0…9.5 · Z 8.3…10.7         | Đo gas/khói (ID 2): `SnO₂` nóng, gặp khí khử thì `Rs` giảm, điện áp `A0` tăng |
| **DS18B20**                                 | 1.7 × 0.1 × 1.4 | X −11.9…−10.2 · Y 8.3…8.4 · Z 8.6…10.0       | Đo nhiệt độ qua 1-Wire, pull-up 4.7 kΩ (ID 4)                                               |
| **Buzzer 5V**                               | 0.8 × 1.0 × 0.8 | X −13.3…−12.5 · Y 8.9…9.9 · Z 8.9…9.8        | Còi báo động khi gas vượt ngưỡng (ID 5)                                                  |

**Lưu ý:** `MQ-2` đo và báo khi vượt ngưỡng cấu hình trong firmware. Thân chính của MQ-2 và DS18B20 nằm trong `Body1`, nên số liệu ở bảng là của thân chính.

---

## 4. Lỗ và cổng luồn dây

- **Hai lỗ xuyên mặt trước Ø0.9:** lỗ sau lưng LCD (X −6.0, Z 20.2) cho 4 dây I2C; lỗ sau lưng Keypad (X −9.27, Z 13.6) cho cáp bẹ 7–8 sợi. Linh kiện phía trước che kín cả hai lỗ.
- **Ba cổng luồn dây trên `Body1`**, mỗi cổng có vành cổ góp 0.2 cm để dây không bị sờn mép: **trên** Ø0.9 (dây I2C lên LCD), **phải** Ø1.0 (cáp Keypad và 3 dây servo), **đáy** Ø0.9 (cáp nguồn 5V, tách khỏi các đường tín hiệu).

---

## 5. Trạng thái hiện tại

- **Đã có:** hộp 6 tấm, ô cửa, khe LCD, khe thông khí, vị trí các linh kiện như mục 3.
- **Chưa làm:** cơ cấu khóa then cho servo, bản lề cửa, lỗ thoát âm cho buzzer ngoài vỏ foamex, lỗ luồn đầu dò DS18B20 ra ngoài hộp. Hai lỗ trên vách trái đã được bỏ.
- Các lỗ và cổng trên `Body1`, `Component939` giữ theo thiết kế gốc, **chưa kiểm tra lại** sau khi cụm điện tử lùi 1.0 cm khi tường mỏng đi.
- Timeline có 3 feature lỗi từ trước (`Extrude1`, `Extrude15`, `Extrude16`), chưa xử lý.

---

## 6. Trả lời nhanh khi vấn đáp

1. **Vì sao dùng foamex 5 mm?** Cứng đủ để gắn LCD, keypad và cửa, nhẹ, dễ cắt dán. 3 mm võng ở nhịp 25 cm.
2. **Vì sao đặt điện tử bên trong?** An ninh vật lý và đo đúng không khí trong hộp.
3. **Vì sao khe hút thấp, khe thoát cao?** Đối lưu nhiệt tự nhiên từ cuộn sấy MQ-2 và ESP32.
