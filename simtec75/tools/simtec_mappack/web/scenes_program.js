// Interactive plain-language visuals for every ECU program feature (Factory vs p2 vs p3).
// Blue dashed = A (usually Factory or p2); orange solid = B (usually p3).
"use strict";

const PSCENE = {};

// Shared SVG chart builder: responsive viewBox, clean grid, labeled axes, A (blue dashed) & B (orange solid) curves.
function pPlot(box, { W = 440, H = 185, x0 = 0, x1 = 100, y0 = 0, y1 = 100, xLab = "", yLab = "", xFmt = (v) => v, yFmt = (v) => v,
                      xTicks = 4, yTicks = 3, bands = [], hlines = [], vlines = [], areas = [], curves = [], dots = [] }) {
  const L = 46, R = 14, T = 14, B = 32, pw = W - L - R, ph = H - T - B;
  const X = (v) => L + ((v - x0) / (x1 - x0 || 1)) * pw;
  const Y = (v) => T + ph - ((v - y0) / (y1 - y0 || 1)) * ph;
  const path = (pts) => pts.map(([x, y], i) => `${i ? "L" : "M"}${X(x).toFixed(1)} ${Y(y).toFixed(1)}`).join("");
  let out = "";
  // Shaded vertical/horizontal bands
  for (const b of bands) {
    if (b.x) out += `<rect x="${X(b.x[0]).toFixed(1)}" y="${T}" width="${Math.max(1, X(b.x[1]) - X(b.x[0])).toFixed(1)}" height="${ph}" class="${b.cls || "nofuel"}"/>`;
    if (b.y) out += `<rect x="${L}" y="${Y(b.y[1]).toFixed(1)}" width="${pw}" height="${Math.max(1, Y(b.y[0]) - Y(b.y[1])).toFixed(1)}" class="${b.cls || "nofuel"}"/>`;
    if (b.label) out += `<text x="${(b.lx !== undefined ? X(b.lx) : L + 6).toFixed(1)}" y="${(b.ly !== undefined ? Y(b.ly) : T + 14).toFixed(1)}" class="pplot-note">${esc(b.label)}</text>`;
  }
  // Grid & axes
  for (let i = 0; i <= yTicks; i++) {
    const v = y0 + ((y1 - y0) * i) / yTicks, y = Y(v);
    out += `<line x1="${L}" y1="${y.toFixed(1)}" x2="${W - R}" y2="${y.toFixed(1)}" class="grid${Math.abs(v) < 1e-6 ? " zero" : ""}"/>`;
    out += `<text x="${L - 6}" y="${(y + 4).toFixed(1)}" text-anchor="end">${esc(yFmt(v))}</text>`;
  }
  for (let i = 0; i <= xTicks; i++) {
    const v = x0 + ((x1 - x0) * i) / xTicks, x = X(v);
    out += `<line x1="${x.toFixed(1)}" y1="${T}" x2="${x.toFixed(1)}" y2="${T + ph}" class="grid"/>`;
    out += `<text x="${x.toFixed(1)}" y="${H - 12}" text-anchor="middle">${esc(xFmt(v))}</text>`;
  }
  if (xLab) out += `<text x="${W - R}" y="${H - 1}" text-anchor="end" class="pplot-ax">${esc(xLab)}</text>`;
  if (yLab) out += `<text x="${L + 4}" y="${T + 10}" class="pplot-ax">${esc(yLab)}</text>`;
  // Reference lines
  for (const h of hlines) {
    const y = Y(h.y);
    out += `<line x1="${L}" y1="${y.toFixed(1)}" x2="${W - R}" y2="${y.toFixed(1)}" class="${h.cls || "ghostline"}"/>`;
    if (h.label) out += `<text x="${W - R - 2}" y="${(y - 4).toFixed(1)}" text-anchor="end" class="pplot-note">${esc(h.label)}</text>`;
  }
  for (const vl of vlines) {
    const x = X(vl.x);
    out += `<line x1="${x.toFixed(1)}" y1="${T}" x2="${x.toFixed(1)}" y2="${T + ph}" class="${vl.cls || "cross"}"/>`;
    if (vl.label) out += `<text x="${(x + 4).toFixed(1)}" y="${T + 12}" class="pplot-note">${esc(vl.label)}</text>`;
  }
  // Filled areas between two curves
  for (const a of areas) {
    const d = a.top.map(([x, y], i) => `${i ? "L" : "M"}${X(x).toFixed(1)} ${Y(y).toFixed(1)}`).join("") +
      [...a.bot].reverse().map(([x, y]) => `L${X(x).toFixed(1)} ${Y(y).toFixed(1)}`).join("") + "Z";
    out += `<path d="${d}" class="${a.cls || "fillup"}"/>`;
  }
  // Curves
  for (const c of curves) out += `<path d="${path(c.pts)}" class="${c.cls}"/>`;
  // Dots
  for (const d of dots) out += `<circle cx="${X(d.x).toFixed(1)}" cy="${Y(d.y).toFixed(1)}" r="${d.r || 4.5}" class="${d.cls}"/>`;
  const svg = `<svg class="curve pplot" viewBox="0 0 ${W} ${H}" role="img">${out}</svg>`;
  if (box) box.innerHTML = svg;
  return svg;
}

const pLeg = (pa, pb, cmp, extra = "") => `<div class="legend">${cmp ? `<span><i class="key a"></i>${esc(pa.short)}</span><span><i class="key b"></i>${esc(pb.short)}</span>` : `<span><i class="key b"></i>${esc(pa.short)}</span>`}${extra}</div>`;
const pSlide = (id, label, min, max, step, val, outTxt) => `<label class="slide"><span>${esc(label)} <output data-o="${id}">${esc(outTxt)}</output></span><input type="range" data-k="${id}" min="${min}" max="${max}" step="${step}" value="${val}"></label>`;
const pToggle = (opts, cur) => `<div class="chips">${opts.map(([v, l]) => `<button type="button" data-t="${esc(v)}" aria-pressed="${v === cur}">${esc(l)}</button>`).join("")}</div>`;

