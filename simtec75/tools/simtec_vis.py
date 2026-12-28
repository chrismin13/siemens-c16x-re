#!/usr/bin/env python3
"""Simtec 75 (O758301C + SA58300A) Interactive Torque-Path Simulator & Drive Trace Visualizer.

Reads the real factory calibration binaries (SA58300A, VA58301A, WA58300A) and an optional
decoded `ecu_log.py drive-diag` `.jsonl` trace, auto-detects maneuvers (lift-offs, slow rolls,
downshift blips, clutch-in coast-downs / idle dips), and writes a self-contained offline HTML
visualizer with:
  1. Pedal Maps & Level-2 Monitor Safety Ceiling explorer (interactive RPM + custom curve builder)
  2. Exact 10 ms Load-Change Damping simulator (FUN_0d1538) for step/jab/lift-off/blip maneuvers
  3. Real Drive Trace Analyzer & What-If Replay

Usage:
    python3 -m tools.simtec_vis --trace traces/2026-12-07_ecu/diag1.jsonl \
        --out ecu/simtec75/re/torque_visualizer.html
"""
import argparse
import json
import struct
from pathlib import Path

from . import simtec_maps as sm

SPS_DIR = Path(__file__).resolve().parent.parent / "sps"


def load_cal_map(cal_bytes: bytes, kind: str, desc_v: int):
    old = sm.CAL
    sm.CAL = cal_bytes
    try:
        return sm.load(kind, desc_v)
    finally:
        sm.CAL = old


def extract_pedal_map(cal_bytes: bytes, desc_v: int) -> dict:
    _, xa, ya, data = load_cal_map(cal_bytes, "w2", desc_v)
    return {
        "rpm": xa,
        "ped_pct": [round(y * 100.0 / 255.0, 2) for y in ya],
        "ped_raw": ya,
        "z": [[round(v * 100.0 / 65535.0, 2) for v in row] for row in data],
    }


def extract_l2_pedal_map(cal_bytes: bytes) -> dict:
    # Manual L2 monitor pedal map: rows 0x7E613 (x32 rpm), cols 0x7E61C (0..255), data 0x7E75C (128=100%)
    n_r = cal_bytes[0xE613]
    rpm_ax = [b * 32 for b in cal_bytes[0xE614:0xE614 + n_r]]
    n_p = cal_bytes[0xE61C]
    ped_raw = list(cal_bytes[0xE61D:0xE61D + n_p])
    ped_pct = [round(b * 100.0 / 255.0, 2) for b in ped_raw]
    z = []
    for i in range(n_r):
        row = cal_bytes[0xE75C + i * n_p:0xE75C + (i + 1) * n_p]
        z.append([round(b * 100.0 / 128.0, 2) for b in row])
    return {"rpm": rpm_ax, "ped_raw": ped_raw, "ped_pct": ped_pct, "z": z}


def extract_damping_tables(cal_bytes: bytes) -> dict:
    def b2(d):
        _, xa, ya, data = load_cal_map(cal_bytes, "b2", d)
        return {"x": xa, "y": ya, "z": data}

    def wb1_s(d):
        _, xa, _, data = load_cal_map(cal_bytes, "wb1", d)
        return {"rpm": [x * 32 for x in xa], "v": [v - 32768 for v in data]}

    def bw1_s(d):
        _, xa, _, data = load_cal_map(cal_bytes, "bw1", d)
        return {"x": [x - 32768 for x in xa], "v": data}

    return {
        "z_in_lo": wb1_s(0x9241C),
        "z_in_hi": wb1_s(0x92424),
        "z_out_lo": wb1_s(0x9242C),
        "z_out_hi": wb1_s(0x92434),
        "rate_fac": bw1_s(0x92444),
        "gap_fac": bw1_s(0x9244C),
        "ped_fac1": b2(0x92344),
        "ped_fac2": b2(0x92350),
        "ped_fac3": b2(0x9235C),
        "tipin_z1": b2(0x922D8),
        "tipin_z2": b2(0x922E4),
        "tipin_z3": b2(0x922F0),
        "sport_z1": b2(0x92454),
        "sport_z2": b2(0x92460),
        "sport_z3": b2(0x9246C),
        "tipout_z1": b2(0x92368),
        "tipout_z2": b2(0x92374),
        "tipout_z3": b2(0x92380),
        "cal_808": struct.unpack_from("<H", cal_bytes, 0x808)[0],
        "cal_3e0": cal_bytes[0x3E0],
    }


def load_trace(path: Path | None) -> tuple[list[dict], list[dict]]:
    if not path or not path.exists():
        return [], []
    rows = []
    markers = []
    with path.open() as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            try:
                obj = json.loads(line)
            except json.JSONDecodeError:
                continue
            if "mark" in obj:
                markers.append(obj)
            elif "dt" in obj and "rpm" in obj:
                rows.append(obj)
    events = detect_events(rows, markers)
    return rows, events


def detect_events(rows: list[dict], markers: list[dict]) -> list[dict]:
    """Auto-detect driveability maneuvers from a decoded diag1.jsonl stream."""
    events: list[dict] = []
    for m in markers:
        events.append({"kind": "mark", "dt": m["dt"], "label": f"Mark: {m['mark']}"})

    def add_event(kind: str, dt: float, label: str, min_gap: float = 4.0):
        for e in reversed(events):
            if e["kind"] == kind and abs(e["dt"] - dt) < min_gap:
                return
        events.append({"kind": kind, "dt": round(dt, 2), "label": label})

    for i in range(1, len(rows)):
        p0, p1 = rows[i - 1], rows[i]
        dt = p1["dt"]
        ped0, ped1 = p0.get("ped_pos_pct", 0.0), p1.get("ped_pos_pct", 0.0)
        rpm0, rpm1 = p0.get("rpm", 0), p1.get("rpm", 0)
        spd = p1.get("speed_kmh", 0)
        g = p1.get("gear", 0)
        cl = p1.get("clutch", False)

        # 1. Lift-off: pedal drops sharply from >6% to <=1% while moving
        if ped0 >= 6.0 and ped1 <= 1.2 and spd >= 5:
            add_event("liftoff", dt, f"Lift-off {ped0:.0f}%→{ped1:.0f}% ({spd} km/h G{g})", 3.5)
        # 2. Slow roll vs low-rpm pull: speed 3..14 km/h, pedal > 1%, rpm 650..1600
        if 3 <= spd <= 14 and ped1 >= 1.5 and 650 <= rpm1 <= 1650 and not cl:
            add_event("roll", dt, f"Slow roll {spd} km/h {rpm1}rpm ped={ped1:.1f}%", 6.0)
        # 3. Standstill pull-away: speed <= 2 km/h, pedal > 1%, rpm >= 650
        if spd <= 2 and ped1 >= 1.5 and rpm1 >= 650 and p0.get("ped_pos_pct", 0) <= 0.5:
            add_event("standstill", dt, f"Pull-away {rpm1}rpm ped={ped1:.1f}%", 6.0)
        # 4. Downshift blip: clutch pressed + pedal spike
        if cl and ped1 >= 4.0 and spd >= 8:
            add_event("blip", dt, f"Clutch blip {ped1:.0f}% @ {rpm1}rpm ({spd} km/h)", 3.0)
        # 5. Idle dip / clutch-in coast: rpm below idle_target - 80 while running
        itgt = p1.get("idle_target", 780)
        if 200 < rpm1 < itgt - 80:
            add_event("dip", dt, f"RPM dip {rpm1} vs tgt {itgt} ({spd} km/h)", 5.0)
        # 6. Clutch-in coast-down: clutch pressed, pedal 0, rpm falling from >1300
        if cl and ped1 <= 0.5 and rpm0 > 1300 and rpm1 < rpm0 - 150:
            add_event("coast", dt, f"Clutch coast {rpm0}→{rpm1}rpm ({spd} km/h)", 6.0)

    events.sort(key=lambda e: e["dt"])
    return events


