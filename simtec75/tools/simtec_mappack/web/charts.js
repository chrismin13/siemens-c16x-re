// Numbers as pictures: curves, bars, dials, switches. With one file they show it alone, when comparing both.
"use strict";

// ---- the point the numbers are shown for ----
const TURN = (along) => (along === "col" ? "row" : "col");
function view(s, title) {  // how to draw this item: { along, two, at, pick }
  const it = T[title], two = it.rows > 1 && it.cols > 1;
  const along = two ? s.along || "col" : it.cols > 1 ? "col" : "row";
  const t = table(S.b, title, s), ax = t[along].x, ot = t[TURN(along)].x;
  const v = { along, two, at: s.at ?? (s.travel ? 10 : ax[ax.length >> 1]), pick: s.pick ?? ot[ot.length >> 1] };
  const gap = (at, pick) => { const [p, q] = [S.a, S.b].map((x) => value(x, title, s, along, at, pick)); return Calc.same(p, q) ? 0 : Math.abs(p - q); };
  if (S.a === S.b || !diff(title) || gap(v.at, v.pick)) return v;
  let best = 0;  // the usual point is the same in both: start where they differ most
  for (const p of ot) for (const x of s.travel ? Array.from({ length: 51 }, (_, i) => 2 * i) : ax) if (gap(x, p) > best) { best = gap(x, p); v.at = x; v.pick = p; }
  return v;
}
const isMap = (it) => it.kind === "map1d" || it.kind === "map2d";
function deadzone(sha, tr) {
  const v = (t) => Calc.readRaw(BUF[sha], T[t].addr, T[t].dtype, 1)[0];
  return [tr.zero_add + v(tr.zero_item), tr.full_from - v(tr.full_item)];
}
function value(sha, title, s, along, at, pick) {
  if (s.travel) at = Calc.pedal(at, s.travel, ...deadzone(sha, s.travel));
  const t = table(sha, title, s);
  return along === "col" ? Calc.at(t, at, pick) : Calc.at(t, pick, at);
}
const unitOf = (s, title) => (s.as_time ? "s" : T[title].unit);
const pos = (v, ax) => (ax.unit === "gear" ? (v === 0 ? "neutral" : ["1st", "2nd", "3rd"][v - 1] || v + "th") : Calc.fmt(v, ax.unit, Math.abs(v) >= 10 || Number.isInteger(v) ? 0 : 1));


// ---- short value for lists -------------------------------------------------------------------------------------------
function short(s) {  // { text, svg }: "0.25 s → 0.3 s", or a small curve
  const ts = used(s), title = ts.find((t) => diff(t)) || ts[0], it = T[title];
  if (s.nochart || it.unit === "checksum" || (!diff(title) && !isMap(it) && ts.length > 1)) return {};  // several numbers: none of them stands for the setting
  if (s.onset) {
    const [p, q] = [S.a, S.b].map((x) => Calc.onset(table(x, title, s))), k = Object.keys(q)[0];
    return k && p[k] !== undefined && (diff(title) || Calc.unit(table(S.b, title, s).col.unit)) ? { text: join(...Calc.pair(p[k], q[k], table(S.b, title, s).col.unit)) } : {};
  }
  if (!isMap(it)) return it.rows * it.cols > 1 ? {} : { text: join(...Calc.pair(...[S.a, S.b].map((x) => table(x, title, s).v[0][0]), unitOf(s, title))) };
  return { svg: sparkline(s, title) };
}
const join = (p, q) => (p === q ? p : `${p} → ${q}`);
function sparkline(s, title) {
  const v = view(s, title), L = [S.a, S.b].map((x) => Calc.line(table(x, title, s), v.along, v.pick).filter((p) => isFinite(p[1])));
  const all = L.flat(), xs = all.map((p) => p[0]), ys = all.map((p) => p[1]), x0 = Math.min(...xs), x1 = Math.max(...xs), y0 = Math.min(...ys), y1 = Math.max(...ys);
  if (!all.length) return "";
  const d = (p) => p.map((q, i) => `${i ? "L" : "M"}${(2 + (q[0] - x0) / (x1 - x0 || 1) * 60).toFixed(1)} ${(y1 === y0 ? 12 : 22 - (q[1] - y0) / (y1 - y0) * 20).toFixed(1)}`).join("");
  return `<svg class="spark ${S.cmp ? "" : "one"}" viewBox="0 0 64 24" aria-hidden="true"><path class="lb" d="${d(L[1])}"/>${S.cmp && diff(title) ? `<path class="la" d="${d(L[0])}"/>` : ""}</svg>`;
}

