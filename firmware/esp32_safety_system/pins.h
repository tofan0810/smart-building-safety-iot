#ifndef PINS_H
#define PINS_H

// ============================================================================
// QUY HOẠCH CHÂN GPIO - ESP32 (ĐẦY ĐỦ 6 THIẾT BỊ NGOẠI VI - 14 CHÂN TÍN HIỆU)
// Đồng bộ từ: firmware/wokwi/SO_DO_CHAN_WOKWI.md
// Lưu ý: Các chân nguồn (5V, 3V3, GND) là chân cấp điện cứng, không khai báo.
//        Tránh các chân Strapping (0, 2, 5, 12, 15).
// ============================================================================

// --- 1. Màn hình LCD 1602 (I2C - địa chỉ 0x27) ---
#define PIN_I2C_SDA     21    // Nối vào chân SDA của LCD 1602
#define PIN_I2C_SCL     22    // Nối vào chân SCL của LCD 1602

// --- 2. Cảm biến khí Gas MQ-2 (Analog - ADC1, an toàn khi bật Wi-Fi) ---
#define PIN_MQ2_ADC     34    // Nối vào chân AOUT của MQ-2 (Input-Only)

// --- 3. Cảm biến nhiệt độ DS18B20 (1-Wire + điện trở kéo 4.7k Ohm lên 3.3V) ---
#define PIN_DS18B20     4     // Nối vào chân DQ (Data) của DS18B20

// --- 4. Còi báo động Buzzer 5V ---
#define PIN_BUZZER      25    // Nối vào chân dương (+) của Buzzer

// --- 5. Động cơ Servo SG90 (Chốt cửa) ---
#define PIN_SERVO       13    // Nối vào chân tín hiệu PWM (dây Cam/Vàng) của Servo

// --- 6. Bàn phím ma trận Keypad 4x4 (8 chân) ---
// 4 chân Hàng (R1, R2, R3, R4) - bên trái bo ESP32
#define PIN_KEYPAD_R1   32
#define PIN_KEYPAD_R2   33
#define PIN_KEYPAD_R3   26
#define PIN_KEYPAD_R4   27

// 4 chân Cột (C1, C2, C3, C4) - bên phải bo ESP32
#define PIN_KEYPAD_C1   19
#define PIN_KEYPAD_C2   18
#define PIN_KEYPAD_C3   17
#define PIN_KEYPAD_C4   16

#endif // PINS_H
