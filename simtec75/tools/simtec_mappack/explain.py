"""Data behind the plain-language pages (`serve`, front page): calibration files, explanations, coverage, questions.

Three things are kept apart on purpose:
  numbers        read from the calibration files, never typed in
  explanations   ecu/simtec75/explain/topics/*.toml: what a setting does. Never mentions a version
                 drawing.toml (list of places), parts.toml (where every other value goes), words.toml, links.toml
  notes          ecu/simtec75/explain/calibrations/*.toml: why one calibration was made and how it drove. Optional

    python3 -m tools.simtec_mappack explain-check      # mistakes in the texts, and what still needs explaining
"""
from __future__ import annotations

import hashlib
import json
import os
import re
import threading
import time
import tomllib
from pathlib import Path

from . import definition, diff, dtypes, programs

ROOT = definition.ROOT
SIMTEC = definition.SIMTEC
DIR = SIMTEC / "explain"
QUESTIONS = DIR / "questions.json"
CHANGELOG = ROOT / "docs/APPLIED_MODIFICATIONS.md"
LAYOUT_TAG = b"O7583"  # header text at offset 8: the program family whose layout the definition describes
SURE = ("solid", "code", "guess")
UPLOADS: dict[str, dict] = {}  # sha -> file entry with data; files opened from the browser live until the server stops
_lock = threading.Lock()
_DEF_CACHE: tuple[int, dict] | None = None
_FILES_CACHE: tuple[tuple, list[dict]] | None = None


def _def_cached() -> dict:
    """Load definition.json, reusing the parsed dict until the file changes on disk."""
    global _DEF_CACHE
    mt = definition.DEF_PATH.stat().st_mtime_ns
    if _DEF_CACHE and _DEF_CACHE[0] == mt:
        return _DEF_CACHE[1]
    d = definition.load()
    _DEF_CACHE = (mt, d)
    return d


class BadFile(ValueError):
    """The file cannot be shown; the message is meant for the person."""


def read_calibration(data: bytes, d: dict | None = None) -> bytes:
    """The 61,424 calibration bytes, or BadFile when it is not one or has another layout."""
    d = d or definition.load()
    if len(data) == definition.CAL_LEN + 4:  # car backup: 4-byte start marker at the end
        data = data[:definition.CAL_LEN]
    if len(data) != definition.CAL_LEN:
        raise BadFile(f"This is not a calibration file for this ECU: it has {len(data):,} bytes and should have "
                      f"{definition.CAL_LEN:,}.")
    tag = data[8:13]
    axes = {(a["count_addr"], a["dtype"], a["n"]) for it in d["items"] for a in (it.get("row_axis"), it.get("col_axis"))
            if a}
    bad = sum(dtypes.read(data, c - definition.BASE, t)[0] != n for c, t, n in axes)
    if tag != LAYOUT_TAG or bad:
        name = tag.decode("ascii", "replace") if tag.isalnum() else "unknown"
        raise BadFile(f"This calibration is laid out differently (made for program family {name}, we need "
                      f"{LAYOUT_TAG.decode()}; {bad} of {len(axes)} tables are not where they should be). "
                      f"Showing it would give wrong numbers.")
    return data


def _toml(p: Path) -> dict:
    try:
        return tomllib.loads(p.read_text())
    except tomllib.TOMLDecodeError as e:
        raise ValueError(f"{p.relative_to(ROOT)}: {e}") from e


def topics() -> list[dict]:
    out = []
    for p in sorted((DIR / "topics").glob("*.toml")):
        t = _toml(p)
        t["id"] = p.stem
        t.setdefault("setting", [])
        out.append(t)
    return out


def drawing() -> dict:
    return _toml(DIR / "drawing.toml")


def words() -> list[dict]:
    return _toml(DIR / "words.toml")["word"]


def links() -> list[dict]:
    return _toml(DIR / "links.toml")["link"]


def fn_name(reader: str) -> str:
    """'cam_pos_ctrl (0bf1f0)' -> 'cam_pos_ctrl'"""
    return re.split(r"[\s*(]", reader)[0]


