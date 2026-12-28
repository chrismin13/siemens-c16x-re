// The drawings: the engine on the start page, and the moving pictures of a topic (kind = "..." under [scene] in its text file).
"use strict";

// ---- icons, one per topic -------------------------------------------------------------------------------------------
const ICON = {
  pedal_sensor: '<path d="M6 28h22M10 28l12-20 5 3-11 17"/>',
  pedal_map: '<path d="M5 5v24h24M6 27c6-1 8-14 21-18"/>',
  getting_on_gas: '<path d="M5 28h6l9-19h9M22 5l5 4-5 4"/>',
  lifting_off: '<path d="M5 7h7l8 19h9M23 22l6 4-6 4"/>',
  setting_off: '<path d="M4 25h26M8 25v-6l4-7h9l5 7v6M14 6l3-3 3 3"/>',
  idle: '<path d="M4 17h4c2-5 4-5 6 0s4 5 6 0 4-5 6 0h4"/>',
  anti_stall: '<path d="M4 9c6 0 7 17 13 17s7-8 13-8M26 13l4 5-5 4"/>',
  cruise: '<circle cx="17" cy="17" r="12"/><path d="M17 17l6-6M17 9V7M9 17H7M27 17h-2"/>',
  limits: '<path d="M5 8h24M7 28c5 0 6-15 12-15h10M17 4v0"/>',
  air: '<path d="M4 9h26M4 25h26M12 23l10-12"/><circle cx="17" cy="17" r="1.6"/>',
  cams: '<path d="M17 5a9 9 0 1 0 9 12c1-3 4-4 4-7s-5-5-13-5z"/><circle cx="17" cy="15" r="2.5"/>',
  fuel: '<path d="M17 5c5 7 8 10 8 15a8 8 0 0 1-16 0c0-5 3-8 8-15z"/>',
  fuel_cut: '<path d="M17 5c5 7 8 10 8 15a8 8 0 0 1-16 0c0-5 3-8 8-15zM6 29L28 6"/>',
  mixture: '<path d="M17 6v22M6 12h22M6 12l-3 8h7zM28 12l-3 8h7z"/>',
  spark: '<path d="M19 4L8 19h8l-2 11 12-16h-8z"/>',
  knock: '<path d="M5 14v6h5l7 6V8l-7 6zM22 13c2 2 2 6 0 8M26 9c4 4 4 12 0 16"/>',
  exhaust: '<path d="M4 20h7M23 20h7M11 14h12v12H11zM8 9c2-3 4 1 6-2M18 9c2-3 4 1 6-2"/>',
  cooling: '<path d="M14 20V7a3 3 0 0 1 6 0v13a6 6 0 1 1-6 0zM17 12v12"/>',
  ac: '<path d="M17 4v26M6 10l22 14M28 10L6 24M13 6l4 4 4-4M13 28l4-4 4 4"/>',
  starter: '<circle cx="11" cy="17" r="6"/><path d="M17 17h13M25 17v5M29 17v4"/>',
  gears_clutch: '<path d="M7 6v22M17 6v22M27 6v11H7"/>',
  oil_service: '<path d="M4 16h5l3-4h9l3 4 6-3-7 12H9v-6H4zM14 12V8h5"/>',
  sensors: '<path d="M6 26a13 13 0 1 1 22 0M17 20l6-8"/><circle cx="17" cy="20" r="2"/>',
  fault_finding: '<path d="M8 12h4l2-3h7v3h4v4h3v8h-3l-3 3H12l-4-4zM16 15v5M16 23v0"/>',
  safety_check: '<path d="M17 4l11 4v8c0 7-5 12-11 14C11 28 6 23 6 16V8zM12 17l4 4 7-8"/>',
  inside: '<path d="M9 9h16v16H9zM13 4v5M21 4v5M13 25v5M21 25v5M4 13h5M4 21h5M25 13h5M25 21h5"/>',
  other_cars: '<circle cx="17" cy="17" r="12"/><path d="M9 9l16 16"/>',
};
const icon = (id) => `<svg class="ic" viewBox="0 0 34 34" aria-hidden="true">${ICON[id] || ""}</svg>`;

