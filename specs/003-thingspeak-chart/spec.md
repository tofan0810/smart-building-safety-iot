# Feature Specification: ID 7 — ThingSpeak Read API & Zone E Time-Series Line Chart

> **Feature ID:** `003-thingspeak-chart` (Proposal **ID 7** — Owner: Nguyễn Tiến Cường)  
> **Status:** Draft | **Created:** 2026-12-09  
> **References:** `remote/NHOM1_24127252_24127337_PROPOSAL.pdf` (ID 7, Hình 6 p. 11), `node-red/flows.json`, `.specify/memory/constitution.md`

---

## 1. Overview
Fetch the latest **60 time-series records** (60 minutes at 60-second intervals) from **ThingSpeak Cloud** via `HTTP GET` in Node-RED and visualize both **Gas concentration (ppm — Field 1)** and **Temperature (°C — Field 2)** simultaneously on a **dual-axis Line Chart** in **Zone E** of the `/analytics` Dashboard page (`Biểu đồ ThingSpeak & Nhật ký Cảnh báo`).

### In Scope
- Periodic 60-second `HTTP GET` (+ initial load on startup + manual Refresh button) to ThingSpeak Read API:
  `https://api.thingspeak.com/channels/<THINGSPEAK_CHANNEL_ID>/feeds.json?api_key=<THINGSPEAK_READ_API_KEY>&results=<THINGSPEAK_READ_RESULTS>`
- All config values read from `.env` (`THINGSPEAK_CHANNEL_ID`, `THINGSPEAK_READ_API_KEY`, `THINGSPEAK_READ_RESULTS` defaulting to `60`).
- Parsing `feeds[]` JSON into clean time-series points with Vietnam local time (`UTC+7`, `HH:MM:SS` / `HH:MM`), `gas` (`field1`), and `temp` (`field2`).
- Adding **Zone E** (`ui-group` on existing page `eb0514361fcc4f9c`, placed above Zone F) with a dual-axis Line Chart matching Proposal Hình 6:
  - Left Y-axis: **Gas (ppm)** (red line) + horizontal **400 ppm danger threshold** marker.
  - Right Y-axis: **Temperature (°C)** (blue dashed line).
  - Empty-state / loading / error message handling when no ThingSpeak entries exist yet.
- Strictly additive in `node-red/flows.json` (zero modifications to Toàn's existing nodes or Zone F).

### Out of Scope
- Modifying Toàn's existing Zones A/B/C/D/F, MQTT nodes, or Telegram alert logic.
- Modifying ID 6 ThingSpeak Write nodes.
- Historical date-range picker beyond the latest `results=60` points.

---

## 2. User Stories & Acceptance Criteria

### US-1: Automatic 60-Second ThingSpeak Read & Parse
**As a** building safety administrator,  
**I want** Node-RED to automatically query ThingSpeak's Read API every 60 seconds (and once on startup) for the latest 60 entries,  
**So that** the analytics chart stays continuously up to date with cloud history.

- **AC-1.1:** Given `THINGSPEAK_CHANNEL_ID` and `THINGSPEAK_READ_API_KEY` are set in `.env`, when the timer fires (on startup + every 60s), Node-RED sends `HTTP GET` to `https://api.thingspeak.com/channels/{id}/feeds.json?api_key={key}&results=60`.
- **AC-1.2:** Node-RED parses `msg.payload.feeds` into ordered arrays of local timestamps (`UTC+7`), numeric Gas values (`field1`), and numeric Temp values (`field2`).
- **AC-1.3:** If `THINGSPEAK_CHANNEL_ID` or `THINGSPEAK_READ_API_KEY` is missing/placeholder, the function logs a clear `node.error(...)` with red status and aborts without calling ThingSpeak.

### US-2: Dual-Axis Time-Series Line Chart in Zone E (Proposal Hình 6)
**As a** user viewing the `/analytics` Dashboard page,  
**I want** to see Gas (ppm) and Temperature (°C) plotted together on a dual-axis Line Chart with a 400 ppm danger threshold line,  
**So that** I can spot rising gas or heat trends over the last 60 minutes at a glance.

- **AC-2.1:** Zone E appears at the top of `/dashboard/analytics` (above Zone F Incident Log).
- **AC-2.2:** The chart plots Gas (ppm) on the left Y-axis (red solid line) and Temperature (°C) on the right Y-axis (blue dashed line), with a visible `400 ppm` danger threshold line.
- **AC-2.3:** Hovering/tapping any point shows its exact timestamp (`HH:MM:SS`), Gas (ppm), and Temperature (°C).
- **AC-2.4:** When the ThingSpeak channel has 0 entries yet, the chart displays a friendly `"Chưa có dữ liệu lịch sử trên ThingSpeak"` state instead of crashing.

### US-3: Manual Refresh & Sync Status
**As a** presenter or operator,  
**I want** a manual "Làm mới dữ liệu" (Refresh) button in Zone E and a "Last synced" timestamp,  
**So that** I can immediately pull fresh data after an ID 6 upload during the demo.

- **AC-3.1:** Clicking the Refresh button triggers an immediate ThingSpeak `HTTP GET` and updates the chart + "Last synced" timestamp.

---

## 3. Functional Requirements

| ID | Requirement |
| :--- | :--- |
| **FR-001** | Add `THINGSPEAK_READ_RESULTS=60` to `.env.example` and `.env` (all tunable parameters in config). |
| **FR-002** | Add a new `ui-group` (`VÙNG E — ID 6 & ID 7: Biểu đồ Đường (ThingSpeak Cloud)`) on existing page `eb0514361fcc4f9c` with `width: 12`, `order: 0` (so it renders above Zone F without editing Zone F). |
| **FR-003** | Add additive Node-RED flow at `y = 840`: `inject` (once + every 60s) + Dashboard `ui-button` (Refresh) → `function` (Build Read URL from `.env`) → `http request` (`GET`, `ret: "obj"`) → `function` (Parse `feeds[]` + UTC+7 formatting + status) → `ui-template` (Dual-axis SVG/Chart widget in Zone E) + `debug`. |
| **FR-004** | Zero external CDN dependency required (or graceful pure-SVG chart rendering inside `ui-template`) so the chart ALWAYS renders reliably even if Chart.js CDN is slow/blocked. |
| **FR-005** | Strictly additive in `node-red/flows.json`: zero edits to Toàn's nodes or ID 6 nodes. |

---

## 4. Clarifications (Resolved — Step 3)
1. **Device ID Filter:** **Dropped** for the course defense scope (focus cleanly on Field 1 = Gas and Field 2 = Temperature per Proposal Hình 6).
2. **Chart Rendering:** **Self-contained SVG dual-axis chart** inside `ui-template` (zero external CDN dependency, instant rendering in Dashboard 2.0).