// ---- the picture of one setting ---------------------------------------------------------------------------------------
function visual(box, s) {
  const ts = used(s);
  if (s.nochart) {
    if (S.cmp && (T[ts[0]].rows * T[ts[0]].cols > 1 || ts.length > 1)) box.innerHTML = `<p class="dim">${ts.some((t) => diff(t)) ? "The numbers differ. They're under Technical details." : "The numbers are the same in both."}</p>`;
    return;
  }
  if (s.onset) return onsetTable(box, s, ts[0]);
  if (!isMap(T[ts[0]])) return scalars(box, s, ts);
  const st = { title: ts.find((t) => diff(t)) || ts[0] };
  Object.assign(st, view(s, st.title));
  box.innerHTML = '<div class="chips"></div><div class="pk"></div><div class="read"></div><svg class="chart"></svg><div class="xs"></div><div class="tm"></div><div class="all"></div>';
  const names = s.labels || ts;
  if (ts.length > 1) {
    $(".chips", box).innerHTML = ts.map((t, i) => `<button data-t="${esc(t)}">${S.cmp && diff(t) ? '<i class="dot"></i>' : ""}${esc(names[i])}</button>`).join("");
    for (const b of $(".chips", box).children) b.onclick = () => { st.title = b.dataset.t; const v = view(s, st.title); st.along = v.along; st.two = v.two; draw(); };
  } else $(".chips", box).remove();
  const draw = () => mapChart(box, s, st);
  draw();
  redraw.push(() => { if (box.isConnected) draw(); });
}
function control(box, ax, val, lo, hi, on) {  // buttons for gears, a slider for the rest
  if (ax.unit === "gear") {
    box.innerHTML = `<div class="ctl" style="grid-template-columns:auto 1fr"><span>Gear</span><div class="seg">${Calc.union(ax.x, []).map((g) => `<button data-g="${g}" aria-pressed="${g === val}">${g === 0 ? "N" : g}</button>`).join("")}</div></div>`;
    for (const b of box.querySelectorAll("button")) b.onclick = () => { for (const c of box.querySelectorAll("button")) c.setAttribute("aria-pressed", String(c === b)); on(+b.dataset.g); };
    return;
  }
  const step = (hi - lo) / 200, id = "r" + Math.random().toString(36).slice(2);
  box.innerHTML = `<div class="ctl"><label for="${id}">${esc(cap(ax.name))}</label><input id="${id}" type="range" min="${lo}" max="${hi}" step="${step >= 10 ? 10 : step >= 1 ? 1 : 0.1}" value="${val}"><output>${esc(pos(val, ax))}</output></div>`;
  $("input", box).oninput = (e) => { $("output", box).textContent = pos(+e.target.value, ax); on(+e.target.value); };
}
const cap = (x) => { const n = AXNAME[x] || x || "Position"; return n[0].toUpperCase() + n.slice(1); };
const AXNAME = { rpm: "Revs", "rpm (filtered, moving pedal)": "Revs", "rpm (filtered, standstill pedal)": "Revs", "rpm (knock, hysteresis)": "Revs", "rpm (monitor)": "Revs", "pedal (monitor)": "Pedal",
                 "coolant (monitor)": "Coolant", "coolant (0.25-step)": "Coolant", "coolant (substitute)": "Coolant", "gear (copy)": "Gear", "oil (modelled)": "Oil", "air charge (high byte)": "Air per stroke", "air charge (VVT)": "Air per stroke",
                 "air charge (predicted)": "Air per stroke", "air charge setpoint": "Air per stroke", "air charge (knock, hyst)": "Air per stroke", "engine run time": "Time since start", "indicated torque request": "Pull you're asking for" };

