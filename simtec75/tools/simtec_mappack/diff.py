"""Compare two calibrations item by item, flag risky edits, and fix checksums.

    python3 -m tools.simtec_mappack diff stock.dr edited.bin [--md report.md] [--stubs]
    python3 -m tools.simtec_mappack check edited.bin [--fix [--out fixed.dr]]

`diff` names every changed item from the definition and warns about:
  - Level-3 watchdog Q/A data (an error: the ECU resets),
  - bytes that belong to no known item, unidentified items and low-confidence names,
  - gear-indexed maps (owner rule: one behaviour in every gear),
  - shared axes (the change reaches every map that uses the axis),
  - new values that equal the Z18XER (WA) value but no Z16XER value (never copy Z18XER values),
  - the Level-2 monitor checksum area and header/checksum bytes.
`--stubs` prints CalPatcher calls for ecu/simtec75/custom/build.py, so the change can be recorded with its reason.
"""
from __future__ import annotations

import bisect
from dataclasses import dataclass, field
from pathlib import Path

try:
    from tools import simtec_cks
except ImportError:
    from simtec75.tools import simtec_cks

from . import definition, dtypes

BASE = definition.BASE


def load_bin(path: Path) -> bytes:
    b = Path(path).read_bytes()
    if len(b) == definition.CAL_LEN + 4:  # simtec_flash backup: calibration + 4-byte start marker at 0x7EFF0
        b = b[:definition.CAL_LEN]
    if len(b) != definition.CAL_LEN:
        raise SystemExit(f"{path}: {len(b)} bytes, expected {definition.CAL_LEN} (0x{definition.CAL_LEN:X})")
    return b


@dataclass
class Span:
    lo: int
    hi: int
    item: dict
    part: str  # "data", "row axis", "col axis", "axis count"


@dataclass
class Change:
    item: dict | None
    part: str
    addrs: list[int] = field(default_factory=list)


def spans(d: dict) -> list[Span]:
    out = []
    for it in d["items"]:
        out.append(Span(it["addr"], it["end"], it, "data"))
        for key, part in (("row_axis", "row axis"), ("col_axis", "col axis")):
            ax = it.get(key)
            if ax:
                w = dtypes.width(ax["dtype"])
                out.append(Span(ax["count_addr"], ax["addr"] - 1, it, "axis count"))
                out.append(Span(ax["addr"], ax["addr"] + ax["n"] * w - 1, it, part))
    out.sort(key=lambda s: (s.lo, s.part != "data"))
    return out


def locate(sp: list[Span], addr: int) -> list[Span]:
    los = [s.lo for s in sp]
    i = bisect.bisect_right(los, addr)
    hits, j = [], i - 1
    while j >= 0 and j > i - 400:
        if sp[j].lo <= addr <= sp[j].hi:
            hits.append(sp[j])
        j -= 1
    return hits


def _cells(blob: bytes, it: dict) -> list[int]:
    return dtypes.read(blob, it["addr"] - BASE, it["dtype"], it["rows"] * it["cols"])


def _axis(blob: bytes, ax: dict) -> list[int]:
    return dtypes.read(blob, ax["addr"] - BASE, ax["dtype"], ax["n"])


def _fmt(eq: str, raw: int) -> str:
    if eq == "X":
        return str(raw)
    v = eval(eq.replace("X", f"({raw})"), {"__builtins__": {}})
    return f"{v:.2f}".rstrip("0").rstrip(".")