// 1. Faster pedal reading (100 Hz vs 50 Hz)
PSCENE.pedal_10ms = (box, f, pa, pb, cmp) => {
  let at = 4;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const stepCurve = (period, t0) => {
    const first = Math.ceil(t0 / period) * period;
    const pts = [[0, 0], [first, 0], [first, 1], [60, 1]];
    return { pts, wait: first - t0 };
  };
  const draw = () => {
    const cA = stepCurve(hasA ? 10 : 20, at), cB = stepCurve(hasB ? 10 : 20, at);
    const saved = Math.max(0, cA.wait - cB.wait);
    box.innerHTML = `<div class="g"></div><p class="now">${cmp ? `${esc(pa.short)} waits <b>${cA.wait} ms</b> · ${esc(pb.short)} waits <b>${cB.wait} ms</b>${saved ? ` (${saved} ms sooner)` : " (same tick)"}` : `Waits <b>${cA.wait} ms</b> for next ECU pass`}</p>${pLeg(pa, pb, cmp)}${pSlide("at", "When your foot starts moving", 1, 19, 1, at, `${at} ms`)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 60, y0: 0, y1: 1.2, xTicks: 6, yTicks: 2, xLab: "ms",
      xFmt: (v) => `${v}`, yFmt: (v) => (v === 0 ? "Off" : v >= 1 ? "Sees press" : ""),
      vlines: [{ x: at, cls: "cross", label: "Foot moves" }],
      curves: cmp ? [{ pts: cA.pts, cls: "la" }, { pts: cB.pts, cls: "lb" }] : [{ pts: cA.pts, cls: "lb" }],
      dots: cmp ? [{ x: at + cA.wait, y: 1, cls: "pa" }, { x: at + cB.wait, y: 1, cls: "pb" }] : [{ x: at + cA.wait, y: 1, cls: "pb" }],
    });
    $("input", box).oninput = (e) => { at = +e.target.value; draw(); };
  };
  draw();
};

// 2. 4x finer bottom of the gas pedal
PSCENE.pedal_fine = (box, f, pa, pb, cmp) => {
  let ped = 2.0;
  const maxB = f.by_prog[pb.id]?.vals?.pf_max ?? 9.4;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const dem = (pct, fine, lim) => {
    const cnt = pct * 2.55;
    if (!fine || cnt > lim * 2.55) return Math.floor(cnt) * 0.9;
    const q = Math.floor(cnt * 4) / 4;
    return q <= 1 ? q * 0.9 : q * 0.9;
  };
  const makePts = (fine, lim) => {
    const pts = [];
    for (let x = 0; x <= 10.5; x += 0.05) pts.push([x, dem(x, fine, lim)]);
    return pts;
  };
  const draw = () => {
    const yA = dem(ped, hasA, maxB), yB = dem(ped, hasB, maxB);
    box.innerHTML = `<div class="g"></div><p class="now">At <b>${ped.toFixed(1)}%</b> pedal: ${cmp ? `${esc(pa.short)} asks <b>${yA.toFixed(1)}%</b> · ${esc(pb.short)} asks <b>${yB.toFixed(1)}%</b>` : `asks <b>${yA.toFixed(1)}%</b>`}</p>${pLeg(pa, pb, cmp)}${pSlide("p", "Press the gas pedal lightly", 0, 10, 0.1, ped, `${ped.toFixed(1)}%`)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 10.5, y0: 0, y1: 25, xTicks: 5, yTicks: 5, xLab: "Pedal %", yLab: "Pull asked",
      xFmt: (v) => `${v.toFixed(0)}%`, yFmt: (v) => `${v.toFixed(0)}%`,
      bands: [{ x: [0, Math.min(10.5, maxB)], cls: "nofuel", label: `4× fine zone (to ${maxB.toFixed(1)}%)`, lx: 0.3, ly: 22.5 }],
      vlines: [{ x: ped, cls: "cross" }],
      curves: cmp ? [{ pts: makePts(hasA, maxB), cls: "la" }, { pts: makePts(hasB, maxB), cls: "lb" }] : [{ pts: makePts(hasA, maxB), cls: "lb" }],
      dots: cmp ? [{ x: ped, y: yA, cls: "pa" }, { x: ped, y: yB, cls: "pb" }] : [{ x: ped, y: yA, cls: "pb" }],
    });
    $("input", box).oninput = (e) => { ped = +e.target.value; draw(); };
  };
  draw();
};