HTML_TEMPLATE = r"""<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8" />
<meta name="viewport" content="width=device-width, initial-scale=1" />
<title>Simtec 75 (Z16XER) Torque-Path Simulator &amp; Drive Visualizer</title>
<style>
  :root {
    --panel: var(--card, #171c26);
    --panel2: var(--secondary, #1e2533);
    --bdr: var(--border, #2a3346);
    --txt: var(--foreground, #e6ecf5);
    --mut: var(--muted-foreground, #93a1b8);
    --acc: var(--primary, #4ea1ff);
    --grn: var(--success, #3ddc97);
    --amb: var(--warning, #ffb84d);
    --redc: var(--destructive, #ff5c6c);
    --purp: var(--chart-4, #b388ff);
    --cyn: var(--chart-2, #38d9e9);
    --rad: var(--radius, 8px);
  }
  * { box-sizing: border-box; }
  body { margin: 0; font-family: var(--font-sans, system-ui, -apple-system, Segoe UI, Roboto, sans-serif);
         color: var(--txt); font-size: 13px; line-height: 1.4; }
  .topbar { display: flex; flex-wrap: wrap; align-items: center; justify-content: space-between;
            gap: 8px; margin-bottom: 12px; }
  .tabs { display: flex; flex-wrap: wrap; gap: 6px; }
  .tab { background: var(--panel2); color: var(--mut); border: 1px solid var(--bdr);
         padding: 6px 12px; border-radius: var(--rad); cursor: pointer; font-weight: 500; font-size: 12px; }
  .tab.active { background: var(--acc); color: var(--primary-foreground, #08101c); border-color: var(--acc); }
  .view { display: none; }
  .view.active { display: block; }
  .grid { display: grid; grid-template-columns: 260px 1fr; gap: 12px; align-items: start; }
  @media (max-width: 700px) { .grid { grid-template-columns: 1fr; } }
  .card { background: var(--panel); border: 1px solid var(--bdr); border-radius: var(--rad); padding: 14px; }
  .card h2 { margin: 0 0 8px; font-size: 13px; color: var(--txt); }
  .ctrl { margin-bottom: 9px; }
  .ctrl label { display: flex; justify-content: space-between; font-size: 11px; color: var(--mut); margin-bottom: 2px; }
  .ctrl label span { color: var(--txt); font-family: var(--font-mono, ui-monospace, monospace); }
  input[type=range] { width: 100%; accent-color: var(--acc); }
  .btnrow { display: flex; flex-wrap: wrap; gap: 4px; margin-bottom: 8px; }
  .btn { background: var(--panel2); color: var(--txt); border: 1px solid var(--bdr);
         padding: 4px 8px; border-radius: 5px; cursor: pointer; font-size: 11px; }
  .btn:hover { border-color: var(--acc); }
  .btn.active { background: var(--acc); color: var(--primary-foreground, #08101c); border-color: var(--acc); }
  .badge { display: inline-block; padding: 4px 8px; border-radius: 5px; font-size: 11px; font-weight: 600; }
  .badge.ok { background: rgba(61,220,151,0.16); color: var(--grn); border: 1px solid rgba(61,220,151,0.4); }
  .badge.warn { background: rgba(255,184,77,0.16); color: var(--amb); border: 1px solid rgba(255,184,77,0.4); }
  .badge.bad { background: rgba(255,92,108,0.16); color: var(--redc); border: 1px solid rgba(255,92,108,0.4); }
  canvas { width: 100%; display: block; background: #0c0f15; border-radius: 6px; border: 1px solid var(--bdr); }
  .legend { display: flex; flex-wrap: wrap; gap: 10px; margin: 6px 0 4px; font-size: 11px; color: var(--mut); }
  .legend span { display: inline-flex; align-items: center; gap: 5px; }
  .dot { width: 11px; height: 3px; display: inline-block; border-radius: 2px; }
  .metrics { display: grid; grid-template-columns: repeat(auto-fit, minmax(120px, 1fr)); gap: 6px; margin-top: 8px; }
  .metric { background: var(--panel2); border: 1px solid var(--bdr); border-radius: 6px; padding: 6px 8px; }
  .metric .k { font-size: 10px; color: var(--mut); }
  .metric .v { font-size: 13px; font-weight: 600; font-family: var(--font-mono, ui-monospace, monospace); margin-top: 2px; }
  .events { max-height: 240px; overflow-y: auto; display: flex; flex-direction: column; gap: 4px; }
  .ev { text-align: left; background: var(--panel2); border: 1px solid var(--bdr); color: var(--txt);
        padding: 5px 7px; border-radius: 5px; cursor: pointer; font-size: 11px; display: flex; justify-content: space-between; gap: 6px; }
  .ev:hover { border-color: var(--acc); }
  .ev .t { color: var(--mut); font-family: var(--font-mono, ui-monospace, monospace); }
  .ev.liftoff { border-left: 3px solid var(--redc); }
  .ev.roll { border-left: 3px solid var(--amb); }
  .ev.standstill { border-left: 3px solid var(--grn); }
  .ev.blip { border-left: 3px solid var(--purp); }
  .ev.dip { border-left: 3px solid var(--redc); }
  .ev.coast { border-left: 3px solid var(--cyn); }
  .note { font-size: 11px; color: var(--mut); margin-top: 6px; }
</style>
</head>
<body>
<div class="topbar">
  <div class="tabs">
    <button class="tab active" data-tab="pedal">1. Pedal Maps &amp; L2 Monitor</button>
    <button class="tab" data-tab="damp">2. Damping Simulator (10 ms)</button>
    <button class="tab" data-tab="trace">3. Real Drive Trace &amp; What-If</button>
  </div>
</div>
<main>
  <!-- TAB 1: PEDAL MAPS -->
  <section id="view-pedal" class="view active">
    <div class="grid">
      <div class="card">
        <h2>RPM &amp; Custom Curve</h2>
        <div class="ctrl">
          <label>Engine Speed (RPM) <span id="lbl-rpm">1000 rpm</span></label>
          <input id="sl-rpm" type="range" min="400" max="6000" step="50" value="1000" />
        </div>
        <div class="btnrow" id="rpm-presets">
          <button class="btn" data-rpm="600">600</button>
          <button class="btn" data-rpm="800">800</button>
          <button class="btn active" data-rpm="1000">1000</button>
          <button class="btn" data-rpm="1200">1200</button>
          <button class="btn" data-rpm="2000">2000</button>
          <button class="btn" data-rpm="3200">3200</button>
          <button class="btn" data-rpm="4800">4800</button>
        </div>
        <hr style="border:0;border-top:1px solid var(--border);margin:12px 0;">
        <h2>Custom Unified Pedal Map</h2>
        <div class="ctrl">
          <label>Low-RPM floor @ 600 rpm <span id="lbl-floor">28%</span></label>
          <input id="sl-floor" type="range" min="0" max="50" step="1" value="28" />
        </div>
        <div class="ctrl">
          <label>Curve exponent (1=linear) <span id="lbl-gamma">0.95</span></label>
          <input id="sl-gamma" type="range" min="0.50" max="1.60" step="0.05" value="0.95" />
        </div>
        <div class="ctrl">
          <label>Reach 100% torque at pedal % <span id="lbl-full">75%</span></label>
          <input id="sl-full" type="range" min="35" max="100" step="5" value="75" />
        </div>
        <div class="ctrl">
          <label>High-RPM taper (4800+ rpm) <span id="lbl-taper">30%</span></label>
          <input id="sl-taper" type="range" min="0" max="45" step="1" value="30" />
        </div>
        <div class="btnrow">
          <button class="btn" id="preset-gm2010">Preset: GM 2010 feel</button>
          <button class="btn" id="preset-cable">Preset: Japanese linear</button>
        </div>
        <div id="l2-badge" class="badge ok">Checking Level-2 monitor...</div>
        <div class="note" id="l2-detail"></div>
      </div>
      <div class="card">
        <h2>Driver Demand % vs. Accelerator Pedal % (at selected RPM)</h2>
        <canvas id="cv-pedal" width="960" height="440"></canvas>
        <div class="legend">
          <span><i class="dot" style="background:#ffb84d"></i>SA58300A Standstill (0xAD00, &lt;3 km/h)</span>
          <span><i class="dot" style="background:#4ea1ff"></i>SA58300A Moving (0xB300, &gt;7 km/h)</span>
          <span><i class="dot" style="background:#b388ff"></i>SA58300A Sport Moving (0xC200)</span>
          <span><i class="dot" style="background:#38d9e9"></i>VA58301A GM 2010 Moving (low-rpm floor)</span>
          <span><i class="dot" style="background:#3ddc97;height:4px"></i>Custom Unified Curve</span>
          <span><i class="dot" style="background:#ff5c6c"></i>Level-2 Monitor Ceiling (0x7E75C)</span>
        </div>
        <div class="metrics" id="pedal-metrics"></div>
      </div>
    </div>
  </section>

  <!-- TAB 2: DAMPING SIMULATOR -->
  <section id="view-damp" class="view">
    <div class="grid">
      <div class="card">
        <h2>Maneuver &amp; Operating Point</h2>
        <div class="btnrow" id="maneuver-btns">
          <button class="btn active" data-m="gentle">Gentle 12% press</button>
          <button class="btn" data-m="jab">Jab then settle</button>
          <button class="btn" data-m="liftoff">Hard lift-off (earthquake)</button>
          <button class="btn" data-m="blip">Downshift blip</button>
          <button class="btn" data-m="slowroll">Slow roll 10% @ 900rpm</button>
        </div>
        <div class="ctrl">
          <label>Gear <span id="lbl-gear">2nd</span></label>
          <input id="sl-gear" type="range" min="0" max="5" step="1" value="2" />
        </div>
        <div class="ctrl">
          <label>RPM <span id="lbl-drpm">1600 rpm</span></label>
          <input id="sl-drpm" type="range" min="800" max="4000" step="100" value="1600" />
        </div>
        <hr style="border:0;border-top:1px solid var(--border);margin:12px 0;">
        <h2>Custom Uniform Damping (10 ms passes)</h2>
        <div class="ctrl">
          <label>Tip-in Zone 2 (lash) passes <span id="lbl-iz2">8 (80 ms)</span></label>
          <input id="sl-iz2" type="range" min="0" max="30" step="1" value="8" />
        </div>
        <div class="ctrl">
          <label>Tip-in Zone 3 (main) passes <span id="lbl-iz3">20 (200 ms)</span></label>
          <input id="sl-iz3" type="range" min="0" max="120" step="2" value="20" />
        </div>
        <div class="ctrl">
          <label>Tip-out Zone 3 (lift-off) passes <span id="lbl-oz3">15 (150 ms)</span></label>
          <input id="sl-oz3" type="range" min="0" max="60" step="1" value="15" />
        </div>
        <div class="ctrl">
          <label>Tip-out Zone 2 (lash) passes <span id="lbl-oz2">10 (100 ms)</span></label>
          <input id="sl-oz2" type="range" min="0" max="35" step="1" value="10" />
        </div>
        <div class="ctrl">
          <label>Tip-out Zone 1 (overrun) passes <span id="lbl-oz1">20 (200 ms)</span></label>
          <input id="sl-oz1" type="range" min="0" max="100" step="5" value="20" />
        </div>
        <div class="ctrl">
          <label>Flatten gap/rate/pedal nonlinearities <span id="lbl-flat">100%</span></label>
          <input id="sl-flat" type="range" min="0" max="100" step="10" value="100" />
        </div>
        <div id="damp-l2-badge" class="badge ok">Tip-out vs L2 Monitor: OK</div>
      </div>
      <div class="card">
        <h2>Exact 10 ms Load-Change Damping Response (FUN_0d1538)</h2>
        <canvas id="cv-damp" width="960" height="440"></canvas>
        <div class="legend">
          <span><i class="dot" style="background:#93a1b8"></i>Pedal Input %</span>
          <span><i class="dot" style="background:#ffffff"></i>Raw Torque Target (0xE4E6)</span>
          <span><i class="dot" style="background:#4ea1ff"></i>Stock Normal Damped (0xE58A)</span>
          <span><i class="dot" style="background:#b388ff"></i>Stock Sport Damped</span>
          <span><i class="dot" style="background:#3ddc97;height:4px"></i>Custom Uniform Tune</span>
        </div>
        <div class="metrics" id="damp-metrics"></div>
      </div>
    </div>
  </section>

  <!-- TAB 3: REAL DRIVE TRACE -->
  <section id="view-trace" class="view">
    <div class="grid">
      <div class="card">
        <h2>Auto-Detected Maneuvers (<span id="ev-count">0</span>)</h2>
        <div class="btnrow">
          <button class="btn" id="btn-full-trace">Full Trace</button>
          <button class="btn" id="btn-zoom-in">Zoom In</button>
          <button class="btn" id="btn-zoom-out">Zoom Out</button>
        </div>
        <div class="ctrl">
          <label>Window Start <span id="lbl-t0">0.0 s</span></label>
          <input id="sl-t0" type="range" min="0" max="100" step="0.5" value="0" />
        </div>
        <div class="ctrl">
          <label>Window Width <span id="lbl-tw">30 s</span></label>
          <input id="sl-tw" type="range" min="5" max="300" step="5" value="30" />
        </div>
        <div class="events" id="ev-list"></div>
        <div class="note" id="trace-info"></div>
      </div>
      <div class="card">
        <h2>Real Car Telemetry &amp; Custom-Tune What-If Overlay</h2>
        <canvas id="cv-tr1" width="960" height="200"></canvas>
        <div class="legend">
          <span><i class="dot" style="background:#ffb84d"></i>Pedal % (0xCB35)</span>
          <span><i class="dot" style="background:#4ea1ff"></i>Driver Demand % (0xE4BE)</span>
          <span><i class="dot" style="background:#38d9e9"></i>Standstill→Moving Blend % (0xE4C4)</span>
        </div>
        <canvas id="cv-tr2" width="960" height="220" style="margin-top:8px;"></canvas>
        <div class="legend">
          <span><i class="dot" style="background:#ffffff"></i>Logged Tq Target (0xE4E6)</span>
          <span><i class="dot" style="background:#4ea1ff"></i>Logged Tq Damped (0xE58A)</span>
          <span><i class="dot" style="background:#ff5c6c"></i>Logged Tq Actual (0xCFF2)</span>
          <span><i class="dot" style="background:#3ddc97;height:4px"></i>What-If Custom Tune Damped</span>
        </div>
        <canvas id="cv-tr3" width="960" height="190" style="margin-top:8px;"></canvas>
        <div class="legend">
          <span><i class="dot" style="background:#38d9e9"></i>RPM (0xE15A)</span>
          <span><i class="dot" style="background:#93a1b8"></i>Idle Target (0xE16A)</span>
          <span><i class="dot" style="background:#b388ff"></i>Idle I-Term ×5 (0xD3B8)</span>
          <span><i class="dot" style="background:#ff5c6c"></i>Clutch Pressed</span>
        </div>
      </div>
    </div>
  </section>
</main>

<script>
const DATA = __DATA_JSON__;

// --- 1D & 2D linear interpolation matching Simtec 75 ---
function interp1(xs, ys, x) {
  if (x <= xs[0]) return ys[0];
  const n = xs.length;
  if (x >= xs[n - 1]) return ys[n - 1];
  for (let i = 0; i < n - 1; i++) {
    if (x <= xs[i + 1]) {
      const f = (xs[i + 1] === xs[i]) ? 0 : (x - xs[i]) / (xs[i + 1] - xs[i]);
      return ys[i] + f * (ys[i + 1] - ys[i]);
    }
  }
  return ys[n - 1];
}
function interp2(xs, ys, z, x, y) {
  const nx = xs.length, ny = ys.length;
  let ix = 0, fx = 0;
  if (x <= xs[0]) { ix = 0; fx = 0; }
  else if (x >= xs[nx - 1]) { ix = nx - 2; fx = 1; }
  else {
    for (let i = 0; i < nx - 1; i++) {
      if (x <= xs[i + 1]) { ix = i; fx = (xs[i+1]===xs[i]) ? 0 : (x - xs[i]) / (xs[i+1] - xs[i]); break; }
    }
  }
  let iy = 0, fy = 0;
  if (y <= ys[0]) { iy = 0; fy = 0; }
  else if (y >= ys[ny - 1]) { iy = ny - 2; fy = 1; }
  else {
    for (let j = 0; j < ny - 1; j++) {
      if (y <= ys[j + 1]) { iy = j; fy = (ys[j+1]===ys[j]) ? 0 : (y - ys[j]) / (ys[j+1] - ys[j]); break; }
    }
  }
  const v00 = z[ix][iy], v01 = z[ix][iy + 1];
  const v10 = z[ix + 1][iy], v11 = z[ix + 1][iy + 1];
  const v0 = v00 + fy * (v01 - v00);
  const v1 = v10 + fy * (v11 - v10);
  return v0 + fx * (v1 - v0);
}

// --- Custom unified pedal curve ---
function getCustomPedalParams() {
  return {
    floor600: +document.getElementById("sl-floor").value,
    gamma: +document.getElementById("sl-gamma").value,
    fullPed: +document.getElementById("sl-full").value,
    taper: +document.getElementById("sl-taper").value / 100.0,
  };
}
function customDemandPct(rpm, pedPct, p) {
  if (pedPct <= 0.05) return 0;
  const u = Math.min(1.0, pedPct / p.fullPed);
  let base = 100.0 * Math.pow(u, p.gamma);
  // High-rpm taper (keeps comfortably below L2 monitor map 0x7E75C above 2000 rpm)
  if (rpm > 2000) {
    const tf = Math.min(1.0, (rpm - 2000) / 3000.0);
    base *= (1.0 - p.taper * tf * (1.0 - Math.pow(u, 2.0)));
  }
  // Low-rpm anti-bog floor (fades smoothly to 0 by 1150 rpm)
  const floorScale = Math.max(0.0, Math.min(1.0, (1150 - rpm) / 550.0));
  const floor = p.floor600 * floorScale;
  return Math.min(100.0, Math.max(base, floor + (100 - floor) * Math.pow(u, Math.max(1.0, p.gamma))));
}

// --- Canvas plotting helper ---
function setupCanvas(cv) {
  const ctx = cv.getContext("2d");
  ctx.clearRect(0, 0, cv.width, cv.height);
  return ctx;
}
function drawGrid(ctx, W, H, pad, xmin, xmax, ymin, ymax, xTicks, yTicks, xFmt, yFmt) {
  const pw = W - pad.l - pad.r, ph = H - pad.t - pad.b;
  const X = v => pad.l + (v - xmin) / (xmax - xmin || 1) * pw;
  const Y = v => pad.t + ph - (v - ymin) / (ymax - ymin || 1) * ph;
  ctx.strokeStyle = "#1f2736"; ctx.lineWidth = 1.2;
  ctx.fillStyle = "#b0bdd4"; ctx.font = "17px ui-monospace, monospace";
  for (const xv of xTicks) {
    const x = X(xv);
    ctx.beginPath(); ctx.moveTo(x, pad.t); ctx.lineTo(x, H - pad.b); ctx.stroke();
    ctx.textAlign = "center"; ctx.fillText(xFmt(xv), x, H - pad.b + 22);
  }
  for (const yv of yTicks) {
    const y = Y(yv);
    ctx.beginPath(); ctx.moveTo(pad.l, y); ctx.lineTo(W - pad.r, y); ctx.stroke();
    ctx.textAlign = "right"; ctx.fillText(yFmt(yv), pad.l - 8, y + 6);
  }
  ctx.strokeStyle = "#364156";
  ctx.strokeRect(pad.l, pad.t, pw, ph);
  return { X, Y };
}
function plotLine(ctx, pts, X, Y, color, lw = 2, dash = []) {
  if (!pts.length) return;
  ctx.save();
  ctx.strokeStyle = color; ctx.lineWidth = lw; ctx.setLineDash(dash);
  ctx.beginPath();
  pts.forEach(([x, y], i) => i === 0 ? ctx.moveTo(X(x), Y(y)) : ctx.lineTo(X(x), Y(y)));
  ctx.stroke();
  ctx.restore();
}

// --- TAB 1: PEDAL MAPS ---
function renderPedal() {
  const rpm = +document.getElementById("sl-rpm").value;
  const p = getCustomPedalParams();
  document.getElementById("lbl-rpm").textContent = rpm + " rpm";
  document.getElementById("lbl-floor").textContent = p.floor600 + "%";
  document.getElementById("lbl-gamma").textContent = p.gamma.toFixed(2);
  document.getElementById("lbl-full").textContent = p.fullPed + "%";
  document.getElementById("lbl-taper").textContent = Math.round(p.taper * 100) + "%";

  const cv = document.getElementById("cv-pedal");
  const ctx = setupCanvas(cv);
  const pad = { l: 64, r: 18, t: 18, b: 36 };
  const { X, Y } = drawGrid(ctx, cv.width, cv.height, pad, 0, 100, 0, 115,
    [0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100], [0, 20, 40, 60, 80, 100],
    v => v + "%", v => v + "%");

  const M = DATA.maps;
  const xs = []; for (let i = 0; i <= 100; i++) xs.push(i);
  const curve = m => xs.map(x => [x, interp2(m.rpm, m.ped_pct, m.z, rpm, x)]);

  // Shaded L2 tolerance band (+18% above L2 ceiling)
  const l2Pts = curve(M.l2_man);
  ctx.save();
  ctx.fillStyle = "rgba(255, 92, 108, 0.08)";
  ctx.beginPath();
  l2Pts.forEach(([x, y], i) => i === 0 ? ctx.moveTo(X(x), Y(Math.min(115, y))) : ctx.lineTo(X(x), Y(Math.min(115, y))));
  ctx.lineTo(X(100), Y(115)); ctx.lineTo(X(0), Y(115)); ctx.closePath(); ctx.fill();
  ctx.restore();

  plotLine(ctx, curve(M.sa_stand), X, Y, "#ffb84d", 2.8);
  plotLine(ctx, curve(M.sa_move),  X, Y, "#4ea1ff", 2.8);
  plotLine(ctx, curve(M.sa_sport), X, Y, "#b388ff", 2.4, [7, 5]);
  plotLine(ctx, curve(M.va_move),  X, Y, "#38d9e9", 2.8, [8, 4]);
  plotLine(ctx, xs.map(x => [x, customDemandPct(rpm, x, p)]), X, Y, "#3ddc97", 4);
  plotLine(ctx, l2Pts, X, Y, "#ff5c6c", 2.8, [6, 5]);

  // Global Level-2 monitor margin check across 1200..5500 rpm, 2..100% pedal
  let worstDiff = -999, worstWhere = "";
  for (let r = 1200; r <= 5500; r += 200) {
    for (let x = 2; x <= 100; x += 2) {
      const cust = customDemandPct(r, x, p);
      const l2 = interp2(M.l2_man.rpm, M.l2_man.ped_pct, M.l2_man.z, r, x);
      const diff = cust - l2;
      if (diff > worstDiff) { worstDiff = diff; worstWhere = `${r} rpm @ ${x}% pedal`; }
    }
  }
  const badge = document.getElementById("l2-badge");
  const det = document.getElementById("l2-detail");
  if (worstDiff <= 0) {
    badge.className = "badge ok";
    badge.textContent = `SAFE vs L2 Monitor (max ${worstDiff.toFixed(1)}% below ceiling)`;
  } else if (worstDiff <= 14) {
    badge.className = "badge warn";
    badge.textContent = `MARGINAL (+${worstDiff.toFixed(1)}% above L2, inside ~18% tol)`;
  } else {
    badge.className = "badge bad";
    badge.textContent = `UNSAFE (+${worstDiff.toFixed(1)}% above L2 → 1504 rpm limp!)`;
  }
  det.textContent = `Tightest point (≥1200 rpm): ${worstWhere}. Staying ≤0% needs NO monitor map or 0x73EDC change.`;

  // Key pedal points table
  const mDiv = document.getElementById("pedal-metrics");
  const samplePeds = [2, 5, 10, 20, 40];
  mDiv.innerHTML = samplePeds.map(x => {
    const s = interp2(M.sa_stand.rpm, M.sa_stand.ped_pct, M.sa_stand.z, rpm, x);
    const mv = interp2(M.sa_move.rpm, M.sa_move.ped_pct, M.sa_move.z, rpm, x);
    const gm = interp2(M.va_move.rpm, M.va_move.ped_pct, M.va_move.z, rpm, x);
    const cu = customDemandPct(rpm, x, p);
    return `<div class="metric"><div class="k">@ ${x}% pedal (${rpm} rpm)</div>
      <div class="v" style="font-size:12px;">Stop ${s.toFixed(0)}% · Move ${mv.toFixed(0)}%<br/>GM10 ${gm.toFixed(0)}% · <span style="color:#3ddc97">Cust ${cu.toFixed(0)}%</span></div></div>`;
  }).join("");
}

// --- TAB 2: EXACT 10 MS LOAD-CHANGE DAMPING SIMULATOR ---
function simDamping(pedSeries, rpm, gear, mode, customCfg) {
  const D = DATA.damp;
  const r32 = rpm / 32.0;
  const tqMin = -500, tqMax = 4500;
  const zInLo = interp1(D.z_in_lo.rpm, D.z_in_lo.v, rpm);
  const zInHi = interp1(D.z_in_hi.rpm, D.z_in_hi.v, rpm);
  const zOutLo = interp1(D.z_out_lo.rpm, D.z_out_lo.v, rpm);
  const zOutHi = interp1(D.z_out_hi.rpm, D.z_out_hi.v, rpm);
  const c808 = D.cal_808 || 640;
  const decay = (D.cal_3e0 || 220) / 256.0;
  const p = getCustomPedalParams();

  const tgtOut = [], dmpOut = [];
  let damped = null, prevTgt = null, rateInt = 0;

  for (let i = 0; i < pedSeries.length; i++) {
    const ped = pedSeries[i];
    let dem;
    if (mode === "normal") dem = interp2(DATA.maps.sa_move.rpm, DATA.maps.sa_move.ped_pct, DATA.maps.sa_move.z, rpm, ped);
    else if (mode === "sport") dem = interp2(DATA.maps.sa_sport.rpm, DATA.maps.sa_sport.ped_pct, DATA.maps.sa_sport.z, rpm, ped);
    else dem = customDemandPct(rpm, ped, p);
    const tgt = tqMin + (tqMax - tqMin) * (dem / 100.0);
    if (damped === null) { damped = tgt; prevTgt = tgt; }

    rateInt = rateInt * decay + (tgt - prevTgt);
    prevTgt = tgt;
    const gap = tgt - damped;
    const pedRaw = ped * 2.55;

    let step = gap;
    if (gap > 0) {
      // Tip-in: zone 1 (<zInLo), zone 2 (zInLo..zInHi), zone 3 (>zInHi)
      let N, zoneW, pfac = 256;
      if (damped < zInLo) {
        zoneW = Math.max(zInLo - tqMin, c808);
        N = mode === "sport" ? interp2(D.sport_z1.x, D.sport_z1.y, D.sport_z1.z, r32, gear)
          : mode === "normal" ? interp2(D.tipin_z1.x, D.tipin_z1.y, D.tipin_z1.z, r32, gear)
          : Math.round(customCfg.iz2 * 0.5);
        pfac = interp2(D.ped_fac1.x, D.ped_fac1.y, D.ped_fac1.z, pedRaw, r32);
      } else if (damped < zInHi) {
        zoneW = Math.max(zInHi - zInLo, c808);
        N = mode === "sport" ? interp2(D.sport_z2.x, D.sport_z2.y, D.sport_z2.z, r32, gear)
          : mode === "normal" ? interp2(D.tipin_z2.x, D.tipin_z2.y, D.tipin_z2.z, r32, gear)
          : customCfg.iz2;
        pfac = interp2(D.ped_fac2.x, D.ped_fac2.y, D.ped_fac2.z, pedRaw, r32);
      } else {
        zoneW = Math.max(tqMax - zInHi, c808);
        N = mode === "sport" ? interp2(D.sport_z3.x, D.sport_z3.y, D.sport_z3.z, r32, gear)
          : mode === "normal" ? interp2(D.tipin_z3.x, D.tipin_z3.y, D.tipin_z3.z, r32, gear)
          : customCfg.iz3;
        pfac = interp2(D.ped_fac3.x, D.ped_fac3.y, D.ped_fac3.z, pedRaw, r32);
      }
      if (mode === "custom") {
        pfac = pfac + (256 - pfac) * customCfg.flat;
      }
      N = N * (pfac / 256.0);
      if (N > 0.5) {
        let rawStep = Math.min(zoneW / N, gap);
        let rf = interp1(D.rate_fac.x, D.rate_fac.v, rateInt);
        let gf = interp1(D.gap_fac.x, D.gap_fac.v, gap);
        if (mode === "custom") {
          rf = rf + (255 - rf) * customCfg.flat;
          gf = gf + (255 - gf) * customCfg.flat;
        }
        step = Math.max(1, rawStep * (rf / 255.0) * (gf / 255.0));
        step = Math.min(step, gap);
      }
    } else if (gap < 0) {
      // Tip-out: zone 3 (>zOutHi), zone 2 (zOutLo..zOutHi), zone 1 (<zOutLo)
      const agap = -gap;
      let N, zoneW;
      if (damped > zOutHi) {
        zoneW = Math.max(tqMax - zOutHi, c808);
        N = mode === "custom" ? customCfg.oz3
          : interp2(D.tipout_z3.x, D.tipout_z3.y, D.tipout_z3.z, r32, gear);
        if (N <= 0.5) {
          // Stock Z3 = 0: instant clamp to max(tgt, zOutHi)
          damped = Math.max(tgt, zOutHi);
          step = 0;
        } else {
          let rawStep = Math.min(zoneW / N, agap);
          let gf = interp1(D.gap_fac.x, D.gap_fac.v, gap);
          if (mode === "custom") gf = gf + (255 - gf) * customCfg.flat;
          step = -Math.min(agap, Math.max(1, rawStep * (gf / 255.0)));
        }
      } else if (damped > zOutLo) {
        zoneW = Math.max(zOutHi - zOutLo, c808);
        N = mode === "custom" ? customCfg.oz2
          : interp2(D.tipout_z2.x, D.tipout_z2.y, D.tipout_z2.z, r32, gear);
        step = N <= 0.5 ? gap : -Math.min(agap, zoneW / N);
      } else {
        zoneW = Math.max(zOutLo - tqMin, c808);
        N = mode === "custom" ? customCfg.oz1
          : interp2(D.tipout_z1.x, D.tipout_z1.y, D.tipout_z1.z, r32, gear);
        step = N <= 0.5 ? gap : -Math.min(agap, zoneW / N);
      }
    }
    damped += step;
    tgtOut.push(tgt);
    dmpOut.push(damped);
  }
  return { tgt: tgtOut, dmp: dmpOut };
}

let activeManeuver = "gentle";
function buildManeuver(name) {
  const N = 220; // 2.2 seconds @ 10 ms
  const arr = [];
  for (let i = 0; i < N; i++) {
    const t = i * 0.01;
    if (name === "gentle") arr.push(t < 0.2 ? 0 : t < 0.55 ? 12 * (t - 0.2) / 0.35 : 12);
    else if (name === "jab") arr.push(t < 0.2 ? 0 : t < 0.32 ? 45 : 12);
    else if (name === "liftoff") arr.push(t < 0.35 ? 45 : 0);
    else if (name === "blip") arr.push(t < 0.2 ? 0 : t < 0.42 ? 35 : 0);
    else arr.push(t < 0.2 ? 0 : 10);
  }
  return arr;
}
function getCustomDampCfg() {
  return {
    iz2: +document.getElementById("sl-iz2").value,
    iz3: +document.getElementById("sl-iz3").value,
    oz3: +document.getElementById("sl-oz3").value,
    oz2: +document.getElementById("sl-oz2").value,
    oz1: +document.getElementById("sl-oz1").value,
    flat: +document.getElementById("sl-flat").value / 100.0,
  };
}
function renderDamp() {
  const gear = +document.getElementById("sl-gear").value;
  const rpm = activeManeuver === "slowroll" ? 900 : +document.getElementById("sl-drpm").value;
  const cfg = getCustomDampCfg();
  document.getElementById("lbl-gear").textContent = gear === 0 ? "Neutral (0)" : gear + (gear===1?"st":gear===2?"nd":gear===3?"rd":"th");
  document.getElementById("lbl-drpm").textContent = rpm + " rpm";
  document.getElementById("lbl-iz2").textContent = `${cfg.iz2} (${cfg.iz2*10} ms)`;
  document.getElementById("lbl-iz3").textContent = `${cfg.iz3} (${cfg.iz3*10} ms)`;
  document.getElementById("lbl-oz3").textContent = `${cfg.oz3} (${cfg.oz3*10} ms)`;
  document.getElementById("lbl-oz2").textContent = `${cfg.oz2} (${cfg.oz2*10} ms)`;
  document.getElementById("lbl-oz1").textContent = `${cfg.oz1} (${cfg.oz1*10} ms)`;
  document.getElementById("lbl-flat").textContent = Math.round(cfg.flat * 100) + "%";

  const ped = buildManeuver(activeManeuver);
  const sNorm = simDamping(ped, rpm, gear, "normal", cfg);
  const sSpt  = simDamping(ped, rpm, gear, "sport", cfg);
  const sCust = simDamping(ped, rpm, gear, "custom", cfg);

  const cv = document.getElementById("cv-damp");
  const ctx = setupCanvas(cv);
  const pad = { l: 68, r: 18, t: 18, b: 36 };
  const T = (ped.length - 1) * 0.01;
  const { X, Y } = drawGrid(ctx, cv.width, cv.height, pad, 0, T, -600, 4600,
    [0, 0.5, 1.0, 1.5, 2.0], [-500, 0, 1000, 2000, 3000, 4000],
    v => v.toFixed(1) + "s", v => v);

  // Zero torque line
  plotLine(ctx, [[0, 0], [T, 0]], X, Y, "#3b4760", 1, [3, 3]);
  plotLine(ctx, ped.map((v, i) => [i * 0.01, -500 + v * 50]), X, Y, "#93a1b8", 1.5, [2, 3]);
  plotLine(ctx, sNorm.tgt.map((v, i) => [i * 0.01, v]), X, Y, "#ffffff", 1.5, [4, 4]);
  plotLine(ctx, sNorm.dmp.map((v, i) => [i * 0.01, v]), X, Y, "#4ea1ff", 2.2);
  plotLine(ctx, sSpt.dmp.map((v, i) => [i * 0.01, v]), X, Y, "#b388ff", 1.8);
  plotLine(ctx, sCust.dmp.map((v, i) => [i * 0.01, v]), X, Y, "#3ddc97", 3);

  // Check tip-out settling time vs L2 monitor 1.0 s rule
  const loPed = buildManeuver("liftoff");
  const loCust = simDamping(loPed, 2000, 2, "custom", cfg);
  let settleMs = 0;
  for (let i = 35; i < loCust.dmp.length; i++) {
    if (loCust.dmp[i] <= 300) { settleMs = (i - 35) * 10; break; }
  }
  const db = document.getElementById("damp-l2-badge");
  if (settleMs <= 800) { db.className = "badge ok"; db.textContent = `Tip-out to near-0: ${settleMs} ms (SAFE ≤ 1000 ms L2 limit)`; }
  else if (settleMs <= 1050) { db.className = "badge warn"; db.textContent = `Tip-out to near-0: ${settleMs} ms (CLOSE to 1000 ms L2 limit)`; }
  else { db.className = "badge bad"; db.textContent = `Tip-out to near-0: ${settleMs} ms (RISKS L2 fault!)`; }

  // Max 10ms negative shock in current maneuver
  const maxDrop = arr => { let m = 0; for (let i=1;i<arr.length;i++) m = Math.max(m, arr[i-1]-arr[i]); return Math.round(m); };
  document.getElementById("damp-metrics").innerHTML = `
    <div class="metric"><div class="k">Stock Max 10ms Drop</div><div class="v" style="color:#ff5c6c">-${maxDrop(sNorm.dmp)}</div></div>
    <div class="metric"><div class="k">Custom Max 10ms Drop</div><div class="v" style="color:#3ddc97">-${maxDrop(sCust.dmp)}</div></div>
    <div class="metric"><div class="k">Stock @ +0.5s</div><div class="v">${Math.round(sNorm.dmp[70])}</div></div>
    <div class="metric"><div class="k">Custom @ +0.5s</div><div class="v" style="color:#3ddc97">${Math.round(sCust.dmp[70])}</div></div>
  `;
}

// --- TAB 3: REAL DRIVE TRACE ---
function renderTrace() {
  const rows = DATA.trace;
  const info = document.getElementById("trace-info");
  if (!rows.length) {
    info.textContent = "No drive trace loaded yet — run `python3 -m tools.simtec_vis --trace traces/2026-12-07_ecu/diag1.jsonl` after parking.";
    return;
  }
  const tMax = rows[rows.length - 1].dt;
  const slT0 = document.getElementById("sl-t0");
  slT0.max = Math.max(1, Math.floor(tMax));
  const t0 = +slT0.value;
  const tw = +document.getElementById("sl-tw").value;
  const t1 = Math.min(tMax, t0 + tw);
  document.getElementById("lbl-t0").textContent = t0.toFixed(1) + " s";
  document.getElementById("lbl-tw").textContent = tw + " s";
  info.textContent = `Loaded ${rows.length} samples (${tMax.toFixed(1)} s total) from ${DATA.trace_name}.`;

  const sub = rows.filter(r => r.dt >= t0 && r.dt <= t1);
  if (sub.length < 2) return;
  const pad = { l: 68, r: 18, t: 16, b: 34 };
  const xTicks = []; for (let i = 0; i <= 5; i++) xTicks.push(t0 + (t1 - t0) * i / 5);

  // Plot 1: Pedal, Demand, Standstill blend
  const cv1 = document.getElementById("cv-tr1"), c1 = setupCanvas(cv1);
  const g1 = drawGrid(c1, cv1.width, cv1.height, pad, t0, t1, 0, 105, xTicks, [0, 25, 50, 75, 100], v => v.toFixed(1)+"s", v => v+"%");
  plotLine(c1, sub.map(r => [r.dt, r.ped_pos_pct || 0]), g1.X, g1.Y, "#ffb84d", 2.2);
  plotLine(c1, sub.map(r => [r.dt, r.ped_demand_pct || 0]), g1.X, g1.Y, "#4ea1ff", 2);
  plotLine(c1, sub.map(r => [r.dt, r.standstill_blend_pct || 0]), g1.X, g1.Y, "#38d9e9", 1.5, [4, 4]);

  // Plot 2: Torque target, damped, actual + What-If custom replay
  const p = getCustomPedalParams();
  const whatIf = sub.map(r => {
    const tmin = r.tq_min ?? -400, tmax = r.tq_max ?? 4500;
    const dem = customDemandPct(r.rpm || 800, r.ped_pos_pct || 0, p);
    return [r.dt, tmin + (tmax - tmin) * (dem / 100.0)];
  });
  const cv2 = document.getElementById("cv-tr2"), c2 = setupCanvas(cv2);
  let ymin2 = -1000, ymax2 = 4500;
  sub.forEach(r => {
    ymin2 = Math.min(ymin2, r.tq_target||0, r.tq_damped||0, r.tq_act_eff||0);
    ymax2 = Math.max(ymax2, r.tq_target||0, r.tq_damped||0, r.tq_act_eff||0);
  });
  const g2 = drawGrid(c2, cv2.width, cv2.height, pad, t0, t1, ymin2 - 100, ymax2 + 200, xTicks, [0, 1000, 2000, 3000], v => v.toFixed(1)+"s", v => v);
  plotLine(c2, [[t0, 0], [t1, 0]], g2.X, g2.Y, "#3b4760", 1, [3, 3]);
  plotLine(c2, sub.map(r => [r.dt, r.tq_target ?? 0]), g2.X, g2.Y, "#ffffff", 1.6, [4, 3]);
  plotLine(c2, sub.map(r => [r.dt, r.tq_damped ?? 0]), g2.X, g2.Y, "#4ea1ff", 2.2);
  plotLine(c2, sub.map(r => [r.dt, r.tq_act_eff ?? 0]), g2.X, g2.Y, "#ff5c6c", 2);
  plotLine(c2, whatIf, g2.X, g2.Y, "#3ddc97", 2.2);

  // Plot 3: RPM, Idle target, Idle I-term, Clutch highlight
  const cv3 = document.getElementById("cv-tr3"), c3 = setupCanvas(cv3);
  let rmax = 2500; sub.forEach(r => rmax = Math.max(rmax, r.rpm || 0));
  const g3 = drawGrid(c3, cv3.width, cv3.height, pad, t0, t1, 0, Math.ceil(rmax / 500) * 500, xTicks, [0, 800, 1500, 2500, 3500].filter(v => v <= rmax + 500), v => v.toFixed(1)+"s", v => v);
  // Clutch highlight bands
  c3.save(); c3.fillStyle = "rgba(255, 92, 108, 0.18)";
  for (let i = 0; i < sub.length - 1; i++) {
    if (sub[i].clutch) c3.fillRect(g3.X(sub[i].dt), pad.t, Math.max(2, g3.X(sub[i+1].dt) - g3.X(sub[i].dt)), cv3.height - pad.t - pad.b);
  }
  c3.restore();
  plotLine(c3, sub.map(r => [r.dt, r.rpm || 0]), g3.X, g3.Y, "#38d9e9", 2.2);
  plotLine(c3, sub.map(r => [r.dt, r.idle_target || 780]), g3.X, g3.Y, "#93a1b8", 1.4, [4, 4]);
  plotLine(c3, sub.map(r => [r.dt, Math.max(0, 800 + (r.idle_i || 0) * 1.0)]), g3.X, g3.Y, "#b388ff", 1.6);
}

// --- Event wiring ---
document.querySelectorAll(".tab").forEach(btn => btn.addEventListener("click", () => {
  document.querySelectorAll(".tab").forEach(b => b.classList.remove("active"));
  document.querySelectorAll(".view").forEach(v => v.classList.remove("active"));
  btn.classList.add("active");
  document.getElementById("view-" + btn.dataset.tab).classList.add("active");
  renderPedal(); renderDamp(); renderTrace();
}));
["sl-rpm","sl-floor","sl-gamma","sl-full","sl-taper"].forEach(id =>
  document.getElementById(id).addEventListener("input", () => { renderPedal(); renderDamp(); renderTrace(); }));
document.querySelectorAll("#rpm-presets .btn").forEach(b => b.addEventListener("click", () => {
  document.querySelectorAll("#rpm-presets .btn").forEach(x => x.classList.remove("active"));
  b.classList.add("active");
  document.getElementById("sl-rpm").value = b.dataset.rpm;
  renderPedal();
}));
document.getElementById("preset-gm2010").addEventListener("click", () => {
  document.getElementById("sl-floor").value = 34;
  document.getElementById("sl-gamma").value = 0.85;
  document.getElementById("sl-full").value = 55;
  document.getElementById("sl-taper").value = 24;
  renderPedal(); renderDamp(); renderTrace();
});
document.getElementById("preset-cable").addEventListener("click", () => {
  document.getElementById("sl-floor").value = 18;
  document.getElementById("sl-gamma").value = 1.15;
  document.getElementById("sl-full").value = 90;
  document.getElementById("sl-taper").value = 20;
  renderPedal(); renderDamp(); renderTrace();
});
["sl-gear","sl-drpm","sl-iz2","sl-iz3","sl-oz3","sl-oz2","sl-oz1","sl-flat"].forEach(id =>
  document.getElementById(id).addEventListener("input", renderDamp));
document.querySelectorAll("#maneuver-btns .btn").forEach(b => b.addEventListener("click", () => {
  document.querySelectorAll("#maneuver-btns .btn").forEach(x => x.classList.remove("active"));
  b.classList.add("active");
  activeManeuver = b.dataset.m;
  renderDamp();
}));
["sl-t0","sl-tw"].forEach(id => document.getElementById(id).addEventListener("input", renderTrace));
document.getElementById("btn-full-trace").addEventListener("click", () => {
  if (!DATA.trace.length) return;
  const tmax = Math.ceil(DATA.trace[DATA.trace.length-1].dt);
  document.getElementById("sl-t0").value = 0;
  document.getElementById("sl-tw").max = Math.max(300, tmax);
  document.getElementById("sl-tw").value = tmax;
  renderTrace();
});
document.getElementById("btn-zoom-in").addEventListener("click", () => {
  const el = document.getElementById("sl-tw"); el.value = Math.max(5, Math.round(+el.value / 2)); renderTrace();
});
document.getElementById("btn-zoom-out").addEventListener("click", () => {
  const el = document.getElementById("sl-tw"); el.value = Math.min(+el.max, Math.round(+el.value * 2)); renderTrace();
});

// Populate auto-detected events
const evList = document.getElementById("ev-list");
document.getElementById("ev-count").textContent = DATA.events.length;
DATA.events.forEach(e => {
  const btn = document.createElement("button");
  btn.className = "ev " + e.kind;
  btn.innerHTML = `<span>${e.label}</span><span class="t">${e.dt.toFixed(1)}s</span>`;
  btn.addEventListener("click", () => {
    document.getElementById("sl-t0").value = Math.max(0, e.dt - 8);
    document.getElementById("sl-tw").value = 20;
    renderTrace();
  });
  evList.appendChild(btn);
});

renderPedal(); renderDamp(); renderTrace();
</script>
</body>
</html>
"""