// ---- the engine, cut open -------------------------------------------------------------------------------------------
// hot(topic, label x, y, anchor, touch area [x, y, w, h], drawing)
function engineSvg(tag) {
  const hot = (id, x, y, anchor, [a, b, w, h], art, text) => `<a class="hot" href="${to("topic/" + id)}" data-topic="${id}" aria-label="${esc(TOPIC[id].title)}">
    <rect class="hit" x="${a}" y="${b}" width="${w}" height="${h}" rx="8"/>${art}<text x="${x}" y="${y}" text-anchor="${anchor}">${esc(text || TOPIC[id].title)}${tag(id)}</text></a>`;
  const lobe = (x, r) => `<path class="p" d="M${x - 11} 137a11 11 0 0 1 22 0c0 6-5 9-6 14a5 5 0 0 1-10 0c-1-5-6-8-6-14z" transform="rotate(${r} ${x} 137)"/><circle class="p" cx="${x}" cy="137" r="3"/>`;
  const valve = (x) => `<path class="p" d="M${x} 154v54M${x - 11} 214l11-7 11 7z"/>`;
  return `<svg class="engine" viewBox="0 0 416 474" role="group" aria-label="The engine, cut open. Tap a part.">
  <path class="wire" d="M66 52h54M140 66v14H86v84M170 66v28M196 66v28"/>
  ${hot("pedal_sensor", 4, 106, "start", [4, 6, 70, 106], '<path class="p" d="M14 84l30-60 14 8-32 56z"/><path class="p thin" d="M22 78l12 7M28 66l12 7M34 54l12 7M40 42l12 7"/>', "Your foot")}
  ${hot("pedal_map", 262, 44, "start", [116, 8, 250, 62], '<rect class="p" x="122" y="14" width="126" height="52" rx="7"/><path class="p thin" d="M136 24v32h36M137 54c10-1 12-20 33-25M190 26h44M190 36h44M190 46h30"/>', "Pull you ask for")}
  <path class="airway" d="M4 174h154c14 0 20 12 20 40h-12c0-8-2-14-10-14H4z"/>
  <path class="gasway" d="M222 214c0-28 6-40 20-40h52c14 0 18 8 18 20v38h-26v-26c0-4-2-6-6-6h-30c-10 0-14 4-14 14z"/>
  <path class="p" d="M4 174h154c14 0 20 10 20 26M4 200h148c10 0 14 4 14 14M222 200c0-16 6-26 20-26h52c14 0 18 8 18 20v38M236 214c0-10 4-14 14-14h30c4 0 6 2 6 6v26"/>
  ${hot("air", 40, 224, "middle", [4, 160, 100, 72], '<path class="p" d="M54 196l32-18"/><circle class="p" cx="70" cy="187" r="3.5"/><path class="p thin" d="M12 187h24m-7-5 7 5-7 5"/>')}
  <path class="block" d="M144 214h18v116h-14v100h104V330h-14V214h18v110h12v108H132V324h12z"/>
  <rect class="burn" x="162" y="214" width="76" height="44"/>
  ${hot("fuel", 122, 124, "middle", [94, 108, 52, 64], '<path class="p" d="M126 134l12-6 14 28-6 14-8-4-2 0z"/>')}
  ${hot("cams", 246, 128, "start", [150, 118, 150, 34], lobe(178, 0) + lobe(222, 140))}
  ${valve(178)}${valve(222)}
  ${hot("spark", 206, 104, "middle", [178, 86, 62, 26], '<path class="p" d="M196 112h8v44l3 4v34h-14v-34l3-4zM200 194v20M196 219h8"/>')}
  <path class="flame" d="M200 222l5 9 9 3-9 4-5 10-5-10-9-4 9-3z"/>
  <path class="p" d="M163 258h74v36h-74zM163 266h74M163 273h74"/><path class="p" d="M194 284l12 0 16 84-14 6z"/><circle class="p" cx="200" cy="282" r="5"/>
  <circle class="p" cx="200" cy="386" r="36"/><circle class="p" cx="200" cy="386" r="9"/><circle class="p" cx="215" cy="368" r="6"/>
  ${hot("knock", 104, 290, "middle", [74, 270, 72, 32], '<path class="p" d="M131 279h13v14h-13z"/>')}
  ${hot("cooling", 12, 352, "start", [4, 232, 66, 128], '<path class="cool" d="M34 242h110v12H34zM34 318h110v12H34z"/><path class="p thin" d="M34 242h110M34 254h110M34 318h110M34 330h110"/><rect class="p" x="10" y="236" width="22" height="100" rx="3"/><path class="p thin" d="M10 248h22M10 260h22M10 272h22M10 284h22M10 296h22M10 308h22M10 320h22"/><path class="p" d="M46 262c9 8 9 16 0 24-9-8-9-16 0-24zM46 286c9 8 9 16 0 24-9-8-9-16 0-24z"/>')}
  ${hot("ac", 80, 442, "middle", [50, 366, 62, 82], '<path class="p thin" d="M80 376l118-26M82 422l114 0"/><circle class="p" cx="80" cy="399" r="23"/><circle class="p" cx="80" cy="399" r="7"/><path class="p thin" d="M80 382v10M80 406v10M63 399h10M87 399h10"/>')}
  ${hot("oil_service", 192, 468, "middle", [130, 432, 124, 42], '<path class="oil" d="M137 440h110l-3 12H140z"/><path class="p" d="M132 432h120l-10 22H142z"/>', "Oil")}
  ${hot("mixture", 280, 163, "start", [256, 146, 142, 26], '<path class="p" d="M262 156h8v20h-8zM266 156v-10"/>')}
  ${hot("exhaust", 330, 262, "start", [282, 228, 116, 74], '<path class="p" d="M286 232h26l7 10v36l-7 10h-26l-7-10v-36z"/><path class="p thin" d="M283 246h32M283 254h32M283 262h32M283 270h32"/><path class="p" d="M291 288v8c0 8 5 14 14 14h91M307 288v2c0 3 2 5 5 5h84"/>', "Exhaust")}
  ${hot("starter", 330, 344, "start", [268, 324, 122, 28], '<path class="p" d="M282 330h38v16h-38zM274 334h8v8h-8z"/>')}
  ${hot("gears_clutch", 330, 442, "middle", [250, 354, 148, 94], '<path class="p" d="M258 350h8v72h-8zM270 356h6v60h-6zM280 362h40l16 12v24l-16 12h-40zM336 386h14"/><circle class="p" cx="372" cy="386" r="22"/><circle class="p" cx="372" cy="386" r="9"/><path class="p thin" d="M288 372h20v28h-20zM298 372v28"/>')}
  </svg>`;
}

