---
description: "Actionable, dependency-ordered task list for ID 3 (Keypad 4x4 & Servo SG90 Smart Door Lock)"
---

# Tasks: ID 3 — Keypad 4x4 & Servo SG90 Smart Door Lock

**Input**: Design documents from `/specs/001-keypad-servo/`  
**Prerequisites**: [plan.md](file:///home/fabcom-cn/smart-building-safety-iot/specs/001-keypad-servo/plan.md), [spec.md](file:///home/fabcom-cn/smart-building-safety-iot/specs/001-keypad-servo/spec.md), [constitution.md](file:///home/fabcom-cn/smart-building-safety-iot/.specify/memory/constitution.md)

**Tests**: Manual Wokwi + Serial Monitor + MQTT verification matrix (no automated unit test harness requested in spec).  
**Organization**: Tasks are grouped by user story (US1–US5) to enable incremental, independently testable delivery while preserving Toàn's existing code.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel (different files, no dependencies)
- **[Story]**: Which user story this task belongs to (`US1`–`US5`)

---

## Phase 1: Setup (Shared Configuration & LCD Helper)

**Purpose**: Centralize all ID 3 tunable parameters in config and add a non-breaking 2-line LCD helper without touching Toàn's existing logic.

- [X] T001 [P] Append ID 3 configurable parameters (`DOOR_MASTER_PIN`, `DOOR_AUTO_CLOSE_MS`, `KEYPAD_MAX_WRONG_TRIES`, `KEYPAD_LOCK_DURATION_MS`, `KEYPAD_IDLE_TIMEOUT_MS`, `SERVO_LOCK_ANGLE`, `SERVO_UNLOCK_ANGLE`) to `firmware/esp32_safety_system/config.example.h`
- [X] T002 [P] Append `lcdShowTwoLines(const String& line1, const String& line2)` helper (keeping `lcdInit` and `lcdShowMessage` unchanged) in `firmware/esp32_safety_system/lcd_display.h`

---

## Phase 2: Foundational (Module Skeleton & Hardware Init)

**Purpose**: Create the standalone `keypad_servo.h` module with `#ifndef` config fallbacks, runtime-adjustable parameter variables, and hardware initialization for Keypad 4x4 + Servo SG90.

**⚠️ CRITICAL**: Must complete before User Story phases.

- [X] T003 Create `firmware/esp32_safety_system/keypad_servo.h` with `#ifndef` fallback defaults, mutable runtime config variables (ready for future Web updates), Keypad 4x4 setup using `PIN_KEYPAD_R1..R4`/`C1..C4`, and `ESP32Servo` `doorInit()` (50 Hz, 500–2400 µs, pre-written to `SERVO_LOCK_ANGLE` before `attach()`)

**Checkpoint**: Foundation ready — `keypad_servo.h` compiles cleanly and initializes hardware without jitter.

---

## Phase 3: User Story 1 — Unlock Door with Valid User PIN or Master PIN (Priority: P1) 🎯 MVP

**Goal**: Verify 4-digit `USER_PIN` or `MASTER_PIN` on Keypad 4x4, rotate Servo SG90 to `90°`, and auto-lock back to `0°` after `DOOR_AUTO_CLOSE_MS` (5s).

**Independent Test**: Enter `1234` or `9999` on Keypad → Servo moves to `90°`, LCD displays `"PIN Correct!"` / `"MASTER PIN OK!"` + `"Door Unlocked"`, and Servo returns to `0°` after 5 seconds.

- [X] T004 [US1] Implement `doorOpen()`, `doorClose()`, PIN verification (`USER_PIN` / `MASTER_PIN`), and non-blocking 5-second auto-lock timer in `firmware/esp32_safety_system/keypad_servo.h`
- [X] T005 [US1] Add minimal additive hooks (`#include "keypad_servo.h"`, `doorInit(...)`, `doorLoop()`) in `firmware/esp32_safety_system/esp32_safety_system.ino`

**Checkpoint**: MVP works — valid User PIN / Master PIN unlocks the door and auto-locks after 5s.

---

## Phase 4: User Story 2 — Masked Keypad Entry & LCD Idle Restore (Priority: P2)

**Goal**: Mask digits with `*` on LCD, clear buffer on `*`, submit on `#`/`D` or 4th digit (ignoring empty `#`/`D`), and restore `lastWebLcdMessage` after `KEYPAD_IDLE_TIMEOUT_MS` (4s) of inactivity using non-blocking `millis()` feedback timers.

**Independent Test**: Type `12` (shows `**`), press `*` (clears to `"Enter PIN (4d):"`), type `1`, wait 4s → LCD restores last Web message and partial input clears.

- [X] T006 [US2] Implement masked digit display, `*` clear key, `#`/`D`/4th-digit submit, non-blocking feedback display timer (`FEEDBACK_DISPLAY_MS`), and 4-second idle timeout restore in `firmware/esp32_safety_system/keypad_servo.h`

**Checkpoint**: Smooth, non-blocking keypad UX with zero `delay()` calls.

---

## Phase 5: User Story 3 — Brute-Force Protection (3 Wrong PINs → 30s Lockout) (Priority: P3)

**Goal**: Lock keypad for `KEYPAD_LOCK_DURATION_MS` (30s) after `KEYPAD_MAX_WRONG_TRIES` (3) consecutive wrong attempts, block all PINs (including `MASTER_PIN`) during lockout, show countdown on keypress, and publish `"WARNING: Nhap sai PIN 3 lan!"` to `TOPIC_SECURITY`.

**Independent Test**: Enter `1111` 3 times → LCD shows `"Locked for 30s!"`, MQTT publishes `"WARNING: Nhap sai PIN 3 lan!"` to `TOPIC_SECURITY`, `9999` is blocked with remaining-seconds countdown, and keypad auto-unlocks after 30s.

- [X] T007 [US3] Implement 3-wrong-attempt counter, 30-second lockout state (blocking `USER_PIN` and `MASTER_PIN`), countdown prompt on keypress, auto-unlock recovery, and lockout trigger return flag in `doorLoop()` inside `firmware/esp32_safety_system/keypad_servo.h`
- [X] T008 [US3] Publish `"WARNING: Nhap sai PIN 3 lan!"` to `TOPIC_SECURITY` when `doorLoop()` returns `true` in `firmware/esp32_safety_system/esp32_safety_system.ino`

**Checkpoint**: Brute-force lockout and MQTT security alert verified end-to-end.

---

## Phase 6: User Story 4 — Emergency Auto-Unlock Override (Safety-First) (Priority: P4)

**Goal**: Immediately unlock Servo to `90°`, display `"! EMERGENCY !"` with hazard cause on LCD, and hold door open (overriding 5s auto-lock and 30s lockout) whenever `Gas > 400 ppm` or `Temp > 45.0 °C`; auto-close to `0°` and restore Web LCD when safe.

**Independent Test**: Push Gas > 400 ppm or Temp > 45°C (even during 30s lockout) → Servo opens to `90°`, stays open > 5s, LCD shows `! EMERGENCY !`; lower readings below thresholds → Servo locks to `0°` and LCD restores Web message.

- [X] T009 [US4] Implement `doorSetEmergency(bool gasDanger, bool tempDanger, int gasPpm, float tempC)` with emergency override priority and safe-recovery re-lock in `firmware/esp32_safety_system/keypad_servo.h`
- [X] T010 [US4] Wire `doorSetEmergency(...)` alongside Toàn's existing `danger` check in the 2-second sensor block of `firmware/esp32_safety_system/esp32_safety_system.ino`

**Checkpoint**: Safety-first emergency unlock verified for Gas, Temp, and dual-hazard conditions.

---

## Phase 7: User Story 5 — LCD Priority Coordination with Web MQTT (Priority: P5)

**Goal**: Save every incoming `TOPIC_LCD` message to `lastWebLcdMessage` without interrupting active Emergency, Lockout, or Keypad Entry screens.

**Independent Test**: Send a Web LCD message while typing a PIN → PIN screen stays intact; 4s after stopping input, the new Web message appears automatically on LCD.

- [X] T011 [US5] Implement `doorIsControllingLcd()` and `doorSetWebMessage(const String& msg)` in `firmware/esp32_safety_system/keypad_servo.h`
- [X] T012 [US5] Route `TOPIC_LCD` callback and initial `"San sang! (MQTT)"` message through `doorSetWebMessage(...)` in `firmware/esp32_safety_system/esp32_safety_system.ino`

**Checkpoint**: All 5 User Stories complete in modular firmware (`firmware/esp32_safety_system/`).

---

## Phase 8: Polish & Wokwi Parity

**Purpose**: Keep Wokwi simulation 100% synchronized with modular firmware and verify all 7 test cases from `plan.md`.

- [X] T013 [P] Append `wokwi-membrane-keypad` (`kp1`) and `wokwi-servo` (`servo1`) with GPIO `32, 33, 26, 27`, `19, 18, 17, 16`, and `13` connections (preserving all existing parts/wires) in `firmware/wokwi/diagram.json`
- [X] T014 [P] Append ID 3 config parameters, Keypad + Servo module code, and minimal hooks (plus `Keypad` and `ESP32Servo` library comments) in `firmware/wokwi/sketch_all_in_one.ino`
- [X] T015 Review `git diff` across all modified files to confirm zero unintended changes to Toàn's existing modules (`pins.h`, `buzzer_alarm.h`, `gas_sensor.h`, `temp_sensor.h`, `node-red/flows.json`)
- [ ] T016 Validate TC-1 through TC-7 from `specs/001-keypad-servo/plan.md` on Wokwi + Serial Monitor + MQTT

---

## Dependencies & Execution Order

- **Phase 1 (T001, T002)**: Parallelizable — different files (`config.example.h` and `lcd_display.h`).
- **Phase 2 (T003)**: Depends on Phase 1 — creates `keypad_servo.h`.
- **Phases 3–7 (T004–T012)**: Sequential incremental additions to `keypad_servo.h` and minimal hooks in `esp32_safety_system.ino` (US1 → US2 → US3 → US4 → US5).
- **Phase 8 (T013, T014)**: Parallelizable — different Wokwi files (`diagram.json` and `sketch_all_in_one.ino`), followed by diff review (T015) and Wokwi validation (T016).

## Implementation Strategy
- **MVP Scope:** Phases 1–3 (`T001`–`T005`) deliver working PIN/Master PIN unlock + 5s auto-lock.
- **Full ID 3 Delivery:** Phases 4–8 (`T006`–`T016`) add masked UX, 30s brute-force lockout + `TOPIC_SECURITY`, emergency auto-unlock, LCD priority, and Wokwi parity.