// 3. Smooth S-curve across drivetrain slack
PSCENE.scurve_lash = (box, f, pa, pb, cmp) => {
  let mode = "gear";
  const vB = f.by_prog[pb.id]?.vals || {};
  const band = vB.sc_band ?? 6, minScale = vB.sc_min ?? 0.44, jerk = vB.sc_jerk ?? 0.88;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const sim = (on, neutral) => {
    let tq = -16, prevStep = 0;
    const pts = [[0, tq]];
    for (let i = 1; i <= 40; i++) {
      const target = 34;
      let baseStep = tq < -5 ? 2.4 : tq < 5 ? 1.5 : 2.8;
      if (neutral) baseStep = 5.5;
      let step = Math.min(target - tq, baseStep);
      if (on && !neutral) {
        if (Math.abs(tq) < band) {
          const frac = minScale + (1 - minScale) * (Math.abs(tq) / band);
          step *= frac;
        }
        if (step > prevStep + jerk) step = prevStep + jerk;
        if (step < prevStep - jerk) step = Math.max(0, prevStep - jerk);
      }
      tq = Math.min(target, tq + step);
      prevStep = step;
      pts.push([i * 0.01, tq]);
    }
    return pts;
  };
  const draw = () => {
    const neutral = mode === "neutral";
    const pA = sim(hasA, neutral), pB = sim(hasB, neutral);
    box.innerHTML = `${pToggle([["gear", "In gears 1–5"], ["neutral", "Neutral (shifts & blips)"]], mode)}<div class="g"></div><p class="now">${neutral ? "In neutral, both follow the exact same crisp ramp — blips are untouched." : `Across ±${band} Nm (drivetrain slack), ${esc(pb.short)} slows smoothly to ${Math.round(minScale * 100)}% and rounds the corners.`}</p>${pLeg(pa, pb, cmp)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 0.4, y0: -20, y1: 40, xTicks: 4, yTicks: 3, xLab: "seconds", yLab: "Pull (Nm)",
      xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `${v > 0 ? "+" : ""}${v.toFixed(0)}`,
      bands: neutral ? [] : [{ y: [-band, band], cls: "nofuel", label: `Slack zone (±${band} Nm)`, lx: 0.21, ly: band - 2.5 }],
      curves: cmp ? [{ pts: pA, cls: "la" }, { pts: pB, cls: "lb" }] : [{ pts: pA, cls: "lb" }],
    });
    for (const b of box.querySelectorAll("[data-t]")) b.onclick = () => { mode = b.dataset.t; draw(); };
  };
  draw();
};

// 4. Damping Air Reserve (real RPM cap curve + pre-fill preview)
PSCENE.damping_air_reserve = (box, f, pa, pb, cmp) => {
  let rpm = 1400;
  const vB = f.by_prog[pb.id]?.vals || {};
  const rpms = vB.dr_rpm || [800, 1216, 1600, 2016, 3008, 4000, 4992, 6016];
  const caps = (vB.dr_cap || [16, 16, 14, 11, 7, 3, 0, 0]).map((c) => c * (vB.dr_scale ?? 1));
  const interp = (r) => {
    if (r <= rpms[0]) return caps[0];
    if (r >= rpms.at(-1)) return caps.at(-1);
    for (let i = 0; i < rpms.length - 1; i++) {
      if (r <= rpms[i + 1]) { const t = (r - rpms[i]) / (rpms[i + 1] - rpms[i]); return caps[i] + t * (caps[i + 1] - caps[i]); }
    }
    return 0;
  };
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const draw = () => {
    const cap = interp(rpm);
    const ptsB = rpms.map((r, i) => [r, hasB ? caps[i] : 0]);
    const ptsA = rpms.map((r, i) => [r, hasA ? caps[i] : 0]);
    // Second mini-visual: air pre-fill vs smooth delivered pull during a 0.35 s press
    const airB = [], pull = [], airA = [];
    for (let t = 0; t <= 0.4; t += 0.02) {
      const target = t < 0.04 ? 0 : 45;
      const ramp = t < 0.04 ? 0 : Math.min(45, (t - 0.04) * 180);
      const res = hasB ? Math.min(cap, Math.max(0, target - ramp)) : 0;
      const lagA = Math.max(0, ramp - (t < 0.25 ? (0.25 - t) * 50 : 0));
      pull.push([t, ramp]);
      airB.push([t, ramp + res]);
      airA.push([t, hasA ? ramp + Math.min(cap, Math.max(0, target - ramp)) : lagA]);
    }
    box.innerHTML = `<div class="g1"></div><p class="now">At <b>${rpm.toLocaleString()} rpm</b>: ${cap > 0.1 ? `up to <b>+${cap.toFixed(1)} Nm</b> of air pre-filled while the ramp climbs, then <b>0 Nm</b> once steady` : "<b>0 Nm</b> (air fills fast enough on its own at high revs)"}.</p><div class="g2"></div>${pLeg(pa, pb, cmp, '<span><i class="swatch cool"></i>Air ready ahead of ramp</span>')}${pSlide("r", "Engine revs", 800, 5500, 100, rpm, `${rpm.toLocaleString()} rpm`)}`;
    pPlot($(".g1", box), {
      H: 150, x0: 800, x1: 6000, y0: 0, y1: Math.max(18, Math.ceil(Math.max(...caps) + 2)), xTicks: 5, yTicks: 3, xLab: "rpm", yLab: "Max air pre-fill (Nm)",
      xFmt: (v) => `${(v / 1000).toFixed(1)}k`, yFmt: (v) => `+${v.toFixed(0)}`,
      vlines: [{ x: rpm, cls: "cross" }],
      curves: cmp ? [{ pts: ptsA, cls: "la" }, { pts: ptsB, cls: "lb" }] : [{ pts: ptsA, cls: "lb" }],
      dots: [{ x: rpm, y: hasB ? cap : 0, cls: "pb" }],
    });
    pPlot($(".g2", box), {
      H: 145, x0: 0, x1: 0.4, y0: 0, y1: 60, xTicks: 4, yTicks: 3, xLab: "Press (seconds)", yLab: "Pull / air (Nm)",
      xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `${v.toFixed(0)}`,
      areas: hasB ? [{ top: airB, bot: pull, cls: "fillup" }] : [],
      curves: [{ pts: airA, cls: "la" }, { pts: pull, cls: "lb" }],
    });
    $("input", box).oninput = (e) => { rpm = +e.target.value; draw(); };
  };
  draw();
};

// 5. Light-pedal stall help
PSCENE.idle_support = (box, f, pa, pb, cmp) => {
  let scen = "load";
  const capA = f.by_prog[pa.id]?.vals?.ls_imax || 0, capB = f.by_prog[pb.id]?.vals?.ls_imax || 0;
  const curve = (cap, isClutch) => {
    const dip = isClutch ? (cap >= 19 ? 41 : cap >= 17 ? 48 : 207) : (cap >= 19 ? 32 : cap >= 17 ? 37 : 192);
    const pts = [];
    for (let t = 0; t <= 2.0; t += 0.05) {
      const drop = t < 0.2 ? 0 : dip * Math.exp(-Math.pow((t - 0.65) / 0.38, 2));
      pts.push([t, 785 - drop]);
    }
    return { pts, low: Math.round(785 - dip) };
  };
  const draw = () => {
    const isCl = scen === "clutch";
    const cA = curve(capA, isCl), cB = curve(capB, isCl);
    box.innerHTML = `${pToggle([["load", "1% gas + sudden 12 Nm load"], ["clutch", "4% gas + clutch bite (LPG)"]], scen)}<div class="g"></div><p class="now">Lowest revs: ${cmp ? `${esc(pa.short)} <b>${cA.low} rpm</b> → ${esc(pb.short)} <b>${cB.low} rpm</b>` : `<b>${cA.low} rpm</b>`}${capA && capB && capA !== capB ? ` (cap tightened ${capA} → ${capB} Nm for extra safety margin)` : ""}</p>${pLeg(pa, pb, cmp)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 2.0, y0: 520, y1: 840, xTicks: 4, yTicks: 4, xLab: "seconds", yLab: "Revs",
      xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `${v.toFixed(0)}`,
      bands: [{ y: [520, 620], cls: "danger", label: "Bog / stall zone", lx: 1.28, ly: 545 }],
      hlines: [{ y: 785, cls: "ghostline", label: "Idle target" }],
      curves: cmp ? [{ pts: cA.pts, cls: "la" }, { pts: cB.pts, cls: "lb" }] : [{ pts: cA.pts, cls: "lb" }],
    });
    for (const b of box.querySelectorAll("[data-t]")) b.onclick = () => { scen = b.dataset.t; draw(); };
  };
  draw();
};

