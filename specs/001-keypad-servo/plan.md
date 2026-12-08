# Technical Plan: ID 3 — Keypad 4x4 & Servo SG90 Smart Door Lock

> **Feature ID:** `001-keypad-servo` | **Spec:** `specs/001-keypad-servo/spec.md`  
> **Constitution Check:** Compliant with Principles I–V (`.specify/memory/constitution.md`)

---

## 1. Architecture Overview
Integrate ID 3 into the existing modular ESP32 firmware and Wokwi simulation without breaking ID 1 (LCD), ID 2 (MQ-2 `MQUnifiedsensor`), ID 4 (DS18B20), or ID 5 (Buzzer).

```text
esp32_safety_system.ino (Coordinator: Wi-Fi, Non-Blocking MQTT, 2s Sensor Loop)
├── lcd_display.h      (ID 1: LCD 1602 I2C + lcdShowTwoLines + lastWebLcdMessage)
├── buzzer_alarm.h     (ID 5: Remote & auto Buzzer)
├── gas_sensor.h       (ID 2: MQ-2 via MQUnifiedsensor)
├── temp_sensor.h      (ID 4: DS18B20 1-Wire)
└── keypad_servo.h     (ID 3: NEW — 4x4 Keypad + Servo SG90 + Non-Blocking State Machine)
```

---

## 2. File-by-File Design

### 2.1 `firmware/esp32_safety_system/config.example.h` (Additive Parameters)
- Keep all existing Wi-Fi, MQTT, and threshold macros untouched (`TOPIC_SECURITY` and `DOOR_PIN_SECRET` already exist).
- Append ID 3 configurable parameters so they are centralized in `config.h` and ready for future Web/MQTT adjustment:
  - `DOOR_MASTER_PIN` (`"9999"`)
  - `DOOR_AUTO_CLOSE_MS` (`5000`)
  - `KEYPAD_MAX_WRONG_TRIES` (`3`)
  - `KEYPAD_LOCK_DURATION_MS` (`30000`)
  - `KEYPAD_IDLE_TIMEOUT_MS` (`4000`)
  - `SERVO_LOCK_ANGLE` (`0`)
  - `SERVO_UNLOCK_ANGLE` (`90`)

### 2.2 `firmware/esp32_safety_system/lcd_display.h`
- Add `lcdShowTwoLines(const String& line1, const String& line2)` so `keypad_servo.h` can display clean 2-line prompts (`"Enter PIN:"` / `"****"`, `"! EMERGENCY !"` / `"GAS LEAK: ..."`, `"KEYPAD LOCKED!"` / `"Wait: 25s"`) without duplicating `LiquidCrystal_I2C` ownership.
- Keep `lcdInit()` and `lcdShowMessage()` backwards-compatible.

### 2.3 `firmware/esp32_safety_system/keypad_servo.h` *(NEW)*
- **Hardware objects:**
  - `Keypad` 4x4 using `PIN_KEYPAD_R1..R4` (`32, 33, 26, 27`) and `PIN_KEYPAD_C1..C4` (`19, 18, 17, 16`).
  - `Servo doorServo` (`ESP32Servo`) on `PIN_SERVO` (`13`), `ESP32PWM::allocateTimer(0)`, `setPeriodHertz(50)`, `write(SERVO_LOCK_ANGLE)` before `attach(PIN_SERVO, 500, 2400)`.
- **Config-driven runtime parameters (Web-adjustable ready):**
  - Provide `#ifndef` fallbacks for all ID 3 config macros (so older local `config.h` files still compile cleanly).
  - Store PINs, lockout duration, max attempts, auto-close delay, and idle timeout in runtime variables initialized from `config.h` (making future MQTT/Web updates trivial via setters).
- **Non-blocking state machine:**
  - Replaces `delay(300)`, `delay(1000)`, `delay(1200)` from `remote/code.ino` with `feedbackActive` + `feedbackUntilMillis` so `loop()` and MQTT never block.
  - States & priority:
    1. `isEmergencyOpen` (highest) — door held at `90°`, ignores 5s auto-lock, displays `! EMERGENCY !`.
    2. `isKeypadLocked` — blocks all PINs (including `MASTER_PIN`) for 30s; any keypress shows `"KEYPAD LOCKED!"` / `"Wait: <N>s"`.
    3. `usingKeypad` — buffers up to 4 digits, `*` clears, `#`/`D` or 4th digit verifies PIN.
    4. Idle — LCD shows `lastWebLcdMessage`.
