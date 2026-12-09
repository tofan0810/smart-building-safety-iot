# Feature Specification: ID 6 — ThingSpeak Cloud Time-Series Write

> **Feature ID:** `002-thingspeak-write` (Proposal **ID 6** — Owner: Nguyễn Tiến Cường)  
> **Status:** Draft | **Created:** 2026-12-09  
> **References:** `remote/NHOM1_24127252_24127337_PROPOSAL.pdf` (ID 6), `node-red/flows.json`, `.specify/memory/constitution.md`

---

## 1. Overview
Periodically upload real-time **Gas (MQ-2, ppm)** and **Temperature (DS18B20, °C)** readings from the Node-RED backend to **ThingSpeak Cloud** via `HTTP POST` every **60 seconds**, creating a persistent time-series history that **ID 7 (ThingSpeak Read & Line Chart)** will visualize.

### In Scope
- Periodic 60-second timer (`inject` node) in Node-RED (`node-red/flows.json`).
- Aggregating latest sensor values from Node-RED flow context (`flow.get("latestGas")` and `flow.get("latestTemp")`) without modifying Toàn's existing MQTT or Telegram nodes.
- Reading ThingSpeak credentials and config from `.env` (`THINGSPEAK_WRITE_API_KEY`, `THINGSPEAK_CHANNEL_ID`, `THINGSPEAK_WRITE_URL`).
- Sending `HTTP POST` to ThingSpeak Update API (`field1` = Gas ppm, `field2` = Temperature °C, `field3` = Device / Firmware ID).
- Logging upload success (entry ID) or error status in Node-RED debug/status.

### Out of Scope
- Modifying Toàn's existing `Boc khi Gas`, `Xu ly Nhiet do`, `Cooldown 60s`, or Dashboard Zones A/B/C/D/F.
- Reading ThingSpeak data and rendering the Zone E Line Chart (covered in **ID 7**).
- Direct ESP32 → ThingSpeak HTTP calls (per Proposal p. 5, Node-RED Web Backend aggregates and sends the HTTP POST).

---

## 2. User Stories & Acceptance Criteria

### US-1: Periodic 60-Second Cloud Upload
**As a** building safety administrator,  
**I want** Node-RED to automatically send the latest Gas and Temperature readings to ThingSpeak every 60 seconds,  
**So that** environmental history is preserved in the cloud without hitting ThingSpeak's 15-second free-tier rate limit.

- **AC-1.1:** Given valid `latestGas` and `latestTemp` values exist in flow context and `THINGSPEAK_WRITE_API_KEY` is configured in `.env`, when the 60-second timer fires, Node-RED sends an `HTTP POST` to `https://api.thingspeak.com/update.json` with `api_key`, `field1` (Gas ppm), `field2` (Temperature °C), and `field3` (Device / Firmware ID from `flow.get("latestDeviceId")` or `env.get("DEVICE_ID")`).
- **AC-1.2:** ThingSpeak responds with HTTP `200` and a JSON object containing a positive `entry_id` (not `0`), confirming the data point was stored.

### US-2: Safe Handling of Missing Sensor Data or Missing API Key
**As a** developer running Node-RED before ESP32 connects or before `.env` is filled in,  
**I want** the ThingSpeak write flow to skip empty uploads and report clear errors when credentials are missing,  
**So that** the cloud channel is not polluted with `null`/`NaN` entries and debugging is easy.

- **AC-2.1:** If `THINGSPEAK_WRITE_API_KEY` is missing or still set to a placeholder, the function node logs a clear error via `node.error(...)` and aborts (`return null`) without making an HTTP call.
- **AC-2.2:** If neither `latestGas` nor `latestTemp` has been received yet (`undefined` or `NaN`), the function node skips the upload (`return null`) and updates node status to `"Waiting for sensor data..."`.
- **AC-2.3:** If only one of the two sensors has reported so far, the payload sends only the valid field(s) (or waits until both are available — see Clarification #1).

### US-3: Manual Trigger & Upload Status Visibility
**As a** presenter demoing the project,  
**I want** to manually trigger an immediate upload from the Node-RED editor and see the last upload result,  
**So that** I don't have to wait 60 seconds during testing or grading.

- **AC-3.1:** Clicking the `inject` node button in Node-RED triggers an immediate ThingSpeak upload (subject to ThingSpeak's 15-second minimum interval).
- **AC-3.2:** A status/debug node displays whether the last upload succeeded (with `entry_id` and timestamp) or failed (e.g., rate-limited `0` or HTTP error).

---

## 3. Functional Requirements

| ID | Requirement |
| :--- | :--- |
| **FR-001** | Add `THINGSPEAK_CHANNEL_ID`, `THINGSPEAK_WRITE_API_KEY`, `THINGSPEAK_READ_API_KEY`, `THINGSPEAK_WRITE_URL`, and `DEVICE_ID` placeholders to `.env.example` (loaded automatically by `node-red/start.ps1`). |
| **FR-002** | Use an `inject` node repeating every `60` seconds (plus manual click trigger) on the existing Node-RED tab. |
| **FR-003** | Function node reads `flow.get("latestGas")`, `flow.get("latestTemp")`, optional `flow.get("latestDeviceId")` (falling back to `env.get("DEVICE_ID")`), and `env.get("THINGSPEAK_WRITE_API_KEY")`. |
| **FR-004** | Send `HTTP POST` with `Content-Type: application/json` to `https://api.thingspeak.com/update.json` with body `{ "api_key": "...", "field1": <gas>, "field2": <temp>, "field3": "<device_id>" }`. |
| **FR-005** | Strictly additive in `node-red/flows.json`: zero edits to Toàn's existing nodes or wires. |

---

## 4. Edge Cases
1. **Rate limit (< 15s between manual clicks):** ThingSpeak returns `0` (not an entry object). The response handler must detect `0` and show a `"Rate limited (<15s)"` warning instead of crashing.
2. **ESP32 offline / stale values:** If ESP32 hasn't sent data yet, `latestGas` and `latestTemp` are `undefined` → skip upload cleanly.
3. **Network outage:** HTTP request error is caught cleanly without crashing Node-RED or affecting MQTT/Telegram flows.

---

## 5. Clarifications (Resolved — Step 3)
1. **Partial sensor data:** **Upload whichever valid field(s) are available** (skip only when both `latestGas` and `latestTemp` are `undefined`/`NaN`).
2. **ThingSpeak Channel:** User will set up a new ThingSpeak channel from scratch (setup guide included in `plan.md`).