// 6. Idle anti-stacking
PSCENE.idle_anti_stack = (box, f, pa, pb, cmp) => {
  let wound = 13.5;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const make = (on) => {
    const pts = [];
    for (let t = 0; t <= 0.6; t += 0.02) {
      const pedAdd = t < 0.15 ? 0 : Math.min(20, (t - 0.15) * 120);
      const base = 14 + wound;
      const val = on ? base + Math.max(0, pedAdd - Math.min(wound, pedAdd * 0.6)) : base + pedAdd;
      pts.push([t, val]);
    }
    return pts;
  };
  const draw = () => {
    const pA = make(hasA), pB = make(hasB);
    box.innerHTML = `<div class="g"></div><p class="now">Touching 3.5% gas after creeping: ${cmp ? `${esc(pa.short)} jumps to <b>${pA.at(-1)[1].toFixed(0)} Nm</b> · ${esc(pb.short)} eases to <b>${pB.at(-1)[1].toFixed(0)} Nm</b>` : `eases to <b>${pA.at(-1)[1].toFixed(0)} Nm</b>`}</p>${pLeg(pa, pb, cmp)}${pSlide("w", "Idle pull wound up from creeping", 0, 15, 0.5, wound, `+${wound.toFixed(1)} Nm`)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 0.6, y0: 10, y1: 52, xTicks: 3, yTicks: 4, xLab: "seconds", yLab: "Requested pull (Nm)",
      xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `${v.toFixed(0)}`,
      vlines: [{ x: 0.15, cls: "cross", label: "Touch gas (3.5%)" }],
      curves: cmp ? [{ pts: pA, cls: "la" }, { pts: pB, cls: "lb" }] : [{ pts: pA, cls: "lb" }],
    });
    $("input", box).oninput = (e) => { wound = +e.target.value; draw(); };
  };
  draw();
};

// 7. Instant spark cushion at very low revs
PSCENE.low_rpm_cushion = (box, f, pa, pb, cmp) => {
  let rpm = 900, ped = 4;
  const vB = f.by_prog[pb.id]?.vals || {};
  const mx = vB.ls_res_max ?? 6, rpmEnd = vB.ls_res_rpm ?? 1250, pedEnd = vB.ls_res_ped ?? 11.8;
  const hasB = f.by_prog[pb.id]?.state === "on";
  const calc = (r, p) => {
    if (!hasB) return 0;
    const fr = r <= 850 ? 1 : r >= rpmEnd ? 0 : (rpmEnd - r) / (rpmEnd - 850);
    const fp = p <= 0 || p >= pedEnd ? 0 : (pedEnd - p) / pedEnd;
    return mx * fr * fp;
  };
  const draw = () => {
    const cur = calc(rpm, ped);
    const pts = [];
    for (let r = 700; r <= 1500; r += 25) pts.push([r, calc(r, ped)]);
    box.innerHTML = `<div class="g"></div><p class="now">Instant spark cushion ready right now: <b>+${cur.toFixed(1)} Nm</b>${cur === 0 ? " (off here — zero extra fuel)" : ""}</p>${pLeg(pa, pb, cmp)}${pSlide("r", "Engine revs", 700, 1500, 25, rpm, `${rpm} rpm`)}${pSlide("p", "Gas pedal", 0, 15, 0.5, ped, `${ped.toFixed(1)}%`)}`;
    pPlot($(".g", box), {
      H: 155, x0: 700, x1: 1500, y0: 0, y1: Math.max(8, mx + 2), xTicks: 4, yTicks: 4, xLab: "rpm", yLab: "Instant pull ready (Nm)",
      xFmt: (v) => `${v.toFixed(0)}`, yFmt: (v) => `+${v.toFixed(0)}`,
      vlines: [{ x: rpm, cls: "cross" }],
      curves: cmp ? [{ pts: [[700, 0], [1500, 0]], cls: "la" }, { pts, cls: "lb" }] : [{ pts, cls: "lb" }],
      dots: [{ x: rpm, y: cur, cls: "pb" }],
    });
    const ins = box.querySelectorAll("input");
    ins[0].oninput = (e) => { rpm = +e.target.value; draw(); };
    ins[1].oninput = (e) => { ped = +e.target.value; draw(); };
  };
  draw();
};

// 8. Stop idle memory draining while coasting
PSCENE.coast_idle_freeze = (box, f, pa, pb, cmp) => {
  const band = f.by_prog[pb.id]?.vals?.iz_band ?? 100;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const make = (on) => {
    const pts = [];
    for (let t = 0; t <= 5; t += 0.1) {
      if (t < 3.0) pts.push([t, on ? 0 : -t * 2.2]);
      else pts.push([t, on ? 0 : -6.6 * Math.exp(-(t - 3.0) * 1.4)]);
    }
    return pts;
  };
  box.innerHTML = `<div class="g"></div><p class="now">Coasting above idle +${band} rpm: ${cmp ? `${esc(pa.short)} winds idle memory negative → rev dip on clutch-in · ${esc(pb.short)} freezes it flat` : "holds idle memory steady while coasting"}</p>${pLeg(pa, pb, cmp)}`;
  pPlot($(".g", box), {
    x0: 0, x1: 5, y0: -9, y1: 3, xTicks: 5, yTicks: 4, xLab: "seconds", yLab: "Idle memory (Nm)",
    xFmt: (v) => `${v.toFixed(0)}s`, yFmt: (v) => `${v > 0 ? "+" : ""}${v.toFixed(0)}`,
    bands: [{ x: [0, 3], cls: "nofuel", label: "Coasting in gear (> 3 km/h)", lx: 0.15, ly: 1.6 }],
    vlines: [{ x: 3, cls: "cross", label: "Clutch pressed" }],
    curves: cmp ? [{ pts: make(hasA), cls: "la" }, { pts: make(hasB), cls: "lb" }] : [{ pts: make(hasA), cls: "lb" }],
  });
};

// 9. Cold-start high-idle glide
PSCENE.cold_idle_glide = (box, f, pa, pb, cmp) => {
  let ect = 15;
  const vB = f.by_prog[pb.id]?.vals || {};
  const add = vB.cg_rpm ?? 160, dur = vB.cg_sec ?? 20, maxEct = vB.cg_ect ?? 45;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const baseIdle = (c) => (c <= 0 ? 1020 : c >= 70 ? 780 : 1020 - ((c / 70) * 240));
  const curve = (on) => {
    const base = baseIdle(ect), active = on && ect < maxEct;
    const pts = [];
    for (let t = 0; t <= Math.max(25, dur + 5); t += 1) {
      const lift = active && t < dur ? add * (1 - t / dur) : 0;
      pts.push([t, Math.min(1150, base + lift)]);
    }
    return pts;
  };
  const draw = () => {
    const warm = ect >= maxEct, base = Math.round(baseIdle(ect)), peak = warm ? base : Math.min(1150, base + add);
    box.innerHTML = `<div class="g"></div><p class="now">Starting at <b>${ect} °C</b> coolant: ${warm ? "<b>Warm start — 0 rpm added</b> (identical to Factory)." : `starts at <b>${peak} rpm</b> (+${peak - base} rpm) and glides smoothly to ${base} rpm over ${dur} s.`}</p>${pLeg(pa, pb, cmp)}${pSlide("t", "Coolant temperature at startup", 0, 90, 5, ect, `${ect} °C`)}`;
    pPlot($(".g", box), {
      x0: 0, x1: Math.max(25, dur + 5), y0: 700, y1: 1260, xTicks: 5, yTicks: 4, xLab: "seconds after start", yLab: "Idle target (rpm)",
      xFmt: (v) => `${v.toFixed(0)}s`, yFmt: (v) => `${v.toFixed(0)}`,
      hlines: [{ y: 1216, cls: "ghostline", label: "Safety monitor ceiling (1,216)" }, { y: 1150, cls: "cross", label: "Hard cap (1,150)" }],
      curves: cmp ? [{ pts: curve(hasA), cls: "la" }, { pts: curve(hasB), cls: "lb" }] : [{ pts: curve(hasA), cls: "lb" }],
    });
    $("input", box).oninput = (e) => { ect = +e.target.value; draw(); };
  };
  draw();
};

// 10. Cruise: tap by 2 km/h, hold to jump by 10 km/h
PSCENE.cruise_tens = (box, f, pa, pb, cmp) => {
  let spd = 83;
  const grid = f.by_prog[pb.id]?.vals?.cs_grid ?? 10, near = f.by_prog[pb.id]?.vals?.cs_near ?? 0.5;
  const snap = (v, dir) => {
    const rem = v % grid;
    if (dir > 0) return Math.min(238, (grid - rem <= near ? Math.ceil(v / grid) + 1 : rem <= near ? Math.floor(v / grid) + 1 : Math.ceil(v / grid)) * grid);
    return Math.max(25, (rem <= near ? Math.floor(v / grid) - 1 : grid - rem <= near ? Math.ceil(v / grid) - 1 : Math.floor(v / grid)) * grid);
  };
  const draw = () => {
    box.innerHTML = `<div class="pbox"><div class="pcruise-num"><span>True speed (GPS / ECU)</span><b>${spd} km/h</b><small>Speedo needle reads ~${spd + 4}–${spd + 5} km/h</small></div>
      <div class="row"><button type="button" data-a="m10">Hold − (next ${grid})</button><button type="button" data-a="m2">Tap −2</button><button type="button" data-a="p2">Tap +2</button><button type="button" data-a="p10">Hold + (next ${grid})</button><button type="button" class="plain" data-a="rst">Reset to 83</button></div>
      <p class="dim small" style="margin-top:8px">Try holding + from 83: jumps cleanly to 90 → 100 → 110 (once per second). Short clicks still nudge by 2 km/h.</p></div>`;
    for (const b of box.querySelectorAll("[data-a]")) b.onclick = () => {
      const a = b.dataset.a;
      if (a === "p2") spd = Math.min(238, spd + 2);
      else if (a === "m2") spd = Math.max(25, spd - 2);
      else if (a === "p10") spd = snap(spd, 1);
      else if (a === "m10") spd = snap(spd, -1);
      else spd = 83;
      draw();
    };
  };
  draw();
};

// 11. Cruise stays armed across quick gear changes
PSCENE.cruise_shift = (box, f, pa, pb, cmp) => {
  let hold = 1.4;
  const maxHold = f.by_prog[pb.id]?.vals?.cr_cl_max ?? 3.5;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const make = (on) => {
    const survived = on && hold <= maxHold;
    const pts = [[0, 38], [1.0, 38], [1.02, 0], [1.0 + hold, 0]];
    if (survived) { pts.push([1.0 + hold + 0.35, 36], [7.0, 36]); }
    else { pts.push([7.0, 0]); }
    return pts;
  };
  const draw = () => {
    const ok = hold <= maxHold;
    box.innerHTML = `<div class="g"></div><p class="now">Clutch held for <b>${hold.toFixed(1)} s</b>: ${ok ? `${esc(pb.short)} cuts pull to 0 immediately, then <b>resumes smoothly</b> after the shift (Factory drops out).` : `Over ${maxHold} s limit — <b>both cancel cruise cleanly</b>.`}</p>${pLeg(pa, pb, cmp)}${pSlide("h", "How long you hold the clutch", 0.5, 5.0, 0.1, hold, `${hold.toFixed(1)} s`)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 7.0, y0: 0, y1: 48, xTicks: 7, yTicks: 3, xLab: "seconds", yLab: "Cruise pull (Nm)",
      xFmt: (v) => `${v.toFixed(0)}s`, yFmt: (v) => `${v.toFixed(0)}`,
      bands: [{ x: [1.0, 1.0 + hold], cls: "nofuel", label: "Clutch pressed (0 Nm)", lx: 1.08, ly: 43 }],
      curves: cmp ? [{ pts: make(hasA), cls: "la" }, { pts: make(hasB), cls: "lb" }] : [{ pts: make(hasA), cls: "lb" }],
    });
    $("input", box).oninput = (e) => { hold = +e.target.value; draw(); };
  };
  draw();
};

