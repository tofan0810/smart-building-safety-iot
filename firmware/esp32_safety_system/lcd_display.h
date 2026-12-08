#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

/*
 * ============================================================================
 * MODULE: lcd_display.h (ID 1 - Phu trach: Nguyen Khanh Toan)
 * Nhiem vu: Quan ly toan bo thao tac khoi tao va hien thi chu len man hinh
 *           LCD 1602 thong qua module chuyen doi I2C (chip PCF8574).
 * ============================================================================
 */

#include <Wire.h>               // Thu vien phat tin hieu vat ly chuan I2C (SDA, SCL)
#include <LiquidCrystal_I2C.h>  // Thu vien dieu khien LCD 1602 qua giao tiep I2C

// Khai bao doi tuong LCD: dia chi I2C 0x27 (hex), kich thuoc 16 cot x 2 dong
LiquidCrystal_I2C lcd(0x27, 16, 2);

/*
 * HAM: lcdInit
 * Nhiem vu: Khoi tao bus I2C tren 2 chan GPIO chi dinh, bat man hinh LCD va den nen.
 * Tham so:
 *   - sdaPin: Chan GPIO truyen du lieu noi tiep SDA (vd: 21 tren Wokwi)
 *   - sclPin: Chan GPIO phat xung nhip dong ho SCL (vd: 22 tren Wokwi)
 */
void lcdInit(int sdaPin, int sclPin) {
  Wire.begin(sdaPin, sclPin);   // Gan phan cung I2C vao dung 2 chan SDA va SCL
  lcd.init();                   // Gui chuoi xung khoi dong phan cung chip LCD
  lcd.backlight();              // Bat den nen LED de nhin ro chu
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Dang ket noi..."); // Hien thi trang thai ban dau khi khoi dong
}

/*
 * HAM: lcdShowMessage
 * Nhiem vu: Xoa man hinh cu va in chuoi tin nhan (toi da 32 ky tu) chia deu
 *           ra 2 dong (moi dong 16 ky tu) cua man hinh LCD 1602.
 * Tham so:
 *   - msg: Chuoi ky tu ASCII can hien thi
 */
void lcdShowMessage(const String& msg) {
  lcd.clear();                            // Xoa sach ky tu cu tranh bi dinh duoi chu
  lcd.setCursor(0, 0);                    // Dat con tro tai cot 0, dong 0 (dong thu 1)
  lcd.print(msg.substring(0, 16));        // Cat va in toi da 16 ky tu dau len dong 1

  // Neu chuoi dai hon 16 ky tu thi tu dong ngat phan con lai xuong dong 2
  if (msg.length() > 16) {
    lcd.setCursor(0, 1);                  // Dat con tro tai cot 0, dong 1 (dong thu 2)
    lcd.print(msg.substring(16, 32));     // In 16 ky tu tiep theo (gioi han 32 ky tu)
  }
}

/*
 * HAM: lcdShowTwoLines
 * Nhiem vu: Hien thi ro rang 2 dong doc lap (moi dong toi da 16 ky tu)
 *           phuc vu module Keypad / Emergency (ID 3) dung chung man hinh LCD.
 */
void lcdShowTwoLines(const String& line1, const String& line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1.substring(0, 16));
  if (line2.length() > 0) {
    lcd.setCursor(0, 1);
    lcd.print(line2.substring(0, 16));
  }
}

#endif // LCD_DISPLAY_H