def places(d: dict | None = None, ts: list[dict] | None = None) -> dict[str, list[dict]]:
    """{topic: [{id, title, items, about}]}: every value without its own explanation, in the place where parts.toml puts it."""
    d = d or definition.load()
    p, done = _toml(DIR / "parts.toml"), explained(ts)
    of = {f: (t, i) for t, rows in p["parts"].items() for i, r in enumerate(rows) for f in r[1:]}
    oc, out = p["other_cars"], {}
    other = [(title, re.compile(rx)) for title, rx in oc["parts"]]
    for it in d["items"]:
        if it["title"] in done:
            continue
        fn = fn_name(it["readers"][0]) if it["readers"] else "-"
        if it["clarity"] == "unused" or re.search(oc["name"], it["title"]) or re.search(oc["note"], it["comment"]):
            text = it["title"] + " " + it["comment"]
            key = oc["topic"], next((i for i, (_, rx) in enumerate(other) if rx.search(text)), len(other))
        else:
            key = of.get(fn) or (p["prefix"].get(fn.split("_")[0], "inside"), 99)
        out.setdefault(key, []).append(it["title"])
    names = {(t, i): r[0] for t, rows in p["parts"].items() for i, r in enumerate(rows)}
    names |= {(oc["topic"], i): t for i, (t, _) in enumerate(other)} | {(oc["topic"], len(other)): oc["rest"]}
    res: dict[str, list[dict]] = {}
    for (t, i), items in sorted(out.items()):
        title = names.get((t, i), "Everything else")
        res.setdefault(t, []).append(dict(id=re.sub(r"\W+", "_", title.lower()).strip("_"), title=title, items=items, about=p.get("about", {}).get(title, "")))
    return res


def notes() -> list[dict]:
    out = []
    for p in sorted((DIR / "calibrations").glob("*.toml")):
        n = _toml(p)
        n["id"] = p.stem
        out.append(n)
    return sorted(out, key=lambda n: n.get("order", 999))


def on_the_car() -> dict | None:
    """The engine calibration marked Active in docs/APPLIED_MODIFICATIONS.md (the one place that records it)."""
    if not CHANGELOG.is_file():
        return None
    found = None
    for ln in CHANGELOG.read_text().splitlines():
        q = [c.strip() for c in ln.strip().strip("|").split(" | ")]
        if len(q) >= 6 and q[0].isdigit() and "Engine ECU" in q[2] and q[5].startswith("**Active"):
            sha = re.findall(r"SHA-?256[^`]*`([0-9a-f]{8})", q[4], re.I)
            if sha:
                found = dict(sha=sha[-1], since=q[1])
    return found


def _paths() -> list[tuple[str, Path]]:
    out = [("ours", p) for p in sorted((SIMTEC / "custom/out").glob("*.dr"))]
    out += [("gm", p) for p in sorted(definition.SPS.glob("*.dr"))]
    out += [("car", p) for p in sorted((SIMTEC / "backups").glob("*_cal.bin"))]
    return out


def files(d: dict | None = None) -> list[dict]:
    """Every calibration that can be shown, one entry per content (a car backup equal to a build is the same entry)."""
    global _FILES_CACHE
    use_cache = d is None
    if use_cache:
        d = _def_cached()
        paths = _paths()
        with _lock:
            up_key = tuple(sorted(UPLOADS))
        key = (
            tuple((g, str(p), p.stat().st_mtime_ns) for g, p in paths),
            tuple((p.name, p.stat().st_mtime_ns) for p in sorted((DIR / "calibrations").glob("*.toml"))),
            CHANGELOG.stat().st_mtime_ns if CHANGELOG.is_file() else 0,
            up_key,
        )
        if _FILES_CACHE and _FILES_CACHE[0] == key:
            return _FILES_CACHE[1]
    else:
        paths = _paths()
    byhash: dict[str, dict] = {}
    skipped = []
    for group, p in paths:
        try:
            data = read_calibration(p.read_bytes(), d)
        except BadFile as e:
            skipped.append(dict(file=p.name, why=str(e)))
            continue
        sha = hashlib.sha256(data).hexdigest()
        rel = str(p.relative_to(ROOT))
        if sha in byhash:
            byhash[sha]["also"].append(rel)
        else:
            byhash[sha] = dict(sha=sha, group=group, file=p.name, path=rel, also=[], data=data)
    with _lock:
        for sha, e in UPLOADS.items():
            if sha not in byhash:
                byhash[sha] = dict(e, also=[])
    ns = notes()
    car = on_the_car()
    for sha, e in byhash.items():
        note = next((n for n in ns if any(sha.startswith(s) for s in n.get("sha256", []))), None)
        if note:
            e["note"] = note["id"]
            e["name"] = note["name"]
        else:
            e["name"] = Path(e["file"]).stem.replace("SA58300A_custom_", "").replace("_cal", "")
            same = next((n for n in ns if n.get("file") == e["file"]), None)
            if same:  # rebuilt since the notes were written: say so instead of showing them as this file's
                e["rebuilt"] = same["id"]
        e["on_car"] = bool(car and sha.startswith(car["sha"]))
    out = list(byhash.values())
    order = {n["id"]: n.get("order", 999) for n in ns}
    out.sort(key=lambda e: (("ours", "gm", "car", "loaded").index(e["group"]), order.get(e.get("note"), 999), e["file"]))
    res = [dict(e, skipped=skipped) if i == 0 else e for i, e in enumerate(out)]
    if use_cache:
        _FILES_CACHE = (key, res)
    return res


