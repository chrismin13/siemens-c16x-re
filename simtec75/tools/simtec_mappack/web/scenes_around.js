// Moving pictures for "Around the engine" and "The ECU itself". The A/C uses the bars in scenes.js, the sensors its plain chart.
"use strict";

// ---- starter: how long you hold the key, and how long it turns -----------------------------------------------------------------
SCENE.starter = (box, sc) => {
  const st = keep("starter", { key: 0.4 }), files = shown(), END = 3;
  box.innerHTML = `<div class="tracks"></div><p class="now"></p>${slide("key", "How long you hold the key", 0.1, 2.5, 0.1, st.key)}<p class="dim small">An example where the engine catches after ${Calc.num(sc.catches)} s. A cold engine takes longer.</p>`;
  wire(box, st, { key: (v) => Calc.fmt(v, "s", 1) }, () => {
    const r = files.map((f) => { const want = Math.max(st.key, one(f, sc.least) / 1000), ran = want >= sc.catches; return { ran, stop: ran ? sc.catches : want, wait: one(f, sc.again) }; }), w = (a, b, c) => `<i class="bar on ${c}" style="left:${a / END * 100}%;width:${(b - a) / END * 100}%"></i>`;
    $(".tracks", box).innerHTML = `<div class="rows"><div><span>You hold the key</span><b>${Calc.fmt(st.key, "s", 1)}</b><div class="track">${w(0, st.key, "")}</div></div>
      <div><span>${go(sc.to, "Starter turns")}</span><b>${arrow(r.map((q) => q.stop), "s")}</b><div class="track">${r.map((q, k) => w(0, q.stop, cls(k))).join("")}</div></div>
      <div><span>Engine runs</span><b>${[...new Set(r.map((q) => (q.ran ? "yes" : "no")))].join(" → ")}</b><div class="track">${r.map((q, k) => (q.ran ? w(q.stop, END, cls(k)) : "")).join("")}</div></div></div><div class="trimx"><span>key turned</span><span>${END} s</span></div>`;
    const m = r[r.length - 1];
    $(".now", box).textContent = m.ran ? (st.key < m.stop ? "You let go, and it carried on until the engine ran." : "The starter stops by itself when the engine runs.") : `You let go too early. Wait ${Calc.fmt(m.wait, "s")} before the next try.`;
  });
};