function mapChart(box, s, st) {
  const A = table(S.a, st.title, s), B = table(S.b, st.title, s), ax = B[st.along], oth = B[TURN(st.along)], unit = unitOf(s, st.title);
  const xs = s.travel ? [0, 100] : Calc.union(A[st.along].x, ax.x).filter(isFinite), x0 = xs[0], x1 = xs[xs.length - 1];
  const xaxis = s.travel ? { name: "How far you press", unit: "%", x: [0, 100] } : ax;
  st.at = Math.min(x1, Math.max(x0, st.at));
  for (const b of box.querySelectorAll(".chips button")) b.setAttribute("aria-pressed", String(b.dataset.t === st.title));
  const ctlKey = st.title + st.along;
  if (box.dataset.ctl !== ctlKey) {  // the sliders stay while dragging, and are only made again for another table
    box.dataset.ctl = ctlKey;
    if (st.two) { const o = Calc.union(A[TURN(st.along)].x, oth.x); if (!o.includes(st.pick) && oth.unit === "gear") st.pick = o[o.length >> 1]; st.pick = Math.min(o[o.length - 1], Math.max(o[0], st.pick)); control($(".pk", box), oth, st.pick, o[0], o[o.length - 1], (v) => { st.pick = v; mapChart(box, s, st); }); } else $(".pk", box).innerHTML = "";
    control($(".xs", box), xaxis, st.at, x0, x1, (v) => { st.at = v; mapChart(box, s, st); });
  }
  const line = (sha, t, pick = st.pick) => {
    if (s.travel) return Array.from({ length: 201 }, (_, i) => [i / 2, value(sha, st.title, s, st.along, i / 2, st.pick)]);
    const p = Calc.line(t, st.along, pick);
    return [[x0, p[0][1]], ...p, [x1, p[p.length - 1][1]]];
  };
  const la = line(S.a, A), lb = line(S.b, B), va = value(S.a, st.title, s, st.along, st.at, st.pick), vb = value(S.b, st.title, s, st.along, st.at, st.pick);
  const [ta, tb] = Calc.pair(va, vb, unit);
  $(".read", box).innerHTML = !S.cmp ? `<span><b class="big">${esc(tb)}</b></span>` :
    `<span><i class="key a"></i>${esc(nameOf(S.a))} <b>${esc(ta)}</b></span><span><i class="key b"></i>${esc(nameOf(S.b))} <b>${esc(tb)}</b></span>`;

  // scales
  const svg = $("svg.chart", box), W = Math.max(260, box.clientWidth), H = 230, L = 52, R = 10, TP = 10, BT = 34;
  const all = [...la, ...lb, ...(st.two && !s.travel ? oth.x.flatMap((p) => line(S.b, B, p)) : [])].map((p) => p[1]).filter(isFinite);
  let lo = Math.min(...all), hi = Math.max(...all);
  if (st.lim && st.lim.key === ctlKey) { lo = Math.min(lo, st.lim.lo); hi = Math.max(hi, st.lim.hi); }  // the scale only grows while you drag
  st.lim = { key: ctlKey, lo, hi };
  const zero = !/^(rpm|°C|km\/h|km|°CA|°|kPa|ADC|enum)$/.test(unit);  // times, pull and shares start at 0, so a small difference looks small
  if (lo > 0 && (zero || lo < hi * 0.6)) lo = 0;
  if (hi < 0 && (zero || hi > lo * 0.6)) hi = 0;
  if (hi - lo < 1e-9) { const d = Math.abs(hi) * 0.2 || 1; lo -= lo === 0 ? 0 : d; hi += d; }
  const yt = ticks(lo, hi, 4), y0 = Math.min(lo, yt[0]), y1 = Math.max(hi, yt[yt.length - 1]);
  const PX = (x) => L + (x - x0) / (x1 - x0 || 1) * (W - L - R), PY = (y) => TP + (y1 - y) / (y1 - y0) * (H - TP - BT);
  const path = (p) => p.filter((q) => isFinite(q[1])).map((q, i) => (i ? "L" : "M") + PX(q[0]).toFixed(1) + " " + PY(q[1]).toFixed(1)).join("");
  const xt = ticks(x0, x1, W < 420 ? 4 : 6).filter((x) => x >= x0 && x <= x1);
  const sec = unit === "ms" && Math.max(Math.abs(lo), Math.abs(hi)) >= 100, ys = (yt[1] - yt[0]) / (sec ? 1000 : 1), yd = [0, 1, 2, 3, 4].find((d) => Math.abs(+ys.toFixed(d) - ys) < ys * 1e-6) ?? 5, yl = (y) => Calc.num(sec ? y / 1000 : y, yd);
  svg.setAttribute("viewBox", `0 0 ${W} ${H}`); svg.setAttribute("height", H);
  svg.setAttribute("role", "img"); svg.setAttribute("aria-label", `${s.title}: ${S.cmp ? `${nameOf(S.a)} ${ta}, ${nameOf(S.b)} ` : ""}${tb}`);
  svg.innerHTML = yt.map((y) => `<line class="grid" x1="${L}" x2="${W - R}" y1="${PY(y)}" y2="${PY(y)}"/><text x="${L - 7}" y="${PY(y) + 4}" text-anchor="end">${yl(y)}</text>`).join("") +
    xt.map((x, i) => `<text x="${PX(x)}" y="${H - BT + 17}" text-anchor="${i === xt.length - 1 && PX(x) > W - 30 ? "end" : "middle"}">${esc(Calc.num(x))}</text>`).join("") +
    `<text x="${W - R}" y="${H - 3}" text-anchor="end">${esc(cap(xaxis.name) + (Calc.unit(xaxis.unit) ? ", " + Calc.unit(xaxis.unit) : ""))}</text>` +
    (st.two && !s.travel && oth.unit !== "none" ? Calc.union(oth.x, []).map((p) => `<path class="kin" d="${path(line(S.b, B, p))}"/>`).join("") : "") +
    `<line class="cross" x1="${PX(st.at)}" x2="${PX(st.at)}" y1="${TP}" y2="${H - BT}"/><path class="lb" d="${path(lb)}"/>${!S.cmp ? "" : `<path class="la" d="${path(la)}"/><circle class="pa ring" r="5.5" cx="${PX(st.at)}" cy="${PY(va)}"/>`}<circle class="pb ring" r="5.5" cx="${PX(st.at)}" cy="${PY(vb)}"/>` +
    `<text x="4" y="${H - 3}">${esc({ ms: sec ? "seconds" : "milliseconds", s: "seconds" }[unit] || Calc.unit(unit) || "")}</text>`;
  const move = (e) => {
    const r = svg.getBoundingClientRect(), x = x0 + ((e.clientX - r.left) / r.width * W - L) / (W - L - R) * (x1 - x0);
    st.at = Math.min(x1, Math.max(x0, x));
    const inp = $(".xs input", box);
    if (inp) { inp.value = st.at; st.at = +inp.value; $(".xs output", box).textContent = pos(st.at, xaxis); }
    mapChart(box, s, st);
  };
  svg.onpointermove = move; svg.onpointerdown = move;
  if (isTime([va, vb], unit)) { if (!$(".race", box)) { $(".tm", box).innerHTML = race([va], unit); wireRace(box); } $(".race", box).dataset.s = (S.cmp ? [va, vb] : [va]).map((x) => secs(x, unit)).join(); if (S.cmp && $(".race .bar.b", box) === null) $(".race .track", box).innerHTML = '<i class="bar on a" style="left:0;width:100%"></i><i class="bar on b" style="left:0;width:100%"></i>'; } else $(".tm", box).innerHTML = "";
  $(".all", box).innerHTML = !S.cmp ? "" : strip(s, (sha) => value(sha, st.title, s, st.along, st.at, st.pick), unit, box.clientWidth, "The same point in all our versions");
}
function ticks(lo, hi, n) {
  const raw = (hi - lo) / n || 1, p = 10 ** Math.floor(Math.log10(raw)), step = [1, 2, 2.5, 5, 10].map((k) => k * p).find((k) => k >= raw * 0.999), out = [];
  for (let v = Math.floor(lo / step + 1e-9) * step; v < hi + step * 0.999; v += step) out.push(+v.toPrecision(10));
  return out;
}
// One dot per version of ours, for the value at the chosen point.
function strip(s, get, unit, width, title) {
  const f = series().filter((x) => BUF[x.sha]), v = f.map((x) => get(x.sha));
  if (f.length < 2 || v.every((x) => Calc.same(x, v[0]))) return f.length > 1 ? `<h4>${title}</h4><p class="dim small">The same in all of them.</p>` : "";
  const W = Math.max(260, width), H = 104, fin = v.filter(isFinite), lo = Math.min(...fin), hi = Math.max(...fin), w = W / f.length;
  const big = unit === "ms" && Math.max(...fin.map(Math.abs)) >= 100, sc = big ? 1000 : 1, u = big ? "s" : unit;
  const Y = (x) => 74 - (isFinite(x) ? (x - lo) / (hi - lo || 1) : 1) * 48;
  return `<h4>${title}${Calc.unit(u) ? `, in ${esc(Calc.unit(u))}` : ""}</h4><svg class="strip" viewBox="0 0 ${W} ${H}" height="${H}" role="img" aria-label="${esc(f.map((x, i) => x.name + " " + Calc.fmt(v[i] / sc, u)).join(", "))}">
    <polyline class="grid" fill="none" points="${v.map((x, i) => `${(i + 0.5) * w},${Y(x)}`).join(" ")}"/>` +
    f.map((x, i) => { const c = (i + 0.5) * w, k = x.sha === S.b ? "pb" : x.sha === S.a ? "pa" : "pc";
      return `<circle class="${k} ring" cx="${c}" cy="${Y(v[i])}" r="6"/><text class="ink" x="${c}" y="${Y(v[i]) - 11}" text-anchor="middle">${esc(unit === "flag" ? Calc.fmt(v[i], unit) : Calc.num(v[i] / sc))}</text><text x="${c}" y="${H - 6}" text-anchor="middle">${esc(x.name)}</text>`; }).join("") + "</svg>";
}