// 12. Smoother cruise pull & gentle stalk Cancel
PSCENE.cruise_smooth_cancel = (box, f, pa, pb, cmp) => {
  let trig = "stalk";
  const rate = f.by_prog[pb.id]?.vals?.cr_so_rate ?? 6.25;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const make = (on, isBrake) => {
    const pts = [];
    for (let t = 0; t <= 1.2; t += 0.01) {
      let y;
      if (t < 0.6) {
        const raw = 32 + Math.floor(t * 10) * 2.5;
        y = on ? 32 + t * 25 : raw;
      } else if (isBrake || !on) {
        y = 0;
      } else {
        y = Math.max(0, 47 - (t - 0.6) * rate * 100);
      }
      pts.push([t, y]);
    }
    return pts;
  };
  const draw = () => {
    const isBrake = trig === "brake";
    box.innerHTML = `${pToggle([["stalk", "Press Cancel on stalk"], ["brake", "Touch the brake pedal"]], trig)}<div class="g"></div><p class="now">${isBrake ? "<b>Brake pedal:</b> cuts pull vertically to 0 in a single 0.01 s tick in every program." : `<b>Stalk Cancel:</b> ${esc(pb.short)} smooths the 0.1 s cruise steps and glides pull off gently instead of dropping abruptly.`}</p>${pLeg(pa, pb, cmp)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 1.2, y0: 0, y1: 55, xTicks: 6, yTicks: 3, xLab: "seconds", yLab: "Cruise pull (Nm)",
      xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `${v.toFixed(0)}`,
      vlines: [{ x: 0.6, cls: "cross", label: isBrake ? "Brake touched" : "Cancel pressed" }],
      curves: cmp ? [{ pts: make(hasA, isBrake), cls: "la" }, { pts: make(hasB, isBrake), cls: "lb" }] : [{ pts: make(hasA, isBrake), cls: "lb" }],
    });
    for (const b of box.querySelectorAll("[data-t]")) b.onclick = () => { trig = b.dataset.t; draw(); };
  };
  draw();
};

// 13. Air lead (real RPM curve from p2 vs p3)
PSCENE.air_lead = (box, f, pa, pb, cmp) => {
  const mk = (pid) => {
    const d = f.by_prog[pid], v = d?.vals || {};
    const rpms = v.al_rpm || [800, 1216, 1600, 2016, 3008, 4000, 4992, 6016];
    const up = v.al_up || rpms.map(() => 0);
    return rpms.map((r, i) => [r, d?.state === "on" ? up[i] : 0]);
  };
  const pA = mk(pa.id), pB = mk(pb.id);
  const noteB = f.by_prog[pb.id]?.state === "off" ? `${esc(pb.short)} has Air lead <b>Off by default</b> (replaced by Damping Air Reserve).` : `${esc(pb.short)} boosts opening most at low revs where the intake fills slowest.`;
  box.innerHTML = `<div class="g"></div><p class="now">${noteB}</p>${pLeg(pa, pb, cmp)}`;
  pPlot($(".g", box), {
    H: 165, x0: 800, x1: 6000, y0: 0, y1: 1.8, xTicks: 5, yTicks: 3, xLab: "rpm", yLab: "Air lead gain",
    xFmt: (v) => `${(v / 1000).toFixed(1)}k`, yFmt: (v) => `${v.toFixed(1)}×`,
    curves: cmp ? [{ pts: pA, cls: "la" }, { pts: pB, cls: "lb" }] : [{ pts: pA, cls: "lb" }],
  });
};

// 14. Silky fuel-cut return to idle
PSCENE.fuelcut_reentry = (box, f, pa, pb, cmp) => {
  let foot = "off";
  const step = f.by_prog[pb.id]?.vals?.fc_step ?? 1.25;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const make = (on, touch) => {
    const pts = [];
    for (let i = 0; i <= 35; i++) {
      const t = i * 0.01;
      let y;
      if (t < 0.08) y = -18;
      else if (touch || !on) y = 4;
      else y = Math.min(4, -18 + (i - 8) * step);
      pts.push([t, y]);
    }
    return pts;
  };
  const draw = () => {
    const touch = foot === "gas";
    box.innerHTML = `${pToggle([["off", "Foot off gas (coasting to idle)"], ["gas", "Touch the gas pedal"]], foot)}<div class="g"></div><p class="now">${touch ? "<b>Touch the gas:</b> ramp cancels in 0.01 s — zero added delay." : `<b>Off-gas coast:</b> pull returns at ${step} Nm per 0.01 s (~0.16 s) instead of thumping back in one tick.`}</p>${pLeg(pa, pb, cmp)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 0.35, y0: -22, y1: 10, xTicks: 4, yTicks: 4, xLab: "seconds", yLab: "Pull floor (Nm)",
      xFmt: (v) => `${v.toFixed(2)}s`, yFmt: (v) => `${v > 0 ? "+" : ""}${v.toFixed(0)}`,
      vlines: [{ x: 0.08, cls: "cross", label: "Fuel returns" }],
      curves: cmp ? [{ pts: make(hasA, touch), cls: "la" }, { pts: make(hasB, touch), cls: "lb" }] : [{ pts: make(hasA, touch), cls: "lb" }],
    });
    for (const b of box.querySelectorAll("[data-t]")) b.onclick = () => { foot = b.dataset.t; draw(); };
  };
  draw();
};

