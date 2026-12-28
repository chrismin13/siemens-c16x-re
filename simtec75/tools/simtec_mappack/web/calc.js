// Reading and comparing calibration values. No page code here, so it can be tested on its own (test_calc.js).
"use strict";
(function (root) {
  const BASE = 0x70000;
  const cache = {};
  const fn = (eq) => cache[eq] || (cache[eq] = new Function("X", "return " + eq + ";"));
  const width = (dt) => (dt.endsWith("16") ? 2 : 1);

  function readRaw(buf, addr, dt, n) {
    const out = new Array(n), w = width(dt);
    for (let k = 0; k < n; k++) {
      const o = addr - BASE + k * w;
      let v = w === 2 ? buf[o] | (buf[o + 1] << 8) : buf[o];
      if (dt[0] === "s" && v >= (w === 2 ? 0x8000 : 0x80)) v -= w === 2 ? 0x10000 : 0x100;
      out[k] = v;
    }
    return out;
  }

  // An axis in real units. `over` = [name, unit, equation] from the text file replaces what the map pack says.
  function axis(buf, ax, over, n) {
    if (!ax) return { name: "", unit: "", x: Array.from({ length: n }, (_, i) => i), none: true };
    const eq = over ? over[2] : ax.eq;
    return { name: over ? over[0] : ax.label, unit: over ? over[1] : ax.unit, x: readRaw(buf, ax.addr, ax.dtype, ax.n).map(fn(eq)) };
  }

  // One setting out of one file: { x (columns), y (rows), v[row][column] }, all in real units.
  function table(buf, it, opt = {}) {
    let f = fn(it.eq);
    if (opt.as_time) { const g = f; f = (X) => (g(X) > 0 ? opt.as_time / g(X) : Infinity); }
    const raw = readRaw(buf, it.addr, it.dtype, it.rows * it.cols).map(f);
    const v = [];
    for (let r = 0; r < it.rows; r++) v.push(raw.slice(r * it.cols, (r + 1) * it.cols));
    return { col: axis(buf, it.col_axis, opt.col, it.cols), row: axis(buf, it.row_axis, opt.row, it.rows), v,
             unit: opt.as_time ? "s" : it.unit, step: !!opt.step };
  }

  // Position of p on an axis: [index, index + 1, weight]. Outside the axis the last value holds, as in the ECU.
  function find(ax, p, step) {
    const n = ax.length;
    if (n === 1 || p < ax[0]) return [0, 0, 0];
    let i = 0;
    while (i + 1 < n && ax[i + 1] <= p) i++;  // breakpoints may repeat (gear 0, 0, 0, 1 ...): the last one counts
    if (step || i === n - 1) return [i, i, 0];
    return [i, i + 1, (p - ax[i]) / (ax[i + 1] - ax[i])];
  }

  function at(t, colPos, rowPos) {
    const [c0, c1, cw] = find(t.col.x, colPos, t.step), [r0, r1, rw] = find(t.row.x, rowPos, t.step);
    const mix = (a, b, w) => (w === 0 ? a : a + (b - a) * w);
    return mix(mix(t.v[r0][c0], t.v[r0][c1], cw), mix(t.v[r1][c0], t.v[r1][c1], cw), rw);
  }

  // One line of a table for the chart: [[x, value], ...] along "col" or "row", at `pick` on the other axis.
  function line(t, along, pick) {
    const other = along === "col" ? t.row.x : t.col.x, x = t[along].x;
    const [p0, p1, w] = find(other, pick, t.step);
    const val = (i, p) => (along === "col" ? t.v[p][i] : t.v[i][p]);
    const pts = x.map((q, i) => [q, w === 0 ? val(i, p0) : val(i, p0) + (val(i, p1) - val(i, p0)) * w]);
    if (!t.step) return pts;
    return pts.flatMap((p, i) => (i ? [[p[0], pts[i - 1][1]], p] : [p]));
  }

  const union = (a, b) => [...new Set([...a, ...b])].sort((p, q) => p - q);

  // What two tables do, compared at every breakpoint of both: same / higher / lower / mixed, seen from a to b.
  function compare(a, b) {
    let up = 0, down = 0, n = 0;
    for (const r of union(a.row.x, b.row.x)) for (const c of union(a.col.x, b.col.x)) {
      const p = at(a, c, r), q = at(b, c, r);
      n++;
      if (same(p, q)) continue;
      if (q > p) up++; else down++;
    }
    return { kind: !up && !down ? "same" : !down ? "higher" : !up ? "lower" : "mixed", up, down, n };
  }
  const same = (p, q) => p === q || Math.abs(p - q) <= 1e-9 * Math.max(1, Math.abs(p), Math.abs(q));

  // For stage tables (fan): from which input on each stage applies. { stage: input }
  function onset(t) {
    const out = {};
    t.v[0].forEach((s, i) => { if (s > 0 && !(s in out)) out[s] = t.col.x[i]; });
    return out;
  }
  // Stage tables compared by where the stages begin: a fan that comes on at 100 instead of 110 °C is "lower".
  function compareOnset(a, b) {
    const p = onset(a), q = onset(b), d = Object.keys(q).filter((k) => k in p && p[k] !== q[k]).map((k) => q[k] > p[k]);
    return { kind: !d.length ? "same" : d.every((x) => x) ? "higher" : d.every((x) => !x) ? "lower" : "mixed" };
  }

  // Do the bytes of an item (values or axes) differ?
  function differs(a, b, it) {
    const spans = [[it.addr, it.end]];
    for (const ax of [it.row_axis, it.col_axis]) if (ax) spans.push([ax.addr, ax.addr + ax.n * width(ax.dtype) - 1]);
    for (const [lo, hi] of spans) for (let k = lo - BASE; k <= hi - BASE; k++) if (a[k] !== b[k]) return true;
    return false;
  }

  // What the ECU does with the pull after you press or lift: 0d1538 with the pedal moving at t = 0, one step per 10 ms.
  // Same sums as tools/drivelog/powertrain.py Ramp (test_ramp compares them). `I` finds an item by its name.
  // o: { gear, rpm, pedal (%), from, ask, loss, max (Nm), sport }. Returns [[seconds, Nm, zone 0..2], ...] until it is there.
  // Zones: 0 engine braking, 1 the slack, 2 pulling. Pressing goes 0, 1, 2 and lifting 2, 1, 0.
  function ramp(buf, I, o) {
    const up = o.ask > o.from, sg = up ? 1 : -1, way = up ? "in" : "out", T = (n, opt) => table(buf, I(n), opt), r32 = Math.floor(o.rpm / 32) * 32;
    const one = (n) => T(n).v[0][0], rnd = (x) => Math.floor(x + 0.5);
    const name = (z) => (up ? `m_tipin_z${z}_man${o.sport ? "_sport" : ""}` : o.sport ? `m_damp_man_sport_tipout_z${z}` : `m_tipout_z${z}_man`);
    const times = [1, 2, 3].map((z) => at(T(name(z)), o.gear, r32) / 10);
    const fac = [1, 2, 3].map((z) => (up ? rnd(at(T(`m_tipin_pedal_factor_${z}`), r32, o.pedal) * 256) : 256));
    const edge = [-o.loss, at(T(`m_tq_zone_${way}_lo`), r32, 0), at(T(`m_tq_zone_${way}_hi`), r32, 0), o.max].map((x) => rnd(x * 32));
    const rateT = T("m_tip_rate_factor", { col: ["", "", "X-32768"] }), gapT = T("m_tip_gap_factor"), width = one("c_tq_zone_min_width") * 32, decay = rnd(one("c_tq_rate_decay") * 256);
    const target = rnd(o.ask * 32), where = (x) => (x < edge[1] ? 0 : x < edge[2] ? 1 : 2);
    let last = rnd(o.from * 32), mean = last, out = last, rate = 0;
    const pts = [[0, out / 32, where(out)]];
    for (let n = 1; n <= 600 && sg * (target - out) > 0; n++) {
      const d = last - target, m = target + (d >= 0 ? 1 : -1) * Math.floor((Math.abs(d) + 1) / 2), gap = m - out;
      rate = ((rate + m - mean) * decay) >> 8; last = target; mean = m;
      if (sg * gap <= 0) { pts.push([n / 100, out / 32, up ? 2 : 0]); break; }
      const scale = rnd(at(rateT, rate, 0) * 255) * rnd(at(gapT, gap / 32, 0) * 255);
      let zone = 0;
      for (const z of up ? [0, 1, 2] : [2, 1, 0]) {
        const final = z === (up ? 2 : 0), end = edge[up ? z + 1 : z];
        if (!final && sg * (end - out) <= 0) continue;
        zone = z;
        const passes = (rnd(times[z]) * fac[z]) >> 8;
        if (!passes) { out = target; if (z === 1) break; } else {
          const w = Math.max(width, edge[z + 1] - edge[z]);
          out += sg * Math.floor(Math.min(Math.abs(gap), Math.floor((w + (passes >> 1)) / passes)) * scale / 65536);
        }
        if (final || sg * (end - out) > 0) break;
        out = end;
      }
      pts.push([n / 100, out / 32, zone]);
    }
    return pts;
  }

  // Pedal travel (0..100 % of what the foot does) -> what the ECU calls the pedal position.
  function pedal(travel, adc, zero, full) {
    const v = adc.rest + (adc.floor - adc.rest) * travel / 100;
    return Math.min(100, Math.max(0, 100 * (v - zero) / (full - zero)));
  }

  // ---- numbers as people write them -------------------------------------------------------------------------------
  const UNIT = { "% demand": "%", "°CA": "°", "mg/stroke": "mg", raw: "", factor: "", ratio: "", enum: "", gear: "", flag: "",
                 count: "", code: "", checksum: "", ADC: "steps", "x2000 revs": "× 2000 turns", events: "", "°CA/s": "°/s",
                 K: "°C", "% of idle speed": "%" };
  function digits(v) { const a = Math.abs(v); return a >= 100 || a === 0 ? 0 : a >= 10 ? 1 : 2; }
  function num(v, d) {
    if (!isFinite(v)) return "never";
    let s = v.toFixed(d ?? digits(v));
    if (s.includes(".")) s = s.replace(/\.?0+$/, "");
    if (s === "-0") s = "0";
    const [i, f] = s.replace("-", "").split(".");
    return (s[0] === "-" ? "−" : "") + (i.length > 4 ? i.replace(/\B(?=(\d{3})+$)/g, ",") : i) + (f ? "." + f : "");
  }
  function fmt(v, unit, d) {
    if (unit === "flag") return v ? "on" : "off";
    if (!isFinite(v)) return "never";
    if (unit === "ms" && Math.abs(v) >= 100) { v /= 1000; unit = "s"; d = d === undefined ? undefined : d + 2; }
    const u = unit in UNIT ? UNIT[unit] : unit;
    return num(v, d) + (u ? (u === "°" || u === "°/s" ? u : " " + u) : "");
  }
  // Two values side by side: enough digits to see that they differ, and the same unit for both.
  function pair(p, q, unit) {
    if (unit === "ms" && Math.max(Math.abs(p), Math.abs(q)) >= 100) { p /= 1000; q /= 1000; unit = "s"; }
    let a = fmt(p, unit), b = fmt(q, unit);
    for (let d = 0; a === b && !same(p, q) && d < 6; d++) { a = fmt(p, unit, d); b = fmt(q, unit, d); }
    return [a, b];
  }

  const api = { BASE, readRaw, table, at, line, find, compare, onset, compareOnset, differs, pedal, ramp, union, same, num, fmt, pair, unit: (u) => (u in UNIT ? UNIT[u] : u) };
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else root.Calc = api;
})(typeof self !== "undefined" ? self : this);
