"""Write the map definition as a TunerPro XDF (format 1.60), and read an XDF back (used by the tests).

Addresses in the XDF are file offsets of the calibration (.dr, 0xEFF0 bytes; a `simtec_flash backup` .bin has the
same offsets). Data are little-endian (mmedtypeflags 0x02), row-major: rows = the Simtec x / A axis, columns = y / B.
"""
from __future__ import annotations

import math
import re
import xml.etree.ElementTree as ET
from pathlib import Path
from xml.sax.saxutils import escape, quoteattr

from . import definition, dtypes

XDF_PATH = definition.OUT_DIR / "simtec75_O7583.xdf"

CLARITY_CATEGORIES = {"unclear": "(unclear)"}
CLARITY_TAGS = {"unclear": "UNCLEAR", "partly": "partly clear", "unused": "not used"}
TITLE_TAGS = {"gear-axis": "gear", "z16-variants-differ": "Z16 varies", "level3-axis": "L3 axis"}

DESC_MAX = 1000  # TunerPro RT 5.00.10305 aborts above 1,023 characters (found 2026-12-25)
CUT_NOTE = " ... (cut, full text in the browser pages)"

ASCII = {"°": "deg", "²": "^2", "§": "sec.", "—": "-", "–": "-", "→": "->", "×": "x", "≈": "~", "…": "...",
         "µ": "u", "−": "-", "·": "*", "≥": ">=", "≤": "<="}


def ascii(s: str) -> str:
    for k, v in ASCII.items():
        s = s.replace(k, v)
    return s.encode("ascii", "xmlcharrefreplace").decode()


def t(tag, text):
    return f"<{tag}>{escape(ascii(str(text)))}</{tag}>"


def _eval(eq: str, x: float) -> float:
    return eval(eq.replace("X", f"({x})"), {"__builtins__": {}})


def _bits(dtype):
    return 8 * dtypes.width(dtype)


def _flags(dtype):
    return f"0x{(2 if dtypes.width(dtype) == 2 else 0) | (1 if dtypes.signed(dtype) else 0):02X}"


def _off(addr):
    return addr - definition.BASE


def _decimals(eq):
    return 0 if eq == "X" or re.fullmatch(r"X(\*\d+)?([+-]\d+)?", eq) else 2


def title(it: dict) -> str:
    """The title TunerPro lists: name, then short tags for what to watch out for."""
    tags = [TITLE_TAGS[f] for f in it["flags"] if f in TITLE_TAGS]
    if it["clarity"] in CLARITY_TAGS:
        tags.insert(0, CLARITY_TAGS[it["clarity"]])
    return it["title"] + "".join(f" [{t}]" for t in tags)


def describe(it: dict) -> str:
    """The description TunerPro shows. TunerPro crashes while loading if any is longer than 1,023 characters, so a long
    comment is cut (never the warnings); the browser pages show it in full."""
    text = _describe(it, it.get("comment"))
    over = len(ascii(text)) - DESC_MAX
    if over <= 0:
        return text
    full = ascii(it.get("comment") or "")
    keep = len(full) - over - len(CUT_NOTE)
    if keep < 0:
        raise ValueError(f"0x{it['addr']:05X}: description too long for TunerPro even without its comment")
    return _describe(it, full[:keep].rsplit(" ", 1)[0] + CUT_NOTE)


def _describe(it: dict, comment: str | None) -> str:
    L = [definition.CLARITY[it["clarity"]] + "."]
    L += [f"  {x}." for x in it["open"]]
    nm = it.get("name")
    if nm:
        L.append(f"{nm} [{it['conf']} confidence]")
    else:
        L.append("Unidentified item (no name yet). View only until it is understood.")
    if comment:
        L.append(comment)
    dims = f"{it['rows']}x{it['cols']}" if it["rows"] > 1 else f"{it['cols']}"
    L.append(f"Address 0x{it['addr']:05X} (file 0x{_off(it['addr']):04X}), {dims} {it['dtype']}, {it['size']} bytes."
             f" Subsystem: {it['subsystem']}.")
    if it.get("descriptor"):
        L.append(f"Descriptor {it['descriptor']}; library {it.get('lib') or '-'}.")
    if it.get("readers"):
        L.append("Read by: " + ", ".join(it["readers"][:8]) + (" ..." if len(it["readers"]) > 8 else ""))
    for key, label in (("row_axis", "Rows"), ("col_axis", "Columns")):
        ax = it.get(key)
        if ax:
            s = f"{label}: {ax['label']} ({ax['unit']}), input {ax['input']}"
            if ax.get("input_name"):
                s += f" = {ax['input_name']}"
            if ax.get("shared_with"):
                s += f". Axis shared with {len(ax['shared_with'])} other item(s): editing it changes them too"
            L.append(s + ".")
    if it["unit"] != "raw":
        L.append(f"Values: {it['unit']} = {it['eq']} ({it.get('unit_src', '')}).")
    else:
        L.append("Values: raw (scaling not established).")
    if it.get("differs"):
        L.append("Differs from SA58300A in: " + ", ".join(it["differs"]) + ".")
    else:
        L.append("Identical in all seven O7583 calibrations.")
    warn = []
    if "level3-qa" in it["flags"] or "level3-axis" in it["flags"]:
        warn.append(f"DO NOT EDIT: Level-3 watchdog Q/A data ({it.get('l3', 'axis')}); a change causes watchdog resets")
    if "level2-sum" in it["flags"]:
        warn.append("Level-2 monitor area: covered by the Level-2 sum; keep consistent with the main path")
    if "gear-axis" in it["flags"]:
        warn.append("gear axis: owner rule is one behaviour in every gear")
    if "width-guessed" in it["flags"] or "extent-guessed" in it["flags"]:
        warn.append("layout partly guessed")
    if "z18-only-differs" in it["flags"]:
        warn.append("only the Z18XER (WA) differs: never copy Z18XER values")
    if warn:
        L.append("WARNING: " + "; ".join(warn) + ".")
    L.append("Checksums: run `python3 -m tools.simtec_mappack check <bin> --fix` after saving.")
    return "\n".join(L)


