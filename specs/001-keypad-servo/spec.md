# Feature Specification: ID 3 — Keypad 4x4 & Servo SG90 Smart Door Lock

> **Feature ID:** `001-keypad-servo` (Proposal **ID 3** — Owner: Nguyễn Tiến Cường)  
> **Status:** Draft | **Created:** 2026-12-08  
> **References:** `remote/NHOM1_24127252_24127337_PROPOSAL.pdf` (ID 3), `remote/code.ino`, `.specify/memory/constitution.md`

---

## 1. Overview
Implement a PIN-controlled automatic door lock using a **4x4 Matrix Keypad** (Input) and **RC Servo 9G SG90 180°** (Output) integrated into the existing ESP32 Smart Building Safety System (`firmware/esp32_safety_system/`) and Wokwi simulation (`firmware/wokwi/`).

### In Scope
- 4-digit `USER_PIN` and `MASTER_PIN` verification on ESP32.
- Servo SG90 lock (`0°`) / unlock (`90°`) control with 5-second automatic re-lock.
- Brute-force lockout: 3 consecutive wrong PIN attempts lock the keypad for 30 seconds.
- Emergency safety override: auto-unlock and hold open at `90°` whenever `Gas > 400 ppm` or `Temp > 45.0 °C`, re-locking automatically when readings return to safe levels.
- Coordinated LCD 1602 display priority between Emergency, Keypad Lockout, Keypad Entry, and Web MQTT messages (ID 1).
- Wokwi simulation support (`diagram.json` + `sketch_all_in_one.ino`).

### Out of Scope
- Changing existing ID 1 (LCD), ID 2 (MQ-2 `MQUnifiedsensor`), ID 4 (DS18B20), ID 5 (Buzzer), or ID 8 (Telegram) contracts.
- ThingSpeak Cloud Write/Read (ID 6 & ID 7 — separate specs).
- Node-RED Dashboard UI redesign for keypad management.

---

## 2. User Stories & Acceptance Criteria

### US-1: Unlock Door with Valid User PIN or Master PIN
**As a** building resident or rescue responder,  
**I want to** enter a 4-digit `USER_PIN` or emergency `MASTER_PIN` on the 4x4 keypad,  
**So that** the door unlocks automatically and re-locks after 5 seconds.

- **AC-1.1:** Given the door is locked (`0°`) and keypad is not locked out, when the user enters the 4-digit `USER_PIN` (auto-submitted on the 4th digit or via `#`/`D`), then the servo rotates to `90°`, LCD displays `"PIN Correct!"` / `"Door Unlocked"`, and `wrongPinCount` resets to `0`.
- **AC-1.2:** Given the user enters `MASTER_PIN`, then the servo rotates to `90°` and LCD displays `"MASTER PIN OK!"` / `"Door Unlocked"`.
- **AC-1.3:** Given the door was unlocked via PIN and no emergency is active, when `5000 ms` have elapsed since unlock, then the servo automatically rotates back to `0°` (Locked).

### US-2: Masked Keypad Entry & LCD Idle Restore
**As a** user entering a PIN at the door,  
**I want** masked input feedback, a clear key, and automatic return to the Web LCD message when idle,  
**So that** my PIN stays private and the door screen stays useful.

- **AC-2.1:** When the user presses digits `'0'`–`'9'` (up to 4 digits), the LCD displays `"Enter PIN:"` on line 1 and masked asterisks (`*`, `**`, `***`, `****`) on line 2.
- **AC-2.2:** When the user presses `'*'`, the buffered PIN clears immediately and LCD displays `"Enter PIN (4d):"`.
- **AC-2.3:** When no key is pressed for `4000 ms` (and neither lockout nor emergency is active), the keypad exits active mode, clears partial input, and restores the last Web MQTT message (`lastWebLcdMessage`) on the LCD.

### US-3: Brute-Force Protection (3 Wrong PINs → 30s Lockout)
**As a** building administrator,  
**I want** the keypad to temporarily lock after 3 consecutive failed attempts,  
**So that** unauthorized users cannot brute-force the door PIN.

- **AC-3.1:** On wrong PIN attempts 1 and 2, LCD shows `"Wrong PIN! (1/3)"` or `"(2/3)"` and `"Try again"`.
- **AC-3.2:** On the 3rd consecutive wrong attempt, the keypad enters locked state for `30000 ms` (`30s`) and displays `"Wrong PIN! (3/3)"` / `"Locked for 30s!"`.
- **AC-3.3:** During the 30s lockout, any keypress displays `"KEYPAD LOCKED!"` / `"Wait: <N>s"` and does not unlock the door.
- **AC-3.4:** After `30000 ms`, the lockout clears automatically (`wrongPinCount = 0`), LCD briefly shows `"Keypad Unlocked"`, and then restores `lastWebLcdMessage`.