// 15. Hot-oil exhaust camshaft protection
PSCENE.vvt_oil_park = (box, f, pa, pb, cmp) => {
  let oil = 98, rpm = 1100;
  const vB = f.by_prog[pb.id]?.vals || {};
  const lo = vB.op_lo ?? 106, hi = vB.op_hi ?? 135, rpmLim = vB.op_rpm ?? 1408;
  const draw = () => {
    const parked = oil >= hi || (oil >= lo && rpm <= rpmLim);
    box.innerHTML = `<div class="g"></div><p class="now">At <b>${oil} °C</b> oil and <b>${rpm.toLocaleString()} rpm</b>: ${parked ? `<span class="ptag new">Exhaust cam PARKED (protected)</span>` : `<span class="ptag">Normal exhaust cam timing</span>`}</p>${pSlide("o", "Estimated oil temperature", 70, 145, 1, oil, `${oil} °C`)}${pSlide("r", "Engine revs", 800, 4000, 100, rpm, `${rpm.toLocaleString()} rpm`)}`;
    pPlot($(".g", box), {
      H: 165, x0: 800, x1: 4000, y0: 70, y1: 145, xTicks: 4, yTicks: 3, xLab: "rpm", yLab: "Oil °C",
      xFmt: (v) => `${(v / 1000).toFixed(1)}k`, yFmt: (v) => `${v.toFixed(0)}°`,
      bands: [{ y: [hi, 145], cls: "danger", label: `All-rev park (≥${hi}°C)`, lx: 2200, ly: hi + 4 }],
      areas: [{ top: [[800, hi], [rpmLim, hi]], bot: [[800, lo], [rpmLim, lo]], cls: "danger" }],
      hlines: [{ y: lo, cls: "ghostline", label: `Low-rev park (${lo}°C ≤ ${rpmLim} rpm)` }],
      vlines: [{ x: rpmLim, cls: "ghostline" }],
      dots: [{ x: rpm, y: oil, r: 6, cls: parked ? "pb ring" : "pa ring" }],
    });
    const ins = box.querySelectorAll("input");
    ins[0].oninput = (e) => { oil = +e.target.value; draw(); };
    ins[1].oninput = (e) => { rpm = +e.target.value; draw(); };
  };
  draw();
};

// 16. Optional earlier camshaft response
PSCENE.vvt_cam_lead = (box, f, pa, pb, cmp) => {
  const mk = (lead) => {
    const pts = [];
    for (let t = 0; t <= 0.5; t += 0.02) {
      const start = lead ? 0.06 : 0.16;
      const y = t < start ? 10 : Math.min(35, 10 + (t - start) * 110);
      pts.push([t, y]);
    }
    return pts;
  };
  box.innerHTML = `<div class="g"></div><p class="now"><b>Off by default in p3.</b> When switched on live during a logged test, camshafts start moving ~0.1 s earlier as you press the gas.</p><div class="legend"><span><i class="key a"></i>Default (Factory / p3 off)</span><span><i class="key b"></i>If toggled On live</span></div>`;
  pPlot($(".g", box), {
    H: 155, x0: 0, x1: 0.5, y0: 0, y1: 42, xTicks: 5, yTicks: 4, xLab: "seconds", yLab: "Cam position (°)",
    xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `${v.toFixed(0)}°`,
    vlines: [{ x: 0.05, cls: "cross", label: "Foot presses gas" }],
    curves: [{ pts: mk(false), cls: "la" }, { pts: mk(true), cls: "lb" }],
  });
};

// 17. Prepare engine before radiator fan starts
PSCENE.fan_lead_inrush = (box, f, pa, pb, cmp) => {
  const dlyB = f.by_prog[pb.id]?.vals?.fl_dly ?? 0.3;
  const inrB = f.by_prog[pb.id]?.vals?.fi_on ? (f.by_prog[pb.id]?.vals?.fi_nm ?? 4) : 0;
  const dlyA = f.by_prog[pa.id]?.vals?.fl_dly ?? 0;
  const inrA = f.by_prog[pa.id]?.vals?.fi_on ? (f.by_prog[pa.id]?.vals?.fi_nm ?? 0) : 0;
  const dipCurve = (dly, inr) => {
    const dip = inr > 0 ? 37 : dly > 0 ? 52 : 63;
    const pts = [];
    for (let t = 0; t <= 1.6; t += 0.04) {
      const peakT = dly + 0.35;
      const y = t < dly ? 786 : 786 - dip * Math.exp(-Math.pow((t - peakT) / 0.28, 2));
      pts.push([t, y]);
    }
    return { pts, dip };
  };
  const cA = dipCurve(dlyA, inrA), cB = dipCurve(dlyB, inrB);
  box.innerHTML = `<div class="g"></div><p class="now">Idle dip when radiator fan kicks in: ${cmp ? `${esc(pa.short)} drops <b>−${cA.dip} rpm</b> → ${esc(pb.short)} drops <b>−${cB.dip} rpm</b>` : `drops <b>−${cA.dip} rpm</b>`}</p>${pLeg(pa, pb, cmp)}`;
  pPlot($(".g", box), {
    x0: 0, x1: 1.6, y0: 700, y1: 805, xTicks: 4, yTicks: 4, xLab: "seconds", yLab: "Idle revs",
    xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `${v.toFixed(0)}`,
    vlines: [{ x: 0.02, cls: "ghostline", label: "ECU adds fan pull" }, ...(dlyB > 0 ? [{ x: dlyB, cls: "cross", label: `Relay closes (+${inrB} Nm pulse)` }] : [])],
    curves: cmp ? [{ pts: cA.pts, cls: "la" }, { pts: cB.pts, cls: "lb" }] : [{ pts: cA.pts, cls: "lb" }],
  });
};

