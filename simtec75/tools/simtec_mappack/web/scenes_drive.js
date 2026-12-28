// Moving pictures for "While you drive".
"use strict";

// ---- your foot: the travel that is ignored at both ends --------------------------------------------------------------------
SCENE.pedal = (box, sc) => {
  const st = keep("pedal", { t: 30 }), tr = sc.travel, z = shown().map((f) => deadzone(f, tr)), T = (v) => Math.max(0, Math.min(100, (v - tr.rest) / (tr.floor - tr.rest) * 100));
  const A = (t) => (62 - 0.36 * t) * Math.PI / 180, P = (t, r) => `${(70 + r * Math.cos(A(t))).toFixed(1)} ${(172 - r * Math.sin(A(t))).toFixed(1)}`, arc = (a, b, r) => `M${P(a, r)}A${r} ${r} 0 0 1 ${P(b, r)}`;
  box.innerHTML = `<div class="duo foot"><svg class="footpic" viewBox="0 0 270 186" aria-hidden="true"></svg><div><p class="dim small nomar">The ECU sees</p><div class="read tall"></div><p class="now"></p></div></div>${slide("t", "How far you press", 0, 100, 1, st.t)}`;
  wire(box, st, { t: (v) => v + " %" }, () => {
    const sees = z.map((q) => Calc.pedal(st.t, tr, ...q)), l = sees[sees.length - 1];
    $("svg", box).innerHTML = `<path class="p thin" d="M20 172h240"/>` + z.map((q, k) => { const r = 156 + (z.length - 1 - k) * -14; return `<path class="arc" d="${arc(0, 100, r)}"/><path class="arc live ${cls(k)}" d="${arc(T(q[0]), T(q[1]), r)}"/>`; }).join("") +
      `<text x="${P(0, 176).split(" ")[0]}" y="14" text-anchor="middle">foot off</text><text x="262" y="${+P(100, 160).split(" ")[1] + 20}" text-anchor="end">floor</text><path class="pedalbar" d="M70 172L${P(st.t, 138)}"/><circle class="p" cx="70" cy="172" r="7"/>`;
    $(".read", box).innerHTML = sees.map((v, k) => `<span>${key(k)}<b class="big">${Calc.fmt(v, "%", 0)}</b></span>`).join("");
    $(".now", box).textContent = l === 0 ? "Counts as foot off." : l === 100 ? "Counts as the floor." : "";
  });
};

// ---- setting off: air kept ready, hidden by a late spark -------------------------------------------------------------------
SCENE.reserve = (box, sc) => {
  const st = keep("reserve", { ask: sc.ask, rpm: sc.rpm }), files = shown();
  let t = null;
  box.innerHTML = `<svg class="curve" role="img"></svg><div class="row"><button class="play">▶ The clutch bites</button></div>${slide("ask", "Pull you're asking for", 0, 150, 1, st.ask)}${slide("rpm", "Revs", 700, 3000, 50, st.rpm)}`;
  const svg = $("svg", box);
  const draw = () => {
    const r = files.map((f) => look(f, sc.item, st.ask, st.rpm)), W = Math.max(280, svg.clientWidth), H = 196, top = 180, X = (v) => 8 + v / top * (W - 16), bh = S.cmp ? 26 : 34;
    svg.setAttribute("viewBox", `0 0 ${W} ${H}`); svg.setAttribute("height", H);
    const w = Math.min(1, (t ?? 0) / 0.08), slow = Math.min(1, (t ?? 0) / 0.35), need = Math.max(...r, 15);
    const row = (y, name, k, extra, hid) => `<text x="8" y="${y - 6}" class="ink">${esc(name)}</text><rect class="tr" x="8" y="${y}" width="${W - 16}" height="${bh}" rx="4"/>${hid ? `<rect class="hid ${cls(k)}" x="${X(st.ask)}" y="${y}" width="${Math.max(0, X(st.ask + hid) - X(st.ask))}" height="${bh}"/>` : ""}<rect class="full ${cls(k)}" x="8" y="${y}" width="${X(st.ask + extra) - 8}" height="${bh}"/>`;
    svg.innerHTML = files.map((f, k) => row(24 + k * (S.cmp ? 46 : 0), S.cmp ? nameOf(f) : "With air kept ready", k, r[k] * w, r[k])).join("") + (S.cmp ? "" : row(88, "Without it", 0, need * slow, 0)) +
      `<text x="8" y="${S.cmp ? 122 : 146}" class="ink b">${files.map((f, k) => `${S.cmp ? nameOf(f) + ": " : ""}${Calc.fmt(r[k], "Nm", 0)} ready`).join(", ")}</text><text x="8" y="${S.cmp ? 144 : 168}">${t === null ? "Pale: air that's already in, held back by a late spark." : t < 0.3 ? "The spark lets go at once. New air is still on its way." : "New air has arrived too."}</text>`;
  };
  $(".play", box).onclick = () => run(box, 1.4, (n) => { t = n; draw(); }, () => { t = null; draw(); });
  wire(box, st, { ask: (v) => v + " Nm", rpm: (v) => Calc.num(v) + " rpm" }, draw);
};

