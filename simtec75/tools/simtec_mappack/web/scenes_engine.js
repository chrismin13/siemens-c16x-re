// Moving pictures for "In the engine". The tools they use are in scenes.js.
"use strict";

// ---- air: the throttle is quick, the intake behind it has to fill ------------------------------------------------------------
const FILL = (rpm) => 0.3 * (800 / rpm) ** 0.756;  // seconds until it's nearly full, from our drives (docs/ECU_SIMTEC75.md)
SCENE.air = (box, sc) => {
  const st = keep("air", { rpm: sc.rpm }), files = shown();
  let t = null;
  box.innerHTML = `<svg class="loop airpic" viewBox="0 0 400 150" aria-hidden="true"></svg><p class="now"></p><div class="row"><button class="play">▶ Press the pedal</button></div>${slide("rpm", "Revs", 700, 6000, 50, st.rpm)}`;
  const draw = () => {
    const open = files.map((f) => look(f, sc.item, 600, st.rpm)), a = t === null ? 0 : open[open.length - 1] * Math.min(1, t / 0.08), full = FILL(st.rpm), fill = t === null ? 0.18 : 0.18 + 0.82 * (1 - Math.exp(-3 * Math.max(0, t - 0.03) / full));
    const x = 100, y = 75, r = 31, th = (90 - a) * Math.PI / 180, h = 92 * fill;
    $("svg", box).innerHTML = `<path class="airway" d="M4 44h96v62H4z"/><rect class="fillup" x="150" y="${121 - h}" width="140" height="${h}"/><rect class="airway" x="100" y="44" width="50" height="62" style="opacity:${0.25 + fill * 0.75}"/>
      <path class="p" d="M4 44h146V28h140v28h46M4 106h146v16h140V94h46"/><rect class="p" x="336" y="30" width="56" height="90" rx="4"/><path class="p thin" d="M336 82h56M364 82v38"/><path class="p" style="stroke-width:4" d="M${x - r * Math.cos(th)} ${y + r * Math.sin(th)}L${x + r * Math.cos(th)} ${y - r * Math.sin(th)}"/><circle class="p" cx="${x}" cy="${y}" r="3.5"/>
      <text x="${x}" y="144" text-anchor="middle">Throttle</text><text x="220" y="144" text-anchor="middle">Intake</text><text x="364" y="144" text-anchor="middle">Engine</text><path class="p thin" d="M14 75h36m-8-6 8 6-8 6"/>`;
    $(".now", box).textContent = `At ${Calc.num(st.rpm)} rpm the intake needs about ${Calc.fmt(Math.round(full * 50) * 20, "ms")} to fill.` + (t !== null && fill > 0.95 ? " Full." : "");
  };
  $(".play", box).onclick = () => run(box, FILL(st.rpm) + 0.7, (n) => { t = n; draw(); }, () => { t = null; draw(); });
  wire(box, st, { rpm: (v) => Calc.num(v) + " rpm" }, draw);
};