def build_html(trace_path: Path | None, out_path: Path):
    sa = (SPS_DIR / "SA58300A.dr").read_bytes()
    va = (SPS_DIR / "VA58301A.dr").read_bytes()
    trace_rows, events = load_trace(trace_path)
    payload = {
        "maps": {
            "sa_stand": extract_pedal_map(sa, 0x921D8),
            "sa_move": extract_pedal_map(sa, 0x921CC),
            "sa_sport": extract_pedal_map(sa, 0x92220),
            "va_move": extract_pedal_map(va, 0x921CC),
            "l2_man": extract_l2_pedal_map(sa),
        },
        "damp": extract_damping_tables(sa),
        "trace": trace_rows,
        "events": events,
        "trace_name": str(trace_path) if trace_path else "",
    }
    html = HTML_TEMPLATE.replace("__DATA_JSON__", json.dumps(payload))
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(html)
    print(f"Wrote {out_path} ({len(html):,} bytes; trace={len(trace_rows)} samples, {len(events)} events)")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--trace", type=Path, help="optional decoded diag1.jsonl trace")
    ap.add_argument("--out", type=Path, default=Path("ecu/simtec75/re/torque_visualizer.html"))
    args = ap.parse_args()
    build_html(args.trace, args.out)


if __name__ == "__main__":
    main()