// ---- tools for the moving pictures ------------------------------------------------------------------------------------------
// A scene is SCENE.kind(box, sc). sc is [scene] in the topic's text file: item names and examples. The numbers come from the file(s) shown.
const SCENE = {}, KEEP = {};
const keep = (k, o) => KEEP[k] || (KEEP[k] = o);  // where the sliders stood, also after changing the mode or the file
const shown = () => (S.cmp ? [S.a, S.b] : [S.a]);
const one = (sha, t) => table(sha, t).v[0][0];
const look = (sha, t, col, row = 0, o) => Calc.at(table(sha, t, o), col, row);
const ic = (k) => (S.cmp ? `<i class="key ${"ab"[k]}"></i>` : "");
const both = (v, unit) => words2(v, unit).map((t, k) => `<span>${key(k)}<b>${esc(t)}</b></span>`).join("");  // one number per file, with its name
const arrow = (v, unit) => { const t = words2(v, unit); return t.length > 1 && t[0] !== t[1] ? `${t[0]} → <span class="ch">${t[1]}</span>` : t[0]; };
const go = (path, name) => (path ? `<a href="${to("topic/" + path)}">${esc(name)}</a>` : esc(name));
const calm = () => matchMedia("(prefers-reduced-motion: reduce)").matches;
const slide = (id, name, min, max, step, v) => `<label class="slide"><span>${esc(name)} <output></output></span><input type="range" data-s="${id}" min="${min}" max="${max}" step="${step}" value="${v}"></label>`;
const seg = (id, name, opts) => `<div class="seg" role="group" aria-label="${esc(name)}" data-g="${id}">${opts.map(([v, t]) => `<button data-v="${v}">${esc(t)}</button>`).join("")}</div>`;
const gears = [[0, "N"], [1, "1"], [2, "2"], [3, "3"], [4, "4"], [5, "5"]];
function wire(box, st, text, draw) {  // sliders and buttons change st, then draw() runs. text: { slider: (v) => what it says }
  const put = () => {
    for (const i of box.querySelectorAll("[data-s]")) $("output", i.closest("label")).textContent = text[i.dataset.s](st[i.dataset.s]);
    for (const g of box.querySelectorAll("[data-g]")) for (const b of g.children) b.setAttribute("aria-pressed", String(+b.dataset.v === st[g.dataset.g]));
  };
  for (const i of box.querySelectorAll("[data-s]")) i.oninput = () => { st[i.dataset.s] = +i.value; put(); draw(); };
  for (const b of box.querySelectorAll("[data-g] button")) b.onclick = () => { st[b.parentElement.dataset.g] = +b.dataset.v; put(); draw(); };
  wireMode(box); put(); draw();
  redraw.push(() => { if (box.isConnected) draw(); });
}
function run(box, seconds, step, end) {  // step(t) on every frame; ends by itself, or when the page or the numbers change
  cancelAnimationFrame(box._run);
  const t0 = performance.now(), f = (n) => { const t = (n - t0) / 1000; if (t < seconds && box.isConnected) { step(t); box._run = requestAnimationFrame(f); } else if (box.isConnected) end(); };
  box._run = requestAnimationFrame(f);
}
// A small chart. x, y: [from, to, unit]. lines: { p: [[x, y]], c: class }. under / over: (X, Y) => svg
function plot(svg, o) {
  const W = Math.max(250, svg.clientWidth), H = o.h || 190, L = o.left ?? (o.yname ? 50 : 40), B = o.nox ? 8 : 24, T = o.top || 12, R = 8, [x0, x1, xu] = o.x, [y0, y1, yu] = o.y;
  const X = (v) => L + (v - x0) / (x1 - x0) * (W - L - R), Y = (v) => T + (y1 - v) / (y1 - y0) * (H - T - B), path = (p) => p.map((q, i) => `${i ? "L" : "M"}${X(q[0]).toFixed(1)} ${Y(q[1]).toFixed(1)}`).join("");
  const xt = o.nox ? [] : ticks(x0, x1, W < 300 ? 2 : W < 420 ? 4 : 6).filter((v) => v >= x0 && v <= x1), yt = o.ny === 0 ? [] : ticks(y0, y1, o.ny || 4).filter((v) => v >= y0 && v <= y1);
  svg.setAttribute("viewBox", `0 0 ${W} ${H}`); svg.setAttribute("height", H); svg.setAttribute("aria-hidden", "true");
  svg.innerHTML = (o.under ? o.under(X, Y, W, H) : "") + yt.map((v) => `<line class="grid ${v === 0 && y0 < 0 ? "zero" : ""}" x1="${L}" x2="${W - R}" y1="${Y(v)}" y2="${Y(v)}"/><text x="${L - 6}" y="${Y(v) + 4}" text-anchor="end">${esc(o.yname ? o.yname(v) : Calc.num(v))}</text>`).join("") +
    xt.map((v, i) => (i === xt.length - 2 && X(xt[i + 1]) - X(v) < 34 + 8 * (xu || "").length ? "" : `<text x="${X(v)}" y="${H - 6}" text-anchor="${i === xt.length - 1 ? "end" : i ? "middle" : "start"}">${Calc.num(v)}${i === xt.length - 1 && xu ? " " + xu : ""}</text>`)).join("") + (yu ? `<text x="${L + 5}" y="${T + 9}">${esc(yu)}</text>` : "") +
    (o.lines || []).map((l) => (l.p.length > 1 ? `<path class="${l.c}" d="${path(l.p)}"/>` : "")).join("") + (o.over ? o.over(X, Y, W, H) : "");
}
const lineCls = (k) => (S.cmp ? ["la", "lb"][k] : "lb");
const rowsHtml = (rows) => `<div class="rows">${rows.map((r) => `<div class="${r.on ? "win" : ""}"><span>${r.name}</span><b>${r.val}</b>${r.bars ? `<div class="track">${r.bars.map((b, k) => `<i class="bar on ${cls(k)}" style="left:${b[0]}%;width:${Math.max(0.5, b[1] - b[0])}%"></i>`).join("")}</div>` : ""}</div>`).join("")}</div>`;