// ---- cams: when the valves are open ------------------------------------------------------------------------------------------
SCENE.cams = (box, sc) => {
  const st = keep("cams", { air: sc.air, rpm: sc.rpm }), files = shown();
  box.innerHTML = `<svg class="curve"></svg><p class="now"></p>${slide("air", "Air per stroke", 50, 600, 5, st.air)}${slide("rpm", "Revs", 700, 6500, 50, st.rpm)}<p class="dim small">The shape is a sketch. How far the humps move is real.</p>`;
  wire(box, st, { air: (v) => v + " mg", rpm: (v) => Calc.num(v) + " rpm" }, () => {
    const v = files.map((f) => ({ ex: sc.park_ex - look(f, sc.ex, st.air, st.rpm), inn: sc.park_in - look(f, sc.in, st.air, st.rpm) })), m = v[v.length - 1];
    const hump = (c) => Array.from({ length: 61 }, (_, i) => { const x = c - 125 + i * 250 / 60; return [x, Math.cos((x - c) / 250 * Math.PI) ** 2]; });
    const E = (q) => -118 + q.ex, I = (q) => 118 - q.inn, both2 = (q) => { const a = I(q) - 125, b = E(q) + 125; return b > a ? Array.from({ length: 31 }, (_, i) => { const x = a + (b - a) * i / 30; return [x, Math.min(Math.cos((x - E(q)) / 250 * Math.PI) ** 2, Math.cos((x - I(q)) / 250 * Math.PI) ** 2)]; }) : []; };
    plot($("svg", box), { x: [-260, 260], y: [0, 1.18], h: 178, left: 6, nox: true, ny: 0, lines: [...v.flatMap((q, k) => [{ p: hump(E(q)), c: lineCls(k) }, { p: hump(I(q)), c: lineCls(k) }])],
      under: (X, Y) => { const p = both2(m); return (p.length ? `<path class="mixed" d="M${X(p[0][0])} ${Y(0)}${p.map((q) => `L${X(q[0]).toFixed(1)} ${Y(q[1]).toFixed(1)}`).join("")}L${X(p[30][0])} ${Y(0)}z"/>` : "") + `<line class="cross" x1="${X(0)}" x2="${X(0)}" y1="${Y(1.05)}" y2="${Y(0)}"/>`; },
      over: (X, Y) => `<text x="${X(-150)}" y="${Y(1.06)}" text-anchor="middle" class="ink">Exhaust valve open</text><text x="${X(150)}" y="${Y(1.06)}" text-anchor="middle" class="ink">Intake valve open</text><text x="${X(0)}" y="${Y(1.1)}" text-anchor="middle">top</text>` });
    const s = m.ex + m.inn;
    $(".now", box).innerHTML = `Exhaust closes <b>${Calc.fmt(m.ex, "°CA", 0)}</b> later, intake opens <b>${Calc.fmt(m.inn, "°CA", 0)}</b> earlier. ${s > 45 ? "Lots of burnt gas stays in: saves fuel." : s > 20 ? "Some burnt gas stays in." : "Hardly any burnt gas stays in."}`;
  });
};

// ---- fuel: how much a start needs --------------------------------------------------------------------------------------------
SCENE.fuel = (box, sc) => {
  const st = keep("fuel", { t: sc.at }), files = shown();
  box.innerHTML = `<div class="duo"><svg class="spray" viewBox="30 0 110 150" aria-hidden="true"></svg><div class="out"></div></div>${slide("t", "Coolant when you start", -30, 80, 1, st.t)}`;
  wire(box, st, { t: (v) => v + " °C" }, () => {
    const g = (i, row) => files.map((f) => look(f, i, st.t, row)), prime = g(sc.prime, 0), crank = g(sc.crank, sc.rpm), k = crank[crank.length - 1], top = 115;
    const n = Math.round(6 + k * 0.9), w = 14 + k * 0.28;
    $("svg", box).innerHTML = `<path class="p" d="M72 4h26v22l-5 6v18l-4 6h-8l-4-6V32l-5-6zM98 12h22"/>` + Array.from({ length: n }, (_, i) => { const R = (k) => { const x = Math.sin(i * k + 1.3) * 43758.5453; return x - Math.floor(x); }, u = R(12.9898), d = R(78.233); return `<circle class="drop" cx="${(85 + (u * 2 - 1) * w * (0.25 + d)).toFixed(1)}" cy="${(64 + d * 80).toFixed(1)}" r="${(2 + (i % 3) * 0.6).toFixed(1)}"/>`; }).join("");
    const bars = (v) => v.map((x) => [0, x / top * 100]);
    $(".out", box).innerHTML = rowsHtml([{ name: go("fuel/first_squirt", "First squirt"), val: arrow(prime, "ms"), bars: bars(prime) }, { name: go("fuel/start", "Then every squirt while cranking"), val: arrow(crank, "ms"), bars: bars(crank) }, { name: "Idling warm, for comparison", val: "about 3 ms", bars: [[0, 3 / top * 100]] }]);
  });
};