- **Clean decoupled API:**
  - `void doorInit(const String& userPin, const String& masterPin)`
  - `void doorSetWebMessage(const String& msg)` — saves `lastWebLcdMessage` and displays it immediately only if `!doorIsControllingLcd()`.
  - `bool doorIsControllingLcd()` — returns `usingKeypad || isKeypadLocked || isEmergencyOpen`.
  - `bool doorLoop()` — handles keypad scan, lockout expiry, feedback expiry, 5s auto-lock, and 4s idle restore. Returns `true` on the exact tick a 3-wrong-PIN lockout triggers (so `.ino` publishes to `TOPIC_SECURITY`).
  - `void doorSetEmergency(bool gasDanger, bool tempDanger, int gasPpm, float tempC)` — opens/holds door on hazard, closes & restores Web LCD when hazard clears.

### 2.4 `firmware/esp32_safety_system/esp32_safety_system.ino` (Minimal Additive Hooks Only)
- **Preserve all of Toàn's existing code** (`setup()` Wi-Fi, `reconnectMQTT()`, sensor reads, buzzer auto-alarm, and MQTT topics/payloads remain untouched).
- Add only 5 small hooks:
  1. `#include "keypad_servo.h"`
  2. `doorInit(DOOR_PIN_SECRET, DOOR_MASTER_PIN);` in `setup()` (and `doorSetWebMessage("San sang! (MQTT)");`)
  3. In `mqttCallback()` for `TOPIC_LCD`: call `doorSetWebMessage(msg)` so incoming Web messages respect Keypad/Emergency LCD priority.
  4. In `loop()`: call `if (doorLoop()) { client.publish(TOPIC_SECURITY, "WARNING: Nhap sai PIN 3 lan!"); }`
  5. Inside the 2s sensor block right after Toàn's `bool danger = ...`: call `doorSetEmergency(gasPpm > GAS_THRESHOLD_PPM, tempValid && tempC > TEMP_THRESHOLD_C, gasPpm, tempC);`

### 2.5 Untouched Files (Strictly Preserved)
- `pins.h`, `buzzer_alarm.h`, `gas_sensor.h`, `temp_sensor.h`, `node-red/flows.json` — **zero changes**.
- `lcd_display.h` — existing functions untouched; only append `lcdShowTwoLines(...)`.
- `config.example.h` — existing lines untouched; only add `#define DOOR_MASTER_PIN "9999"`.

### 2.6 Wokwi Parity (`firmware/wokwi/`)
- **`diagram.json`:** Keep all existing parts/wires untouched; only append `wokwi-membrane-keypad` (`kp1`) and `wokwi-servo` (`servo1`) with their connections.
- **`sketch_all_in_one.ino`:** Keep Toàn's existing LCD/Buzzer/Gas/Temp/Wi-Fi/MQTT code intact; only append the ID 3 Keypad+Servo section and the same 5 minimal hooks.

---

## 3. Verification Matrix (Wokwi + Serial Monitor + MQTT)
| Test Case | Action | Expected Result |
| :--- | :--- | :--- |
| **TC-1: User PIN** | Enter `1234` | Servo → `90°`, LCD `"PIN Correct!"` / `"Door Unlocked"`, auto-locks to `0°` after 5s |
| **TC-2: Master PIN** | Enter `9999` | Servo → `90°`, LCD `"MASTER PIN OK!"` / `"Door Unlocked"`, auto-locks after 5s |
| **TC-3: Clear & Idle** | Type `12`, press `*`, type `1`, wait 4s | `*` clears buffer; after 4s idle, LCD restores `lastWebLcdMessage` |
| **TC-4: 3x Wrong Lockout** | Enter `1111` 3 times | LCD `"Locked for 30s!"`, MQTT publishes `"WARNING: Nhap sai PIN 3 lan!"` to `TOPIC_SECURITY`, `9999` blocked during 30s, auto-unlocks after 30s |
| **TC-5: Emergency Override** | Raise Gas > 400 ppm or Temp > 45°C (even during lockout) | Servo immediately → `90°`, LCD `"! EMERGENCY !"`, stays open > 5s; returns to `0°` & restores Web LCD when safe |
| **TC-6: LCD Priority** | Send Web MQTT message to `TOPIC_LCD` while typing PIN | Saved without overwriting PIN screen; appears automatically 4s after typing stops |
| **TC-7: Offline Safety** | Disconnect Wi-Fi/MQTT | Keypad PIN unlock, 5s auto-lock, and emergency auto-unlock still work smoothly |
