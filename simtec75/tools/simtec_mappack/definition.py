"""Build the Simtec 75 (O758301C) map definition: every calibration item with its layout, name, axes, units and flags.

Sources, all in the repo:
  ecu/simtec75/re/cal_map.tsv     structure of the calibration (scripts/build_cal_map.py)
  ecu/simtec75/re/symbols/*.tsv   names, comments and confidence (map names on the descriptor, cal names on the address)
  ecu/simtec75/re/functions.tsv   reader function names -> subsystem
  ecu/simtec75/re/decomp/*.c      axis input variables (inputs.py)
  tools/simtec_mappack/units.py   physical units
  ecu/simtec75/custom/build.py    Level-3 watchdog Q/A ranges (do not edit)
  ecu/simtec75/sps/*.dr           the other O7583 calibrations, for the "differs in" column

The definition is the single source for every front end (XDF, browser viewer, diff report). It describes the file
layout only; addresses are physical (0x70000 = file offset 0).
"""
from __future__ import annotations

import collections
import hashlib
import json
import re
import struct
from pathlib import Path

from . import inputs, units

def _find_roots() -> tuple[Path, Path]:
    p = Path(__file__).parent
    for anc in (p, *p.parents):
        if (anc / "ecu/simtec75/sps").is_dir():
            return anc, anc / "ecu/simtec75"
        if (anc / "simtec75/sps").is_dir():
            return anc, anc / "simtec75"
    simtec = Path(__file__).resolve().parents[2]
    return simtec.parent, simtec


ROOT, SIMTEC = _find_roots()
RE = SIMTEC / "re"
SPS = SIMTEC / "sps"
OUT_DIR = SIMTEC / "mappack"
CUSTOM = SIMTEC / "custom"
DEF_PATH = OUT_DIR / "simtec75_O7583.json"
BASE = 0x70000
CAL_LEN = 0xEFF0

# The O7583 calibrations share one layout. Z16XER: SA (this car), SD, VA, VD, VF, XA. WA is the Z18XER (compare only).
VARIANTS = {
    "SA": "SA58300A.dr", "SD": "SD58300A.dr", "VA": "VA58301A.dr", "VD": "VD58301A.dr",
    "VF": "VF58301A.dr", "XA": "XA58301A.dr", "WA": "WA58300A.dr",
}
Z16 = ("SD", "VA", "VD", "VF", "XA")

CRC_RANGES = ((0x70000, 0x73ADF), (0x74000, 0x7E9BD))
L2_RANGES = ((0x73A00, 0x73ADD), (0x7E5EE, 0x7E9BB))

CATEGORY = {
    "tq": "Torque", "thr": "Throttle", "idle": "Idle", "air": "Air charge / load", "fuel": "Fuel", "inj": "Fuel",
    "lam": "Lambda", "ign": "Ignition", "knk": "Knock", "cam": "Cam / VVT", "cool": "Cooling / fan",
    "ac": "A/C", "cat": "Catalyst", "catstart": "Catalyst", "evap": "Evap", "misf": "Misfire",
    "mon": "Level-2 monitor", "sys": "System", "sens": "Sensors", "drv": "Drivetrain", "eng": "Engine state",
    "cru": "Cruise", "obd": "OBD / DTC", "diag": "Diagnostics", "imm": "Immobiliser", "can": "CAN", "io": "I/O",
    "nvm": "NVM", "crk": "Crank / cam sync", "ccp": "CCP", "lib": "Library", "data": "System",
}
CAT_UNKNOWN = "Unknown subsystem"
CAT_HEADER = "Header and checksums"
CAT_UNIDENT = "Not used by the ECU"
CAT_L3 = "DO NOT EDIT: watchdog Q/A"

# How well an item is understood. Shown the same way in every front end. In a symbol comment, `inferred: ...` says which
# part is concluded but not proven, `unknown: ...` what nobody has found out, and `[unused]` that no code reads it.
CLARITY = {
    "known": "Known: the program code proves it",
    "partly": "Partly clear: the role is known, a detail is not proven",
    "unclear": "UNCLEAR: we don't know well enough what it does",
    "unused": "Not used: nothing in the ECU program reads it",
}
OPEN_MARK = re.compile(r"\b(inferred|unknown):\s*", re.I)
CORRECTS = re.compile(r"^CORRECTS .*?(?:\.tsv|the cal TSVs|the map pack)[^:]{0,40}: *")