def diff(a: bytes, b: bytes, d: dict | None = None, variants: dict | None = None) -> dict:
    d = d or definition.load()
    sp = spans(d)
    if variants is None:
        variants = {k: (definition.SPS / f).read_bytes() for k, f in definition.VARIANTS.items()}
    changes: dict[tuple, Change] = {}
    for i in range(len(a)):
        if a[i] == b[i]:
            continue
        addr = BASE + i
        hits = locate(sp, addr)
        if not hits:
            key = ("unknown", addr & ~0xF)
            changes.setdefault(key, Change(None, "no known item")).addrs.append(addr)
            continue
        for h in hits:
            key = (h.item["id"], h.part)
            changes.setdefault(key, Change(h.item, h.part)).addrs.append(addr)
    report = dict(items=[], errors=[], warnings=[], notes=[], bytes=sum(1 for i in range(len(a)) if a[i] != b[i]))
    for (iid, part), ch in sorted(changes.items(), key=lambda kv: kv[1].addrs[0]):
        it = ch.item
        if it is None:
            rng = f"0x{ch.addrs[0]:05X}-0x{ch.addrs[-1]:05X}"
            report["warnings"].append(f"{rng}: {len(ch.addrs)} byte(s) changed outside every known item")
            report["items"].append(dict(title=f"unknown bytes {rng}", part=part, cells=[], flags=["unknown"]))
            continue
        rec = dict(title=it["title"], id=it["id"], part=part, kind=it["kind"], name=it.get("name"), conf=it["conf"],
                   addr=it["addr"], flags=list(it["flags"]), cells=[])
        if part == "data":
            ca, cb = _cells(a, it), _cells(b, it)
            for k, (x, y) in enumerate(zip(ca, cb)):
                if x != y:
                    r, c = divmod(k, it["cols"])
                    rec["cells"].append(dict(row=r, col=c, before=x, after=y, before_s=_fmt(it["eq"], x),
                                             after_s=_fmt(it["eq"], y)))
            # Z18XER copy check: changed cells whose new value equals WA's and no Z16XER file's value. A uniform fill
            # (one value written everywhere) that happens to hit WA in a few cells is not a copy.
            wa = _cells(variants["WA"], it)
            z16 = [_cells(variants[v], it) for v in ("SA",) + tuple(definition.Z16)]
            hits = [c for c in rec["cells"] if c["after"] == wa[c["row"] * it["cols"] + c["col"]]
                    and all(c["after"] != z[c["row"] * it["cols"] + c["col"]] for z in z16)]
            n = len(rec["cells"])
            distinct = len({c["after"] for c in hits})
            if hits and (n == 1 or (2 * len(hits) >= n and distinct >= 2)):
                report["warnings"].append(f"{it['title']}: {len(hits)} of {n} changed value(s) equal the Z18XER (WA) "
                                          f"value and no Z16XER value; Z18XER values must not be copied")
            elif len(hits) >= 3:
                report["notes"].append(f"{it['title']}: {len(hits)} of {n} changed value(s) coincide with Z18XER (WA)")
        elif part in ("row axis", "col axis"):
            ax = it["row_axis" if part == "row axis" else "col_axis"]
            xa, xb = _axis(a, ax), _axis(b, ax)
            for k, (x, y) in enumerate(zip(xa, xb)):
                if x != y:
                    rec["cells"].append(dict(row=None, col=k, before=x, after=y, before_s=_fmt(ax["eq"], x),
                                             after_s=_fmt(ax["eq"], y)))
            if xb != sorted(xb):
                report["errors"].append(f"{it['title']}: {part} is no longer rising: {xb}")
            if ax.get("shared_with"):
                report["warnings"].append(f"{it['title']}: {part} is shared with {len(ax['shared_with'])} other "
                                          f"item(s) ({', '.join(ax['shared_with'][:6])}): they change too")
        else:
            report["errors"].append(f"{it['title']}: axis point count changed (layout is fixed by the program)")
        # flag checks
        fl = it["flags"]
        if "level3-qa" in fl or ("level3-axis" in fl and part != "data"):
            report["errors"].append(f"{it['title']}: Level-3 watchdog Q/A data ({it.get('l3', 'axis')}); the ECU "
                                    f"will reset")
        if it["clarity"] == "unclear":
            report["warnings"].append(f"{it['title']}: unclear item; understand it before changing it ({'; '.join(it['open'])})")
        elif it["clarity"] == "unused":
            report["warnings"].append(f"{it['title']}: nothing in the ECU program reads this, so changing it does nothing")
        elif it["clarity"] == "partly":
            report["notes"].append(f"{it['title']}: partly clear ({'; '.join(it['open'])})")
        if "gear-axis" in fl:
            report["warnings"].append(f"{it['title']}: gear-indexed; owner rule is one behaviour in every gear")
        if "level2-sum" in fl:
            report["notes"].append(f"{it['title']}: in the Level-2 monitor checksum area (fixed by check --fix); "
                                   f"keep it consistent with the main torque path")
        if "checksum" in fl or "header" in fl:
            report["notes"].append(f"{it['title']}: header/checksum bytes")
        report["items"].append(rec)
    report["errors"] = list(dict.fromkeys(report["errors"]))
    report["warnings"] = list(dict.fromkeys(report["warnings"]))
    report["notes"] = list(dict.fromkeys(report["notes"]))
    return report