// ---- fuel cut: rolling to a stop with the foot off -----------------------------------------------------------------------------
SCENE.fuelcut = (box, sc) => {
  const st = keep("fuelcut", { g: 3, rpm: 3000 }), files = shown();
  box.innerHTML = `<svg class="curve"></svg><div class="fuelbars"></div><p class="now"></p><div class="row">${seg("g", "Gear", gears)}</div>${slide("rpm", "Revs when you let go", 1200, 5000, 50, st.rpm)}<p class="dim small">Warm engine, A/C off, letting the car slow down by itself.</p>`;
  wire(box, st, { rpm: (v) => Calc.num(v) + " rpm" }, () => {
    const fall = st.g ? [0, 520, 330, 230, 175, 140][st.g] : 1100, r = files.map((f) => {
      const idle = look(f, sc.idle, 85), above = idle + look(f, sc.offset, st.g, 85), back = look(f, sc.back, st.g, 85), wait = look(f, sc.delay, st.g, st.rpm), at = st.rpm - fall * wait, off = at > above ? wait : null;
      return { idle, off, on: off === null ? null : (st.rpm - Math.max(back, idle)) / fall, back };
    });
    const m = r[r.length - 1], end = Math.max((st.rpm - m.idle) / fall * 1.15, 1), R = (s) => Math.max(m.idle, st.rpm - fall * s);
    plot($("svg", box), { x: [0, end, "s"], y: [0, Math.max(3000, st.rpm * 1.08), "rpm"], h: 170, left: 44, lines: [{ p: [[0, R(0)], [(st.rpm - m.idle) / fall, m.idle], [end, m.idle]], c: "ghostline solidline" }],
      under: (X, Y) => (m.off === null ? "" : `<rect class="nofuel" x="${X(m.off)}" width="${Math.max(0, X(Math.min(end, m.on)) - X(m.off))}" y="${Y(R(m.off))}" height="${Y(0) - Y(R(m.off))}"/>`),
      over: (X, Y) => (m.off === null ? "" : `<text class="ink" x="${(X(m.off) + X(Math.min(end, m.on))) / 2}" y="${Y(0) - 10}" text-anchor="middle">${X(m.on) - X(m.off) > 60 ? "no fuel" : ""}</text>`) });
    $(".now", box).innerHTML = '<span class="dim">Without fuel:</span>' + both(r.map((q) => (q.off === null ? 0 : (q.on - q.off) * 1000)), "ms").replace(/<b>0[^<]*<\/b>/g, "<b>never off here</b>") + (m.off === null ? "" : `<br><span>Off after ${Calc.fmt(m.off * 1000, "ms")}, back at ${Calc.fmt(m.back, "rpm")}.</span>`);
  });
};

// ---- fuel correction: two hands on the tap ---------------------------------------------------------------------------------------
SCENE.mixture = (box, sc) => {
  const st = keep("mixture", { off: 8 }), files = shown();
  box.innerHTML = `<div class="out"></div><p class="now"></p>${slide("off", "Fuel that's missing", -40, 40, 1, st.off)}`;
  wire(box, st, { off: (v) => (v < 0 ? `${-v} % too much` : v + " %") }, () => {
    const s = Math.sign(st.off) || 1, need = Math.abs(st.off), r = files.map((f) => { const mem = Math.min(need, Math.abs(one(f, s > 0 ? sc.mem_add : sc.mem_less))), now = Math.min(need - mem, Math.abs(look(f, s > 0 ? sc.now_add : sc.now_less, 84))); return { mem, now, left: need - mem - now }; });
    const seg2 = (a, b, c) => (b > a ? `<i class="${c}" style="left:${50 + (s > 0 ? a : -b) / 40 * 50}%;width:${(b - a) / 40 * 50}%"></i>` : "");
    $(".out", box).innerHTML = r.map((q, k) => `${S.cmp ? `<div class="small">${ic(k)}${esc(nameOf(files[k]))}</div>` : ""}<div class="trim">${seg2(0, q.mem, "mem")}${seg2(q.mem, q.mem + q.now, "quick")}${seg2(q.mem + q.now, need, "left")}<b></b></div>`).join("") + '<div class="trimx"><span>takes fuel away</span><span>adds fuel</span></div><div class="legend"><span><i class="mem"></i>What it remembers</span><span><i class="quick"></i>What it corrects right now</span><span><i class="left"></i>Too much for it</span></div>';
    const m = r[r.length - 1];
    $(".now", box).textContent = !need ? "Nothing to correct." : m.left ? "It can't correct this much. Something is broken." : m.now ? "Its memory is full. The quick part has to help, so there's little room left." : "Fully corrected. You don't notice anything.";
  });
};