GEAR_INPUTS = {0xCBC5, 0xCBC2, 0xCBC3}


def _hex(a):
    return f"{a:05x}"


def split_comment(com: str) -> tuple[str, list[str], bool]:
    """(meaning, what is still open, unused) from a symbol comment."""
    unused = "[unused]" in com
    com = CORRECTS.sub("", com.replace("[unused]", "")).strip()
    parts = OPEN_MARK.split(com)
    found = {"unknown": [], "inferred": []}
    for k, v in zip(parts[1::2], parts[2::2]):
        v = v.strip(" ;|.")
        if v:
            found[k.lower()].append(v)
    return parts[0].strip(" ;|"), [f"Not known: {v}" for v in found["unknown"]] + \
        [f"Not proven: {v}" for v in found["inferred"]], unused


def clarity(it: dict, ram_conf: dict[int, str]):
    """Set it["clarity"] and it["open"], and take the markers out of the comment."""
    if it["src_kind"] in ("header", "checksum") and it["conf"] == "none":
        it.update(clarity="known", open=[])
        return
    it["comment"], todo, unused = split_comment(it["comment"])
    no_text = not todo
    for key, what in (("row_axis", "rows"), ("col_axis", "columns")):
        ax = it.get(key)
        if not ax:
            continue
        base = ax["input"].split("~")[0]
        if ax["input"] == "?":
            todo.append(f"Not known: which signal picks the {what}")
        elif base.startswith("0x") and ram_conf.get(int(base, 16), "low") == "low":
            ax["unsure"] = True
            todo.append(f"Not proven: what the signal {ax.get('input_name') or ax['input']} (picks the {what}) means")
    if unused:
        c = "unused"
        it.update(readers=[], category=CAT_UNIDENT)
    elif it["conf"] in ("none", "low") or not it["comment"]:
        c = "unclear"
    elif it["conf"] != "high" or todo:
        c = "partly"
    else:
        c = "known"
    if no_text and c == "unclear":
        todo.insert(0, "Not known: what it does; the name is only a guess" if it.get("name") else
                    "Not known: what it does. Only the function that reads it is known")
    elif no_text and c == "partly" and it["conf"] != "high":
        todo.insert(0, "Not proven: the role was read from the code, but not every detail was checked")
    it.update(clarity=c, open=[] if c == "unused" else todo)


def load_symbols():
    """{addr: (name, comment, confidence)} for map/cal symbols and for RAM. Later files win."""
    cal, ram = {}, {}
    for f in sorted((RE / "symbols").glob("*.tsv")):
        if "15_boot" in f.name:
            continue
        for ln in f.read_text().splitlines():
            q = ln.split("\t")
            if len(q) < 3 or q[0] not in ("map", "cal", "ram"):
                continue
            try:
                a = int(q[1], 16)
            except ValueError:
                continue
            com = q[3] if len(q) > 3 else ""
            conf = q[4].strip() if len(q) > 4 and q[4].strip() else "low"
            if q[0] == "ram":
                ram[a] = (q[2], com, conf)
            else:
                cal[a] = (q[2], com, conf)
    return cal, ram


def load_functions():
    out = {}
    for ln in (RE / "functions.tsv").read_text().splitlines()[1:]:
        q = ln.split("\t")
        out[q[0].lower().lstrip("0") or "0"] = q[1]
    return out


def read_cal_map():
    rows = []
    for ln in (RE / "cal_map.tsv").read_text().splitlines()[1:]:
        q = ln.split("\t")
        q += [""] * (8 - len(q))
        rows.append(dict(start=int(q[0], 16), end=int(q[1], 16), kind=q[2], desc=q[3], lib=q[4], dims=q[5],
                         readers=[r for r in q[6].split(",") if r], note=q[7]))
    return rows


def read_fixes():
    """{addr: {field: value}} from cal_fixes.tsv: checked by hand, wins over cal_map.tsv and inputs.py."""
    out = collections.defaultdict(dict)
    for ln in (RE / "cal_fixes.tsv").read_text().splitlines():
        if ln.strip() and not ln.startswith("#"):
            a, field, value = ln.split("\t")[:3]
            out[int(a, 16)][field] = value
    return out