def check(blob: bytes) -> list[str]:
    """Problems that would stop tools.simtec_flash (checksums, IDs, size)."""
    try:
        from tools.simtec_flash import image
    except ImportError:
        from simtec75.tools.simtec_flash import image
    return image.check_image(blob)


def fix(blob: bytes) -> bytes:
    return simtec_cks.fix_bytes(blob)


def stubs(report: dict, b: bytes, d: dict | None = None) -> list[str]:
    """CalPatcher calls (ecu/simtec75/custom/build.py) that reproduce the data changes of a diff."""
    d = d or definition.load()
    byid = {it["id"]: it for it in d["items"]}
    out = []
    for rec in report["items"]:
        if not rec.get("id") or "checksum" in rec["flags"]:
            continue
        it = byid[rec["id"]]
        nm = it.get("name") or f"item_{it['addr']:05x}"
        if rec["part"] == "data":
            o = it["addr"] - BASE
            u = "u16" if dtypes.width(it["dtype"]) == 2 else "u8"  # CalPatcher takes the stored (unsigned) value
            vals = dtypes.read(b, o, u, it["rows"] * it["cols"])
            fn = "set_u16_array" if u == "u16" else "set_bytes"
            if it["kind"] == "scalar":
                fn = "set_" + u
                out.append(f'p.{fn}(GROUP, "COMPLAINTS", 0x{it["addr"]:05X}, {vals[0]}, "{nm}", "REASON (code/drive data)")')
            else:
                out.append(f'p.{fn}(GROUP, "COMPLAINTS", 0x{it["addr"]:05X}, {vals}, "{nm}", '
                           f'"REASON (code/drive data)", "stock", "new")')
        elif rec["part"] in ("row axis", "col axis"):
            ax = it["row_axis" if rec["part"] == "row axis" else "col_axis"]
            vals = _axis(b, ax)
            fn = "set_u16_array" if dtypes.width(ax["dtype"]) == 2 else "set_bytes"
            out.append(f'p.{fn}(GROUP, "COMPLAINTS", 0x{ax["addr"]:05X}, {vals}, "{nm} {rec["part"]}", '
                       f'"REASON (code/drive data)", "stock", "new")')
    return out


def markdown(report: dict, a_name: str, b_name: str, max_cells: int = 12) -> str:
    L = [f"# Calibration diff: `{a_name}` -> `{b_name}`", "",
         f"{report['bytes']} byte(s) differ in {len(report['items'])} item part(s).", ""]
    for key, head in (("errors", "Errors"), ("warnings", "Warnings"), ("notes", "Notes")):
        if report[key]:
            L += [f"## {head}", ""] + [f"- {x}" for x in report[key]] + [""]
    L += ["## Changed items", "", "| Item | Part | Cells | Before -> after (first cells) |", "|---|---|---:|---|"]
    for r in report["items"]:
        cells = r["cells"]
        ex = "; ".join((f"[{c['row']},{c['col']}] " if c["row"] is not None else f"[{c['col']}] ")
                       + f"{c['before_s']} -> {c['after_s']}" for c in cells[:max_cells])
        if len(cells) > max_cells:
            ex += f"; ... (+{len(cells) - max_cells})"
        L.append(f"| `{r['title']}` | {r['part']} | {len(cells)} | {ex} |")
    return "\n".join(L) + "\n"
