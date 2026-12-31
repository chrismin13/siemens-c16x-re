// The plain-language pages. Numbers come from the calibration files, texts from ecu/simtec75/explain/.
// There is one list of places (groups > topics > settings and parts). Comparing two files only marks things in it.
"use strict";
const $ = (s, el = document) => el.querySelector(s);
const esc = (s) => String(s ?? "").replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
const tx = (s) => esc(s).replace(/(\d) (?=°|%|rpm|km|Nm|s\b)/g, "$1\u00a0");  // keep a number and its unit on one line
// a, b: the two files (sha), the same one when not comparing. only: hide what's the same in both.
const S = { a: "", b: "", cmp: false, sport: false, only: false };
// Program comparison state: pa/pb are program ids ("stock", "p2", "p3"), ponly hides unchanged features.
const P = { a: "stock", b: "p3", only: true };
let DEF, T, X, FILES, BUF = {}, TOPIC = {}, WHERE = {}, NOTE = {}, SET = {}, PART = {}, ORDER = [], REL = {};
let PROG = {}, FEAT = {}, PROG_ORDER = [], PROG_BY_TOPIC = {};
// Remember scroll position & open <details> per page so Back/Forward feels instant and never loses your place.
const SCROLL = {}, OPEN_DET = {};
let _clickedLink = false, _lastTreeHtml = "";
if ("scrollRestoration" in history) history.scrollRestoration = "manual";
try { Object.assign(SCROLL, JSON.parse(sessionStorage.getItem("ecu_scroll") || "{}")); } catch { /* ignore */ }
function saveScroll(path, y) {
  if (path === undefined) return;
  SCROLL[path] = Math.round(y);
  try { sessionStorage.setItem("ecu_scroll", JSON.stringify(SCROLL)); } catch { /* ignore */ }
}

// ---- loading ------------------------------------------------------------------------------------------------------
async function getJson(url, opt) {
  const r = await fetch(url, opt), j = await r.json();
  if (!r.ok) throw new Error(j.error || r.statusText);
  return j;
}
async function buf(sha) {
  if (!BUF[sha]) {
    const r = await fetch("/api/file?sha=" + sha);
    if (!r.ok) throw new Error("This file is gone. Open it again.");
    BUF[sha] = new Uint8Array(await r.arrayBuffer());
  }
  return BUF[sha];
}
const file = (sha) => FILES.files.find((f) => f.sha === sha);
const byStart = (s) => s && FILES.files.find((f) => f.sha.startsWith(s));
const nameOf = (sha) => file(sha)?.name || "?";
const series = () => FILES.files.filter((f) => f.note && NOTE[f.note].series).sort((p, q) => NOTE[p.note].order - NOTE[q.note].order);
let _seriesLoading = false;
async function preloadSeries() {
  if (_seriesLoading) return;
  _seriesLoading = true;
  try {
    let added = false;
    for (const f of series()) {
      if (!BUF[f.sha]) { await buf(f.sha); added = true; }
    }
    if (added) for (const fn of redraw) fn();
  } catch { /* retry on next compare */ } finally { _seriesLoading = false; }
}

async function loadFiles() {
  FILES = await getJson("/api/files");
}
const factory = () => (series()[0] || FILES.files[0]).sha;