// ---- any other drawing: the numbers themselves, from another side than on the setting's own page -----------------------
SCENE.chart = (box, sc) => { box.innerHTML = `${sc.sport ? modeSeg() : ""}<div class="vis"></div>`; visual($(".vis", box), { topic: "", id: "", ...sc }); wireMode(box); };

// ---- what comes on where: one slider, a bar for everything that has a limit on it ------------------------------------------
// band: on, off (item, sum of items, or number), stage (for tables with stages), below = true (acts below the limit), to, name, note
SCENE.bands = (box, sc) => {
  const files = shown(), span = sc.to - sc.from, X = (v) => Math.max(0, Math.min(100, (v - sc.from) / span * 100)), k = files.length - 1, art = ART[sc.art], show = (v) => Calc.fmt(v / (sc.per || 1), sc.unit, 0), st = keep(sc.art, { t: sc.at });
  const val = (sha, x, b) => (Array.isArray(x) ? x.reduce((n, i) => n + (i[0] === "-" ? -val(sha, i.slice(1), b) : val(sha, i, b)), 0) : typeof x !== "string" ? x : b.stage ? Calc.onset(table(sha, x))[b.stage] : one(sha, x));
  const rows = sc.band.map((b) => ({ ...b, v: files.map((f) => ({ on: val(f, b.on, b), off: b.off !== undefined ? val(f, b.off, b) : null })) }));
  const on = rows.map((r) => r.v.map(() => false)), bar = (a, b) => `left:${X(Math.min(a, b))}%;width:${Math.abs(X(b) - X(a))}%`;
  box.innerHTML = `${art.svg}<p class="now" aria-live="polite"></p>
    <div class="bands">${rows.map((r, i) => `<div class="band" data-i="${i}"><span title="${esc(r.note || "")}">${go(r.to, r.name)}</span><span class="n">${S.cmp && !Calc.same(r.v[0].on, r.v[1].on) ? Calc.pair(r.v[0].on / (sc.per || 1), r.v[1].on / (sc.per || 1), sc.unit).join(" → ") : show(r.v[0].on)}</span>
      <div class="track">${r.v.map((v, j) => `<i class="bar ${cls(j)}" style="${bar(v.on, r.below ? sc.from : sc.to)}"></i>${v.off !== null ? `<i class="bar soft ${cls(j)}" style="${bar(v.off, v.on)}"></i>` : ""}`).join("")}</div></div>`).join("")}<div class="cursor"></div></div>
    ${slide("t", sc.name, sc.from, sc.to, sc.step || 0.25, st.t)}
    ${rows.some((r) => r.off !== undefined) ? `<p class="dim small">The pale part of a bar: once it's on, it stays on until there.${S.cmp ? ` The drawing follows ${esc(nameOf(S.b))}.` : ""}</p>` : ""}`;
  const svg = $("svg", box), inp = $("input", box), bands = $(".bands", box);
  if (calm()) svg.classList.add("still");
  bands.onpointermove = bands.onpointerdown = (e) => {
    if (e.target.closest("a") || (e.type === "pointermove" && !e.buttons)) return;
    const r = bands.getBoundingClientRect(); inp.value = sc.from + (e.clientX - r.left) / r.width * span; inp.oninput();
  };
  wire(box, st, { t: show }, () => {
    rows.forEach((r, i) => r.v.forEach((v, j) => { on[i][j] = r.below ? st.t <= v.on || (on[i][j] && v.off !== null && st.t < v.off) : st.t >= v.on || (on[i][j] && v.off !== null && st.t > v.off); }));
    rows.forEach((r, i) => box.querySelectorAll(`.band[data-i="${i}"] .bar:not(.soft)`).forEach((b, j) => b.classList.toggle("on", on[i][j])));
    $(".cursor", box).style.left = X(st.t) + "%";
    $(".now", box).textContent = art.set(svg, rows.map((r, i) => on[i][k]), X(st.t) / 100, st.t) || "";
  });
};
const fanSvg = (x, y) => `<g transform="translate(${x} ${y})"><circle class="p" r="36"/><g class="blades">${[0, 72, 144, 216, 288].map((a) => `<path transform="rotate(${a})" d="M0-4c-9-10-8-23 2-28 7 7 5 20-1 28z"/>`).join("")}</g><circle r="5" class="hub"/></g><text x="${x}" y="${y + 56}" text-anchor="middle" class="fan"></text>`;
const setFan = (svg, n) => { svg.dataset.stage = n; $(".fan", svg).textContent = ["Fan off", "Fan slow", "Fan fast"][n]; };
const ART = {
  cooling: {
    svg: `<svg class="loop" viewBox="0 0 400 176" aria-hidden="true"><path class="pipe" d="M122 46h166M122 132h166"/><path class="flow" d="M122 46h166"/><path class="flow back" d="M288 132H122"/><path class="pipe sm" d="M150 46v86"/><path class="flow sm" d="M150 46v86"/>
      <rect class="hotbox" x="26" y="24" width="96" height="130" rx="10"/><text x="74" y="94" text-anchor="middle" class="ink">Engine</text><circle class="p" cx="198" cy="46" r="15"/><path class="p valve" d="M198 33v26"/><text x="198" y="80" text-anchor="middle">Thermostat</text>
      <rect class="p" x="288" y="24" width="24" height="130" rx="3"/><path class="p thin" d="M288 38h24M288 52h24M288 66h24M288 80h24M288 94h24M288 108h24M288 122h24M288 136h24"/><text x="300" y="170" text-anchor="middle">Radiator</text>${fanSvg(354, 88)}</svg>`,
    set(svg, on, f) { svg.classList.toggle("open", on[0] || on[3]); setFan(svg, on[2] ? 2 : on[1] ? 1 : 0); $(".hotbox", svg).style.fillOpacity = 0.1 + 0.5 * f; },
  },
  ac: {
    svg: `<svg class="loop acloop" viewBox="0 0 400 176" aria-hidden="true"><path class="p thin" d="M60 40l108 18M60 136l108-18"/><circle class="p" cx="60" cy="88" r="48"/><text x="60" y="93" text-anchor="middle" class="ink">Engine</text>
      <g class="pump"><circle class="p" cx="168" cy="88" r="30"/><g class="arms"><path class="p" d="M168 62v52M142 88h52"/></g></g><g class="clutchplate"><rect class="hotbox" x="204" y="66" width="54" height="44" rx="5"/></g><text x="222" y="134" text-anchor="middle" class="cstate"></text><path class="pipe sm" d="M258 88h44"/><path class="flow" d="M258 88h44"/>${fanSvg(348, 88)}</svg>`,
    set(svg, on) { const run = !on[0] && !on[3]; svg.classList.toggle("open", run); setFan(svg, on[2] ? 2 : on[1] ? 1 : 0); $(".cstate", svg).textContent = run ? "Compressor on" : "Compressor off"; return on[0] ? "Too little pressure: there may not be enough gas in it, so it stays off." : on[3] ? "Too much pressure: it goes off to protect the pipes." : ""; },
  },
  revs: {
    svg: `<svg class="dial wide" viewBox="0 0 200 142" aria-hidden="true"></svg>`,
    set(svg, on, f, t) {
      svg.outerHTML === "" || (svg.innerHTML = dial([t], "rpm").replace(/^<svg[^>]*>|<\/svg>$/g, ""));
      return on[1] ? "Fuel off. The engine can't rev further by itself." : on[0] ? "The spark fires late to hold the revs here." : "Free to rev.";
    },
  },
};