// Values without an axis. One: a switch, a dial or a thermometer. Several with the same unit: bars on one scale.
function scalars(box, s, ts) {
  const get = (sha, t) => table(sha, t, s).v[0][0];
  const draw = () => {
    const rows = ts.map((t, i) => ({ name: s.labels ? s.labels[i] : "", unit: unitOf(s, t), v: S.cmp ? [get(S.a, t), get(S.b, t)] : [get(S.a, t)] }));
    box.innerHTML = rows.length === 1 ? single(rows[0]) : bars(rows);
    box.insertAdjacentHTML("beforeend", S.cmp ? strips(ts.map((t, i) => { const v = series().filter((f) => BUF[f.sha]).map((f) => get(f.sha, t)); return v.length > 1 && v.some((x) => !Calc.same(x, v[0])) ? strip(s, (sha) => get(sha, t), unitOf(s, t), box.clientWidth, ts.length > 1 ? `${esc(rows[i].name || t)} in all our versions` : "All our versions") : ""; })) : "");
    wireRace(box, rows[0]);
  };
  draw(); redraw.push(() => { if (box.isConnected) draw(); });
}
const key = (k) => (S.cmp ? `<i class="key ${"ab"[k]}"></i>${esc(nameOf(k ? S.b : S.a))} ` : "");
const words2 = (v, unit) => (v.length === 1 ? [Calc.fmt(v[0], unit)] : Calc.pair(v[0], v[1], unit));
function single({ v, unit }) {
  const txt = words2(v, unit), big = `<div class="read">${txt.map((t, k) => `<span>${key(k)}<b class="big">${esc(t)}</b></span>`).join("")}</div>`;
  if (unit === "flag") return `<div class="switches">${v.map((x, k) => `<span>${key(k)}<i class="switch ${x ? "on" : ""}"></i><b>${x ? "On" : "Off"}</b></span>`).join("")}</div>`;
  if ((unit === "rpm" && v.every((x) => x >= 0 && x <= 7000)) || (unit === "km/h" && v.every((x) => x >= 0 && x <= 240))) return dial(v, unit) + big;
  if (unit === "°C" && v.every((x) => x >= -40 && x <= 160)) return line(v, -40, 160, [0, 40, 80, 120], unit) + big;
  if (unit === "%" && v.every((x) => x >= 0 && x <= 100)) return line(v, 0, 100, [0, 25, 50, 75, 100], unit) + big;
  if (isTime(v, unit)) return race(v, unit) + big;
  return big;
}
const cls = (k) => (S.cmp ? "ab"[k] : "one");
function line(v, lo, hi, marks, unit) {  // a scale with a marker
  const X = (x) => (x - lo) / (hi - lo) * 100;
  return `<div class="scale"><div class="track">${v.map((x, k) => `<i class="bar on ${cls(k)}" style="left:0;width:${X(x)}%"></i>`).join("")}</div><div class="marks">${marks.map((m) => `<span style="left:${X(m)}%">${Calc.fmt(m, unit)}</span>`).join("")}</div></div>`;
}
function dial(v, unit, full) {
  const top = full || (unit === "rpm" ? 7000 : v.every((x) => x <= 60) ? 60 : 240), step = unit === "rpm" ? 1000 : top / 6, A = (x) => (-120 + x / top * 240) * Math.PI / 180, P = (x, r) => `${(100 + r * Math.sin(A(x))).toFixed(1)} ${(92 - r * Math.cos(A(x))).toFixed(1)}`;
  const m = Array.from({ length: Math.round(top / step) + 1 }, (_, i) => i * step);
  return `<svg class="dial" viewBox="0 0 200 142" aria-hidden="true"><path class="rim" d="M${P(0, 78)}A78 78 0 1 1 ${P(top, 78)}"/>${m.map((x) => `<path class="p thin" d="M${P(x, 78)}L${P(x, 70)}"/><text x="${P(x, 57).split(" ")[0]}" y="${+P(x, 57).split(" ")[1] + 4}" text-anchor="middle">${unit === "rpm" ? x / 1000 : x}</text>`).join("")}
    ${v.map((x, k) => `<path class="needle ${cls(k)}" d="M100 92L${P(x, 68)}"/>`).join("")}<circle cx="100" cy="92" r="6" class="hub"/><text x="100" y="128" text-anchor="middle">${unit === "rpm" ? "× 1000 rpm" : unit}</text></svg>`;
}
function bars(rows) {
  const same = rows.every((r) => r.unit === rows[0].unit) && !["flag", "raw", "count", "enum", "checksum", "mask", "code"].includes(rows[0].unit), all = rows.flatMap((r) => r.v).filter(isFinite), lo = Math.min(0, ...all), hi = Math.max(0, ...all) || 1, X = (x) => (x - lo) / (hi - lo) * 100;
  return `<div class="rows">${rows.map((r) => { const t = words2(r.v, r.unit), ch = r.v.length > 1 && !Calc.same(...r.v);
    return `<div><span>${esc(r.name)}</span><b>${r.unit === "flag" && !ch ? `<i class="switch ${r.v[0] ? "on" : ""}"></i>` : ""}${ch ? `${esc(t[0])} → <span class="ch">${esc(t[1])}</span>` : esc(t[0])}</b>${same ? `<div class="track">${r.v.map((x, k) => `<i class="bar on ${cls(k)}" style="left:${X(Math.min(0, x))}%;width:${Math.max(0.6, X(Math.max(0, x)) - X(Math.min(0, x)))}%"></i>`).join("")}</div>` : ""}</div>`; }).join("")}</div>`;
}