async function init() {
  [DEF, X, FILES] = await Promise.all([getJson("/api/def"), getJson("/api/explain"), getJson("/api/files")]);
  T = Object.fromEntries(DEF.items.map((i) => [i.title, i]));
  for (const t of X.topics) { TOPIC[t.id] = t; for (const s of t.setting) { s.topic = t.id; s.where = `${t.id}/${s.id}`; SET[s.where] = s; for (const i of own(s)) WHERE[i] = s; } }
  for (const [t, ps] of Object.entries(X.places)) for (const p of ps) { p.topic = t; for (const i of p.items) PART[i] = p; }
  for (const n of X.notes) NOTE[n.id] = n;
  for (const k of X.links) { const [p, q] = k.between; (REL[p] ||= []).push({ to: q, how: k.how }); (REL[q] ||= []).push({ to: p, how: k.how }); }
  ORDER = X.drawing.group.flatMap((g) => g.topics);
  PROG = Object.fromEntries((X.programs?.versions || []).map((v) => [v.id, v]));
  FEAT = Object.fromEntries((X.programs?.features || []).map((f) => [f.id, f]));
  const topicRank = Object.fromEntries(ORDER.map((id, i) => [id, i]));
  PROG_ORDER = [...(X.programs?.features || [])].sort((p, q) => (topicRank[p.topic] ?? 99) - (topicRank[q.topic] ?? 99)).map((f) => f.id);
  PROG_BY_TOPIC = {};
  for (const id of PROG_ORDER) { const f = FEAT[id]; (PROG_BY_TOPIC[f.topic] ||= []).push(f); }
  try { const pm = JSON.parse(localStorage.getItem("ecu_prog")); if (pm && PROG[pm.a] && PROG[pm.b]) Object.assign(P, pm); } catch { /* private window */ }
  wordSetup();
  const h0 = location.hash.replace(/^#\/?/, "");
  if (!h0.includes("?") && h0 !== "program" && !h0.startsWith("program/")) {  // come back to what was shown last time
    try { const m = JSON.parse(localStorage.getItem("ecu")); if (m && byStart(m.a) && byStart(m.b)) { Object.assign(S, m); history.replaceState(null, "", to(h0)); } } catch { /* private window, or nothing saved */ }
  }
  document.addEventListener("click", (e) => {
    const a = e.target.closest("a[href^='#']");
    if (a) { _clickedLink = true; setTimeout(() => { _clickedLink = false; }, 120); }
  }, true);
  let _st = 0;
  addEventListener("scroll", () => {
    if (!PATH && !$("#main h1, #main .engine")) return;
    clearTimeout(_st);
    _st = setTimeout(() => saveScroll(PATH, scrollY), 80);
  }, { passive: true });
  addEventListener("hashchange", route);
  $("#pick").onchange = (e) => { if (e.target.files[0]) openFile(e.target.files[0]); e.target.value = ""; };
  $("[data-tab=compare]").onclick = sheet;
  $("#sheet").onclick = (e) => { if (e.target.id === "sheet") e.target.close(); };
  sidebar();
  let w = innerWidth;
  addEventListener("resize", () => { if (innerWidth !== w) { w = innerWidth; for (const f of redraw) f(); } });
  await route();
}
async function openFile(f) {
  try {
    const r = await getJson("/api/load?name=" + encodeURIComponent(f.name), { method: "POST", body: f });
    await loadFiles(); tell("");
    link(S.cmp ? { b: r.sha } : { a: factory(), b: r.sha, cmp: true, only: true });
    if ($("#sheet").open) $("#sheet").close();
  } catch (e) { tell(`${f.name}: ${e.message}`); if ($("#sheet").open) $("#sheet").close(); }
}
function tell(msg) {
  $("#note").innerHTML = msg ? `<div><span>${esc(msg)}</span><button>OK</button></div>` : "";
  if (msg) $("#note button").onclick = () => tell("");
}


// ---- addresses: #/topic/idle/target?a=..&b=..&sport=1&only=1, and no ? at all for the factory file on its own -------------
let PATH = "", redraw = [];
function to(path, o) {
  const s = { ...S, ...o }, q = {};
  if (s.cmp) { q.a = s.a.slice(0, 12); q.b = s.b.slice(0, 12); } else if (s.a !== factory()) q.a = s.a.slice(0, 12);
  if (s.sport) q.sport = 1;
  if (s.cmp && s.only) q.only = 1;
  const p = new URLSearchParams(q).toString();
  return "#/" + path + (p ? "?" + p : "");
}
const link = (o, path = PATH) => { location.hash = to(path, o); };

function toProg(path, o) {
  const s = { ...P, ...o }, q = {};
  if (s.a !== "stock") q.pa = s.a;
  if (s.b !== "p3") q.pb = s.b;
  if (!s.only) q.ponly = 0;
  const qs = new URLSearchParams(q).toString();
  return "#/" + path + (qs ? "?" + qs : "");
}
const linkProg = (o, path = PATH) => { location.hash = toProg(path, o); };

function progDiff(f, a = P.a, b = P.b) {
  const pa = f.by_prog[a], pb = f.by_prog[b];
  if (!pa || !pb) return { changed: false, kind: "same", badge: "Same", cls: "" };
  const ka = JSON.stringify(pa.knobs || []), kb = JSON.stringify(pb.knobs || []);
  const same = pa.state === pb.state && pa.behavior === pb.behavior && ka === kb;
  if (a === b) {
    const lbl = { on: "On", off: "Off by default", always: "Built-in", stock: "Factory" }[pa.state] || "Factory";
    return { changed: pa.state !== "stock", kind: pa.state, badge: lbl, cls: pa.state === "off" ? "off" : pa.state === "stock" ? "" : "new" };
  }
  if (same) return { changed: false, kind: "same", badge: "Same", cls: "off" };
  if (pa.state === "stock" && (pb.state === "on" || pb.state === "always")) return { changed: true, kind: "new", badge: "New · On", cls: "new" };
  if (pa.state === "stock" && pb.state === "off") return { changed: true, kind: "new_off", badge: "New · Off by default", cls: "off" };
  if (pa.state === "on" && pb.state === "off") return { changed: true, kind: "off", badge: "Turned off", cls: "off" };
  if (pa.state === "off" && pb.state === "on") return { changed: true, kind: "on", badge: "Turned on", cls: "new" };
  if (pb.state === "stock") return { changed: true, kind: "removed", badge: "Not in " + (PROG[b]?.short || b), cls: "off" };
  return { changed: true, kind: "upgraded", badge: "Upgraded", cls: "chg" };
}

async function route() {
  let [path, q] = location.hash.replace(/^#\/?/, "").split("?");
  const p = new URLSearchParams(q || ""), a = byStart(p.get("a")), b = byStart(p.get("b"));
  if (path === "changes") { path = ""; p.set("only", "1"); }  // pages that used to exist
  if (path === "everything") path = "list";
  const isProg = path === "program" || path.startsWith("program/");
  if (isProg) {
    const pa = p.get("pa"), pb = p.get("pb"), ponly = p.get("ponly");
    if (pa && PROG[pa]) P.a = pa; else if (q !== undefined && !pa) P.a = "stock";
    if (pb && PROG[pb]) P.b = pb; else if (q !== undefined && !pb) P.b = "p3";
    if (ponly !== null) P.only = ponly !== "0"; else if (q !== undefined) P.only = true;
    try { localStorage.setItem("ecu_prog", JSON.stringify({ ...P })); } catch { /* private window */ }
  }
  const prevPath = PATH, wasRendered = !!$("#main h1, #main .engine, #main .tree");
  const same = path === prevPath && wasRendered, y = scrollY;
  const fromClick = _clickedLink; _clickedLink = false;
  if (wasRendered) {
    saveScroll(prevPath, y);
    OPEN_DET[prevPath] = [...$("#main").querySelectorAll("details[open][data-k]")].map((d) => d.dataset.k);
  }
  PATH = path;
  S.a = (a || byStart(factory())).sha; S.b = (b || byStart(S.a)).sha;
  S.cmp = S.a !== S.b; S.sport = p.get("sport") === "1"; S.only = S.cmp && p.get("only") === "1";
  if (!isProg) {
    const need = (S.cmp ? [S.a, S.b] : [S.a]).filter((sha) => !BUF[sha]);
    if (need.length) {
      try { await Promise.all(need.map((sha) => buf(sha))); } catch (e) { return tell(e.message); }
      if (location.hash.replace(/^#\/?/, "").split("?")[0].replace(/^changes$/, "").replace(/^everything$/, "list") !== path) return;
    }
    if (S.cmp) preloadSeries();
  }
  try { localStorage.setItem("ecu", JSON.stringify({ ...S })); } catch { /* private window */ }
  if (!isProg) findDiffs();
  document.body.classList.toggle("cmp", isProg ? P.a !== P.b : S.cmp); document.body.classList.toggle("home", !path);
  const [page, ...rest] = path.split("/").map(decodeURIComponent), m = $("#main");
  const restoreList = !fromClick || ["", "program", "list", "versions"].includes(path);
  const open = same ? (OPEN_DET[prevPath] || []) : (restoreList ? (OPEN_DET[path] || []) : []);
  redraw = []; SEEN = new Set(); m.innerHTML = ""; m.className = "pg-" + (page || "home");
  if (isProg) progLens(); else lens();
  crumbs(page || "", rest);
  ({ topic: pageTopic, part: pagePart, list: pageList, versions: pageVersions, item: pageItem, questions: pageQuestions, program: pageProgram }[page] || pageHome)(m, ...rest);
  for (const k of open) { const d = $(`details[data-k="${k}"]`, m); if (d) d.open = true; }
  drawTree();
  for (const t of document.querySelectorAll("[data-tab]")) {
    const on = t.dataset.tab === { "": "", list: "list", topic: "", part: "", item: "", versions: "compare", program: "program" }[page];
    if (on) t.setAttribute("aria-current", "page"); else t.removeAttribute("aria-current");
    if (t.href) t.href = t.dataset.tab === "program" ? toProg("program") : to(t.dataset.tab);
  }
  document.title = ($("h1", m)?.textContent || "What's in the ECU") + " · ECU";
  const targetY = same ? y : (restoreList && SCROLL[path] ? SCROLL[path] : 0);
  scrollTo(0, targetY);
  if (targetY > 0) requestAnimationFrame(() => scrollTo(0, targetY));
}

// ---- what differs -------------------------------------------------------------------------------------------------
let DIFF = new Set(), DKEY = "";
function findDiffs() {
  if (DKEY === S.a + S.b) return;
  DKEY = S.a + S.b;
  DIFF = new Set(S.cmp ? DEF.items.filter((i) => Calc.differs(BUF[S.a], BUF[S.b], i)).map((i) => i.title) : []);
}
const own = (s) => [...s.items, ...(s.sport || [])];
const used = (s) => (S.sport && s.sport ? s.sport : s.items);
const diff = (title, a = S.a, b = S.b) => (a === S.a && b === S.b ? DIFF.has(title) : Calc.differs(BUF[a], BUF[b], T[title]));
const changed = (s) => own(s).some((t) => DIFF.has(t));  // a setting, or { items } of a part
const parts = (id) => X.places[id] || [];
const nPart = (p) => p.items.filter((t) => DIFF.has(t)).length;
const nTopic = (id) => TOPIC[id].setting.filter(changed).length + parts(id).reduce((n, p) => n + nPart(p), 0);
const nAll = () => ORDER.reduce((n, id) => n + nTopic(id), 0);
const nBetween = (a, b) => { const d = DIFF; DIFF = new Set(DEF.items.filter((i) => Calc.differs(BUF[a], BUF[b], i)).map((i) => i.title)); const n = nAll(); DIFF = d; return n; };
const table = (sha, title, s) => Calc.table(BUF[sha], T[title], s || {});
const count = (n, one, many) => `${Calc.num(n)} ${n === 1 ? one : many || one + "s"}`;
const dot = (on) => (on ? '<i class="dot"></i>' : "");

// ---- words you can tap --------------------------------------------------------------------------------------------------
let WORDS = null, SEEN = new Set();
function wordSetup() {
  const all = X.words.flatMap((w, i) => w.is.map((t) => [t, i])).sort((p, q) => q[0].length - p[0].length);
  WORDS = { of: Object.fromEntries(all.map(([t, i]) => [t.toLowerCase(), i])), rx: new RegExp("\\b(" + all.map(([t]) => t.replace(/[.*+?^${}()|[\]\\/]/g, "\\$&")).join("|") + ")\\b", "gi") };
  document.addEventListener("click", (e) => {
    const b = e.target.closest(".word");
    if (!b) return;
    const host = b.closest("p, li, dd") || b.parentElement, was = host.nextElementSibling;
    b.setAttribute("aria-expanded", String(b.getAttribute("aria-expanded") !== "true"));
    if (was?.classList.contains("means")) { const again = was.dataset.w === b.dataset.w; was.remove(); if (again) return; for (const o of host.querySelectorAll(".word")) o.setAttribute("aria-expanded", String(o === b)); }
    const w = X.words[+b.dataset.w];
    host.insertAdjacentHTML("afterend", `<p class="means" data-w="${b.dataset.w}">${tx(w.means)}${w.to ? ` <a href="${to("topic/" + w.to)}">More about it</a>` : ""}</p>`);
  });
}
function say(s) {  // text with the first use of every word on the page marked
  return tx(s).replace(WORDS.rx, (m) => {
    const i = WORDS.of[m.toLowerCase()], w = X.words[i];
    if (i === undefined || SEEN.has(i) || PATH === "topic/" + w.to) return m;
    SEEN.add(i);
    return `<button class="word" data-w="${i}" aria-expanded="false">${m}</button>`;
  });
}
const paras = (s) => String(s || "").trim().split(/\n\s*\n/).filter(Boolean).map((p) => `<p>${say(p.trim().replace(/\s*\n\s*/g, " "))}</p>`).join("");
const first = (s) => { const t = String(s || "").trim(), m = t.match(/^[\s\S]*?[.!?:;](?=\s|$)/); return (m ? m[0] : t).replace(/[:;]$/, "."); };
function lead(s) {  // [the one sentence, the rest]
  if (s.say) return [s.say, s.text];
  const f = first(s.text);
  return [f, s.text.trim().slice(f.length)];
}

// ---- the bar on top: where you are, and which file the numbers come from ----------------------------------------------------
const LAYERS = '<svg class="ic" viewBox="0 0 34 34" aria-hidden="true"><path d="M17 5l13 7-13 7L4 12zM4 18l13 7 13-7M4 24l13 7 13-7"/></svg>';
const HOUSE = '<svg class="ic" viewBox="0 0 34 34" aria-hidden="true"><path d="M5 16L17 6l12 10M8 14v14h18V14M14 28v-8h6v8"/></svg>';
const CHIP = '<svg class="ic" viewBox="0 0 34 34" aria-hidden="true"><rect x="10" y="10" width="14" height="14" rx="2"/><path d="M14 5v5M20 5v5M14 24v5M20 24v5M5 14h5M5 20h5M24 14h5M24 20h5"/></svg>';
function crumbs(page, [x, y]) {  // Home > topic > setting. The last one is also a menu of everything next to it
  const it = page === "item" && T[x], set = page === "topic" ? SET[`${x}/${y}`] : it && WHERE[x], part = page === "part" ? parts(x).find((p) => p.id === y) : it && !set ? PART[x] : null;
  const id = set?.topic || part?.topic || (page === "topic" || page === "part" ? x : ""), topic = TOPIC[id], opt = (path, name, on) => `<option value="${esc(path)}" ${on ? "selected" : ""}>${esc(name)}</option>`;
  const up = [], group = (name, o) => (o ? `<optgroup label="${esc(name)}">${o}</optgroup>` : "");
  let now = "", menu = "", progJump = false;
  if (page === "program") {
    const f = x && FEAT[x];
    if (f) {
      up.push(["program", "Program changes"]);
      now = f.title;
      progJump = true;
      const list = PROG_ORDER.filter((fid) => fid === x || !P.only || progDiff(FEAT[fid]).changed);
      menu = X.drawing.group.map((g) => {
        const fs = list.filter((fid) => g.topics.includes(FEAT[fid].topic));
        return group(g.title, fs.map((fid) => opt("program/" + fid, FEAT[fid].title, fid === x)).join(""));
      }).join("");
    } else now = "Program changes";
  } else if (topic) {
    if (set || part) up.push(["topic/" + id, topic.title]);
    if (part && it) up.push([`part/${id}/${part.id}`, part.title]);
    now = set?.title || (it ? brief(it) : part?.title) || topic.title;
    menu = part && it ? part.items.filter((i) => !S.only || DIFF.has(i) || i === x).map((i) => opt("item/" + encodeURIComponent(i), brief(T[i]), i === x)).join("")
      : set || part ? group(topic.title, topic.setting.filter((s) => !S.only || changed(s) || s === set).map((s) => opt("topic/" + s.where, s.title, s === set)).join("")) + group("Other numbers", parts(id).filter((p) => !S.only || nPart(p) || p === part).map((p) => opt(`part/${id}/${p.id}`, p.title, p === part)).join(""))
      : X.drawing.group.map((g) => group(g.title, g.topics.filter((t) => !S.only || nTopic(t) || t === id).map((t) => opt("topic/" + t, TOPIC[t].title, t === id)).join(""))).join("");
  } else now = { list: "Everything", versions: "Our versions", questions: "Your questions" }[page] || "";
  $("#crumbs").innerHTML = `<a class="house" href="${to("")}" aria-label="Home" ${now ? "" : 'aria-current="page"'}>${HOUSE}${now ? "" : "<b>Home</b>"}</a>` + up.map(([p, n]) => `<i>›</i><a href="${p === "program" ? toProg(p) : to(p)}">${esc(n)}</a>`).join("") +
    (now ? `<i>›</i>${menu ? `<span class="jump"><b>${esc(now)}</b><select aria-label="Go to another one">${menu}</select></span>` : `<b>${esc(now)}</b>`}` : "");
  if (menu) $("#crumbs select").onchange = (e) => { location.hash = progJump ? toProg(e.target.value) : to(e.target.value); };
}
function progLens() {
  const el = $("#lens"), pa = PROG[P.a], pb = PROG[P.b], cmp = P.a !== P.b;
  const n = PROG_ORDER.filter((id) => progDiff(FEAT[id]).changed).length;
  el.innerHTML = (cmp
    ? `<a class="btn prog-who" href="${toProg("program")}" style="padding:6px 4px"><span><i class="key a"></i>${esc(pa?.short || P.a)}</span> <span><i class="key b"></i>${esc(pb?.short || P.b)}</span></a>` +
      `<div class="seg only" role="group" aria-label="What to show"><button data-ponly="1" aria-pressed="${P.only}">${count(n, "difference")}</button><button data-ponly="" aria-pressed="${!P.only}">All ${PROG_ORDER.length}</button></div>`
    : `<a class="btn prog-who" href="${toProg("program")}">${esc(pa?.name || P.a)}</a>`);
  for (const b of el.querySelectorAll("[data-ponly]")) b.onclick = () => linkProg({ only: !!b.dataset.ponly });
}
function lens() {
  const el = $("#lens"), n = S.cmp ? nAll() : 0;
  if (!S.cmp) el.innerHTML = `<button class="who ${S.a === factory() ? "" : "own"}" aria-label="Numbers from ${esc(nameOf(S.a))}. Change"><span class="wide-only">Numbers from </span><b>${esc(nameOf(S.a))}</b></button><button class="wide-only add">Compare</button>`;
  else el.innerHTML = `<button class="who" aria-label="Comparing ${esc(nameOf(S.a))} with ${esc(nameOf(S.b))}. Change"><span><i class="key a"></i>${esc(nameOf(S.a))}</span> <span><i class="key b"></i>${esc(nameOf(S.b))}</span></button>
    ${n ? `<div class="seg only" role="group" aria-label="What to show"><button data-only="1" aria-pressed="${S.only}">${count(n, "difference")}</button><button data-only="" aria-pressed="${!S.only}">All<span class="wide-only"> settings</span></button></div>` : '<span class="dim">No differences</span>'}<button class="x wide-only" aria-label="Stop comparing">✕</button>`;
  $(".who", el).onclick = sheet;
  if ($(".add", el)) $(".add", el).onclick = sheet;
  for (const b of el.querySelectorAll("[data-only]")) b.onclick = () => link({ only: !!b.dataset.only });
  if ($(".x", el)) $(".x", el).onclick = () => link({ b: S.a, cmp: false, only: false });
}
function options(sel, none) {
  const g = { "Our versions": [], "GM's files": [], "Read from the car": [], "Opened now": [] };
  for (const f of FILES.files) g[f.group === "ours" || (f.note && NOTE[f.note].series) ? "Our versions" : f.group === "gm" ? "GM's files" : f.group === "car" ? "Read from the car" : "Opened now"].push(f);
  g["Our versions"].sort((p, q) => (NOTE[p.note]?.order ?? 99) - (NOTE[q.note]?.order ?? 99));
  const hint = (f) => (f.group === "gm" && f.note && !NOTE[f.note].series ? ` (${NOTE[f.note].title})` : "");  // GM's two letters say nothing by themselves
  return (none ? `<option value="">${none}</option>` : "") + Object.entries(g).filter(([, v]) => v.length).map(([k, v]) => `<optgroup label="${k}">` +
    v.map((f) => `<option value="${f.sha}" ${f.sha === sel ? "selected" : ""}>${esc(f.name + hint(f))}${f.on_car ? " (on the car)" : ""}</option>`).join("") + "</optgroup>").join("");
}
function sheet() {  // which file, or which two. The quick ones on top are what you'd want most of the time
  const d = $("#sheet"), all = series(), car = FILES.files.find((f) => f.on_car), last = all.at(-1), first = byStart(factory()), quick = [];
  const add = (a, b) => { if (a && b && a !== b && !quick.some(([p, q]) => p === a && q === b)) quick.push([a, b]); };
  const before = (f) => f?.note && all.find((x) => x.note === NOTE[f.note].based_on);
  add(first, car); add(before(car), car); add(car, last);
  d.innerHTML = `<form method="dialog"><h2>See what's different</h2>
    <ul class="rowlist">${quick.map(([a, b], i) => `<li><button type="button" data-q="${i}" aria-pressed="${S.cmp && a.sha === S.a && b.sha === S.b}"><span><i class="key a"></i>${esc(a.name)}</span><span><i class="key b"></i>${esc(b.name)}</span><small>${b === car ? "on the car" : b === last ? "newest" : ""}</small></button></li>`).join("")}</ul>
    <h2>Or choose yourself</h2><div class="two"><label><span><i class="key a"></i>Show</span><select id="fa">${options(S.a)}</select></label>
    <label><span><i class="key b"></i>Compare with</span><select id="fb">${options(S.cmp ? S.b : "", "Nothing")}</select></label></div>
    <p class="more"><a href="${toProg("program")}">Compare ECU programs (Factory, p2 &amp; p3)</a></p>
    <p class="more"><a href="${to("versions")}">What each version changed, and why</a></p><p class="more"><button type="button" class="plain" id="open">Open a file from this device</button></p>
    <div class="btns">${S.cmp ? '<button type="button" class="stop">Stop comparing</button>' : ""}<button class="done">Done</button></div></form>`;
  const pick = (a, b) => link(b && b !== a ? { a, b, cmp: true, only: S.cmp ? S.only : true } : { a, b: a, cmp: false, only: false });
  $("#fa").onchange = $("#fb").onchange = () => pick($("#fa").value, $("#fb").value);
  for (const b of d.querySelectorAll("[data-q]")) b.onclick = () => { const [p, q] = quick[+b.dataset.q]; link({ a: p.sha, b: q.sha, cmp: true, only: true }, S.cmp ? PATH : ""); d.close(); };
  $("#open").onclick = () => $("#pick").click();
  if (S.cmp) $(".stop", d).onclick = () => { link({ b: S.a, cmp: false, only: false }); d.close(); };
  for (const a of d.querySelectorAll(".more a")) a.onclick = () => d.close();
  if (!d.open) d.showModal();
}
const modeSeg = () => `<div class="seg mode" role="group" aria-label="Pedal mode"><button data-mode="0" aria-pressed="${!S.sport}">Normal</button><button data-mode="1" aria-pressed="${S.sport}">Sport</button></div>`;
function wireMode(box) { for (const b of box.querySelectorAll("[data-mode]")) b.onclick = () => { if ((b.dataset.mode === "1") !== S.sport) location.replace(to(PATH, { sport: !S.sport })); }; }

// ---- the list of everything: beside the page on a computer, its own page on a phone -------------------------------------
const TREE = { q: "", n: 60, open: new Set() };
const findBox = () => `<input type="search" class="find" placeholder="Search" aria-label="Search" value="${esc(TREE.q)}"><div class="tree"></div>`;
function wireFind(el) {
  $(".find", el).oninput = (e) => { TREE.q = e.target.value; TREE.n = 60; drawTree(); for (const f of document.querySelectorAll(".find")) if (f !== e.target) f.value = TREE.q; };
  el.addEventListener("click", (e) => {
    const b = e.target.closest("[data-open]"), id = b?.dataset.open;
    if (id) { TREE.open.has(id) ? TREE.open.delete(id) : TREE.open.add(id); drawTree(); }
    if (e.target.closest(".morehits")) { TREE.n += 200; drawTree(); }
  });
}
function sidebar() {
  $("#side").innerHTML = `<a class="home" href="#/">${HOUSE}Home</a><a class="home prog" href="#/program">${CHIP}Program changes <span class="cnt">p3</span></a><a class="home vers" href="#/versions">${LAYERS}Our versions</a>${findBox()}`;
  wireFind($("#side"));
}
function drawTree() {
  const cur = PATH.split("/").map(decodeURIComponent), it = cur[0] === "item" && T[cur[1]], at = it ? (WHERE[it.title] || PART[it.title])?.topic : /^(topic|part)$/.test(cur[0]) ? cur[1] : "";
  const html = TREE.q.trim() ? results() : treeHtml(at);
  for (const [q, p] of [[".home", ""], [".prog", "program"], [".vers", "versions"]]) {
    const a = $("#side " + q);
    if (!a) continue;
    a.href = p === "program" ? toProg("program") : to(p);
    const active = p === "program" ? (PATH === "program" || PATH.startsWith("program/")) : PATH === p;
    if (active) a.setAttribute("aria-current", "page"); else a.removeAttribute("aria-current");
  }
  for (const el of document.querySelectorAll(".tree")) {
    if (el.dataset.h !== html) { el.innerHTML = html; el.dataset.h = html; }
    for (const a of el.querySelectorAll("a")) {
      if (a.hash.replace(/^#\/?/, "").split("?")[0] === PATH) a.setAttribute("aria-current", "page");
      else a.removeAttribute("aria-current");
    }
  }
  const here = $("#side .tree a[aria-current]"), side = $("#side");
  if (here && side.clientHeight) { const r = here.getBoundingClientRect(); if (r.top < 60 || r.bottom > innerHeight) side.scrollTop += r.top - innerHeight / 3; }
}
const num = (n) => (S.cmp && n ? `<span class="cnt">${n}</span>` : "");
function treeHtml(at) {
  return X.drawing.group.map((g) => {
    const ids = g.topics.filter((id) => !S.only || nTopic(id));
    if (!ids.length) return "";
    return `<h2>${esc(g.title)}</h2><ul>${ids.map((id) => {
      const open = TREE.open.has(id) !== (id === at);  // the place you're in is open, a tap closes it
      const sets = TOPIC[id].setting.filter((s) => !S.only || changed(s)), ps = parts(id).filter((p) => !S.only || nPart(p));
      return `<li><div class="t"><a href="${to("topic/" + id)}">${icon(id)}<span>${esc(TOPIC[id].title)}</span>${num(nTopic(id))}</a>${sets.length + ps.length ? `<button class="plain" data-open="${id}" aria-expanded="${open}" aria-label="What's in ${esc(TOPIC[id].title)}"></button>` : ""}</div>` +
        (open ? `<ul>${sets.map((s) => `<li><a href="${to("topic/" + s.where)}"><span>${esc(s.title)}</span>${dot(changed(s))}</a></li>`).join("")}${ps.map((p) => `<li class="quiet"><a href="${to(`part/${id}/${p.id}`)}"><span>${esc(p.title)}</span>${num(nPart(p))}</a></li>`).join("")}</ul>` : "") + "</li>";
    }).join("")}</ul>`;
  }).join("") + `<h2></h2><ul><li><div class="t"><a href="${to("questions")}"><span>Your questions</span></a></div></li></ul>`;
}
function results() {
  const ws = TREE.q.toLowerCase().split(/\s+/).filter(Boolean), has = (...x) => { const t = x.flat().join(" ").toLowerCase(); return ws.every((w) => t.includes(w)); };
  const top = [], mid = [], low = [], last = [];
  for (const id of PROG_ORDER) {
    const f = FEAT[id], t = TOPIC[f.topic];
    if (has(f.title, f.say, f.why, f.catch, f.safety, t?.title || "")) {
      const d = progDiff(f, "stock", "p3");
      const row = `<li><a href="${toProg("program/" + f.id)}"><span>${esc(f.title)}<small>Program p3 · ${esc(t?.title || "")}</small></span><span class="ptag ${d.cls}">${esc(d.badge)}</span></a></li>`;
      if (has(f.title)) top.push(row); else mid.push(row);
    }
  }
  for (const id of ORDER) {
    const t = TOPIC[id];
    if (has(t.title) && (!S.only || nTopic(id))) top.push(`<li><a href="${to("topic/" + id)}"><span><b>${esc(t.title)}</b></span>${num(nTopic(id))}</a></li>`);
    for (const s of t.setting) if ((!S.only || changed(s))) {
      const row = `<li><a href="${to("topic/" + s.where)}"><span>${esc(s.title)}<small>${esc(t.title)}</small></span>${dot(changed(s))}</a></li>`;
      if (has(s.title, t.title)) top.push(row); else if (has(s.title, t.title, s.say || "", s.text, s.labels || [], own(s), own(s).map((i) => T[i].comment))) mid.push(row);
    }
    for (const p of parts(id)) {
      if (has(p.title) && (!S.only || nPart(p))) mid.push(`<li><a href="${to(`part/${id}/${p.id}`)}"><span>${esc(p.title)}<small>${esc(t.title)}</small></span>${num(nPart(p))}</a></li>`);
      for (const i of p.items) if ((!S.only || DIFF.has(i)) && has(i, T[i].comment, T[i].addr.toString(16), p.title, t.title)) (id === "other_cars" ? last : low).push(itemRow(i, t.title));
    }
  }
  const all = [...top, ...mid, ...low, ...last];
  return `<p class="dim small">${all.length ? count(all.length, "result") : "Nothing found. Try another word, or clear the search and look through the list."}${S.only ? " among the differences" : ""}</p><ul class="hits">${all.slice(0, TREE.n).join("")}</ul>${all.length > TREE.n ? '<button class="morehits">Show more</button>' : ""}`;
}
const filled = (s) => say(s).replace(/\{(\w+)\}/g, (m, i) => `<b>${arrow(shown().map((f) => one(f, i)), T[i].unit)}</b>`);  // {item} in a sentence: its number
function itemRow(i, sub, val) {
  const v = val ? short({ topic: "", id: i, items: [i], nochart: !isMap(T[i]) && T[i].rows * T[i].cols > 1 }) : {};
  return `<li><a href="${to("item/" + encodeURIComponent(i))}"><span>${esc(brief(T[i]))}<small>${sub ? esc(sub) + " · " : ""}<code>${esc(i)}</code></small></span>${v.svg || v.text ? `<span class="val">${v.svg || esc(v.text)}</span>` : ""}${dot(DIFF.has(i))}</a></li>`;
}
const NOISE = [  // what our notes start or end with that only a programmer needs
  [/^\s*;?\s*(Dormant here|Do not edit)[:,]?\s*/i, ""], [/^data (of )?(map )?\w+:\s*/i, ""], [/^\[s\d+\]\s*/, ""],
  [/^((step )?[12]D )?(step )?([us]\d+|\d+x\d+ [us]\d+|\d+ [us]\d+)(\[\d+\])?( on \w+)?\s*(=\s*(?:0x[0-9A-Fa-f]+|-?[\d.]+)|x\/\d+)?\s*((°C|km\/h|rpm|ms|s|%|V)(?![\w]))?\s*(\([^)]*\))?\s*([:=]|(?=\w))\s*/i, ""],
  [/^(SA|WA)\s*=\s*-?\d+\s*(\([^)]*\))?\s*:\s*/, ""], [/^(km\/h|rpm|10 ms|X)\s*[*\/]\s*\d+(\/\w+)?:\s*/i, ""], [/^\w+_\w+\s*(\([^)]*\))?\s*:\s*/, ""], [/^!= 0:\s*/, "If on, "],
  [/\s*\((?:[^()]*(?:\b0[0-9a-f]{5}|0x[0-9A-Fa-f]{2,}|\b[us](8|16)\b|\braw\b|\bSA\b|\bWA\b|\bF[0-9A-F]{3}\.\d+|=\s*-?\d)[^()]*|-?\d+|data[^()]*)\)/g, ""], [/\s*\[(?:data |s\d)[^\]]*\]/g, ""], [/[,;]?\s*\b(SA|WA|VA|XA)(\/\w\w)?\s*=\s*-?\d+\b/g, ""],
  [/[,;]?\s*(\b(in|into|to|by|via|at|on|flag|of)\s+)?@?(->\s*)?\b(0[0-9a-f]{5}|0x[0-9A-Fa-f]{3,}|F[0-9A-F]{3}\.\d+|9[0-9A-F]{4})\b(\s*[\/+@]\s*\S+)*/g, ""], [/\s*=\s*-?\d[\d.]*( \w+)?( \([^)]*\))?(?=$|[,;.])/g, ""], [/\s+([,.;:)])/g, "$1"], [/\(\s*\)/g, ""],
];
function brief(it) {  // what the technical note says first, for a list
  let t = NOISE.reduce((x, [rx, to]) => x.replace(rx, to), String(it.comment || "")).replace(/^[\s:;,=.\-]+/, "");
  t = (t.match(/^[\s\S]*?[.!?](?=\s|$)/) || [t])[0].replace(/[\s.,;:=]+$/, "");
  if ((t.match(/\(/g) || []).length > (t.match(/\)/g) || []).length) t = t.slice(0, t.lastIndexOf("(")).trim();
  if (t.length > 130) t = t.slice(0, 127).replace(/\s+\S*$/, "") + "…";
  return t.length > 3 && !/^\w+_\w+$/.test(t) ? t[0].toUpperCase() + t.slice(1) : it.title.replace(/^[a-z]_/, "").replace(/_/g, " ");
}