// 18. Early overheat chime & flashing engine light
PSCENE.overheat_warning = (box, f, pa, pb, cmp) => {
  let t = 104;
  const hi = f.by_prog[pb.id]?.vals?.oh_hi ?? 109.5, lo = f.by_prog[pb.id]?.vals?.oh_lo ?? 106.5;
  const draw = () => {
    const stages = [
      ["Fan stage 1", 100, t >= 100],
      ["Fan stage 2 (full speed)", 105, t >= 105],
      ["Cluster red coolant lamp", 107, t >= 107],
      [`ECU chime + flashing engine light`, hi, t >= hi],
      ["A/C compressor cuts off", 112, t >= 112],
    ];
    const pct = Math.max(0, Math.min(100, ((t - 90) / 26) * 100));
    box.innerHTML = `<div class="pbox"><div class="bands">
      ${stages.map(([n, thr, on]) => `<div class="band"><span>${on ? "<b>" : ""}${esc(n)}${on ? "</b>" : ""}</span><span class="n">${thr} °C</span><div class="track"><i class="bar ${on ? "on b" : ""}" style="left:${((thr - 90) / 26 * 100).toFixed(1)}%;right:0"></i></div></div>`).join("")}
      <div class="cursor" style="left:${pct.toFixed(1)}%"></div></div>
      <p class="now" style="margin-top:8px">At <b>${t.toFixed(1)} °C</b>: ${t >= hi ? `<span class="ptag new">Chime every 10 s + flashing lamp</span> (clears below ${lo} °C)` : t >= 107 ? "Cluster red coolant lamp is on." : t >= 100 ? "Radiator fan is cooling normally." : "Normal operating temperature."}</p>
      ${pSlide("t", "Coolant temperature", 90, 116, 0.5, t, `${t.toFixed(1)} °C`)}</div>`;
    $("input", box).oninput = (e) => { t = +e.target.value; draw(); };
  };
  draw();
};

// 19. Instant catch for A/C and electrical loads
PSCENE.ac_elec_catch = (box, f, pa, pb, cmp) => {
  let kind = "ac";
  const acCap = f.by_prog[pb.id]?.vals?.ac_cap ?? 8, elCap = f.by_prog[pb.id]?.vals?.el_nm ?? 4;
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const make = (on, isAc) => {
    const pts = [], load = isAc ? acCap : elCap;
    for (let t = 0; t <= 2.0; t += 0.04) {
      let y = 0;
      if (t >= 0.2) {
        if (isAc) y = on ? load : load * (1 - Math.exp(-(t - 0.2) / 0.75));
        else y = on ? load * Math.exp(-(t - 0.2) / 0.55) : 0;
      }
      pts.push([t, y]);
    }
    return pts;
  };
  const draw = () => {
    const isAc = kind === "ac";
    box.innerHTML = `${pToggle([["ac", "A/C compressor clutches in"], ["el", "Sudden ≥0.4 V electrical dip"]], kind)}<div class="g"></div><p class="now">${isAc ? `${esc(pb.short)} adds up to +${acCap} Nm immediately instead of waiting on the factory's 1.3 s filter (zero extra A/C cycles).` : `${esc(pb.short)} catches sudden electrical dips immediately with up to +${elCap} Nm (fan + elec + A/C capped at 10 Nm total).`}</p>${pLeg(pa, pb, cmp)}`;
    pPlot($(".g", box), {
      x0: 0, x1: 2.0, y0: 0, y1: Math.max(10, acCap + 2), xTicks: 4, yTicks: 4, xLab: "seconds", yLab: "Added idle pull (Nm)",
      xFmt: (v) => `${v.toFixed(1)}s`, yFmt: (v) => `+${v.toFixed(0)}`,
      vlines: [{ x: 0.2, cls: "cross", label: isAc ? "A/C engages" : "Voltage dips ≥0.4 V" }],
      curves: cmp ? [{ pts: make(hasA, isAc), cls: "la" }, { pts: make(hasB, isAc), cls: "lb" }] : [{ pts: make(hasA, isAc), cls: "lb" }],
    });
    for (const b of box.querySelectorAll("[data-t]")) b.onclick = () => { kind = b.dataset.t; draw(); };
  };
  draw();
};

// 20. Clutch pedal required for one-touch starting
PSCENE.clutch_start = (box, f, pa, pb, cmp) => {
  let clutch = "down", key = "flick";
  const hold = f.by_prog[pb.id]?.vals?.ct_hold ?? 3;
  const draw = () => {
    const res = clutch === "down"
      ? (key === "flick" ? "Cranks immediately (up to 2 s one-touch; stops right away if you lift the clutch)." : "Cranks immediately while key is held.")
      : (key === "flick" ? "Stays silent — car won't lurch if left in gear." : `Waits ${hold} s as a safety override, then cranks only while you keep holding the key.`);
    box.innerHTML = `<div class="pbox">
      <div class="pbar" style="margin:0 0 8px">${pToggle([["down", "Clutch pressed"], ["up", "Clutch up"]], clutch)}${pToggle([["flick", "Quick flick of key"], ["hold", `Hold key (${hold} s)`]], key)}</div>
      <p class="now"><b>${esc(pb.short)}:</b> ${res}</p>
      ${cmp && pa.id === "stock" ? `<p class="dim small"><b>Factory:</b> Cranks immediately even with clutch up.</p>` : ""}</div>`;
    const chips = box.querySelectorAll(".chips");
    for (const b of chips[0].querySelectorAll("[data-t]")) b.onclick = () => { clutch = b.dataset.t; draw(); };
    for (const b of chips[1].querySelectorAll("[data-t]")) b.onclick = () => { key = b.dataset.t; draw(); };
  };
  draw();
};

// 21. Fuel-pump prime & delayed crank pre-prime
PSCENE.pump_preprime = (box, f, pa, pb, cmp) => {
  let mins = 5;
  const thr = (f.by_prog[pb.id]?.vals?.pp_idle_thr ?? 180) / 60, dly = f.by_prog[pb.id]?.vals?.pp_dly_t ?? 1.5;
  const hasDlyB = f.by_prog[pb.id]?.vals?.pp_dly_on === 1;
  const draw = () => {
    const wait = hasDlyB && mins >= thr ? dly : 0;
    box.innerHTML = `<div class="pbox"><div class="bands">
      <div class="band"><span>Fuel pump pre-prime</span><span class="n">${wait ? `${wait.toFixed(1)} s` : "Not needed"}</span><div class="track"><i class="bar ${wait ? "on b" : ""}" style="left:0;width:${(wait / 4 * 100).toFixed(1)}%"></i></div></div>
      <div class="band"><span>Starter turns engine</span><span class="n">${wait ? `Starts at ${wait.toFixed(1)} s` : "Immediate"}</span><div class="track"><i class="bar on a" style="left:${(wait / 4 * 100).toFixed(1)}%;width:35%"></i></div></div>
    </div><p class="now" style="margin-top:8px">Sat for <b>${mins} min</b>: ${wait ? `builds fuel rail pressure for <b>${wait.toFixed(1)} s</b> first, then cranks (key & clutch checked continuously).` : `pump ran recently (< ${thr} min) — cranks immediately.`}</p>
    ${pSlide("m", "Minutes since fuel pump last ran", 0, 10, 1, mins, `${mins} min`)}</div>`;
    $("input", box).oninput = (e) => { mins = +e.target.value; draw(); };
  };
  draw();
};