// A time you can feel: the bar fills in exactly that time.
const secs = (x, unit) => (unit === "ms" ? x / 1000 : x);
const isTime = (v, unit) => (unit === "ms" || unit === "s") && v.every((x) => secs(x, unit) >= 0.03 && secs(x, unit) <= 20);
const race = (v, unit) => `<div class="race" data-s="${v.map((x) => secs(x, unit)).join()}"><button class="play">▶ Feel how long that is</button><div class="track">${v.map((x, k) => `<i class="bar on ${cls(k)}" style="left:0;width:100%"></i>`).join("")}</div></div>`;
function wireRace(box) {
  const r = $(".race", box);
  if (!r) return;
  $(".play", r).onclick = () => r.querySelectorAll(".bar").forEach((b, i) => { b.getAnimations().forEach((a) => a.cancel()); b.animate([{ width: "0%" }, { width: "100%" }], { duration: +r.dataset.s.split(",")[i] * 1000 }); });
}

// Things that come on at one point and go off at another (fan stages).
function strips(list) {  // one or two are shown, more go behind a click
  const l = list.filter(Boolean);
  return l.length < 3 ? l.join("") : l[0] + `<details class="tech"><summary>The other ${l.length - 1} in all our versions</summary>${l.slice(1).join("")}</details>`;
}
function onsetTable(box, s, title) {
  const files = S.cmp ? [S.a, S.b] : [S.a], un = table(S.b, title, s).col.unit, P = s.partner;
  const of = (t) => files.map((f) => Calc.onset(table(f, t, t === title ? s : {}))), main = of(title), other = P && of(P[0]);
  const keys = [...new Set(main.flatMap((o) => Object.keys(o)))].filter((k) => k <= 2), all = [...main, ...(other || [])].flatMap((o) => keys.map((k) => o[k])).filter((x) => x !== undefined);
  const lo = Math.min(...all), hi = Math.max(...all), pad = (hi - lo || 5) * 0.35, X = (x) => (x - lo + pad) / (hi - lo + 2 * pad) * 100;
  const draw = () => {
    box.innerHTML = `<div class="rows">${keys.map((k) => { const v = main.map((o) => o[k] ?? Infinity), t = words2(v, un), ch = v.length > 1 && !Calc.same(...v);
      return `<div><span>${esc((s.onset_name || "Step") + " " + k)}</span><b>${ch ? `${esc(t[0])} → <span class="ch">${esc(t[1])}</span>` : esc(t[0])}</b><div class="track">${v.map((x, i) => `<i class="bar on ${cls(i)}" style="left:${X(x)}%"></i>${other ? `<i class="bar soft ${cls(i)}" style="left:${X(other[i][k])}%;width:${X(x) - X(other[i][k])}%"></i>` : ""}`).join("")}</div></div>`; }).join("")}</div>` +
      (other ? '<p class="dim small">The pale part: it stays on down to there.</p>' : "") +
      (S.cmp ? keys.map((k) => { const g = (sha) => Calc.onset(table(sha, title, s))[k] ?? Infinity, v = series().filter((f) => BUF[f.sha]).map((f) => g(f.sha)); return v.some((x) => !Calc.same(x, v[0])) ? strip(s, g, un, box.clientWidth, `${s.onset_name || "Step"} ${k} in all our versions`) : ""; }).join("") : "");
  };
  draw(); redraw.push(() => { if (box.isConnected) draw(); });
}