// ---- pressing or lifting: the slack closing and the pull building or going away (way = "out") ------------------------
const RPM = [800, 1000, 1200, 1400, 1600, 1800, 2000], LOSS = [22, 21, 21, 20, 19, 18, 17], MAX = [103.8, 105.8, 108, 111.2, 116, 121.8, 126.3];  // from our drives, as in tools/calsim/engine.py
const mid = (y, x) => { const i = Math.min(RPM.length - 2, Math.max(0, RPM.findIndex((r) => r > x) - 1)), w = Math.min(1, Math.max(0, (x - RPM[i]) / (RPM[i + 1] - RPM[i]))); return y[i] + (y[i + 1] - y[i]) * w; };
SCENE.ramp = (box, sc) => {
  const out = sc.way === "out", st = keep("ramp" + out, { gear: sc.gear, pedal: 30 }), two = S.cmp, files = two ? [S.a, S.b] : [S.a];
  let t = null, timer = 0;
  box.innerHTML = `<div class="duo"><svg class="teeth" viewBox="0 0 170 120" aria-hidden="true"></svg><svg class="curve" role="img"></svg></div>
    <div class="row"><button class="play">${out ? "▶ Lift off" : "▶ Press the pedal"}</button><div class="seg" role="group" aria-label="Gear">${[0, 1, 2, 3, 4, 5].map((g) => `<button data-g="${g}">${g || "N"}</button>`).join("")}</div>${modeSeg()}</div>
    <label class="slide"><span>${out ? "How far it was pressed" : "How far you press"} <output></output></span><input type="range" min="3" max="100" step="1" value="${st.pedal}"></label>
    <div class="legend">${sc.parts.map((p, i) => `<a href="${to("topic/" + p.to)}"><i class="z${out ? 2 - i : i}"></i>${esc(p.name)}</a>`).join("")}</div>
    <p class="dim small">What the ECU asks for at ${sc.rpm} rpm, ${out ? "when you let go at once. Pressing the clutch or going to idle changes it." : "starting with your foot off. The engine follows a little later, because the air needs time."}</p>`;
  const loss = mid(LOSS, sc.rpm), max = mid(MAX, sc.rpm), svg = $(".curve", box);
  let runs = [];
  const calc = () => {
    runs = files.map((f) => {
      const share = Calc.at(table(f, S.sport ? "m_ped_man_sport_moving" : "m_ped_man_moving"), st.pedal, sc.rpm) / 100, ask = -loss + share * (max + loss);
      return { ask, end: out ? -loss : ask, start: out ? ask : -loss, pts: Calc.ramp(BUF[f], (n) => T[n], { gear: st.gear, rpm: sc.rpm, pedal: out ? 0 : st.pedal, from: out ? ask : -loss, ask: out ? -loss : ask, loss, max, sport: S.sport }) };
    });
  };
  const at = (r, s) => r.pts[Math.min(r.pts.length - 1, Math.max(0, Math.round(s * 100)))];
  const near = (r) => (r.pts.find((p) => Math.abs(p[1] - r.start) >= 0.95 * Math.abs(r.end - r.start)) || r.pts[r.pts.length - 1])[0];
  const draw = () => {
    const W = Math.max(230, svg.clientWidth), H = 210, L = 34, B = 24, end = Math.max(0.5, Math.min(2.5, Math.max(...runs.map(near)) * 1.3)), hi = Math.max(40, ...runs.map((r) => r.ask)) * 1.08, lo = -loss - 4;
    const X = (s) => L + s / end * (W - L - 6), Y = (n) => 8 + (hi - n) / (hi - lo) * (H - B - 8), m = runs[runs.length - 1], now = t ?? end;
    const path = (p) => p.map((q, i) => `${i ? "L" : "M"}${X(Math.min(q[0], end)).toFixed(1)} ${Y(q[1]).toFixed(1)}`).join("");
    const upto = (r) => { const p = r.pts.filter((q) => q[0] <= end); const z = p[p.length - 1]; return z[0] < end ? [...p, [end, r.pts[r.pts.length - 1][1], out ? 0 : 2]] : p; };
    const seg = [0, 1, 2].map((z) => upto(m).filter((q, i, a) => q[2] === z || a[i + 1]?.[2] === z));
    svg.setAttribute("viewBox", `0 0 ${W} ${H}`); svg.setAttribute("height", H);
    svg.setAttribute("aria-label", files.map((f, i) => `${nameOf(f)}: there after ${near(runs[i]).toFixed(2)} s`).join(", "));
    svg.innerHTML = ticks(lo, hi, 4).filter((y) => y >= lo && y <= hi).map((y) => `<line class="grid ${y === 0 ? "zero" : ""}" x1="${L}" x2="${W}" y1="${Y(y)}" y2="${Y(y)}"/><text x="${L - 5}" y="${Y(y) + 4}" text-anchor="end">${Calc.num(y)}</text>`).join("") +
      ticks(0, end, 4).filter((x) => x <= end).map((x) => `<text x="${X(x)}" y="${H - 6}" text-anchor="${x ? "middle" : "start"}">${Calc.num(x)}${x ? "" : " s"}</text>`).join("") + `<text x="${L + 4}" y="17">Nm</text>` +
      (two ? `<path class="la" d="${path(upto(runs[0]))}"/>` : "") + seg.map((p, z) => (p.length > 1 ? `<path class="zone z${z}" d="${path(p)}"/>` : "")).join("") +
      runs.map((r, i) => `<circle class="${two && !i ? "pa" : "pn"} ring" r="6" cx="${X(Math.min(now, end))}" cy="${Y(at(r, now)[1])}"/>`).join("") +
      runs.map((r, i) => `<text class="ink b" x="${W - 6}" y="${out ? 30 + i * 17 : Y(lo) - 8 - (runs.length - 1 - i) * 17}" text-anchor="end">${two ? esc(nameOf(files[i])) + ": " : ""}there after ${Calc.fmt(near(r) * 1000, "ms")}</text>`).join("");
    const p = at(m, now), zl = Calc.at(table(files[files.length - 1], `m_tq_zone_${sc.way || "in"}_lo`), sc.rpm, 0), zh = Calc.at(table(files[files.length - 1], `m_tq_zone_${sc.way || "in"}_hi`), sc.rpm, 0);
    const g = st.gear ? Math.max(0, Math.min(1, (p[1] - zl) / (zh - zl))) : 0, dx = 6 + g * 42;
    $(".teeth", box).innerHTML = st.gear ? `<path class="wheel" d="M6 114V84h34V46h20v38h64V46h20v38h20v30z"/><text x="85" y="104" text-anchor="middle" class="inv">wheels</text>
      <g transform="translate(${dx} 0)"><path class="zf${p[2]}" d="M0 8h116v30H76v40H54V38H0z"/><text x="58" y="28" text-anchor="middle" class="inv">engine</text></g>` : '<text x="85" y="56" text-anchor="middle">No gear:</text><text x="85" y="74" text-anchor="middle">no slack to cross</text>';
    $("output", box).textContent = st.pedal + " %";
    for (const b of box.querySelectorAll("[data-g]")) b.setAttribute("aria-pressed", String(+b.dataset.g === st.gear));
  };
  const redo = () => { cancelAnimationFrame(timer); t = null; calc(); draw(); };
  $("input", box).oninput = (e) => { st.pedal = +e.target.value; redo(); };
  for (const b of box.querySelectorAll("[data-g]")) b.onclick = () => { st.gear = +b.dataset.g; redo(); };
  $(".play", box).onclick = () => {
    cancelAnimationFrame(timer);
    const t0 = performance.now(), end = Math.min(2.5, Math.max(...runs.map(near)) * 1.3);
    const step = (n) => { t = (n - t0) / 1000; if (t < end && box.isConnected) { draw(); timer = requestAnimationFrame(step); } else { t = null; draw(); } };
    timer = requestAnimationFrame(step);
  };
  wireMode(box); redo();
  redraw.push(() => { if (box.isConnected) draw(); });
};