def _axis_xml(axid: str, ax: dict | None, n: int) -> str:
    if ax is None:  # label axis: index numbers, no data in the file
        labels = "".join(f'<LABEL index="{i}" value="{i}" />' for i in range(n))
        return (f'<XDFAXIS id="{axid}" uniqueid="0x0"><EMBEDDEDDATA mmedelementsizebits="8" mmedmajorstridebits="-32" '
                f'mmedminorstridebits="0" /><indexcount>{n}</indexcount><datatype>0</datatype><unittype>0</unittype>'
                f'<DALINK index="0" />{labels}<MATH equation="X"><VAR id="X" /></MATH></XDFAXIS>')
    b = _bits(ax["dtype"])
    units = ax["label"] + ("" if ax["unit"] == "raw" else f" ({ax['unit']})")
    return (f'<XDFAXIS id="{axid}" uniqueid="0x0"><EMBEDDEDDATA mmedtypeflags="{_flags(ax["dtype"])}" '
            f'mmedaddress="0x{_off(ax["addr"]):X}" mmedelementsizebits="{b}" mmedcolcount="{ax["n"]}" '
            f'mmedmajorstridebits="{b}" mmedminorstridebits="0" />{t("units", units)}<indexcount>{ax["n"]}</indexcount>'
            f'<decimalpl>{_decimals(ax["eq"])}</decimalpl><embedinfo type="1" /><datatype>0</datatype>'
            f'<unittype>0</unittype><DALINK index="0" /><MATH equation={quoteattr(ax["eq"])}><VAR id="X" /></MATH>'
            f'</XDFAXIS>')