// ---- the plain numbers, for the technical part -------------------------------------------------------------------------
function tech(title, s) {
  const it = T[title], o = s.generic ? {} : { row: s.row, col: s.col }, A = Calc.table(BUF[S.a], it, o), B = Calc.table(BUF[S.b], it, o), one = it.rows * it.cols === 1;
  const ov = (ax) => `<b>${esc(cap(ax.name))}</b>${Calc.unit(ax.unit) ? " in " + esc(Calc.unit(ax.unit)) : ""}`;
  const axes = A.col.x.join() === B.col.x.join() && A.row.x.join() === B.row.x.join();
  const grid = (t, other) => `<div class="scroll"><table class="cells"><tr>${it.rows > 1 ? "<th></th>" : ""}${t.col.x.map((x) => `<th>${Calc.num(x)}</th>`).join("")}</tr>${t.v.map((r, i) => `<tr>${it.rows > 1 ? `<th>${Calc.num(t.row.x[i])}</th>` : ""}${r.map((v, k) => { const p = other && other.v[i][k]; return other && !Calc.same(p, v) ? `<td class="ch">${Calc.pair(p, v, "").join(" → ")}</td>` : `<td>${Calc.num(v)}</td>`; }).join("")}</tr>`).join("")}</table></div>`;
  let h = `<div class="item">${s.generic ? "" : openBox(it)}<p><code>${esc(title)}</code> at <code>0x${it.addr.toString(16).toUpperCase()}</code>, ${it.rows > 1 ? it.rows + " × " + it.cols : it.cols} ${esc(it.dtype)}. ${esc(it.comment || "")}</p>
    <p class="dim">Unit: ${esc(it.unit)}${it.unit === "raw" ? " (we don't know the scale)" : ` = ${esc(it.eq)}`}. Used by ${esc((it.readers || []).join(", ") || "unknown")}. <a href="/details#${new URLSearchParams({ item: it.id, base: "sha:" + S.a.slice(0, 12), cmp: "sha:" + S.b.slice(0, 12) })}">Open in the map viewer</a></p>`;
  if (one) h += `<p>${Calc.pair(A.v[0][0], B.v[0][0], it.unit).map(esc).join(" → ")}</p>`;
  else if (it.unit === "checksum") h += "";
  else {
    if (it.col_axis) h += `<p class="dim">Across: ${ov(A.col)}.${it.row_axis ? ` Down: ${ov(A.row)}.` : ""} ${axes && diff(title) ? `Marked cells: ${esc(nameOf(S.a))} → ${esc(nameOf(S.b))}.` : ""}</p>`;
    h += axes ? grid(B, A) : `<p>The table is laid out differently in the two files.</p><p>${esc(nameOf(S.a))}</p>${grid(A)}<p>${esc(nameOf(S.b))}</p>${grid(B)}`;
  }
  return h + "</div>";
}

