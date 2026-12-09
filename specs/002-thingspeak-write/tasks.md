---
description: "Actionable, dependency-ordered task list for ID 6 (ThingSpeak Cloud Time-Series Write)"
---

# Tasks: ID 6 — ThingSpeak Cloud Time-Series Write

**Input**: Design documents from `/specs/002-thingspeak-write/`  
**Prerequisites**: [plan.md](file:///home/fabcom-cn/smart-building-safety-iot/specs/002-thingspeak-write/plan.md), [spec.md](file:///home/fabcom-cn/smart-building-safety-iot/specs/002-thingspeak-write/spec.md), [constitution.md](file:///home/fabcom-cn/smart-building-safety-iot/.specify/memory/constitution.md)

**Tests**: Manual Node-RED + ThingSpeak Channel verification matrix (TC-1 to TC-5 in `plan.md`).  
**Organization**: Tasks are grouped by user story (US1–US3) with strictly additive changes to `node-red/flows.json` (preserving all of Toàn's existing nodes).

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel (different files, no dependencies)
- **[Story]**: Which user story this task belongs to (`US1`–`US3`)

---

## Phase 1: Setup (Environment & Cloud Prerequisites)

**Purpose**: Define all ThingSpeak and Device ID config keys in `.env.example` so no credentials or endpoints are hardcoded.

- [ ] T001 [P] Append `THINGSPEAK_CHANNEL_ID`, `THINGSPEAK_WRITE_API_KEY`, `THINGSPEAK_READ_API_KEY`, `THINGSPEAK_WRITE_URL`, and `DEVICE_ID` placeholders to `.env.example`
- [X] T002 Create ThingSpeak Channel (`Field 1: Gas (ppm)`, `Field 2: Temperature (C)`, `Field 3: Device ID`) and copy Channel ID + Write/Read API Keys into local gitignored `.env`

---

## Phase 2: User Story 1 — Periodic 60-Second Cloud Upload (Priority: P1) 🎯 MVP

**Goal**: Automatically aggregate `latestGas`, `latestTemp`, and `Device ID` every 60 seconds and send an `HTTP POST` to ThingSpeak (`field1`, `field2`, `field3`).

**Independent Test**: Trigger Gas and Temp values (via Wokwi or Toàn's test inject nodes), wait 60s (or click ID6 inject), and confirm a new row with `field1`, `field2`, `field3`, and `created_at` appears on ThingSpeak.

- [ ] T003 [US1] Append `inject` node (`ID6: Chu ky 60s ThingSpeak`, 60s repeat + manual click) at `y = 720` on tab `e9a320c9f7a9795b` in `node-red/flows.json`
- [ ] T004 [US1] Append `function` node (`ID6: Dong goi ThingSpeak POST`) reading `flow.get("latestGas")`, `flow.get("latestTemp")`, `flow.get("latestDeviceId") || env.get("DEVICE_ID")`, and `env.get("THINGSPEAK_WRITE_API_KEY")` to build the JSON body (`field1`, `field2`, `field3`) in `node-red/flows.json`
- [ ] T005 [US1] Append `http request` node (`ID6: POST ThingSpeak`, `POST`, `ret: "obj"`) wired from `ID6: Dong goi ThingSpeak POST` in `node-red/flows.json`

**Checkpoint**: MVP works — Node-RED uploads Gas, Temperature, and Device ID to ThingSpeak every 60 seconds.

---

## Phase 3: User Story 2 — Safe Handling of Missing Data or API Key (Priority: P2)

**Goal**: Guard against missing/placeholder API keys and empty sensor context while supporting partial sensor uploads (upload whichever valid field is available).

**Independent Test**: Click ID6 inject with missing API key (logs clear error, no HTTP call), with no sensor data yet (yellow `"Waiting for sensor data"` status), and with Gas-only data (uploads `field1` + `field3` cleanly).

- [ ] T006 [US2] Add API key validation (reject empty or placeholder `DAN_WRITE_API_KEY...` with `node.error` + red status) and partial-field guard (skip only when both `latestGas` and `latestTemp` are missing/NaN) inside `ID6: Dong goi ThingSpeak POST` in `node-red/flows.json`

**Checkpoint**: Safe against misconfiguration, startup races, and partial sensor arrivals.

---

## Phase 4: User Story 3 — Manual Trigger & Upload Status Visibility (Priority: P3)

**Goal**: Provide instant visual feedback in Node-RED (green `entry_id` status, yellow `<15s` rate-limit warning, red HTTP error) plus Debug sidebar logging.

**Independent Test**: Click ID6 inject twice within 5 seconds → first shows green `OK entry_id #<id>`, second shows yellow `Rate limited (<15s)` without crashing Node-RED.

- [ ] T007 [US3] Append `function` node (`ID6: Kiem tra ket qua ThingSpeak`) to parse HTTP `200` + `entry_id`, detect rate-limit `0`, set color-coded `node.status(...)`, and output a summary object in `node-red/flows.json`
- [ ] T008 [US3] Append `debug` node (`ID6: Log ThingSpeak`) wired from `ID6: Kiem tra ket qua ThingSpeak` in `node-red/flows.json`

**Checkpoint**: Full upload observability and rate-limit handling verified.

---

## Phase 5: Polish & Validation

**Purpose**: Ensure valid JSON, zero regressions to Toàn's existing flows, and end-to-end verification on ThingSpeak.

- [ ] T009 Validate `node-red/flows.json` with `python3 -m json.tool` and inspect `git diff` to confirm zero modifications to Toàn's existing nodes or wires
- [ ] T010 Run verification cases TC-1 through TC-5 from `specs/002-thingspeak-write/plan.md` in Node-RED and confirm entries appear on ThingSpeak Channel

---

## Dependencies & Execution Order

- **Phase 1 (T001, T002)**: `T001` (`.env.example`) and `T002` (ThingSpeak web setup + `.env`) can run in parallel.
- **Phases 2–4 (T003–T008)**: Sequential additive edits to `node-red/flows.json` (US1 → US2 → US3).
- **Phase 5 (T009–T010)**: JSON & diff audit (`T009`) followed by live ThingSpeak verification (`T010`).

## Implementation Strategy
- **MVP Scope:** Phases 1–2 (`T001`–`T005`) deliver working 60-second ThingSpeak uploads.
- **Full ID 6 Delivery:** Phases 3–5 (`T006`–`T010`) add safety guards, partial-field uploads, rate-limit handling, and live verification.