def public(entries: list[dict]) -> dict:
    return dict(files=[{k: v for k, v in e.items() if k not in ("data", "skipped")} for e in entries],
                skipped=entries[0]["skipped"] if entries else [], car=on_the_car())


def upload(name: str, data: bytes) -> dict:
    data = read_calibration(data)
    sha = hashlib.sha256(data).hexdigest()
    with _lock:
        UPLOADS[sha] = dict(sha=sha, group="loaded", file=Path(name).name[:120] or "file", path="", data=data)
        while len(UPLOADS) > 20:
            UPLOADS.pop(next(iter(UPLOADS)))
    return dict(sha=sha)


def file_bytes(sha: str) -> bytes | None:
    return next((e["data"] for e in files() if sha and e["sha"].startswith(sha)), None)


# ---- what is explained --------------------------------------------------------------------------------------------

def setting_items(s: dict) -> list[str]:
    return list(s.get("items", [])) + list(s.get("sport", []))


def explained(ts: list[dict] | None = None) -> dict[str, str]:
    """{item title: 'topic/setting'}"""
    return {i: f"{t['id']}/{s['id']}" for t in (ts or topics()) for s in t["setting"] for i in setting_items(s)}


def state(it: dict, done: dict[str, str]) -> str:
    """plain = explained simply, note = technical note only, else how well we know it (definition.CLARITY)."""
    if it["title"] in done:
        return "plain"
    return "note" if it["clarity"] == "known" else it["clarity"]


def changed_titles(a: bytes, b: bytes, d: dict) -> set[str]:
    """Titles of all items whose values or axes differ."""
    out = set()
    for it in d["items"]:
        sp = [(it["addr"], it["end"])]
        for ax in (it.get("row_axis"), it.get("col_axis")):
            if ax:
                sp.append((ax["addr"], ax["addr"] + ax["n"] * dtypes.width(ax["dtype"]) - 1))
        if any(a[lo - definition.BASE:hi + 1 - definition.BASE] != b[lo - definition.BASE:hi + 1 - definition.BASE]
               for lo, hi in sp):
            out.add(it["title"])
    return out


VERSION_WORDS = re.compile(r"\bv\d+\b|\bversion \d|SA58300A|custom", re.I)


def problems(d: dict | None = None) -> list[str]:
    """Mistakes in the texts. Empty = fine."""
    d = d or definition.load()
    titles = {it["title"]: it for it in d["items"]}
    ts, dr, ns, bad = topics(), drawing(), notes(), []
    tids = {t["id"] for t in ts}
    seen: dict[str, str] = {}
    placed = [x for g in dr["group"] for x in g["topics"]]
    for x in placed:
        if x not in tids:
            bad.append(f"drawing.toml: no topic {x!r}")
    for t in sorted(tids - set(placed)):
        bad.append(f"drawing.toml: topic {t!r} is in no group")
    for x in sorted({x for x in placed if placed.count(x) > 1}):
        bad.append(f"drawing.toml: topic {x!r} is there twice")
    sids = set()
    for t in ts:
        for k in ("title", "short", "text"):
            if not t.get(k):
                bad.append(f"{t['id']}: {k} is missing")
        for s in t["setting"]:
            w = f"{t['id']}/{s.get('id')}"
            if w in sids:
                bad.append(f"{w}: used twice")
            sids.add(w)
            for k in ("id", "title", "text", "items", "sure"):
                if not s.get(k):
                    bad.append(f"{w}: {k} is missing")
            if s.get("sure") not in SURE:
                bad.append(f"{w}: sure must be one of {', '.join(SURE)}")
            if s.get("labels") and len(s["labels"]) != len(s["items"]):
                bad.append(f"{w}: {len(s['labels'])} labels for {len(s['items'])} items")
            if s.get("sport") and len(s["sport"]) != len(s["items"]):
                bad.append(f"{w}: sport must list the same settings as items, in the same order")
            for i in setting_items(s) + [s["travel"][k] for k in ("zero_item", "full_item") if s.get("travel")]:
                if i not in titles:
                    bad.append(f"{w}: no item {i!r} in the map pack")
            for i in setting_items(s):
                if i in seen and seen[i] != w:
                    bad.append(f"{w}: {i} is already explained in {seen[i]}")
                seen[i] = w
        text = json.dumps(t, ensure_ascii=False)
        m = VERSION_WORDS.search(text)
        if m:
            bad.append(f"{t['id']}: mentions {m.group(0)!r}; what a version did belongs in explain/calibrations/")
    bad += _problems_around(d, ts, titles, tids, sids)
    nids = {n["id"] for n in ns}
    for n in ns:
        for k in ("name", "sha256", "title", "status"):
            if not n.get(k):
                bad.append(f"calibrations/{n['id']}: {k} is missing")
        if n.get("based_on") and n["based_on"] not in nids:
            bad.append(f"calibrations/{n['id']}: based_on {n['based_on']!r} does not exist")
        if n.get("near") and n["near"] not in nids:
            bad.append(f"calibrations/{n['id']}: near {n['near']!r} does not exist")
        for k in n.get("why", {}):
            if k not in sids:
                bad.append(f"calibrations/{n['id']}: why for {k!r}, which is not a setting")
    bad += programs.problems(tids, sids)
    return bad


