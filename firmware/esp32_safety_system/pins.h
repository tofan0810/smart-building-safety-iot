#ifndef PINS_H
#define PINS_H

// ============================================================================
// QUY HOẠCH CHÂN GPIO (Tách biệt giữa Giả lập Wokwi và Phần cứng ESP32-CAM)
// ============================================================================

#ifdef USE_WOKWI
  // --- Chế độ 1: ESP32 DevKit v1 trên Wokwi ---
  #define PIN_I2C_SDA     21
  #define PIN_I2C_SCL     22
  #define PIN_DS18B20     4     // Cần điện trở kéo lên 4.7k Ohm lên 3.3V
  #define PIN_MQ2_ADC     34    // Chân Input-Only (ADC1), an toàn khi bật Wi-Fi
  #define PIN_BUZZER      25
  #define PIN_SERVO       13

  // Keypad 4x4 (hoặc 3x4) - Sẽ điền chi tiết ở Chặng 3
  // Lưu ý: Tránh các chân Strapping (0, 2, 5, 12, 15) nếu không cần thiết
#else
  // --- Chế độ 2: ESP32-CAM Ai-Thinker (Phần cứng thật) ---
  // CẢNH BÁO VẬT LÝ:
  // - GPIO 4 nối với đèn Flash LED công suất lớn.
  // - GPIO 0 dùng để vào chế độ nạp code (Bootloader).
  // - GPIO 1, 3 dùng cho UART0 (TX0, RX0) nạp code & Serial Monitor.
  // - Các chân Camera OV2640 chiếm sẵn phần lớn GPIO; chỉ dùng các chân trống an toàn.
  // - Sẽ đối chiếu & chốt lại toàn bộ ở Chặng 5 trước khi đấu dây thật!
#endif

#endif // PINS_H