// ---- gears: revs and speed say which gear it is ----------------------------------------------------------------------------------
SCENE.gears = (box, sc) => {
  const st = keep("gears", { v: 40, rpm: 2400 }), files = shown(), f = files[files.length - 1], ax = readAxis(f, sc.item), slow = one(f, sc.slow), VM = 160, RM = 6500;
  box.innerHTML = `<div class="duo gear"><svg class="gate" viewBox="8 -8 134 146" aria-hidden="true"></svg><svg class="curve" style="cursor:crosshair"></svg></div><p class="now" aria-live="polite"></p>${slide("v", "Speed", 0, VM, 1, st.v)}${slide("rpm", "Revs", 600, RM, 50, st.rpm)}`;
  const G = { 1: [30, 25], 2: [30, 105], 3: [75, 25], 4: [75, 105], 5: [120, 25], 0: [75, 65] }, svg = $(".curve", box), gearAt = () => (st.v < slow ? 0 : Calc.at({ ...ax, step: true }, st.rpm / Math.max(0.1, st.v) * 256, 0));
  let M = null;
  const put = (e) => {
    if (e.type === "pointermove" && !e.buttons) return;
    const r = svg.getBoundingClientRect(), i = (id) => $(`[data-s="${id}"]`, box);
    i("v").value = (e.clientX - r.left - M.x0) / (M.x1 - M.x0) * VM; i("rpm").value = (M.y0 - (e.clientY - r.top)) / (M.y0 - M.y1) * RM; i("v").oninput(); i("rpm").oninput();
  };
  svg.onpointerdown = svg.onpointermove = put;
  wire(box, st, { v: (v) => v + " km/h", rpm: (v) => Calc.num(v) + " rpm" }, () => {
    const g = gearAt(), x = ax.col.x, bands = ax.v[0].map((n, i) => ({ n, a: x[i], b: x[i + 1] })).filter((q) => q.n > 0 && q.b);
    plot(svg, { x: [0, VM, "km/h"], y: [0, RM, "rpm"], h: 200, left: 44, lines: [],
      under: (X, Y, W, H) => {
        M = { x0: X(0), x1: X(VM), y0: Y(0), y1: Y(RM) };
        const end = (k) => { const v = RM * 256 / k; return v <= VM ? [X(v), Y(RM)] : [X(VM), Y(VM * k / 256)]; };
        return bands.map((q) => { const [p, r] = [end(q.a), end(q.b)], corner = RM * 256 / q.a > VM && RM * 256 / q.b < VM ? `L${X(VM)} ${Y(RM)}` : "", mid2 = end(Math.sqrt(q.a * Math.min(q.b, 40000))); return `<path class="fan2 ${q.n === g ? "on" : ""}" d="M${X(0)} ${Y(0)}L${p[0]} ${p[1]}${corner}L${r[0]} ${r[1]}z"/><text x="${X(0) + (mid2[0] - X(0)) * 0.8}" y="${Y(0) + (mid2[1] - Y(0)) * 0.8 + 4}" text-anchor="middle" class="ink b">${q.n}</text>`; }).join("");
      },
      over: (X, Y) => `<circle class="${S.cmp ? "pb" : "pn"} ring" r="7" cx="${X(st.v)}" cy="${Y(st.rpm)}"/>` });
    $(".gate", box).innerHTML = `<path class="p" d="M30 25v80M75 25v80M120 25v40M30 65h90"/>` + [1, 2, 3, 4, 5].map((n) => `<text x="${G[n][0]}" y="${G[n][1] + (G[n][1] < 60 ? -10 : 20)}" text-anchor="middle" class="${n === g ? "ink b" : ""}">${n}</text>`).join("") + `<circle class="knob" cx="${G[g][0]}" cy="${G[g][1]}" r="11"/>`;
    $(".now", box).textContent = g ? `The ECU thinks: gear ${g}.` : st.v < slow ? "Too slow to tell, so it says neutral." : "This fits no gear: neutral, or the clutch is slipping.";
  });
};
const readAxis = (sha, i) => table(sha, i);

// ---- oil service: five counters, the first one at zero decides ----------------------------------------------------------------------
SCENE.oil = (box, sc) => {
  const st = keep("oil", { km: 250, cold: 6 }), files = shown();
  box.innerHTML = `<div class="out"></div><p class="now" aria-live="polite"></p>${slide("km", "Driving in a week", 20, 1200, 10, st.km)}${slide("cold", "Starts in a week that count as short or cold", 0, 30, 1, st.cold)}`;
  wire(box, st, { km: (v) => v + " km", cold: (v) => String(v) }, () => {
    const turns = st.km * sc.turns_per_km, rows = [["distance", "Distance", (f) => one(f, sc.km_max) / st.km], ["time", "Time", (f) => one(f, sc.days_max) / 7], ["work", "Engine work", (f) => one(f, sc.work_max) * 2000 / turns], ["short_trips", "Cold starts", (f) => one(f, sc.cold_max) / Math.max(0.001, st.cold)], ["short_trips", "Short trips", (f) => one(f, sc.short_max) / Math.max(0.001, st.cold)]];
    const wk = rows.map(([, , g]) => files.map(g)), k = files.length - 1, first2 = files.map((_, j) => wk.reduce((b, w, i) => (w[j] < wk[b][j] ? i : b), 0)), end = Math.min(520, 2.5 * Math.min(...wk.flat())), txt = (w) => (w > 520 ? "10 years or more" : w >= 156 ? `${Calc.num(w / 52, 1)} years` : w >= 9 ? `${Calc.num(w / 4.35, 0)} months` : `${Calc.num(w, 0)} weeks`);
    $(".out", box).innerHTML = rowsHtml(rows.map(([id, n], i) => ({ name: go("oil_service/" + id, n), val: [...new Set(wk[i].map(txt))].join(" → "), on: first2[k] === i, bars: wk[i].map((w) => [0, Math.min(100, w / end * 100)]) })));
    $(".now", box).innerHTML = files.map((f, j) => `${S.cmp ? ic(j) + esc(nameOf(f)) + ": " : ""}${rows[first2[j]][1].toLowerCase()} runs out first, after about ${txt(wk[first2[j]][j])}, ${Calc.num(Math.round(wk[first2[j]][j] * st.km / 100) * 100)} km.`).map((t) => t.replace(/^[a-z]/, (c) => c.toUpperCase())).join("<br>");
  });
};