def _scene_kinds() -> set[str]:
    return {k for f in (Path(__file__).parent / "web").glob("scenes*.js") for k in re.findall(r"^SCENE\.(\w+) =", f.read_text(), re.M)}


def _item_names(x) -> set[str]:
    """Every calibration item named anywhere in a [scene]."""
    if isinstance(x, dict):
        return set().union(*map(_item_names, x.values()))
    if isinstance(x, list):
        return set().union(*map(_item_names, x))
    return {x.lstrip("-")} if isinstance(x, str) and re.fullmatch(r"-?[cm]_\w+", x) else set()


def _problems_around(d: dict, ts: list[dict], titles: dict, tids: set, sids: set) -> list[str]:
    """Pictures, tappable words, links and the places for everything that isn't explained."""
    bad = []
    ok = lambda to: to in tids or to in sids  # noqa: E731
    for t in ts:
        for q in t.get("picture", []):
            if not (DIR / "img" / q["file"]).is_file():
                bad.append(f"{t['id']}: no picture {q['file']!r} in img/")
        sc = t.get("scene", {})
        if sc and sc.get("kind") not in _scene_kinds():
            bad.append(f"{t['id']}: no drawing of kind {sc.get('kind')!r} in web/scenes*.js")
        for i in _item_names(sc):
            if i not in titles:
                bad.append(f"{t['id']}: the drawing uses {i!r}, which isn't in the map pack")
        for b in sc.get("band", []) + sc.get("parts", []):
            if b.get("to") and not ok(b["to"]):
                bad.append(f"{t['id']}: the drawing links to {b['to']!r}, which doesn't exist")
    seen = set()
    for w in words():
        for x in w["is"]:
            if x.lower() in seen:
                bad.append(f"words.toml: {x!r} is there twice")
            seen.add(x.lower())
        if w.get("to") and not ok(w["to"]):
            bad.append(f"words.toml: {w['is'][0]!r} links to {w['to']!r}, which doesn't exist")
        if VERSION_WORDS.search(w["means"]):
            bad.append(f"words.toml: {w['is'][0]!r} mentions a version")
    pairs = set()
    for k in links():
        a, b = k["between"]
        for x in (a, b):
            if x not in sids:
                bad.append(f"links.toml: {x!r} is not a setting")
        if frozenset((a, b)) in pairs or a == b:
            bad.append(f"links.toml: {a} and {b} are linked twice")
        pairs.add(frozenset((a, b)))
    p = _toml(DIR / "parts.toml")
    fns = {fn_name(r) for it in d["items"] for r in it["readers"]} | {"-"}
    named = [f for rows in p["parts"].values() for r in rows for f in r[1:]]
    for f in named:
        if f not in fns:
            bad.append(f"parts.toml: no function {f!r} reads any value")
        if named.count(f) > 1:
            bad.append(f"parts.toml: {f!r} is there twice")
    about, heads = p.get("about", {}), {x["title"] for ps in places(d, ts).values() for x in ps}
    bad += [f"parts.toml: no sentence under [about] for {x!r}" for x in sorted(heads - set(about))]
    bad += [f"parts.toml: [about] has {x!r}, which isn't a group" for x in sorted(set(about) - heads)]
    bad += [f"parts.toml: {k!r} mentions a version" for k, v in about.items() if VERSION_WORDS.search(v)]
    bad += [f"parts.toml: {k!r} uses {i!r}, which isn't in the map pack" for k, v in about.items() for i in re.findall(r"\{(\w+)\}", v) if i not in titles]
    for t in [*p["parts"], *p["prefix"].values(), p["other_cars"]["topic"]]:
        if t not in tids:
            bad.append(f"parts.toml: no topic {t!r}")
    return bad