// ---- spark: where it fires, and what a late spark costs -----------------------------------------------------------------------------
SCENE.spark = (box, sc) => {
  const st = keep("spark", { air: sc.air, rpm: sc.rpm, late: null }), files = shown(), f = files[files.length - 1];
  box.innerHTML = `<div class="duo"><svg class="sparkpic" viewBox="0 0 230 150" aria-hidden="true"></svg><div class="out"></div></div>${slide("late", "Fire later", 0, 50, 1, 0)}${slide("air", "Air per stroke", 60, 600, 5, st.air)}${slide("rpm", "Revs", 700, 6000, 50, st.rpm)}`;
  const at = (i) => look(f, i, st.air, st.rpm), inp = $('[data-s="late"]', box);
  let last = null;
  const where = (d) => (Math.abs(d) < 0.5 ? "at the top" : `${Calc.num(Math.abs(d), 0)}° ${d > 0 ? "before" : "after"} the top`);
  if (st.late === null) st.late = Math.round(Math.max(0, at(sc.best) - at(sc.normal)));
  inp.value = st.late;
  wire(box, st, { late: (v) => Calc.num(v) + "°", air: (v) => v + " mg", rpm: (v) => Calc.num(v) + " rpm" }, () => {
    const best = at(sc.best), norm = Math.max(0, best - at(sc.normal)), lim = at(sc.latest), key2 = st.air + "/" + st.rpm;
    if (last !== null && last !== key2) { st.late = Math.round(norm); inp.value = st.late; $("output", inp.closest("label")).textContent = Calc.num(st.late) + "°"; }  // another point: start again at normal
    last = key2;
    if (st.late > lim) { st.late = Math.floor(lim); inp.value = st.late; $("output", inp.closest("label")).textContent = Calc.num(st.late) + "°"; }
    const pull = Calc.at(table(f, sc.eff), st.late, 0) * 100, P = (d, r) => { const a = -d * 1.35 * Math.PI / 180; return `${(115 + r * Math.sin(a)).toFixed(1)} ${(128 - r * Math.cos(a)).toFixed(1)}`; };
    const mark = (d, r0, r1, c) => `<path class="${c}" d="M${P(d, r0)}L${P(d, r1)}"/>`, cl = (d) => Math.max(-62, Math.min(62, d)), fire = best - st.late;
    $("svg", box).innerHTML = `<path class="arc" d="M${P(60, 92)}A92 92 0 0 1 ${P(-60, 92)}"/><path class="arc safe" d="M${P(cl(best), 92)}A92 92 0 0 1 ${P(cl(best - lim), 92)}"/>${mark(0, 84, 104, "p thin")}<text x="115" y="18" text-anchor="middle">top</text>${mark(cl(best), 84, 100, "p")}${mark(cl(best - norm), 84, 100, "p")}
      <text x="${P(cl(best), 116).split(" ")[0]}" y="${+P(cl(best), 116).split(" ")[1] + 4}" text-anchor="${best > 8 ? "end" : "middle"}">best</text><path class="pedalbar" d="M115 128L${P(cl(fire), 80)}"/><circle class="p" cx="115" cy="128" r="6"/><path class="flame" d="M0 -9l3 6 6 2-6 2-3 7-3-7-6-2 6-2z" transform="translate(${P(cl(fire), 92)}) scale(1.4)"/>`;
    const normal = files.map((x) => look(x, sc.normal, st.air, st.rpm));
    $(".out", box).innerHTML = rowsHtml([{ name: "It fires", val: where(fire) }, { name: "Pull left", val: Calc.fmt(pull, "%", 0), bars: [[0, pull]] }]).replace(/bar on [^"]*/g, "bar on one") + `<p class="dim small">${Math.abs(st.late - norm) < 1 ? "This is where it normally fires." : st.late < norm ? "Earlier than normal: here it could knock." : "Later than normal: the pull drops at once, the air stays."}${S.cmp && !Calc.same(...normal) ? ` Normal: ${esc(Calc.pair(...normal, "°CA").join(" → "))} before the top.` : ""}</p>`;
  });
};

// ---- knock: back off fast, come back slowly ------------------------------------------------------------------------------------------
SCENE.knock = (box, sc) => {
  const st = keep("knock", { rpm: sc.rpm, hits: [0] }), files = shown();
  box.innerHTML = `<p class="dim small nomar">How much later that cylinder fires</p><svg class="curve"></svg><div class="row"><button data-h="0">+ Light knock</button><button data-h="1">+ Heavy knock</button><button class="plain" data-h="x">Start again</button></div>${slide("rpm", "Revs", 1000, 6000, 50, st.rpm)}`;
  const draw = () => {
    const r = files.map((f) => {
      const back = look(f, sc.recover, st.rpm) * st.rpm / 120, max = Math.abs(look(f, sc.max, 277, st.rpm)), step = [sc.light, sc.heavy].map((i) => look(f, i, st.rpm)), p = [[0, 0]];
      let v = 0, t = 1;
      st.hits.forEach((h, i) => { if (i) { t += 2; v = Math.max(0, v - 2 * back); } p.push([t, v]); v = Math.min(max, v + step[h]); p.push([t, v]); });
      return { p, v, t, back, max };
    }), end = Math.max(12, ...r.map((q) => q.t + q.v / q.back)) * 1.04;
    for (const q of r) { q.p.push([q.t + q.v / q.back, 0], [end, 0]); }
    const m = r[r.length - 1], hi = Math.max(5, ...r.flatMap((q) => q.p.map((x) => x[1]))) * 1.15;
    plot($("svg", box), { x: [0, end, "s"], y: [0, hi, ""], h: 180, yname: (v) => Calc.num(v) + "°", lines: r.map((q, k) => ({ p: q.p, c: lineCls(k) })), over: (X, Y) => (hi > m.max ? `<line class="cross" x1="${X(0)}" x2="${X(end)}" y1="${Y(m.max)}" y2="${Y(m.max)}"/><text x="${X(end)}" y="${Y(m.max) - 5}" text-anchor="end">the most it may do</text>` : "") });
  };
  for (const b of box.querySelectorAll("[data-h]")) b.onclick = () => { st.hits = b.dataset.h === "x" ? [0] : [...st.hits, +b.dataset.h].slice(-12); draw(); };
  wire(box, st, { rpm: (v) => Calc.num(v) + " rpm" }, draw);
};

// ---- exhaust: heating the catalyst, and the tank fumes in rounds ----------------------------------------------------------------------
SCENE.exhaust = (box, sc) => {
  const st = keep("exhaust", { t: 25 }), files = shown();
  box.innerHTML = `<h4>${go(sc.heat_to, "Heating the catalyst")}</h4><svg class="curve"></svg>${slide("t", "Coolant when you start", -10, 80, 1, st.t)}<h4>${go(sc.fumes_to, "Letting in the tank fumes")}</h4><div class="fumes"></div>`;
  wire(box, st, { t: (v) => v + " °C" }, () => {
    const l = files.map((f) => { const t = table(f, sc.heat); return Array.from({ length: 91 }, (_, s) => [s, s > 70 ? 0 : Calc.at(t, st.t, s) * 100]); });
    plot($("svg", box), { x: [0, 90, "s"], y: [0, 105], h: 140, ny: 2, yname: (v) => v + " %", lines: l.map((p, k) => ({ p, c: lineCls(k) })), over: (X, Y) => (Math.max(...l[l.length - 1].map((p) => p[1])) < 1 ? `<text class="ink" x="${X(45)}" y="${Y(50)}" text-anchor="middle">No heating with this start</text>` : `<text x="${X(90)}" y="${Y(0) - 6}" text-anchor="end">since the start</text>`) });
    const T0 = 1200;
    $(".fumes", box).innerHTML = files.map((f, k) => {
      const [a, b, p] = [sc.first, sc.next, sc.pause].map((i) => one(f, i)), blocks = [];
      let t = 0, len = a;
      while (t < T0 && blocks.length < 40) { blocks.push([t, Math.min(T0, t + len)]); t += len + p; len = b; }
      return `${S.cmp ? `<div class="small">${ic(k)}${esc(nameOf(f))}</div>` : ""}<div class="track">${blocks.map(([x, y]) => `<i class="bar on ${S.cmp ? "ab"[k] + " full2" : "one"}" style="left:${x / T0 * 100}%;width:${(y - x) / T0 * 100}%"></i>`).join("")}</div>`;
    }).join("") + '<div class="trimx"><span>warm engine</span><span>20 minutes later</span></div><p class="dim small">Colour: the valve is open. In the gaps it checks the fuel without the fumes.</p>';
  });
};
