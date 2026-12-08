# Smart Building Safety System — Project Constitution

> **Course:** Physics for IT (`PHY00007`) — Group 01 (Nguyễn Khánh Toàn `24127252`, Nguyễn Tiến Cường `24127337`)  
> **Scope:** 8-ID Smart Building Safety System per `NHOM1_24127252_24127337_PROPOSAL.pdf`  
> **Version:** 1.0.0 | **Ratified:** 2026-12-08

---

## Core Engineering Principles

### I. Modular Firmware Architecture & Wokwi Parity
- Every hardware feature MUST live in its own header module under `firmware/esp32_safety_system/` (e.g., `lcd_display.h`, `buzzer_alarm.h`, `gas_sensor.h`, `temp_sensor.h`, `keypad_servo.h`).
- `esp32_safety_system.ino` acts strictly as the coordinator (Wi-Fi, MQTT, module init, and main loop).
- All GPIO assignments MUST be centralized in `firmware/esp32_safety_system/pins.h` (no magic pin numbers scattered in modules).
- Every firmware change MUST keep `firmware/wokwi/sketch_all_in_one.ino` and `firmware/wokwi/diagram.json` in sync so the full system remains testable in Wokwi.

### II. Non-Blocking Execution & Offline Resilience
- Avoid blocking `delay()` in `loop()`; use `millis()` state machines for periodic sensor reads (2s), door auto-lock (5s), LCD idle restore (4s), keypad lockout (30s), and MQTT reconnects.
- Local safety features (gas/temp threshold checks, buzzer auto-alarm, keypad PIN unlock, and emergency door unlock) MUST continue functioning even if Wi-Fi or MQTT is disconnected.

### III. Safety-First Override & LCD Display Priority
- Hazard thresholds are fixed to match the proposal: **Gas > 400 ppm** OR **Temperature > 45.0 °C**.
- During an active hazard, emergency override MUST immediately unlock the door servo (`90°`), trigger the buzzer, display an emergency alert on the LCD, and hold the door open until readings return below thresholds.
- LCD display priority (highest to lowest):
  1. Emergency alert (`isEmergencyOpen`)
  2. Keypad lockout countdown (`isKeypadLocked`)
  3. Active Keypad PIN entry / feedback (`usingKeypad`)
  4. Last Web MQTT message (`lastWebLcdMessage`, restored automatically after 4s of keypad inactivity or when an emergency clears)

### IV. Interface & Contract Compatibility
- Preserve existing working modules and contracts in `main`:
  - `DS18B20` (`temp_sensor.h`), `MQ-2` via `MQUnifiedsensor` (`gas_sensor.h`), `LCD 1602 I2C` (`lcd_display.h`), and `Buzzer` (`buzzer_alarm.h`).
  - MQTT topics defined in `config.example.h` / `config.h` and JSON payloads (`{"gas": <int>}`, `{"temperature": <float>}`) expected by `node-red/flows.json`.
- Servo hardware contract: `ESP32Servo` (`50 Hz`, `500–2400 µs`), `0°` = Locked, `90°` = Unlocked, pre-positioned to `0°` before `attach()` to prevent startup jitter.

### V. Configuration-Driven Parameters, Secret Hygiene & Proposal Traceability
- **No Hardcoded Parameters:** All tunable runtime parameters (PINs, thresholds, timers/durations, retry/attempt limits, servo angles, intervals, and service endpoints) MUST be defined in `config.example.h` / `config.h` (firmware) or `.env.example` / `.env` (Node-RED) and loaded into mutable runtime variables where appropriate so they can be adjusted from the Web in the future.
- **No Unnecessary Rewrites of Teammates' Code:** When adding new features, preserve teammates' existing working modules (`pins.h`, `buzzer_alarm.h`, `gas_sensor.h`, `temp_sensor.h`, `node-red/flows.json`) and use additive hooks or minimal adjustments.
- Never commit real Wi-Fi credentials, PINs, Telegram tokens, or ThingSpeak API keys to tracked files; keep safe placeholders in `config.example.h` and `.env.example`.
- Every feature spec, plan, and task MUST trace directly to an ID in `NHOM1_24127252_24127337_PROPOSAL.pdf` (ID 1–ID 8).

---

## Governance
- This constitution applies to all remaining features (**ID 3**, **ID 6**, **ID 7**) and any bug fixes or hardware migration work.
- Any deviation (e.g., changing pinouts for real hardware or updating MQTT topic prefixes) requires updating both this constitution and `pins.h` / `config.example.h` together.
