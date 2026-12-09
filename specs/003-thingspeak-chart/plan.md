# Technical Plan: ID 7 — ThingSpeak Read API & Zone E Time-Series Line Chart

> **Feature ID:** `003-thingspeak-chart` | **Spec:** `specs/003-thingspeak-chart/spec.md`  
> **Constitution Check:** Compliant with Principles I–V (strictly additive in `node-red/flows.json`, zero changes to Toàn's existing nodes or ID 6 nodes, all parameters/keys in `.env.example` / `.env`).

---

## 1. Architecture Overview

```text
[Inject: Startup + Every 60s] ──┐
                                ├──► [Function: Build Read URL] ──► [HTTP GET ThingSpeak] ──► [Function: Parse Feeds] ──┬──► [ui-template: Zone E Dual-Axis SVG Chart]
[Dashboard Button: Refresh]   ──┘                                                                                       └──► [Debug: ID7 Log]
```

- **Zero edits** to Toàn's existing nodes (Zones A/B/C/D/F) or ID 6 nodes.
- New Dashboard group **Zone E** (`id7_group_chart`) attaches to existing Page 2 (`eb0514361fcc4f9c` — `/analytics`) with `order: 0` so it automatically renders **above** Zone F (`order: 1`).

---

## 2. File-by-File Design

### 2.1 `.env.example` & `.env` (Additive Config)
- Append `THINGSPEAK_READ_RESULTS=60` (so the number of fetched points is configurable without editing code).

### 2.2 `node-red/flows.json` (8 New Additive Nodes on Tab `e9a320c9f7a9795b`, `y = 840..900`)

1. **`ui-group` — `id7_group_chart`**:
   - Name: `VÙNG E — ID 6 & ID 7: Biểu đồ Đường (ThingSpeak Cloud)`
   - Page: `eb0514361fcc4f9c` (`/analytics`), `width: 12`, `order: 0`.
2. **`inject` — `id7_inject_60s`** (`ID7: Doc ThingSpeak 60s`):
   - `once: true`, `onceDelay: 2`, `repeat: "60"`, manual click enabled (`x: 210, y: 840`).
3. **`ui-button` — `id7_btn_refresh`** (`ID7: Nut Lam moi Bieu do`):
   - Placed in `id7_group_chart` (`order: 1`, `width: 3`), label `"🔄 Làm mới dữ liệu ThingSpeak"` (`x: 210, y: 900`).
4. **`function` — `id7_build_get`** (`ID7: Tao URL ThingSpeak GET`, `x: 490, y: 860`):
   - Reads `channelId = env.get("THINGSPEAK_CHANNEL_ID")`, `readKey = env.get("THINGSPEAK_READ_API_KEY")`, and `results = Number(env.get("THINGSPEAK_READ_RESULTS")) || 60`.
   - Validates `channelId` and `readKey` (not empty or `"DAN_..."`); otherwise logs `node.error(...)` + red status + `return null`.
   - Builds `msg.url = https://api.thingspeak.com/channels/${channelId}/feeds.json?api_key=${readKey}&results=${results}`.
5. **`http request` — `id7_http_get`** (`ID7: GET ThingSpeak`, `method: "GET"`, `ret: "obj"`, `x: 760, y: 860`).
6. **`function` — `id7_parse_feeds`** (`ID7: Xu ly Du lieu Bieu do`, `x: 1030, y: 860`):
   - Checks `msg.statusCode === 200` and `Array.isArray(msg.payload?.feeds)`.
   - Converts each feed item to `{ time: "HH:MM", fullTime: "HH:MM:SS", gas: Number|null, temp: Number|null }` using `Asia/Ho_Chi_Minh` (`UTC+7`).
   - Computes summary stats (`count`, `latestGas`, `latestTemp`, `syncedAt`, `gasThreshold: 400`).
   - Sets green node status `"OK (<count> diem @ <HH:MM:SS>)"` or red status on error.
7. **`ui-template` — `id7_chart_template`** (`ID7: Bieu do Dual-Axis Gas & Nhiet do`, `x: 1320, y: 840`):
   - Placed in `id7_group_chart` (`order: 2`, `width: 12`, `height: 6`).
   - Vue 3 template (Dashboard 2.0 native) rendering a clean, responsive **self-contained SVG dual-axis Line Chart** matching Proposal Hình 6:
     - Left Y-axis: **Gas (0–600+ ppm)** — solid red line (`#dc2626`) + dashed red horizontal threshold line at **400 ppm** (`NGƯỠNG BÁO ĐỘNG GAS 400 PPM`).
     - Right Y-axis: **Temperature (0–60 °C)** — dashed blue line (`#0284c7`).
     - Legend, point count, "Last synced" badge, hover tooltip showing `HH:MM:SS`, Gas (ppm), and Temp (°C), and friendly empty-state message when `points.length === 0`.
8. **`debug` — `id7_debug_log`** (`ID7: Log Doc ThingSpeak`, `x: 1300, y: 900`).

---

## 3. Verification Matrix
| Test Case | Action | Expected Result |
| :--- | :--- | :--- |
| **TC-1: Startup & 60s Poll** | Deploy Node-RED with valid `.env` | Auto-fetches after 2s, green status `OK (<N> diem)`, refreshes every 60s |
| **TC-2: Empty Channel** | Query channel with 0 entries | Chart shows friendly `"Chưa có dữ liệu lịch sử trên ThingSpeak"` state (no errors) |
| **TC-3: Dual-Axis Render** | Upload 2+ points via ID 6, click Refresh | Zone E renders at top of `/dashboard/analytics` with red Gas line (left axis), blue dashed Temp line (right axis), and 400 ppm threshold line |
| **TC-4: Manual Refresh** | Click `"🔄 Làm mới dữ liệu ThingSpeak"` on Dashboard | Immediately pulls latest points and updates "Last synced" timestamp |
| **TC-5: Missing Key Guard** | Remove `THINGSPEAK_CHANNEL_ID` or `THINGSPEAK_READ_API_KEY` | Red error status in editor, no unhandled exception |