// ---- idle: what happens at which revs, for a coolant temperature -----------------------------------------------------------
SCENE.ladder = (box, sc) => {
  const st = keep("ladder", { t: sc.at, ac: 0, g: 2 }), files = shown();
  box.innerHTML = `<div class="row">${seg("ac", "A/C", [[0, "A/C off"], [1, "A/C on"]])}${seg("g", "Gear", [[0, "Neutral"], [2, "In 2nd"]])}</div><div class="rungs"></div>${slide("t", "Coolant", 0, 100, 1, st.t)}<p class="dim small">With your foot off the gas.</p>`;
  const [LO, HI] = sc.range;
  wire(box, st, { t: (v) => v + " °C" }, () => {
    const val = files.map((f) => {
      const idle = look(f, sc.idle[st.ac], st.t);
      return { idle, off: idle + look(f, sc.off, st.g, st.t), back: look(f, sc.back[st.ac], st.g, st.t), catch: idle * one(f, sc.catch) };
    });
    const rung = [["off", "Fuel can go off above", "fuel_cut/from"], ["back", "Fuel comes back at", "fuel_cut/back"], ["idle", "Idle speed", "idle/target"], ["catch", "Stall help comes at once below", "anti_stall/emergency"]];
    const Y = (v) => 100 - (Math.max(LO, Math.min(HI, v)) - LO) / (HI - LO) * 100, m = val[val.length - 1];
    const ys = rung.map(([k]) => Y(m[k])), at = [...ys];
    for (let i = 1; i < at.length; i++) at[i] = Math.max(at[i], at[i - 1] + 15);  // labels keep their distance
    $(".rungs", box).innerHTML = `<div class="pole"><i class="nofuel" style="top:0;height:${Y(m.off)}%"></i><i class="danger" style="top:${Y(m.catch)}%;bottom:0"></i>${val.map((v, j) => rung.map(([k]) => `<b class="${cls(j)} ${k}" style="top:${Y(v[k])}%"></b>`).join("")).join("")}</div>
      <svg class="leads" viewBox="0 0 10 100" preserveAspectRatio="none" aria-hidden="true">${ys.map((y, i) => `<path d="M0 ${y}L10 ${at[i]}"/>`).join("")}</svg><ul>${rung.map(([k, n, p], i) => `<li style="top:${at[i]}%" class="${k}"><a href="${to("topic/" + p)}">${n}</a><b>${arrow(val.map((v) => v[k]), "rpm")}</b></li>`).join("")}</ul>`;
  });
};