def write(d: dict, path: Path = XDF_PATH) -> Path:
    cats = list(d["categories"]) + sorted(set(CLARITY_CATEGORIES.values()))
    cidx = {c: i for i, c in enumerate(cats)}
    used = set()
    out = ['<!-- Written by EHUConnect tools.simtec_mappack (generated; do not edit) -->', '<XDFFORMAT version="1.60">',
           "  <XDFHEADER>", "    <flags>0x1</flags>", "    <fileversion>1.0</fileversion>",
           "    " + t("deftitle", "Simtec 75 O758301C / O7583 calibration (SA58300A Z16XER)"),
           "    " + t("description", "Generated from ecu/simtec75/re (cal_map.tsv, symbols, decompiled code). Base "
                                     "file: the 0xEFF0-byte calibration (.dr) or a simtec_flash backup. Items under "
                                     "'DO NOT EDIT' are Level-3 watchdog data. Fix checksums with tools.simtec_mappack "
                                     "check --fix before flashing; real changes belong in ecu/simtec75/custom/build.py. If an item disagrees "
                                     "with the notes in ecu/simtec75/re, the notes are newer: rebuild."),
           "    " + t("author", "EHUConnect"),
           '    <BASEOFFSET offset="0" subtract="0" />',
           '    <DEFAULTS datasizeinbits="8" sigdigits="2" outputtype="1" signed="0" lsbfirst="1" float="0" />',
           f'    <REGION type="0xFFFFFFFF" startaddress="0x0" size="0x{d["length"]:X}" regionflags="0x0" '
           f'name="Binary File" desc="This region describes the bin file edited by this XDF" />']
    for c in cats:
        out.append(f'    <CATEGORY index="0x{cidx[c]:X}" name={quoteattr(ascii(c))} />')
    out.append("  </XDFHEADER>")
    for it in d["items"]:
        u = definition.uid(it)
        while u in used:
            u += 1
        used.add(u)
        # TunerPro nests a second CATEGORYMEM as a sub-folder: only unclear items get one, so the others stay
        # at the top of each subsystem. Flags go into the title as short tags.
        mem = [it["category"]]
        if it["clarity"] in CLARITY_CATEGORIES and it["category"] not in (definition.CAT_L3, definition.CAT_HEADER,
                                                           definition.CAT_UNIDENT):
            mem.append(CLARITY_CATEGORIES[it["clarity"]])
        catmem = "".join(f'<CATEGORYMEM index="{i}" category="{cidx[c] + 1}" />' for i, c in enumerate(mem))
        desc = describe(it)
        if it["kind"] == "scalar":
            out.append(f'  <XDFCONSTANT uniqueid="0x{u:X}" flags="0x0">{t("title", title(it))}{t("description", desc)}'
                       f'{catmem}<EMBEDDEDDATA mmedtypeflags="{_flags(it["dtype"])}" mmedaddress="0x{_off(it["addr"]):X}" '
                       f'mmedelementsizebits="{_bits(it["dtype"])}" mmedmajorstridebits="0" mmedminorstridebits="0" />'
                       f'{t("units", "" if it["unit"] == "raw" else it["unit"])}<decimalpl>{_decimals(it["eq"])}</decimalpl>'
                       f'<datatype>0</datatype><unittype>0</unittype><DALINK index="0" />'
                       f'<MATH equation={quoteattr(it["eq"])}><VAR id="X" /></MATH></XDFCONSTANT>')
            continue
        lo, hi = sorted(_eval(it["eq"], r) for r in dtypes.rng(it["dtype"]))
        z = (f'<XDFAXIS id="z"><EMBEDDEDDATA mmedtypeflags="{_flags(it["dtype"])}" mmedaddress="0x{_off(it["addr"]):X}" '
             f'mmedelementsizebits="{_bits(it["dtype"])}" mmedrowcount="{it["rows"]}" mmedcolcount="{it["cols"]}" '
             f'mmedmajorstridebits="0" mmedminorstridebits="0" />{t("units", "" if it["unit"] == "raw" else it["unit"])}'
             f'<decimalpl>{_decimals(it["eq"])}</decimalpl><min>{lo:f}</min><max>{hi:f}</max><outputtype>1</outputtype>'
             f'<MATH equation={quoteattr(it["eq"])}><VAR id="X" /></MATH></XDFAXIS>')
        out.append(f'  <XDFTABLE uniqueid="0x{u:X}" flags="0x0">{t("title", title(it))}{t("description", desc)}{catmem}'
                   + _axis_xml("x", it.get("col_axis"), it["cols"]) + _axis_xml("y", it.get("row_axis"), it["rows"])
                   + z + "</XDFTABLE>")
    out.append("</XDFFORMAT>")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(out) + "\n", encoding="ascii")
    return path


# ---------------------------------------------------------------------------------------------------------------------
def read(path: Path = XDF_PATH) -> dict:
    """Parse an XDF into {title: {...}} with the embedded-data layout of each table / constant (file offsets)."""
    root = ET.fromstring(Path(path).read_text(encoding="ascii", errors="replace"))
    out = {}

    def emb(e):
        if e is None:
            return None
        g = lambda k, dflt=None: e.get(k, dflt)
        if g("mmedaddress") is None:
            return None
        return dict(addr=int(g("mmedaddress"), 16), bits=int(g("mmedelementsizebits", "8")),
                    rows=int(g("mmedrowcount", "1")), cols=int(g("mmedcolcount", "1")),
                    flags=int(g("mmedtypeflags", "0"), 16))

    for tb in root.iter("XDFTABLE"):
        rec = dict(kind="table", title=tb.findtext("title"))
        for ax in tb.findall("XDFAXIS"):
            e = emb(ax.find("EMBEDDEDDATA"))
            n = int(ax.findtext("indexcount") or 0)
            m = ax.find("MATH")
            rec[ax.get("id")] = dict(emb=e, n=n, eq=m.get("equation") if m is not None else "X",
                                     units=ax.findtext("units") or "")
        out[rec["title"]] = rec
    for c in root.iter("XDFCONSTANT"):
        m = c.find("MATH")
        out[c.findtext("title")] = dict(kind="constant", title=c.findtext("title"), emb=emb(c.find("EMBEDDEDDATA")),
                                        eq=m.get("equation") if m is not None else "X")
    out["_categories"] = [c.get("name") for c in root.iter("CATEGORY")]
    return out


def values(blob: bytes, e: dict, n: int | None = None) -> list[int]:
    """Read the elements an EMBEDDEDDATA describes (n overrides rows*cols for axes)."""
    w = e["bits"] // 8
    cnt = n if n is not None else e["rows"] * e["cols"]
    signed = bool(e["flags"] & 1)
    le = bool(e["flags"] & 2) or w == 1
    return [int.from_bytes(blob[e["addr"] + i * w:e["addr"] + (i + 1) * w], "little" if le else "big", signed=signed)
            for i in range(cnt)]


if __name__ == "__main__":
    print(write(definition.load()))