DIM2 = re.compile(r"^(\d+)x(\d+) (u8|u16)(\??) \((.*)\)")
DIM1 = re.compile(r"^(\d+) (u8|u16)(\??)(?: \((.*)\))?$")  # no brackets: the code sets no axis of its own
AXSPEC = re.compile(r"(x|y|A|B) (?:(u8|u16) )?@([0-9a-f]{5})(?: = (\S+?))?(?=,|$)")


def _equation_ok(eq):
    return eq and eq != "X"


def build(cal: bytes | None = None) -> dict:
    cal = cal or (SPS / VARIANTS["SA"]).read_bytes()
    variants = {k: (SPS / f).read_bytes() for k, f in VARIANTS.items()}
    syms, ram = load_symbols()
    fnames = load_functions()
    desc_inputs, split_inputs = inputs.scan()
    rows, fixes = read_cal_map(), read_fixes()
    for r in rows:
        v = fixes.get(r["start"], {}).get("readers") if r["kind"] != "axis" else None
        if v:
            r["readers"] = [] if v == "-" else v.split(",")
    from ecu_simtec75_custom_build import L3_FORBIDDEN_RANGES  # noqa: E402  (see _import_build below)

    axis_rows = {r["start"]: r for r in rows if r["kind"] == "axis"}

    def fn(entry):
        e = entry.replace("(direct)", "").lower().lstrip("0")
        return fnames.get(e, f"FUN_{entry[:6]}")

    def readers_of(r):
        out = []
        for e in r["readers"]:
            if not re.match(r"^[0-9a-f]{6}", e):
                out.append(e)
                continue
            direct = "(direct)" in e
            out.append(f"{fn(e)} ({e[:6]}{', direct' if direct else ''})")
        return list(dict.fromkeys(out))

    def main_input(srcs):
        """The signal most callers look up; a fixed value (start-up defaults pass 0xFF) only if no caller has a signal."""
        srcs = [s for s in srcs if s]
        c = collections.Counter([s for s in srcs if s[0] not in "#?"] or srcs)
        return c.most_common(1)[0][0] if c else None

    def subsystem(r):
        c = collections.Counter()
        for e in r["readers"]:
            if not re.match(r"^[0-9a-f]{6}", e):
                if e.startswith("obd_"):
                    c["obd"] += 1
                continue
            n = fn(e)
            m = re.match(r"^([a-z]+)_", n)
            if m and not n.startswith("FUN_"):
                c[m.group(1)] += 1
        return c.most_common(1)[0][0] if c else "?"

    def axis(addr, w, src, role):
        n = cal[addr - BASE] if w == "u8" else struct.unpack_from("<H", cal, addr - BASE)[0]
        a = dict(count_addr=addr, addr=addr + (1 if w == "u8" else 2), dtype=w, n=n, input=src or "?",
                 role=role)
        u = units.axis_unit(src)
        base = (src or "").split("~")[0]
        if base.startswith("0x") and int(base, 16) in ram:
            a["input_name"] = ram[int(base, 16)][0]
        if u:
            a.update(label=u[0], unit=u[1], eq=u[2], unit_src=u[3])
        elif units.axis_label(src):
            lab = units.axis_label(src)
            a.update(label=lab[0], unit="raw", eq="X", unit_src=lab[1])
        else:
            a.update(label=a.get("input_name") or (src if src and src != "?" else "axis"), unit="raw", eq="X")
        return a

    items = []
    axis_users = collections.defaultdict(list)

    def name_for(r):
        """(name, comment, confidence) from the descriptor(s) or the start address; data names end in _data."""
        for d in [x for x in r["desc"].split(",") if x and not x.startswith("ptr@")]:
            v = syms.get(int(d, 16))
            if v:
                return v
        for d in [x for x in r["desc"].split(",") if x.startswith("ptr@")]:
            v = syms.get(int(d[4:], 16))
            if v:
                return v
        v = syms.get(r["start"])
        if v:
            n = v[0][:-5] if v[0].endswith("_data") else v[0]
            return (n, v[1], v[2])
        return None

    for r in rows:
        k = r["kind"]
        fix = fixes.get(r["start"], {})
        if k in ("axis", "filler") or (k in ("map1d", "map2d") and "drop" in fix):
            continue
        it = dict(id=_hex(r["start"]), addr=r["start"], end=r["end"], size=r["end"] - r["start"] + 1, src_kind=k,
                  readers=readers_of(r), notes=r["note"], descriptor=r["desc"], lib=r["lib"])
        nm = name_for(r)
        if nm:
            it.update(name=nm[0], comment=nm[1], conf=nm[2])
        else:
            it.update(name=None, comment="", conf="none")
        sub = subsystem(r)
        it["subsystem"] = sub
        it["category"] = CATEGORY.get(sub, CAT_UNKNOWN)
        flags = []
        if k in ("map1d", "map2d"):
            m2, m1 = DIM2.match(r["dims"]), DIM1.match(r["dims"])
            m = m2 or m1
            if not m:
                it.update(kind="array", dtype="u8", rows=1, cols=it["size"])
                flags.append("layout-unparsed")
            else:
                if m2:
                    nr, nc, w, guess, spec = int(m.group(1)), int(m.group(2)), m.group(3), m.group(4), m.group(5)
                else:
                    nr, nc, w, guess, spec = int(m.group(1)), 1, m.group(2), m.group(3), m.group(4) or ""
                if guess:
                    flags.append("width-guessed")
                specs = AXSPEC.findall(spec)
                ins_desc = desc_inputs.get(int(r["desc"], 16)) if re.fullmatch(r"[0-9a-f]{5}", r["desc"] or "") else None
                axes = []
                for role, aw, aaddr, asrc in specs:
                    aaddr = int(aaddr, 16)
                    if not aw:
                        ar = axis_rows.get(aaddr)
                        aw = ar["dims"].split()[1] if ar and len(ar["dims"].split()) > 1 else "u8"
                    src = None
                    fixed = fix.get("rows" if m2 and role in ("x", "A") else "cols")
                    if fixed:
                        src = fixed
                    elif asrc and asrc.startswith("0x"):
                        src = asrc
                    elif asrc == "rpm":
                        src = "rpm"
                    elif ins_desc:
                        srcs = [x[1] if role == "x" else x[2] for x in ins_desc]
                        src = main_input(srcs)
                    elif aaddr in split_inputs:
                        srcs = [x[1] for x in split_inputs[aaddr]]
                        src = main_input(srcs)
                    ax = axis(aaddr, aw, src, role)
                    if src == "rpm":
                        ax.update(label="rpm", unit="rpm", eq="X", unit_src="VVT table: B axis = rpm (notes/14)")
                    axes.append(ax)
                    axis_users[aaddr].append(it["id"])
                # Simtec stores data[row = x/A index][col = y/B index]
                it.update(kind="map2d" if m2 else "map1d", dtype=w, rows=nr, cols=nc,
                          row_axis=axes[0] if axes else None, col_axis=axes[1] if len(axes) > 1 else None)
                if m1:  # show 1D maps as one row with the breakpoints across
                    it.update(rows=1, cols=nr, col_axis=it.pop("row_axis"), row_axis=None)
                    if not axes:
                        it.update(kind="array")
                expect = nr * nc * (2 if w == "u16" else 1)
                if expect != it["size"]:
                    flags.append(f"size-mismatch({expect}!={it['size']})")
                if "step" in (r["note"] + r["lib"]):
                    flags.append("step")
                for ax in axes:
                    b = ax["input"].split("~")[0]
                    if b.startswith("0x") and int(b, 16) in GEAR_INPUTS:
                        flags.append("gear-axis")
        elif k == "scalar":
            w = r["dims"] if r["dims"] in ("u8", "u16") else "u8"
            it.update(kind="scalar", dtype=w, rows=1, cols=1)
        elif k == "checksum" or k == "header":
            it.update(kind="array", dtype="u8", rows=1, cols=it["size"], category=CAT_HEADER)
            flags.append(k)
        else:  # table, ptrtarget, map?, unknown
            w = "u16" if r["dims"].startswith("u16") and it["size"] % 2 == 0 else "u8"
            n = it["size"] // (2 if w == "u16" else 1)
            cols = n
            if n > 32:
                cols = next((c for c in (16, 20, 10, 8, 12, 24, 32) if n % c == 0), n)
            it.update(kind="array", dtype=w, rows=n // cols, cols=cols)
            if k == "unknown" and not r["readers"]:
                it["category"] = CAT_UNIDENT
            flags.append("extent-guessed" if k != "table" or "guessed" in r["note"] else "indexed")
            if r["dims"] == "40 bytes":
                it["category"] = "OBD / DTC"
        # value units
        u = None
        if it.get("name") in units.NAME_UNITS:
            u = units.NAME_UNITS[it["name"]]
        elif it.get("comment"):
            for pat, unit, eq in units.COMMENT_UNITS:
                if re.search(pat, it["comment"]):
                    u = (unit, eq, "symbol comment")
                    break
        if u:
            it.update(unit=u[0], eq=u[1], unit_src=u[2])
        else:
            it.update(unit="raw", eq="X")
        # safety flags
        a, b = it["addr"], it["end"]
        for lo, hi, why in L3_FORBIDDEN_RANGES:
            if a <= hi and lo <= b:
                flags.append("level3-qa")
                it["category"] = CAT_L3
                it.setdefault("l3", why)
        if any(a <= hi and lo <= b for lo, hi in L2_RANGES):
            flags.append("level2-sum")
        if not any(lo <= a and b <= hi for lo, hi in CRC_RANGES):
            flags.append("outside-crc")
        it["flags"] = sorted(set(flags))
        items.append(it)

    # cal_map.tsv keeps a table/pointer-target row whole even where a higher-priority row owns some of its bytes:
    # clip arrays to the next item so every byte belongs to one item
    items.sort(key=lambda i: (i["addr"], i["kind"] != "scalar", -i["size"]))
    merged, by_addr = [], {}
    for it in items:  # two indexed tables at one address (read as bytes and as words): keep one, merge readers
        prev = by_addr.get(it["addr"])
        if it["kind"] == "array" and prev is not None and prev["kind"] == "array":
            prev["readers"] = list(dict.fromkeys(prev["readers"] + it["readers"]))
            if it.get("name") and not prev.get("name"):
                prev.update(name=it["name"], comment=it["comment"], conf=it["conf"])
            continue
        by_addr.setdefault(it["addr"], it)
        merged.append(it)
    items[:] = merged
    for k, it in enumerate(items[:-1]):
        nxt = next((j for j in items[k + 1:] if j["addr"] > it["addr"]), None)
        if it["kind"] == "array" and nxt and nxt["addr"] <= it["end"]:
            it["end"] = nxt["addr"] - 1
            it["size"] = it["end"] - it["addr"] + 1
            w = 2 if it["dtype"] == "u16" else 1
            if it["size"] % w:
                it["dtype"], w = "u8", 1
            it["rows"], it["cols"] = 1, it["size"] // w
            if "clipped" not in it["flags"]:
                it["flags"].append("clipped")

    # axes shared between maps, and Level-3 axes
    for it in items:
        for key in ("row_axis", "col_axis"):
            ax = it.get(key)
            if not ax:
                continue
            users = sorted(set(axis_users[ax["count_addr"]]) - {it["id"]})
            if users:
                ax["shared_with"] = users
            span = (ax["count_addr"], ax["addr"] + ax["n"] * (2 if ax["dtype"] == "u16" else 1) - 1)
            for lo, hi, why in L3_FORBIDDEN_RANGES:
                if span[0] <= hi and lo <= span[1]:
                    ax["level3"] = why
                    if "level3-qa" not in it["flags"]:
                        it["flags"].append("level3-axis")

    # which other calibrations hold different bytes for this item (data or axes)
    for it in items:
        spans = [(it["addr"], it["end"])]
        for key in ("row_axis", "col_axis"):
            ax = it.get(key)
            if ax:
                spans.append((ax["count_addr"], ax["addr"] + ax["n"] * (2 if ax["dtype"] == "u16" else 1) - 1))
        diff = []
        for v in VARIANTS:
            if v == "SA":
                continue
            blob = variants[v]
            if any(blob[s - BASE:e - BASE + 1] != cal[s - BASE:e - BASE + 1] for s, e in spans):
                diff.append(v)
        it["differs"] = diff
        if any(v in Z16 for v in diff):
            it["flags"].append("z16-variants-differ")
        elif diff == ["WA"]:
            it["flags"].append("z18-only-differs")

    # [bytes] in the comment: the item is separate bytes, although some code reads or copies it as a word
    for it in items:
        if "[bytes]" in (it.get("comment") or "") and it["kind"] == "array":
            it["comment"] = it["comment"].replace("[bytes]", "").strip()
            it.update(dtype="u8", rows=1, cols=it["size"])

    # signed data: the symbol comment carries [s8] / [s16] (established from the code, e.g. signed compares)
    for it in items:
        m = re.search(r"\[(s8|s16)\]", it.get("comment") or "")
        if m and it["dtype"] in ("u8", "u16") and it["dtype"][1:] == m.group(1)[1:]:
            it["dtype"] = m.group(1)

    ram_conf = {a: v[2] for a, v in ram.items()}
    for it in items:
        clarity(it, ram_conf)

    # titles (unique; TunerPro lists them alphabetically inside each category)
    for it in items:
        if not it.get("name") and it.get("src_kind") in ("header", "checksum"):
            m = re.search(r"name=(\w+)", it["notes"])
            label = m.group(1) if m else re.sub(r"[^a-z0-9]+", "_", it["notes"].lower())[:28].strip("_")
            it["title"] = f"{it['src_kind']}_{label} @{it['addr']:05X}"
            continue
        if it.get("name"):
            it["title"] = it["name"]
        else:
            dims = f"{it['rows']}x{it['cols']}" if it["kind"] == "map2d" else (
                f"{it['cols']}" if it["kind"] == "map1d" else it["dtype"])
            # no meaning yet: label with the function that reads it, which is fact, not a guess
            rd = [r.split(" (")[0] for r in it["readers"]]
            who = (rd[0] + (f"+{len(rd) - 1}" if len(rd) > 1 else "")) if rd else it["subsystem"]
            it["title"] = f"? {who} {it['kind']} {dims} @{it['addr']:05X}"

    seen = collections.Counter()
    for it in items:
        seen[it["id"]] += 1
        if seen[it["id"]] > 1:
            it["id"] += f"_{it['dtype']}"
    tcount = collections.Counter(it["title"] for it in items)
    for it in items:
        if tcount[it["title"]] > 1:
            it["title"] += f" @{it['addr']:05X}" + ("" if it["kind"] != "scalar" else f" {it['dtype']}")
    cats = sorted({it["category"] for it in items})
    return dict(
        format="ehuconnect-simtec-mappack/1",
        program="O758301C", calibration="SA58300A", layout="O7583",
        base=BASE, length=CAL_LEN,
        note="Generated by `python3 -m tools.simtec_mappack build` from ecu/simtec75/re. Do not edit by hand.",
        variants=list(VARIANTS), z16=list(Z16),
        crc_ranges=CRC_RANGES, l2_ranges=L2_RANGES,
        level3=[dict(lo=lo, hi=hi, why=w) for lo, hi, w in L3_FORBIDDEN_RANGES],
        categories=cats, items=items,
    )


def _import_build():
    """Make ecu/simtec75/custom/build.py importable as ecu_simtec75_custom_build (it is a script, not a package)."""
    import importlib.util
    import sys
    if "ecu_simtec75_custom_build" in sys.modules:
        return
    spec = importlib.util.spec_from_file_location("ecu_simtec75_custom_build", CUSTOM / "build.py")
    mod = importlib.util.module_from_spec(spec)
    sys.modules["ecu_simtec75_custom_build"] = mod
    spec.loader.exec_module(mod)


_import_build()


def load(path: Path = DEF_PATH) -> dict:
    return json.loads(path.read_text())


def save(d: dict, path: Path = DEF_PATH):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(d, indent=1, ensure_ascii=False) + "\n")


def uid(it) -> int:
    """Stable 16-bit-ish TunerPro unique id from the address and kind."""
    h = hashlib.sha1(f"{it['addr']:x}:{it['kind']}:{it['dtype']}".encode()).hexdigest()
    return int(h[:5], 16)