// ---- pages ---------------------------------------------------------------------------------------------------------
function pageHome(m) {
  if (S.only) return pageDiffs(m);
  const tag = (id) => { const n = nTopic(id); return S.cmp && n ? `<tspan class="cnt"> ● ${n}</tspan>` : ""; };
  const nProg = PROG_ORDER.filter((id) => progDiff(FEAT[id], "stock", "p3").changed).length;
  const pBanner = nProg ? `<a class="pbanner" href="${toProg("program", { a: "stock", b: "p3", only: true })}">${CHIP}<span><b>Program changes (Factory → p3)</b><small>${count(nProg, "plain-English change")} to review — compare Factory, p2 &amp; p3</small></span><span class="ptag new">Review</span></a>` : "";
  m.innerHTML = `<h1 class="sr">What's in the ECU</h1><p class="hint dim">Pick a part to see what the ECU does there.</p>${pBanner}${engineSvg(tag)}` + X.drawing.group.map((g) => {
    const ids = g.topics.filter((id) => !S.only || nTopic(id));
    return ids.length ? `<section class="${g.quiet ? "quiet" : ""}"><h2>${esc(g.title)}</h2><ul class="rowlist">${ids.map((id) => `<li><a href="${to("topic/" + id)}">${icon(id)}<span>${esc(TOPIC[id].title)}</span>${num(nTopic(id))}</a></li>`).join("")}</ul></section>` : "";
  }).join("");
}
function pageDiffs(m) {  // home while only the differences are shown: every one of them, where it belongs
  m.className = "pg-diffs";
  const n = nAll(), what = (s) => { const v = short(s), hid = !used(s).some((t) => DIFF.has(t)); return hid ? `<small class="dim">in ${S.sport ? "Normal" : "Sport"}</small>` : v.svg || esc(v.text || ""); };
  m.innerHTML = `<h1>${n ? `${count(n, "difference")} between` : "No differences between"} <span class="nb"><i class="key a"></i>${esc(nameOf(S.a))}</span> and <span class="nb"><i class="key b"></i>${esc(nameOf(S.b))}</span></h1>` +
    ORDER.filter(nTopic).map((id) => `<section><h2><a href="${to("topic/" + id)}">${icon(id)}${esc(TOPIC[id].title)}</a></h2><ul class="rowlist">${TOPIC[id].setting.filter(changed).map((s) => `<li><a href="${to("topic/" + s.where)}"><span>${esc(s.title)}</span><span class="val">${what(s)}</span></a></li>`).join("")}${parts(id).filter(nPart).map((p) => `<li class="quiet"><a href="${to(`part/${id}/${p.id}`)}"><span>${esc(p.title)}</span>${num(nPart(p))}</a></li>`).join("")}</ul></section>`).join("");
}
function pageList(m) { m.innerHTML = `<h1 class="sr">Everything in the ECU</h1>${findBox().replace('<div class="tree">', `<ul class="rowlist only-phone"><li><a href="${toProg("program")}">${CHIP}<span>Program changes<small>Compare Factory, p2 &amp; p3 in plain English</small></span><span class="cnt">p3</span></a></li><li><a href="${to("versions")}">${LAYERS}<span>Our versions<small>What each calibration changed, and why</small></span></a></li></ul><div class="tree">`)}`; wireFind(m); }