def reason(note: dict, w: str, items: list[str], ns: dict[str, dict], data: dict[str, bytes], d: dict) -> dict | None:
    """Why this calibration has these values: its own note, or that of the nearest ancestor with the same values.

    The page shows the same one first (web/explain.js, whyBox())."""
    n = note
    while n:
        if n["id"] != note["id"] and (n["id"] not in data or changed_titles(data[n["id"]], data[note["id"]], d) & set(items)):
            return None
        if w in n.get("why", {}):
            return dict(n["why"][w], id=n["id"])
        n = ns.get(n.get("based_on"))
    return None


def missing_reasons(d: dict) -> list[str]:
    """Settings that a calibration changed against the one it is based on, without a reason in its notes."""
    ns = {n["id"]: n for n in notes()}
    data = {e["note"]: e["data"] for e in files(d) if e.get("note")}
    out = []
    for n in ns.values():
        if n.get("based_on") in data and n["id"] in data:
            ch = changed_titles(data[n["based_on"]], data[n["id"]], d)
            for t in topics():
                for s in t["setting"]:
                    w = f"{t['id']}/{s['id']}"
                    if ch & set(setting_items(s)) and w not in n.get("why", {}) and w != "safety_check/checksums":
                        out.append(f"{n['id']}: {w}")
    return out


def coverage(d: dict | None = None) -> dict:
    d = d or definition.load()
    done = explained()
    count = {"plain": 0, "note": 0, "partly": 0, "unclear": 0, "unused": 0}
    for it in d["items"]:
        count[state(it, done)] += 1
    stock = (definition.SPS / "SA58300A.dr").read_bytes()
    ours: dict[str, list[str]] = {}
    for e in files(d):
        if e["group"] == "ours":
            for t in changed_titles(stock, e["data"], d):
                if t not in done:
                    ours.setdefault(t, []).append(e["name"])
    return dict(count=count, changed_unexplained=ours, no_reason=missing_reasons(d))


# ---- questions ----------------------------------------------------------------------------------------------------

def questions() -> list[dict]:
    try:
        return json.loads(QUESTIONS.read_text())
    except FileNotFoundError:
        return []


def _save_questions(qs: list[dict]):
    tmp = QUESTIONS.with_suffix(".tmp")
    tmp.write_text(json.dumps(qs, indent=1, ensure_ascii=False) + "\n")
    os.replace(tmp, QUESTIONS)


def ask(where: str, title: str, text: str, a: str = "", b: str = "") -> dict:
    with _lock:
        qs = questions()
        q = dict(id=max([x["id"] for x in qs], default=0) + 1, when=time.strftime("%Y-%m-%d %H:%M"),
                 where=str(where)[:200], title=str(title)[:200], a=str(a)[:80], b=str(b)[:80],
                 text=str(text).strip()[:2000], answer="")
        qs.append(q)
        _save_questions(qs)
        return q


def remove_question(qid: int) -> bool:
    with _lock:
        qs = questions()
        left = [q for q in qs if q["id"] != qid]
        if len(left) == len(qs):
            return False
        _save_questions(left)
        return True


def bundle() -> dict:
    ts = topics()
    return dict(topics=ts, drawing=drawing(), notes=notes(), questions=questions(), words=words(), links=links(),
                places=places(_def_cached(), ts), programs=programs.load())


def cli(_a=None) -> int:
    d = definition.load()
    bad = problems(d)
    print("\n".join(bad) if bad else "texts OK")
    cov = coverage(d)
    c = cov["count"]
    print(f"{sum(c.values())} settings: {c['plain']} explained simply, {c['note']} technical note only, "
          f"{c['partly']} partly clear, {c['unclear']} unclear, {c['unused']} not used by the ECU")
    progs = programs.load()
    if progs["versions"]:
        print(f"{len(progs['versions'])} ECU programs ({', '.join(v['short'] for v in progs['versions'])}): "
              f"{len(progs['features'])} program changes explained")
    for t, v in sorted(cov["changed_unexplained"].items()):
        print(f"  changed but not explained: {t} ({', '.join(v)})")
    for x in cov["no_reason"]:
        print(f"  changed without a reason in calibrations/{x}")
    return 1 if bad else 0