### US-4: Emergency Auto-Unlock Override (Safety-First)
**As a** building occupant during a gas leak or fire,  
**I want** the door to unlock automatically and stay open until the hazard clears,  
**So that** occupants can evacuate safely without entering a PIN.

- **AC-4.1:** When `gasPpm > 400` OR `(tempValid && tempC > 45.0)`, the system immediately enters emergency state (`isEmergencyOpen = true`), rotates the servo to `90°`, and displays `"! EMERGENCY !"` with the hazard reason (`"GAS & HIGH TEMP"`, `"GAS LEAK: <n>ppm"`, or `"HIGH TEMP: <t>C"`) on the LCD.
- **AC-4.2:** While `isEmergencyOpen == true`, the 5-second auto-lock timer MUST NOT close the door.
- **AC-4.3:** When both gas and temperature return to safe levels (`gasPpm <= 400` AND `tempC <= 45.0`), `isEmergencyOpen` clears, the servo rotates back to `0°`, and the LCD restores `lastWebLcdMessage`.

### US-5: LCD Priority Coordination with Web MQTT (ID 1)
**As a** user sending messages from the Node-RED Web Dashboard,  
**I want** incoming LCD messages saved without interrupting active PIN entry, lockout, or emergency alerts,  
**So that** critical door UI states are never overwritten.

- **AC-5.1:** When a message arrives on `TOPIC_LCD`, it is always saved to `lastWebLcdMessage`.
- **AC-5.2:** The LCD immediately displays `lastWebLcdMessage` ONLY if `!usingKeypad && !isKeypadLocked && !isEmergencyOpen`. Otherwise, it is shown automatically once the higher-priority state finishes.

---

## 3. Functional Requirements

| ID | Requirement |
| :--- | :--- |
| **FR-001** | Servo SG90 attaches on `PIN_SERVO` (GPIO 13) using `ESP32Servo` (`50 Hz`, `500–2400 µs`), pre-written to `0°` before `attach()` to avoid startup jitter. |
| **FR-002** | 4x4 Keypad scans rows `{PIN_KEYPAD_R1..R4}` (`32, 33, 26, 27`) and cols `{PIN_KEYPAD_C1..C4}` (`19, 18, 17, 16`) via the `Keypad` library. |
| **FR-003** | `DOOR_PIN_SECRET` and `DOOR_MASTER_PIN` are defined in `config.example.h` / `config.h` (default `"1234"` and `"9999"`). |
| **FR-004** | All feedback displays and timers (5s auto-lock, 4s keypad idle, 30s lockout, brief status messages) MUST be non-blocking (`millis()`) so MQTT `client.loop()` and 2s sensor reads are never blocked. |
| **FR-005** | Local Keypad + Servo + Emergency Unlock MUST continue working even if Wi-Fi or MQTT is disconnected (non-blocking Wi-Fi/MQTT reconnect). |
| **FR-006** | Modular code lives in `firmware/esp32_safety_system/keypad_servo.h`, coordinated by `esp32_safety_system.ino`. |
| **FR-007** | Wokwi files (`firmware/wokwi/diagram.json` and `firmware/wokwi/sketch_all_in_one.ino`) include the 4x4 Keypad and Servo SG90 wired to the exact same GPIOs. |

---

## 4. Edge Cases
1. **Emergency triggers while keypad is locked out (30s):** Emergency overrides lockout immediately—door unlocks to `90°` and displays `! EMERGENCY !`.
2. **Emergency triggers while door is already open via PIN:** `isEmergencyOpen` becomes `true`, preventing the 5s auto-lock from closing the door until the hazard clears.
3. **Emergency clears while user is typing PIN:** Door closes to `0°` and LCD restores cleanly without leaving stale text.
4. **Partial PIN typed then abandoned:** After 4s of inactivity, `input_pin` is cleared so the next user starts fresh.
5. **Rapid `#`/`D` press with empty input:** Ignored (does not count as a wrong PIN attempt).

---

## 5. Clarifications (Resolved — Step 3)
1. **Master PIN during 30s lockout:** **Blocked** during the 30s lockout (matches `remote/code.ino`).
2. **MQTT Security Alert (`TOPIC_SECURITY`):** **Enabled** — when 3 consecutive wrong PINs trigger the 30s lockout, ESP32 publishes `"WARNING: Nhap sai PIN 3 lan!"` to `TOPIC_SECURITY` (when MQTT is connected).