// 22. Safe oil-prime / clear-flood crank mode
PSCENE.oil_prime_mode = (box) => {
  let cancel = "held", pedal = "none";
  const draw = () => {
    const armed = cancel === "held" && pedal === "none";
    const msg = armed
      ? `<span class="ptag new">OIL-PRIME ARMED</span> Engine light <b>flashes</b> on dash · fuel &amp; pump prime <b>100% cut</b> so you can safely build oil pressure.`
      : pedal !== "none"
        ? `<span class="ptag off">ABORTED IMMEDIATELY</span> Touching gas (>3%) or brake cancels oil-prime cleanly.`
        : `<span class="ptag">Normal start</span> Turn ignition ON first, then hold Cruise Cancel with feet off gas &amp; brake to arm.`;
    box.innerHTML = `<div class="pbox">
      <div class="pbar" style="margin:0 0 8px">${pToggle([["off", "Cancel released"], ["held", "Hold Cruise Cancel (after key-on)"]], cancel)}${pToggle([["none", "Feet off gas & brake"], ["gas", "Touch gas / brake"]], pedal)}</div>
      <p class="now">${msg}</p></div>`;
    const chips = box.querySelectorAll(".chips");
    for (const b of chips[0].querySelectorAll("[data-t]")) b.onclick = () => { cancel = b.dataset.t; draw(); };
    for (const b of chips[1].querySelectorAll("[data-t]")) b.onclick = () => { pedal = b.dataset.t; draw(); };
  };
  draw();
};

// 23. KOEO oil-temp bug fix
PSCENE.oil_koeo_fix = (box, f, pa, pb, cmp) => {
  const hasA = f.by_prog[pa.id]?.state === "on", hasB = f.by_prog[pb.id]?.state === "on";
  const mk = (on) => {
    const pts = [];
    for (let m = 0; m <= 10; m += 0.5) pts.push([m, on ? 102 : 25 + 77 * Math.exp(-m / 4.5)]);
    return pts;
  };
  box.innerHTML = `<div class="g"></div><p class="now">Sitting parked with ignition on and engine off: ${cmp ? `${esc(pa.short)} falsely drags estimated oil temp down toward outside air · ${esc(pb.short)} holds it steady until restart.` : "holds estimated oil temp steady until restart."}</p>${pLeg(pa, pb, cmp)}`;
  pPlot($(".g", box), {
    H: 165, x0: 0, x1: 10, y0: 20, y1: 115, xTicks: 5, yTicks: 3, xLab: "minutes parked (key on)", yLab: "Est. oil °C",
    xFmt: (v) => `${v.toFixed(0)}m`, yFmt: (v) => `${v.toFixed(0)}°`,
    curves: cmp ? [{ pts: mk(hasA), cls: "la" }, { pts: mk(hasB), cls: "lb" }] : [{ pts: mk(hasA), cls: "lb" }],
  });
};

// 24. Built-in safety walls & automatic stand-down
PSCENE.safety_failsafes = (box) => {
  box.innerHTML = `<svg class="curve pplot" viewBox="0 0 440 120" role="img" aria-label="Safety flow diagram">
    <rect x="6" y="34" width="96" height="52" rx="8" class="block"/><text x="54" y="56" text-anchor="middle" class="ink">Feature</text><text x="54" y="72" text-anchor="middle">switch</text>
    <path d="M102 60h18" class="p"/><rect x="120" y="34" width="96" height="52" rx="8" class="block"/><text x="168" y="56" text-anchor="middle" class="ink">Hard</text><text x="168" y="72" text-anchor="middle">ceilings</text>
    <path d="M216 60h18" class="p"/><rect x="234" y="34" width="96" height="52" rx="8" class="block"/><text x="282" y="56" text-anchor="middle" class="ink">Limp / fault</text><text x="282" y="72" text-anchor="middle">stand-down</text>
    <path d="M330 60h18" class="p"/><rect x="348" y="24" width="86" height="72" rx="8" class="cool" stroke="var(--a)" stroke-width="2"/><text x="391" y="52" text-anchor="middle" class="ink">Factory</text><text x="391" y="68" text-anchor="middle" class="ink">Safety</text><text x="391" y="84" text-anchor="middle">untouched</text>
  </svg><p class="dim small">Any switch off = bit-for-bit Factory. Any limp mode or safety reaction = instant stand-down to Factory.</p>`;
};

// 25. Fast diagnostic logging & flight recorder
PSCENE.telemetry_recorder = (box, f, pa, pb, cmp) => {
  const hasRichB = f.by_prog[pb.id]?.vals?.tr_on === 1;
  const rows = [
    ["100× / sec", "Revs, requested pull, air pull, stall floor", true],
    ["80× / sec", "Idle pull, light-pedal help, gas pedal, state", true],
    ["4× / sec", "Cams, oil temp, cruise speed, knock, misfires, fuel trims", hasRichB],
    ["Trip recorder", "Pre-crank V, lowest crank V, crank ms, post-start dip, peaks", hasRichB],
  ];
  box.innerHTML = `<div class="pbox"><div class="pstreams">${rows.map(([rate, desc, on]) => `<div class="${on ? "" : "dim"}"><span class="ptag ${on ? "new" : "off"}">${esc(rate)}</span><span>${esc(desc)}${on ? "" : " (not in " + esc(pb.short) + ")"}</span></div>`).join("")}</div></div>`;
};

// 26. Live on-the-fly RAM adjustment
PSCENE.live_ram_tuning = (box) => {
  box.innerHTML = `<svg class="curve pplot" viewBox="0 0 440 120" role="img" aria-label="Live RAM tuning lifecycle">
    <rect x="6" y="34" width="96" height="52" rx="8" class="block"/><text x="54" y="56" text-anchor="middle" class="ink">Saved in</text><text x="54" y="72" text-anchor="middle">Flash</text>
    <path d="M102 60h18" class="p"/><rect x="120" y="34" width="96" height="52" rx="8" class="cool" stroke="var(--a)" stroke-width="2"/><text x="168" y="56" text-anchor="middle" class="ink">Key ON</text><text x="168" y="72" text-anchor="middle">loads RAM</text>
    <path d="M216 60h18" class="p"/><rect x="234" y="34" width="96" height="52" rx="8" class="block"/><text x="282" y="56" text-anchor="middle" class="ink">Live tweak</text><text x="282" y="72" text-anchor="middle">clamped</text>
    <path d="M330 60h18" class="p"/><rect x="348" y="34" width="86" height="52" rx="8" class="block"/><text x="391" y="56" text-anchor="middle" class="ink">Key OFF</text><text x="391" y="72" text-anchor="middle">resets</text>
  </svg><p class="dim small">42 switches &amp; knobs can be tweaked while driving (after security unlock) and revert automatically when you turn the key off.</p>`;
};