const figures = (t) => (t.picture?.length ? `<div class="figs">${t.picture.map((p) => `<figure><img src="/img/${esc(p.file)}" alt="${esc(p.name)}"><figcaption>${esc(p.name)}</figcaption></figure>`).join("")}</div>` : "");
function settingRow(s) {
  const v = short(s), ch = changed(s), hid = ch && !used(s).some((t) => DIFF.has(t));
  return `<li><a href="${to("topic/" + s.where)}"><span>${dot(ch)}${esc(s.title)}</span><span class="val">${hid ? `<small class="dim">differs in ${S.sport ? "Normal" : "Sport"}</small>` : v.svg || esc(v.text || "")}</span></a></li>`;
}
function pageTopic(m, id, sid) {
  const t = TOPIC[id];
  if (!t) return pageHome(m);
  if (sid) return SET[`${id}/${sid}`] ? pageSetting(m, SET[`${id}/${sid}`]) : pageTopic(m, id);
  const sets = t.setting.filter((s) => !S.only || changed(s)), hid = t.setting.length - sets.length, ps = parts(id).filter((p) => !S.only || nPart(p)), sc = t.scene && SCENE[t.scene.kind];
  const pfs = PROG_BY_TOPIC[id] || [];
  m.innerHTML = `<h1>${esc(t.title)}</h1><p class="lead">${say(t.short)}</p>${sc ? '<div class="scene"></div>' : figures(t)}
    ${!sc && sets.some((s) => s.sport) ? modeSeg() : ""}
    ${sets.length ? `<ul class="rowlist">${sets.map(settingRow).join("")}</ul>` : ""}
    ${hid ? `<p class="dim">${sets.length ? `${hid} more ${hid === 1 ? "is" : "are"} the same in both.` : "Everything here is the same in both."} <button class="plain show">Show them</button></p>` : ""}
    ${pfs.length && !S.only ? `<h2>Program changes here (p3)</h2><ul class="rowlist">${pfs.map((f) => { const d = progDiff(f, "stock", "p3"); return `<li><a href="${toProg("program/" + f.id, { a: "stock", b: "p3", only: true })}"><span>${esc(f.title)}<small>${esc(f.say)}</small></span><span class="val"><span class="ptag ${d.cls}">${esc(d.badge)}</span></span></a></li>`; }).join("")}</ul>` : ""}
    ${sc ? figures(t) : ""}
    ${t.setting.length ? `<details data-k="how"><summary>How it works</summary><div>${paras(t.text)}</div></details>` : paras(t.text)}
    ${ps.length ? `<details class="other" data-k="other" ${t.setting.length ? "" : "open"}><summary>Other numbers <span class="dim">${Calc.num(ps.reduce((n, p) => n + (S.only ? nPart(p) : p.items.length), 0))}</span>${num(ps.reduce((n, p) => n + nPart(p), 0))}</summary>
      <ul class="rowlist">${ps.map((p) => `<li><a href="${to(`part/${id}/${p.id}`)}"><span>${esc(p.title)}</span><span class="val dim">${p.items.length}</span>${num(nPart(p))}</a></li>`).join("")}</ul></details>` : ""}`;
  if (sc) sc($(".scene", m), t.scene); else wireMode(m);
  if ($(".show", m)) $(".show", m).onclick = () => link({ only: false });
  const o = ORDER.filter((x) => !S.only || nTopic(x) || x === id), i = o.indexOf(id);
  nextPrev(m, o[i - 1] && ["topic/" + o[i - 1], TOPIC[o[i - 1]].title], o[i + 1] && ["topic/" + o[i + 1], TOPIC[o[i + 1]].title]);
}
function nextPrev(m, p, n) {
  const a = (x, cls, txt) => (x ? `<a class="${cls}" href="${to(x[0])}">${txt(esc(x[1]))}</a>` : "<span></span>");
  m.insertAdjacentHTML("beforeend", `<nav class="pn" aria-label="Next and previous">${a(p, "p", (x) => "‹ " + x)}${a(n, "n", (x) => x + " ›")}</nav>`);
}
function pagePart(m, id, pid) {
  const p = parts(id).find((x) => x.id === pid);
  if (!p) return pageTopic(m, id);
  const l = p.items.filter((i) => !S.only || DIFF.has(i));
  m.innerHTML = `<h1>${esc(p.title)}</h1><p class="lead">${filled(p.about)}</p><ul class="rowlist notes">${l.map((i) => itemRow(i, "", true)).join("")}</ul>
    ${l.length < p.items.length ? `<p class="dim">${p.items.length - l.length} more are the same in both. <button class="plain show">Show them</button></p>` : ""}`;
  if ($(".show", m)) $(".show", m).onclick = () => link({ only: false });
  const o = parts(id).filter((x) => !S.only || nPart(x)), i = o.indexOf(p), at = (x) => x && [`part/${id}/${x.id}`, x.title];
  nextPrev(m, at(o[i - 1]), at(o[i + 1]));
}
const OPEN = { partly: "We know what this is for, but this part isn't certain:", unclear: "We don't know well enough what this does, so we don't touch it.", unused: "Nothing in the ECU's program reads this. Changing it does nothing." };
const openBox = (it) => (OPEN[it.clarity] ? `<div class="doubt ${it.clarity}"><p><b>${OPEN[it.clarity]}</b></p>${it.open.length ? `<ul>${it.open.map((x) => `<li>${esc(x)}</li>`).join("")}</ul>` : ""}</div>` : "");
const fnName = (r) => r.split(/[\s*(]/)[0];
function pageItem(m, title) {
  const it = T[title];
  if (!it) return pageList(m);
  if (WHERE[title]) return pageSetting(m, WHERE[title]);
  const p = PART[title], s = { id: title, title, where: "item/" + title, items: [title], nochart: !isMap(it) && it.rows * it.cols > 1, generic: true };
  const mine = new Set((it.readers || []).map(fnName)), near = DEF.items.filter((o) => o !== it && (o.readers || []).some((r) => mine.has(fnName(r)))).map((o) => o.title);
  const seen = new Set(), rel = [...near.filter((i) => WHERE[i]), ...near.filter((i) => !WHERE[i])].filter((i) => { const k = WHERE[i]?.where || i; return !seen.has(k) && seen.add(k); }).slice(0, 8);
  m.innerHTML = `<h1 class="note">${esc(brief(it))}</h1><p class="dim small"><code>${esc(title)}</code></p>${openBox(it)}<div class="vis"></div>
    <details data-k="note" open><summary>Our technical note</summary><p class="small">${esc(it.comment || "None.")}</p></details>
    ${rel.length ? `<h2>Used together with</h2><ul class="rowlist notes">${rel.map((i) => (WHERE[i] ? `<li><a href="${to("topic/" + WHERE[i].where)}"><span>${esc(WHERE[i].title)}<small>${esc(TOPIC[WHERE[i].topic].title)}</small></span>${dot(DIFF.has(i))}</a></li>` : itemRow(i))).join("")}</ul>` : ""}`;
  ending(m, s);
  visual($(".vis", m), s);
  const l = p.items.filter((i) => !S.only || DIFF.has(i) || i === title), i = l.indexOf(title), at = (x) => x && ["item/" + encodeURIComponent(x), brief(T[x])];
  nextPrev(m, at(l[i - 1]), at(l[i + 1]));
}

// ---- one setting ---------------------------------------------------------------------------------------------------
const SURE = { solid: "Sure. It's clear in the ECU's program, or we saw it on the car.", code: "Fairly sure. We read it in the ECU's program but didn't measure it on the car.",
               guess: "Not sure. This is our best guess." };
const up1 = (s) => s[0].toUpperCase() + s.slice(1);
function pageSetting(m, s) {
  const t = TOPIC[s.topic], [one, rest] = lead(s), ch = used(s).some((i) => DIFF.has(i));
  let dir = "", mixed = "";
  if (ch && (s.higher || s.lower)) {
    const ks = used(s).filter((i) => DIFF.has(i)).map((i) => Calc[s.onset ? "compareOnset" : "compare"](table(S.a, i, s), table(S.b, i, s)).kind);
    dir = ks.every((k) => k === "higher") ? "higher" : ks.every((k) => k === "lower") ? "lower" : "mixed";
    if (dir === "mixed") mixed = !isMap(T[used(s)[0]]) ? "Some of these numbers went up and some went down." : byGear(s, used(s).find((i) => DIFF.has(i))) || `${nameOf(S.b)} is higher in some places and lower in others. Move the slider to see where.`;
  }
  const eff = (k, a, w) => (s[k] ? `<p class="eff ${dir === k ? "here" : ""}"><i aria-hidden="true">${a}</i><span><b>${w}:</b> ${say(s[k])}.${dir === k ? ` <span class="tag">${esc(nameOf(S.b))} is ${k}</span>` : ""}</span></p>` : "");
  const rel = REL[s.where] || [];
  m.innerHTML = `<h1>${esc(s.title)}</h1><p class="lead">${say(one)}</p>
    ${s.sport ? modeSeg() : ""}${changed(s) && !ch ? `<p class="dim small">This only differs in ${S.sport ? "Normal" : "Sport"}.</p>` : S.cmp && !ch ? '<p class="dim small">The same in both.</p>' : ""}
    <div class="vis"></div>${eff("higher", "▲", "Higher")}${eff("lower", "▼", "Lower")}${mixed ? `<p class="dim small">${esc(mixed)}</p>` : ""}
    ${S.cmp ? whyBox(S.b, s, "b") + whyBox(S.a, s, "a") : ""}
    ${rel.length ? `<h2>Goes together with</h2><ul class="rowlist rel">${rel.map((r) => `<li><a href="${to("topic/" + r.to)}"><span>${SET[r.to].topic === s.topic ? "" : `<span class="dim">${esc(TOPIC[SET[r.to].topic].title)}:</span> `}${esc(SET[r.to].title)}<small>${esc(r.how)}</small></span>${dot(changed(SET[r.to]))}</a></li>`).join("")}</ul>` : ""}
    <details data-k="more"><summary>More</summary><div>${paras(rest)}${s.affects ? `<p><b>Where you'd notice it:</b> ${say(s.affects)}</p>` : ""}<p class="dim small">${SURE[s.sure]}</p></div></details>`;
  ending(m, s);
  visual($(".vis", m), s); wireMode(m);
  const all = ORDER.flatMap((id) => TOPIC[id].setting).filter((x) => x === s || !S.only || changed(x)), i = all.indexOf(s), at = (x) => x && ["topic/" + x.where, (x.topic === s.topic ? "" : TOPIC[x.topic].title + ": ") + x.title];
  nextPrev(m, at(all[i - 1]), at(all[i + 1]));
}
function ending(m, s) {  // the numbers for whoever wants them, and the button for when it isn't clear
  m.insertAdjacentHTML("beforeend", '<details class="tech" data-k="tech"><summary>Technical details</summary><div></div></details><p class="huhp"><button class="huh">I don\'t get this</button></p><div class="ask"></div>');
  const det = $("details.tech", m);
  det.ontoggle = () => { const d = $("div", det); if (det.open && !d.firstChild) d.innerHTML = own(s).map((t) => tech(t, s)).join(""); };
  questions($(".ask", m), $(".huh", m), s);
}
function whyBox(sha, s, cls) {  // why this file has these numbers, newest reason first, back to where it was like the other file
  const f = file(sha), n = f.note && NOTE[f.note], other = sha === S.b ? S.a : S.b, out = [];
  if (!n?.series || !changed(s) || sha === factory()) return "";
  for (let id = f.note; id; id = NOTE[id].based_on) {
    const g = FILES.files.find((x) => x.note === id), w = NOTE[id].why?.[s.where];
    if (g && BUF[g.sha]) { if (!own(s).some((t) => diff(t, g.sha, other))) break; } else if (!w) continue;
    if (w) out.push({ ...w, name: NOTE[id].name });
  }
  if (!out.length) return `<div class="why ${cls}"><p>Nobody has written down yet why ${esc(f.name)} has this.</p></div>`;
  const one = (r, i) => `<p><b>${i ? `In ${esc(r.name)}` : `Why it's like this in ${esc(f.name)}`}</b>${!i && r.name !== f.name ? ` <span class="dim">(since ${esc(r.name)})</span>` : ""}</p><p>${say(r.why)}</p>${r.catch ? `<p><b>The catch:</b> ${say(r.catch)}</p>` : ""}`;
  return `<div class="why ${cls}">${one(out[0], 0)}${out.length > 1 ? `<details data-k="why-${cls}"><summary>How it got there</summary><div>${out.slice(1).map((r) => one(r, 1)).join("")}</div></details>` : ""}</div>`;
}
function byGear(s, title) {  // "higher in neutral and lower in every gear", when that is all there is to it
  const A = table(S.a, title, s), B = table(S.b, title, s);
  if (B.col.unit !== "gear") return "";
  const only = (t, f) => { const k = t.col.x.map((g, i) => i).filter((i) => f(t.col.x[i])); return { ...t, col: { ...t.col, x: k.map((i) => t.col.x[i]) }, v: t.v.map((r) => k.map((i) => r[i])) }; };
  const [n, g] = [(x) => x === 0, (x) => x > 0].map((f) => Calc.compare(only(A, f), only(B, f)).kind);
  if (n === "mixed" || g === "mixed") return "";
  const w = { same: "the same", higher: "higher", lower: "lower" };
  return `${nameOf(S.b)} is ${w[g]} in every gear and ${w[n]} in neutral.`;
}
function questions(box, btn, s) {
  const list = () => X.questions.filter((q) => q.where === s.where).map((q) => `<div class="qa"><p><b>${esc(q.text || "I don't get this.")}</b></p><p>${q.answer ? esc(q.answer) : '<span class="dim">Saved. No answer yet.</span>'}</p></div>`).join("");
  box.innerHTML = list();
  btn.onclick = () => {
    box.innerHTML = `${list()}<label class="small">What isn't clear? You can also leave this empty.<textarea rows="3"></textarea></label><div><button class="ok">Save the question</button><button class="no">Cancel</button></div>`;
    $("textarea", box).focus();
    $(".no", box).onclick = () => { box.innerHTML = list(); };
    $(".ok", box).onclick = async (e) => {
      e.target.disabled = true;
      try {
        X.questions.push(await getJson("/api/question", { method: "POST", body: JSON.stringify({ where: s.where, title: s.title, text: $("textarea", box).value, a: s.progA || nameOf(S.a), b: s.progB || nameOf(S.b) }) }));
        box.innerHTML = list();
      } catch (err) { e.target.disabled = false; tell("Couldn't save the question: " + err.message); }
    };
  };
}

// ---- ECU program changes (Factory, p2, p3) ------------------------------------------------------------------------
function pageProgram(m, fid) {
  if (fid && FEAT[fid]) return pageProgramFeature(m, FEAT[fid]);
  const vs = X.programs?.versions || [];
  if (!vs.length) { m.innerHTML = "<h1>Program changes</h1><p class='dim'>No program descriptions found.</p>"; return; }
  const pa = PROG[P.a] || vs[0], pb = PROG[P.b] || vs.at(-1), cmp = pa.id !== pb.id;
  const presets = [["stock", "p3", "Factory → p3"], ["p2", "p3", "p2 → p3"], ["stock", "p2", "Factory → p2"]].filter(([a, b]) => PROG[a] && PROG[b]);
  const shown = PROG_ORDER.filter((id) => !cmp || !P.only || progDiff(FEAT[id], pa.id, pb.id).changed);
  const nDiff = PROG_ORDER.filter((id) => progDiff(FEAT[id], pa.id, pb.id).changed).length;
  const opts = (sel) => vs.map((v) => `<option value="${esc(v.id)}" ${v.id === sel ? "selected" : ""}>${esc(v.name)}${v.on_car ? " (on the car)" : ""}</option>`).join("");
  const about = pb.id !== "stock" ? pb : pa;
  const sizeNote = about.new_code_bytes ? `${(about.new_code_bytes / 1024).toFixed(1)} KB of new code` : "";

  const groupsHtml = X.drawing.group.map((g) => {
    const ids = shown.filter((id) => g.topics.includes(FEAT[id].topic));
    if (!ids.length) return "";
    return `<section><h2>${esc(g.title)} <span class="cnt">${ids.length}</span></h2><ul class="rowlist">${ids.map((id) => {
      const f = FEAT[id], d = progDiff(f, pa.id, pb.id);
      return `<li><a href="${toProg("program/" + f.id)}">${icon(f.topic)}<span><b>${esc(f.title)}</b><small>${tx(f.say)}</small></span><span class="val"><span class="ptag ${d.cls}">${esc(d.badge)}</span></span></a></li>`;
    }).join("")}</ul></section>`;
  }).join("");

  m.innerHTML = `<h1>${cmp ? `${count(nDiff, "program change")} between <span class="nb"><i class="key a"></i>${esc(pa.short)}</span> and <span class="nb"><i class="key b"></i>${esc(pb.short)}</span>` : esc(pa.name)}</h1>
    <p class="dim small">${esc(about.status)}</p>
    <div class="pbar">
      <div class="chips">${presets.map(([a, b, lbl]) => `<button type="button" data-pre="${a}:${b}" aria-pressed="${pa.id === a && pb.id === b}">${esc(lbl)}</button>`).join("")}</div>
      ${cmp ? `<div class="seg" role="group" aria-label="Filter"><button type="button" data-po="1" aria-pressed="${P.only}">${count(nDiff, "difference")}</button><button type="button" data-po="" aria-pressed="${!P.only}">All ${PROG_ORDER.length}</button></div>` : ""}
    </div>
    <details data-k="pick-prog"><summary>Choose any two programs to compare</summary><div class="pcustom">
      <label><span><i class="key a"></i>Compare</span><select id="pa">${opts(pa.id)}</select></label>
      <label><span><i class="key b"></i>With</span><select id="pb">${opts(pb.id)}</select></label>
    </div></details>
    <details data-k="about-prog"><summary>About ${esc(about.name)} &amp; companion calibration</summary><div>
      <p>${say(about.summary)}</p>
      ${about.cal_notes?.length ? `<h4>Calibration changes that come with ${esc(about.short)}</h4><ul>${about.cal_notes.map((c) => `<li>${say(c)}</li>`).join("")}</ul>` : ""}
      ${about.tested ? `<p class="small"><b>Testing status:</b> ${tx(about.tested)}</p>` : ""}
      ${sizeNote ? `<p class="dim small">Size: ${esc(sizeNote)} (fits easily in the ECU's free flash space; factory safety monitor untouched).</p>` : ""}
    </div></details>
    ${groupsHtml || '<p class="dim">No differences between these two programs.</p>'}`;

  for (const b of m.querySelectorAll("[data-pre]")) b.onclick = () => { const [a, b2] = b.dataset.pre.split(":"); linkProg({ a, b: b2, only: true }); };
  for (const b of m.querySelectorAll("[data-po]")) b.onclick = () => linkProg({ only: !!b.dataset.po });
  $("#pa", m).onchange = $("#pb", m).onchange = () => linkProg({ a: $("#pa", m).value, b: $("#pb", m).value, only: true });
}

function pageProgramFeature(m, f) {
  const pa = PROG[P.a] || PROG.stock, pb = PROG[P.b] || PROG.p3, cmp = pa.id !== pb.id;
  const da = f.by_prog[pa.id], db = f.by_prog[pb.id], d = progDiff(f, pa.id, pb.id);
  const psc = typeof PSCENE !== "undefined" && PSCENE[f.id];

  // Merge knobs across A and B in B's display order (plus any A-only knobs)
  const kA = Object.fromEntries((da?.knobs || []).map((k) => [k.label, k]));
  const kB = Object.fromEntries((db?.knobs || []).map((k) => [k.label, k]));
  const labels = [...(db?.knobs || []).map((k) => k.label), ...(da?.knobs || []).map((k) => k.label).filter((l) => !(l in kB))];
  const knobsHtml = labels.length ? `<h2>Current settings</h2><ul class="pknobs">${labels.map((lbl) => {
    const a = kA[lbl], b = kB[lbl], va = a?.value, vb = b?.value, isLive = b?.live || a?.live;
    const sameVal = !cmp || va === vb;
    const valHtml = !cmp ? esc(va || "—")
      : sameVal ? esc(vb || "—")
      : `<span class="old">${esc(va || "Not in " + pa.short)}</span><span class="arr">→</span><span class="now">${esc(vb || "Not in " + pb.short)}</span>`;
    return `<li class="${sameVal ? "same" : ""}"><span class="kl">${esc(lbl)}${isLive ? ' <span class="ptag live">live</span>' : ""}</span><span class="kv">${valHtml}</span></li>`;
  }).join("")}</ul>` : "";

  const relHtml = (f.related || []).map((r) => {
    if (SET[r]) { const s = SET[r]; return `<li><a href="${to("topic/" + s.where)}"><span><span class="dim">${esc(TOPIC[s.topic].title)}:</span> ${esc(s.title)}</span></a></li>`; }
    if (TOPIC[r]) return `<li><a href="${to("topic/" + r)}">${icon(r)}<span>${esc(TOPIC[r].title)}<small>${esc(TOPIC[r].short)}</small></span></a></li>`;
    return "";
  }).filter(Boolean).join("");

  const nittyHtml = [
    f.detail ? `<h4>How it works in detail</h4>${paras(f.detail)}` : "",
    f.safety ? `<h4>What keeps it safe</h4>${paras(f.safety)}` : "",
    f.sim ? `<h4>What simulations showed</h4>${paras(f.sim)}` : "",
    (f.patches?.length || f.items?.length) ? `<h4>Switches &amp; internal names</h4><p class="dim small">${f.patches?.length ? `Patch: <code>${esc(f.patches.join(", "))}</code>` : ""}${f.items?.length ? `${f.patches?.length ? " · " : ""}Calibration items: <code>${esc(f.items.join(", "))}</code>` : ""}${f.live_items?.length ? `<br>Live-tunable while running (via <code>tools.simtec_live</code>): <code>${esc(f.live_items.join(", "))}</code>` : ""}</p>` : "",
  ].filter(Boolean).join("");

  m.innerHTML = `<h1>${esc(f.title)}</h1>
    <p class="lead">${say(f.say)}</p>
    <div class="ptags">
      <span class="ptag ${d.cls}">${esc(d.badge)}</span>
      ${f.live ? '<span class="ptag live">Can be adjusted live while running</span>' : ""}
    </div>
    ${psc ? '<div class="scene pscene"></div>' : ""}
    ${cmp
      ? `<div class="pcard a"><h3><i class="key a"></i>In ${esc(pa.name)}</h3><p>${say(da?.behavior || "Not in this program.")}</p></div>
         <div class="pcard b"><h3><i class="key b"></i>In ${esc(pb.name)}</h3><p>${say(db?.behavior || "Not in this program.")}</p></div>`
      : `<div class="pcard b"><h3>In ${esc(pa.name)}</h3><p>${say(da?.behavior || "")}</p></div>`}
    ${knobsHtml}
    ${f.why ? `<div class="pbox"><h3>Why we changed it</h3>${paras(f.why)}</div>` : ""}
    ${f.catch ? `<div class="pbox warn"><h3>The catch / things to watch for</h3>${paras(f.catch)}</div>` : ""}
    ${nittyHtml ? `<details data-k="nitty"><summary>More &amp; nitty-gritty details</summary><div>${nittyHtml}</div></details>` : ""}
    ${relHtml ? `<h2>Related calibration pages</h2><ul class="rowlist">${relHtml}</ul>` : ""}
    <p class="huhp"><button type="button" class="huh">I don't get this</button></p>
    <div class="ask"></div>`;

  if (psc) psc($(".pscene", m), f, pa, pb, cmp);
  questions($(".ask", m), $(".huh", m), { where: "program/" + f.id, title: "Program: " + f.title, progA: pa.name, progB: pb.name });

  const list = PROG_ORDER.filter((id) => id === f.id || !cmp || !P.only || progDiff(FEAT[id], pa.id, pb.id).changed);
  const idx = list.indexOf(f.id);
  const pPrev = list[idx - 1] && ["program/" + list[idx - 1], FEAT[list[idx - 1]].title];
  const pNext = list[idx + 1] && ["program/" + list[idx + 1], FEAT[list[idx + 1]].title];
  const aBtn = (x, cls, txt) => (x ? `<a class="${cls}" href="${toProg(x[0])}">${txt(esc(x[1]))}</a>` : "<span></span>");
  m.insertAdjacentHTML("beforeend", `<nav class="pn" aria-label="Next and previous">${aBtn(pPrev, "p", (x) => "‹ " + x)}${aBtn(pNext, "n", (x) => x + " ›")}</nav>`);
}

// ---- our versions, and the questions ------------------------------------------------------------------------------------
function pageVersions(m) {
  const by = (id) => FILES.files.find((x) => x.note === id), st = series()[0];
  const vs = (a, b, txt) => `<a class="btn" href="${to("", { a: a.sha, b: b.sha, cmp: true, only: true })}">${txt}</a>`;
  const progs = X.programs?.versions || [];
  const progSec = progs.length ? `<h2>ECU programs</h2><p class="dim small">Calibration files tune numbers; ECU programs add new logic that numbers alone can't do.</p>` +
    [...progs].reverse().map((pv) => `<section class="ver"><h2>${esc(pv.name)}${pv.on_car ? ' <span class="tag">on the car</span>' : ""}</h2><p>${esc(pv.title)}</p><p class="dim small">${esc(pv.status)}</p><p>${say(pv.summary)}</p>
      <div class="btns">${pv.id !== "stock" ? `<a class="btn" href="${toProg("program", { a: "stock", b: pv.id, only: true })}">Compare Factory → ${esc(pv.short)}</a>` : ""}${pv.based_on && pv.based_on !== "stock" ? `<a class="btn" href="${toProg("program", { a: pv.based_on, b: pv.id, only: true })}">See what's new since ${esc(PROG[pv.based_on]?.short || pv.based_on)}</a>` : ""}</div></section>`).join("") + `<h2>Calibration versions</h2>` : "";
  const ver = (n) => {
    const f = by(n.id), base = n.based_on && by(n.based_on), sec = (h, x) => (x ? `<h4>${h}</h4>${x}` : "");
    return `<section class="ver"><h2>${esc(n.name)}${f?.on_car ? ' <span class="tag">on the car</span>' : ""}</h2><p>${esc(n.title)}</p><p class="dim small">${esc(n.status)}</p>${n.cars ? `<p class="small">${esc(n.cars)}.</p>` : ""}
      <details data-k="v-${n.id}"><summary>What we changed and how it drove</summary><div>${sec("What we wanted", paras(n.wanted))}${sec("What we changed", n.changed ? `<ul>${n.changed.map((c) => `<li>${say(c)}</li>`).join("")}</ul>` : "")}
      ${sec("How it drove", paras(n.drove))}${sec("What you said", (n.quote || []).map((q) => `<blockquote>“${esc(q.said)}”</blockquote>`).join(""))}${sec("What we learned", paras(n.learned))}</div></details>
      ${!f ? '<p class="dim small">The file for this one isn\'t here.</p>' : `<div class="btns">${base && base !== f ? vs(base, f, `See what changed since ${esc(NOTE[base.note].name)}`) : ""}${st && st !== f && base !== st ? vs(st, f, "Since factory") : ""}</div>`}</section>`;
  };
  const row = (f, name, sub) => `<li><a href="${to("", { a: st.sha, b: f.sha, cmp: true, only: true })}"><span>${esc(name)}<small>${esc(sub)}</small></span><span class="val dim">Compare</span></a></li>`;
  const extra = FILES.files.filter((f) => !NOTE[f.note]), gm = X.notes.filter((n) => n.order >= 100 && by(n.id));
  const gmFile = (n) => {  // one of GM's files
    const f = by(n.id), base = n.near && by(n.near);
    return `<section class="ver" id="v-${n.id}"><h2>${esc(n.name)}</h2><p>${esc(n.title)}</p><p class="dim small">${esc(n.cars || "")}</p>
      ${n.different ? `<ul>${n.different.map((c) => `<li>${say(c)}</li>`).join("")}</ul>` : ""}${n.use ? `<p>${say(n.use)}</p>` : ""}
      <div class="btns">${base && base !== st ? vs(base, f, `Compare with ${esc(NOTE[n.near].name)}`) : ""}${vs(st, f, "Compare with Factory")}</div></section>`;
  };
  // who comes from whom, with how much is different on each line. The counts need GM's files, so they come in a moment later
  const kin = (id) => gm.filter((n) => (n.near || "stock") === id).map((n) => `<li><button type="button" class="plain" data-to="v-${n.id}"><b>${esc(n.name)}</b> ${esc(n.title)}<small data-n="${n.near || "stock"} ${n.id}"></small></button>${kin(n.id) ? `<ul>${kin(n.id)}</ul>` : ""}</li>`).join("");
  m.innerHTML = `<h1>Our versions</h1>${progSec}${X.notes.filter((n) => n.order < 100).sort((p, q) => q.order - p.order).map(ver).join("")}
    ${extra.length ? `<h2>Files without notes</h2><ul class="rowlist">${extra.map((f) => row(f, f.name + (f.on_car ? " (on the car)" : ""), f.rebuilt ? `The notes for ${NOTE[f.rebuilt].name} were written for another build of this file.` : "Nobody has written notes for this one yet.")).join("")}</ul>` : ""}
    ${gm.length ? `<h2>GM's own files</h2><p class="dim small">For looking up how GM did it on other cars. Each one hangs under the file it's closest to.</p><div class="family"><b>Factory</b> Z16XER 2008<ul>${kin("stock")}</ul></div>${gm.map(gmFile).join("")}` : ""}
    ${FILES.skipped.length ? `<details><summary>${count(FILES.skipped.length, "file")} that can't be shown</summary><div>${FILES.skipped.map((s) => `<p class="small"><b>${esc(s.file)}</b>: ${esc(s.why)}</p>`).join("")}</div></details>` : ""}`;
  for (const b of m.querySelectorAll("[data-to]")) b.onclick = () => $("#" + b.dataset.to, m).scrollIntoView({ behavior: "smooth" });
  Promise.all([...(st ? [buf(st.sha)] : []), ...gm.map((n) => buf(by(n.id).sha))]).then(() => { for (const el of m.querySelectorAll("[data-n]")) { const [p, q] = el.dataset.n.split(" ").map((id) => by(id).sha); el.textContent = `${count(nBetween(p, q), "difference")} from ${nameOf(p)}`; } }).catch(() => {});  // without the counts it still reads fine
}
function pageQuestions(m) {
  const qs = [...X.questions].reverse();
  m.innerHTML = `<h1>Your questions</h1><p>What you asked with "I don't get this". Tell Claude to go through them, and the answers show up here and next to the explanation.</p>${qs.length ? "" : '<p class="dim">Nothing here yet.</p>'}`;
  for (const q of qs) {
    const d = document.createElement("div");
    d.className = "ver";
    const qHref = q.where.startsWith("program/") ? toProg(q.where) : to(q.where.startsWith("item/") ? "item/" + encodeURIComponent(q.where.slice(5)) : "topic/" + q.where);
    d.innerHTML = `<p class="dim small">${esc(q.when)} · <a href="${qHref}">${esc(q.title)}</a></p><p><b>${esc(q.text || "I don't get this.")}</b></p>
      <p>${q.answer ? esc(q.answer) : '<span class="dim">No answer yet.</span>'}</p><button>Remove</button>`;
    $("button", d).onclick = async () => { try { await getJson("/api/question", { method: "POST", body: JSON.stringify({ remove: q.id }) }); X.questions = X.questions.filter((x) => x.id !== q.id); route(); } catch (e) { tell(e.message); } };
    m.append(d);
  }
}

init().catch((e) => { $("#main").innerHTML = `<p>Something is wrong with the page's data: ${esc(e.message)}</p>`; });