// ---- almost stalling: the help runs behind the revs ------------------------------------------------------------------------
SCENE.catch = (box, sc) => {
  const st = keep("catch", { low: 65 }), files = shown();
  box.innerHTML = `<p class="dim small nomar">The revs, in % of idle speed</p><svg class="curve revs"></svg><p class="dim small nomar">The help</p><svg class="curve help"></svg>${slide("low", "How deep the revs drop", 45, 100, 1, st.low)}<div class="legend"><span><i class="solid"></i>What it does</span><span><i class="ghost"></i>Without waiting</span></div>`;
  wire(box, st, { low: (v) => v + " % of idle" }, () => {
    const revs = (s) => (s < 0.3 ? 125 : s < 0.8 ? 125 + (st.low - 125) * (s - 0.3) / 0.5 : s < 2.2 ? st.low : s < 2.8 ? st.low + (100 - st.low) * (s - 2.2) / 0.6 : 100), n = Array.from({ length: 101 }, (_, i) => i * 0.04);
    const runs = files.map((f) => {
      const t = table(f, sc.amount), k = one(f, sc.speed), thr = one(f, sc.now) * 100;
      let y = Calc.at(t, 125, 0);
      return { thr, raw: n.map((s) => [s, Calc.at(t, revs(s), 0)]), out: n.map((s) => { const x = Calc.at(t, revs(s), 0); y += k * (x - y); return [s, revs(s) < thr ? x : y]; }) };
    });
    const m = runs[runs.length - 1], hi = Math.max(0.6, ...runs.flatMap((r) => r.raw.map((p) => p[1])));
    plot($(".revs", box), { x: [0, 4], y: [30, 130], h: 120, nox: true, ny: 3, lines: [{ p: n.map((s) => [s, revs(s)]), c: "ghostline" }], under: (X, Y) => `<rect class="danger" x="${X(0)}" width="${X(4) - X(0)}" y="${Y(m.thr)}" height="${Y(30) - Y(m.thr)}"/>`, over: (X, Y) => `<text x="${X(4) - 4}" y="${Y(m.thr) + 14}" text-anchor="end">here it doesn't wait</text>` });
    plot($(".help", box), { x: [0, 4, "s"], y: [-0.3, hi * 1.08], h: 150, yname: (v) => (v === 0 ? "none" : ""), lines: [{ p: m.raw, c: "ghostline" }, ...runs.map((r, k) => ({ p: r.out, c: lineCls(k) }))], over: (X, Y) => `<text x="${X(0) + 5}" y="${Y(hi)}">adds pull</text>` });
  });
};

// ---- cruise control: try the buttons ----------------------------------------------------------------------------------------
SCENE.cruise = (box, sc) => {
  const st = keep("cruise", { v: sc.speed, set: sc.speed }), files = shown(), f = files[files.length - 1];
  box.innerHTML = `<div class="duo"><svg class="dial" viewBox="0 0 200 142" aria-hidden="true"></svg><div><div class="read"></div><div class="row"><button data-tap="-1">− Slower</button><button data-tap="1">+ Faster</button></div><p class="now" aria-live="polite"></p></div></div>${S.cmp ? `<p class="dim small">Tap: ${files.map((x) => `${esc(nameOf(x))} ${Calc.fmt(one(x, sc.step), "km/h")}`).join(", ")}. The buttons follow ${esc(nameOf(f))}.</p>` : ""}`;
  const step = one(f, sc.step), ahead = one(f, sc.ahead), min = one(f, sc.min), up = one(f, sc.up) * 3.6, down = one(f, sc.down) * 3.6;
  const draw = () => {
    const a = (-120 + st.set / 240 * 240) * Math.PI / 180, P = (r) => `${(100 + r * Math.sin(a)).toFixed(1)} ${(92 - r * Math.cos(a)).toFixed(1)}`;
    $("svg", box).innerHTML = dial([st.v], "km/h", 240).replace(/^<svg[^>]*>|<\/svg>$/g, "") + `<path class="setmark" d="M${P(74)}L${P(88)}"/>`;
    $(".read", box).innerHTML = `<span>Set <b class="big">${Calc.num(st.set, 0)}</b> km/h</span><span class="dim">driving ${Calc.num(st.v, 0)}</span>`;
  };
  const tell2 = (x) => { $(".now", box).textContent = x; };
  for (const b of box.querySelectorAll("[data-tap]")) b.onclick = () => {
    const w = st.set + b.dataset.tap * step;
    if (w < min) return tell2(`${Calc.fmt(min, "km/h")} is the slowest.`);
    if (Math.abs(w - st.v) > ahead) return tell2(`Ignored: more than ${Calc.fmt(ahead, "km/h")} away from your real speed.`);
    st.set = w; tell2("");
    const v0 = st.v, dir = Math.sign(st.set - v0), rate = dir > 0 ? up : down;
    run(box, Math.abs(st.set - v0) / rate, (t) => { st.v = v0 + dir * rate * t; draw(); }, () => { st.v = st.set; draw(); });
  };
  draw(); redraw.push(() => { if (box.isConnected) draw(); });
};