// ---- finding faults: 2000 burns, and how many of them may fail ------------------------------------------------------------------------
SCENE.misfires = (box, sc) => {
  const st = keep("misfires", { n: 20 }), files = shown(), C = 50, N = 2000;
  box.innerHTML = `<svg class="burns" viewBox="0 0 500 ${N / C * 9 + 4}" aria-hidden="true"></svg><div class="lamps"></div>${slide("n", "Burns that failed", 0, 150, 1, st.n)}<p class="dim small">Every dot is one burn. 2000 of them are 1000 turns of the engine, about half a minute of driving.</p>`;
  const spot = Array.from({ length: N }, (_, i) => i).sort((a, b) => ((a * 7919 + 13) % 2003) - ((b * 7919 + 13) % 2003)).slice(0, 150);
  $("svg", box).innerHTML = Array.from({ length: N }, (_, i) => `<circle cx="${(i % C) * 10 + 5}" cy="${Math.floor(i / C) * 9 + 6}" r="2.6"/>`).join("");
  const dots = $("svg", box).children;
  wire(box, st, { n: (v) => `${v} of ${N}` }, () => {
    spot.forEach((i, k) => dots[i].classList.toggle("bad", k < st.n));
    $(".lamps", box).innerHTML = files.map((f, k) => { const lim = one(f, sc.limit), on = st.n >= lim; return `<p class="lamp ${on ? "on" : ""}"><svg class="ic" viewBox="0 0 34 34" aria-hidden="true"><path d="M8 12h4l2-3h8v4h4l2 3v8h-6l-2 3h-9l-3-4V12M4 14v9M4 18h4M14 6h8M18 6v3"/></svg><span>${S.cmp ? ic(k) + esc(nameOf(f)) + ": " : ""}${on ? "The engine light comes on." : "No light yet."} <span class="dim">${go(sc.to, `From ${lim}`)}</span></span></p>`; }).join("");
  });
};

// ---- safety check: what you ask for, and what it lets through ----------------------------------------------------------------------------
SCENE.guard = (box, sc) => {
  const st = keep("guard", { rpm: sc.rpm }), files = shown();
  box.innerHTML = `<div class="row">${modeSeg()}</div><svg class="curve"></svg>${slide("rpm", "Revs", 700, 6000, 50, st.rpm)}<div class="legend"><span><i class="solid"></i>${go("pedal_map/map", "What the pedal asks for")}</span><span><i class="danger"></i>${go("safety_check/allowed", "Too much: it steps in")}</span></div>`;
  wire(box, st, { rpm: (v) => Calc.num(v) + " rpm" }, () => {
    const xs = Array.from({ length: 101 }, (_, i) => i), ask = files.map((f) => { const t = table(f, S.sport ? sc.sport : sc.asked); return xs.map((x) => [x, Math.min(100, Calc.at(t, x, st.rpm))]); }), ok = files.map((f) => { const t = table(f, sc.allowed); return xs.map((x) => [x, Math.min(100, Calc.at(t, x, st.rpm))]); }), m = ok[ok.length - 1];
    plot($("svg", box), { x: [0, 100, "% pedal"], y: [0, 100], h: 210, yname: (v) => v + " %", lines: [...(S.cmp && files.some((f, k) => ok[k].some((p, i) => p[1] !== m[i][1])) ? [{ p: ok[0], c: "la thinline" }] : []), ...ask.map((p, k) => ({ p, c: lineCls(k) }))],
      under: (X, Y) => `<path class="danger" d="M${X(0)} ${Y(100)}${m.map((p) => `L${X(p[0]).toFixed(1)} ${Y(p[1]).toFixed(1)}`).join("")}L${X(100)} ${Y(100)}z"/>` });
  });
};
