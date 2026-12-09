# Technical Plan: ID 6 — ThingSpeak Cloud Time-Series Write

> **Feature ID:** `002-thingspeak-write` | **Spec:** `specs/002-thingspeak-write/spec.md`  
> **Constitution Check:** Compliant with Principles I–V (strictly additive in `node-red/flows.json`, zero changes to Toàn's existing nodes, all keys/endpoints in `.env.example` / `.env`).

---

## 1. Architecture Overview

```text
[Toan's existing MQTT nodes] ──► flow.set("latestGas") / flow.set("latestTemp")
                                                   │ (read-only via flow.get)
[Inject: Every 60s] ──► [Function: Build ThingSpeak POST] ──► [HTTP Request: POST] ──► [Function: Check Response] ──► [Debug]
```

- **Zero edits** to Toàn's existing nodes or wires in `node-red/flows.json`.
- All credentials & URLs loaded from `.env` via `env.get(...)` (automatically loaded by `node-red/start.ps1`).

---

## 2. File-by-File Design

### 2.1 `.env.example` (Additive Configuration)
Append ThingSpeak configuration variables (ready for both ID 6 Write and ID 7 Read):
```dotenv
# ThingSpeak Cloud (ID 6 - Write & ID 7 - Read)
THINGSPEAK_CHANNEL_ID=DAN_CHANNEL_ID_CUA_BAN_VAO_DAY
THINGSPEAK_WRITE_API_KEY=DAN_WRITE_API_KEY_CUA_BAN_VAO_DAY
THINGSPEAK_READ_API_KEY=DAN_READ_API_KEY_CUA_BAN_VAO_DAY
THINGSPEAK_WRITE_URL=https://api.thingspeak.com/update.json
DEVICE_ID=nhom1_esp32_safety_01
```

### 2.2 `node-red/flows.json` (5 New Additive Nodes on Tab `e9a320c9f7a9795b`)
Place cleanly below existing flows (`y = 700..760`) so nothing overlaps visually in the Node-RED editor:

1. **`inject` — `ID6: Chu ky 60s ThingSpeak`** (`repeat: "60"`, manual click button enabled, `x: 200, y: 720`).
2. **`function` — `ID6: Dong goi ThingSpeak POST`** (`x: 460, y: 720`):
   - Reads `apiKey = env.get("THINGSPEAK_WRITE_API_KEY")` and `url = env.get("THINGSPEAK_WRITE_URL") || "https://api.thingspeak.com/update.json"`.
   - Validates `apiKey` (not empty and not placeholder `"DAN_WRITE_API_KEY..."`); otherwise calls `node.error(...)` + sets red status + `return null`.
   - Reads `gas = flow.get("latestGas")`, `temp = flow.get("latestTemp")`, and `deviceId = flow.get("latestDeviceId") || env.get("DEVICE_ID") || "nhom1_esp32_safety_01"`.
   - Checks numeric validity: `hasGas = (gas !== undefined && !isNaN(Number(gas)))`, `hasTemp = (temp !== undefined && !isNaN(Number(temp)))`.
   - If `!hasGas && !hasTemp`: sets yellow status `"Waiting for sensor data"` and `return null`.
   - Builds JSON body with `api_key`, whichever valid sensor field(s) exist (`field1` = `Number(gas)`, `field2` = `Number(temp)`), and `field3` = `String(deviceId)` (Firmware / Device ID for multi-device support).
   - Sets `msg.url = url`, `msg.headers = { "Content-Type": "application/json" }`, `msg.payload = body`.
3. **`http request` — `ID6: POST ThingSpeak`** (`method: "POST"`, `ret: "obj"`, `x: 730, y: 720`).
4. **`function` — `ID6: Kiem tra ket qua ThingSpeak`** (`x: 980, y: 720`):
   - Checks `msg.statusCode === 200` and `msg.payload && msg.payload.entry_id > 0`:
     - Success: sets green node status `"OK entry_id #<id> (<HH:MM:SS>)"`.
     - Rate-limited (`msg.payload === 0` or `msg.payload === "0"`): sets yellow status `"Rate limited (<15s)"`.
     - Other error: sets red status `"HTTP <statusCode> error"`.
   - Passes a clean summary object to `debug`.
5. **`debug` — `ID6: Log ThingSpeak`** (`x: 1220, y: 720`).

---

## 3. ThingSpeak Channel Setup (From Scratch)
1. Go to [thingspeak.com](https://thingspeak.com) → Sign in / Create a free MathWorks account.
2. Click **Channels → My Channels → New Channel**.
3. Configure:
   - **Name:** `Smart Building Safety System - Nhom 1`
   - **Field 1:** Check the box → `Gas (ppm)`
   - **Field 2:** Check the box → `Temperature (C)`
   - **Field 3:** Check the box → `Device ID`
   - Click **Save Channel**.
4. Open the **API Keys** tab:
   - Copy **Channel ID** (shown at the top of the page).
   - Copy **Write API Key** (for ID 6).
   - Copy **Read API Key** (for ID 7 later).
5. Copy `.env.example` to `.env` in the repo root and paste those 3 values in, then start Node-RED with `.\node-red\start.ps1` (or export `.env` on Linux before running `node-red`).

---

## 4. Verification Matrix
| Test Case | Action | Expected Result |
| :--- | :--- | :--- |
| **TC-1: Missing Key** | Start Node-RED without `THINGSPEAK_WRITE_API_KEY` and click Inject | Red error logged, no HTTP call sent |
| **TC-2: No Sensor Data Yet** | Click Inject before any Gas/Temp MQTT message arrives | Yellow status `"Waiting for sensor data"`, no HTTP call |
| **TC-3: Partial Data** | Click Toàn's `Test JSON Gas 460` only, then click ID6 Inject | HTTP 200, `entry_id > 0`, Field 1 plotted on ThingSpeak |
| **TC-4: Full Data (60s)** | Trigger both Gas and Temp (or Wokwi), wait 60s | HTTP 200, `entry_id > 0`, both Field 1 & Field 2 appear on ThingSpeak channel |
| **TC-5: Rate Limit** | Click ID6 Inject twice within 5 seconds | Yellow status `"Rate limited (<15s)"`, Node-RED stays healthy |
