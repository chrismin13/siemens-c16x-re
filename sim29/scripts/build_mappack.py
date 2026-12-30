#!/usr/bin/env python3
"""Build Ford SIM29 (7M51BBC) map pack: sim29/mappack/sim29_7M51BBC.json and .xdf (TunerPro 1.60).

Addresses in the XDF are file offsets into any 512 KB SIM29 .bin (0x70000..0x7FFFF = CPU 0xF0000..0xFFFFF).
Also diffs every item across all 6 factory dumps (7M51BBC, 8U1LAB Morgan, 7M51BGA, 7M51AZB, 7U1LBA Caterham, 7M51BBB).

Usage:
    python3 sim29/scripts/build_mappack.py
"""
from __future__ import annotations

import json
import re
import struct
import xml.etree.ElementTree as ET
from pathlib import Path
from xml.sax.saxutils import escape, quoteattr

SIM29 = Path(__file__).resolve().parents[1]
RE = SIM29 / "re"
DUMPS = SIM29 / "dumps"
OUT_DIR = SIM29 / "mappack"
BASE_CPU = 0x80000  # file offset = cpu_addr - 0x80000
CAL_START, CAL_END = 0xF0000, 0x100000
L2_RANGES = ((0xF3F00, 0xF3F62), (0xFF542, 0xFF7DE))
L3_RANGES = (
    (0xF57A8, 0xF5F33),  # L3 WDM Q/A test arrays + 10 expected answers 0xF57BC..0xF57CF
    (0xF753A, 0xF7541),  # L3 decoy map
    (0xF9230, 0xF926F),  # L3 decoy map
    (0xF9470, 0xF9561),  # L3 decoy map
    (0xF9D80, 0xF9E83),  # L3 decoy optimal spark
    (0xFE95E, 0xFEA8D),  # L3 decoy map
    (0xFECCE, 0xFEDAD),  # L3 decoy torque
)
L3_SCALARS = {
    0xF174A, 0xF174B, 0xF17A0, 0xF17A1, 0xF19E0, 0xF19E4,
    0xF1A44, 0xF1A46, 0xF1A48, 0xF1A8F, 0xF1CF1, 0xF1F0C, 0xF2215, 0xF2217,
}
L3_DESCS = {"935a0", "935ac", "935b8", "935c0", "935cc", "935d8"}

SUBSYS_CAT = {
    "tq": "Torque & Pedal",
    "thr": "Throttle",
    "idle": "Idle Control",
    "air": "Air Charge & Load",
    "cam": "Cam Phasers (Ti-VCT)",
    "ign": "Ignition & Spark",
    "fuel": "Fuel & Wall Film",
    "lam": "Lambda & Fuel Trims",
    "knk": "Knock Control",
    "misf": "Misfire Detection",
    "drv": "Drivetrain & Gear",
    "cru": "Cruise Control",
    "cool": "Cooling & Fan",
    "ac": "A/C Compressor",
    "evap": "EVAP & Purge",
    "cat": "Catalyst & O2",
    "crk": "Crank & Cam Sync",
    "mon": "Level-2 Torque Monitor",
    "obd": "OBD & Faults",
    "can": "CAN & Comms",
    "diag": "Diagnostics",
    "io": "I/O & Drivers",
    "sens": "Sensors",
    "nvm": "NVM & VID Block",
    "sys": "System & OS",
    "imm": "PATS / Immobiliser",
}

ASCII_MAP = {
    "°": "deg", "²": "^2", "§": "sec.", "—": "-", "–": "-", "→": "->",
    "×": "x", "≈": "~", "…": "...", "µ": "u", "−": "-", "·": "*", "≥": ">=", "≤": "<=",
}
DESC_MAX = 1000


def to_ascii(s: str) -> str:
    for k, v in ASCII_MAP.items():
        s = s.replace(k, v)
    return s.encode("ascii", "xmlcharrefreplace").decode()


def tag(name: str, text: str) -> str:
    return f"<{name}>{escape(to_ascii(str(text)))}</{name}>"


def load_symbols():
    by_cal = {}   # cpu_addr -> (name, comment, conf)
    by_desc = {}  # desc_cpu_addr -> (name, comment, conf)
    by_func = {}  # func_hex -> name
    for p in sorted((RE / "symbols").glob("*.tsv")):
        for ln in p.read_text().splitlines()[1:]:
            cols = ln.split("\t")
            if len(cols) < 5 or not cols[0] or cols[0].startswith("#"):
                continue
            kind, addr_s, name, comment, conf = cols[:5]
            a = int(addr_s, 16)
            if kind == "func":
                by_func[f"{a:06x}"] = name
            elif kind == "map" and 0x90000 <= a < 0x94000:
                by_desc[a] = (name, comment, conf)
            elif kind in ("cal", "map") and CAL_START <= a < CAL_END:
                by_cal[a] = (name, comment, conf)
    return by_cal, by_desc, by_func


def load_dumps():
    out = {}
    for name in ("7M51BBC", "8U1LAB", "7M51BGA", "7M51AZB", "7U1LBA", "7M51BBB"):
        p = DUMPS / f"{name}.bin"
        if p.exists():
            out[name] = p.read_bytes()
    return out


def parse_dims(kind: str, dims: str, size: int):
    # Examples:
    #   "16x13 u16 (x u16 @f4e38, y u8 @f4e5a)"
    #   "12 u8 (x u8 @f4010)"
    #   "16x12 u8 (A @f4e38, B @f4e5a)"
    #   "u16" / "u8"
    if kind == "scalar":
        w = 2 if "16" in dims or size == 2 else 1
        return 1, 1, f"u{8*w}", None, None
    m = re.match(r"(\d+)x(\d+)\s+(u8|u16|s8|s16)", dims)
    if m:
        r, c, dt = int(m.group(1)), int(m.group(2)), m.group(3)
        ax_m = re.findall(r"(?:x|y|A|B)\s*(u8|u16)?\s*@([0-9a-f]{5})", dims)
        rx = (int(ax_m[0][1], 16), ax_m[0][0] or "u8") if len(ax_m) >= 1 else None
        cx = (int(ax_m[1][1], 16), ax_m[1][0] or "u8") if len(ax_m) >= 2 else None
        return r, c, dt, rx, cx
    m = re.match(r"(\d+)\s+(u8|u16|s8|s16)", dims)
    if m:
        c, dt = int(m.group(1)), m.group(2)
        ax_m = re.findall(r"(?:x|A)\s*(u8|u16)?\s*@([0-9a-f]{5})", dims)
        cx = (int(ax_m[0][1], 16), ax_m[0][0] or "u8") if len(ax_m) >= 1 else None
        return 1, c, dt, None, cx
    w = 2 if "u16" in dims else 1
    return 1, max(1, size // w), f"u{8*w}", None, None


def is_l3(addr: int, desc_s: str, name: str | None, comment: str | None) -> bool:
    if addr in L3_SCALARS or any(a <= addr <= b for a, b in L3_RANGES):
        return True
    if any(d.lower() in L3_DESCS for d in desc_s.split(",")):
        return True
    if name and ("_l3_" in name or "wdm_qa" in name):
        return True
    if comment and ("DO NOT EDIT" in comment or "Level-3" in comment):
        return True
    return False


def infer_category(name: str | None, kind: str, readers: list[str], by_func: dict[str, str], addr: int, l3: bool = False) -> str:
    if l3:
        return "DO NOT EDIT (Level-3 WDM)"
    if kind in ("header", "checksum"):
        return "Header & Checksums"
    for a, b in L2_RANGES:
        if a <= addr <= b:
            return "Level-2 Torque Monitor"
    candidates = []
    if name:
        clean = re.sub(r"^(?:m_|c_|v_)", "", name)
        candidates.append(clean.split("_")[0])
    for r in readers:
        r0 = r.replace("(direct)", "")
        fn = by_func.get(r0, "")
        if fn and "_" in fn:
            candidates.append(fn.split("_")[0])
    for pref in candidates:
        if pref in SUBSYS_CAT:
            return SUBSYS_CAT[pref]
    return "Unidentified"


def build():
    cal_map_path = RE / "cal_map.tsv"
    if not cal_map_path.exists():
        raise SystemExit(f"Missing {cal_map_path}; run build_cal_map.py first.")
    by_cal, by_desc, by_func = load_symbols()
    dumps = load_dumps()
    base_img = dumps["7M51BBC"]

    # Track axis sizes from cal_map
    axis_info = {}
    raw_rows = []
    for ln in cal_map_path.read_text().splitlines()[1:]:
        cols = ln.split("\t")
        if len(cols) < 8:
            continue
        s, e = int(cols[0], 16), int(cols[1], 16)
        kind, desc_s, lib, dims, readers_s, note = cols[2], cols[3], cols[4], cols[5], cols[6], cols[7]
        raw_rows.append((s, e, kind, desc_s, lib, dims, readers_s, note))
        if kind == "axis":
            m = re.match(r"(\d+)\s+(u8|u16)", dims)
            if m:
                axis_info[s] = (int(m.group(1)), m.group(2))

    items = []
    cats_seen = set()
    for s, e, kind, desc_s, lib, dims, readers_s, note in raw_rows:
        if kind in ("filler", "unknown", "axis"):
            continue
        size = e - s + 1
        readers = [r for r in readers_s.split(",") if r]
        # Resolve name/comment/conf from symbols
        sym = by_cal.get(s)
        if not sym and desc_s:
            for dpart in desc_s.split(","):
                if re.fullmatch(r"[0-9a-f]{5}", dpart):
                    sym = by_desc.get(int(dpart, 16))
                    if sym:
                        break
        name, comment, conf = sym if sym else (None, note, "low")
        rows, cols_n, dt, rx, cx = parse_dims(kind, dims, size)
        if comment and "[s16]" in comment and dt == "u16":
            dt = "s16"
        if comment and "[s8]" in comment and dt == "u8":
            dt = "s8"

        # Resolve axis metadata (data starts right after count byte/word!)
        def mk_axis(ax_tuple):
            if not ax_tuple:
                return None
            ax_addr, ax_dt = ax_tuple
            if ax_addr in axis_info:
                n, ax_dt = axis_info[ax_addr]
            else:
                w = 2 if ax_dt == "u16" else 1
                n = struct.unpack_from("<H" if w == 2 else "B", base_img, ax_addr - BASE_CPU)[0]
            w = 2 if ax_dt == "u16" else 1
            return dict(addr=ax_addr + w, header_addr=ax_addr, n=n, dtype=ax_dt)

        row_axis = mk_axis(rx)
        col_axis = mk_axis(cx)
        l3 = is_l3(s, desc_s, name, comment)
        cat = infer_category(name, kind, readers, by_func, s, l3=l3)
        cats_seen.add(cat)
        # Compare across variants
        off0, off1 = s - BASE_CPU, e - BASE_CPU + 1
        differs = [v for v, img in dumps.items() if v != "7M51BBC" and img[off0:off1] != base_img[off0:off1]]
        l2 = any(a <= s <= b for a, b in L2_RANGES)
        reader_names = [by_func.get(r.replace("(direct)", ""), r) for r in readers]
        title = name or f"{kind}_{s:05X}"
        items.append(dict(
            addr=s,
            end=e,
            file_offset=s - BASE_CPU,
            size=size,
            kind=kind,
            title=title,
            name=name,
            comment=comment,
            conf=conf,
            category=cat,
            rows=rows,
            cols=cols_n,
            dtype=dt,
            descriptor=desc_s,
            lib=lib,
            readers=reader_names,
            row_axis=row_axis,
            col_axis=col_axis,
            differs=differs,
            l2=l2,
            l3=l3,
        ))

    categories = sorted(cats_seen)
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    jpath = OUT_DIR / "sim29_7M51BBC.json"
    jpath.write_text(json.dumps(dict(
        ecu="Ford SIM29 (1.6 Ti-VCT Sigma)",
        base_image="7M51BBC.bin",
        base_cpu=BASE_CPU,
        length=len(base_img),
        categories=categories,
        item_count=len(items),
        items=items,
    ), indent=1) + "\n")

    # Write TunerPro 1.60 XDF
    cidx = {c: i for i, c in enumerate(categories)}
    out = [
        "<!-- Generated by siemens-c16x-re sim29/scripts/build_mappack.py -->",
        '<XDFFORMAT version="1.60">',
        "  <XDFHEADER>",
        "    <flags>0x1</flags>",
        "    <fileversion>1.0</fileversion>",
        "    " + tag("deftitle", "Ford SIM29 7M51BBC (Focus Mk2 / Morgan 4/4 / Caterham 1.6 Ti-VCT)"),
        "    " + tag("description", "Generated from sim29/re (cal_map.tsv, symbols, Ghidra disassembly). Base file: 512 KB .bin (calibration at 0x70000..0x7FFFF = CPU 0xF0000..0xFFFFF). Run sim29/scripts/sim29_cks.py fix <bin> after edits."),
        "    " + tag("author", "siemens-c16x-re"),
        '    <BASEOFFSET offset="0" subtract="0" />',
        '    <DEFAULTS datasizeinbits="8" sigdigits="2" outputtype="1" signed="0" lsbfirst="1" float="0" />',
        f'    <REGION type="0xFFFFFFFF" startaddress="0x0" size="0x{len(base_img):X}" regionflags="0x0" name="Binary File" desc="512 KB SIM29 Flash Image" />',
    ]
    for c in categories:
        out.append(f'    <CATEGORY index="0x{cidx[c]:X}" name={quoteattr(to_ascii(c))} />')
    out.append("  </XDFHEADER>")

    def flags_for(dt: str) -> str:
        w = 2 if "16" in dt else 1
        s = 1 if dt.startswith("s") else 0
        return f"0x{(2 if w == 2 else 0) | s:02X}"

    def bits_for(dt: str) -> int:
        return 16 if "16" in dt else 8

    def axis_xml(axid: str, ax: dict | None, n: int) -> str:
        if ax is None:
            labels = "".join(f'<LABEL index="{i}" value="{i}" />' for i in range(n))
            return (
                f'<XDFAXIS id="{axid}" uniqueid="0x0"><EMBEDDEDDATA mmedelementsizebits="8" mmedmajorstridebits="-32" '
                f'mmedminorstridebits="0" /><indexcount>{n}</indexcount><datatype>0</datatype><unittype>0</unittype>'
                f'<DALINK index="0" />{labels}<MATH equation="X"><VAR id="X" /></MATH></XDFAXIS>'
            )
        b = bits_for(ax["dtype"])
        return (
            f'<XDFAXIS id="{axid}" uniqueid="0x0"><EMBEDDEDDATA mmedtypeflags="{flags_for(ax["dtype"])}" '
            f'mmedaddress="0x{ax["addr"] - BASE_CPU:X}" mmedelementsizebits="{b}" mmedcolcount="{ax["n"]}" '
            f'mmedmajorstridebits="{b}" mmedminorstridebits="0" /><indexcount>{ax["n"]}</indexcount>'
            f'<decimalpl>0</decimalpl><embedinfo type="1" /><datatype>0</datatype><unittype>0</unittype>'
            f'<DALINK index="0" /><MATH equation="X"><VAR id="X" /></MATH></XDFAXIS>'
        )

    used_uids = set()
    for it in items:
        uid = it["addr"] & 0xFFFFF
        while uid in used_uids:
            uid += 1
        used_uids.add(uid)
        lines = []
        if it["name"]:
            lines.append(f'{it["name"]} [{it["conf"]} confidence]')
        if it["comment"]:
            lines.append(it["comment"])
        dims_s = f'{it["rows"]}x{it["cols"]}' if it["rows"] > 1 else f'{it["cols"]}'
        lines.append(f'CPU 0x{it["addr"]:05X} (file 0x{it["file_offset"]:05X}), {dims_s} {it["dtype"]}, {it["size"]} B.')
        if it["readers"]:
            lines.append("Read by: " + ", ".join(it["readers"][:6]))
        if it["differs"]:
            lines.append("Differs from 7M51BBC in: " + ", ".join(it["differs"]))
        if it.get("l3"):
            lines.append("WARNING: DO NOT EDIT! Level-3 WDM Q/A self-test data (editing triggers watchdog resets & injector cutoff).")
        if it["l2"]:
            lines.append("WARNING: Level-2 monitor checksummed area (0xF3FFC).")
        desc = to_ascii("\n".join(lines))
        if len(desc) > DESC_MAX:
            desc = desc[: DESC_MAX - 15] + " ... (cut)"
        catmem = f'<CATEGORYMEM index="0" category="{cidx[it["category"]] + 1}" />'
        b = bits_for(it["dtype"])
        fl = flags_for(it["dtype"])
        if it["kind"] == "scalar":
            out.append(
                f'  <XDFCONSTANT uniqueid="0x{uid:X}" flags="0x0">{tag("title", it["title"])}{tag("description", desc)}'
                f'{catmem}<EMBEDDEDDATA mmedtypeflags="{fl}" mmedaddress="0x{it["file_offset"]:X}" '
                f'mmedelementsizebits="{b}" mmedmajorstridebits="0" mmedminorstridebits="0" />'
                f'<decimalpl>0</decimalpl><datatype>0</datatype><unittype>0</unittype><DALINK index="0" />'
                f'<MATH equation="X"><VAR id="X" /></MATH></XDFCONSTANT>'
            )
        else:
            z = (
                f'<XDFAXIS id="z"><EMBEDDEDDATA mmedtypeflags="{fl}" mmedaddress="0x{it["file_offset"]:X}" '
                f'mmedelementsizebits="{b}" mmedrowcount="{it["rows"]}" mmedcolcount="{it["cols"]}" '
                f'mmedmajorstridebits="0" mmedminorstridebits="0" /><decimalpl>0</decimalpl>'
                f'<outputtype>1</outputtype><MATH equation="X"><VAR id="X" /></MATH></XDFAXIS>'
            )
            out.append(
                f'  <XDFTABLE uniqueid="0x{uid:X}" flags="0x0">{tag("title", it["title"])}{tag("description", desc)}'
                f'{catmem}{axis_xml("x", it["col_axis"], it["cols"])}{axis_xml("y", it["row_axis"], it["rows"])}{z}</XDFTABLE>'
            )
    out.append("</XDFFORMAT>")
    xpath = OUT_DIR / "sim29_7M51BBC.xdf"
    xml_text = "\n".join(out) + "\n"
    ET.fromstring(xml_text)  # validate XML well-formedness
    xpath.write_text(xml_text, encoding="ascii")
    named = sum(1 for it in items if it["name"])
    print(f"Wrote {jpath.name} and {xpath.name}: {len(items)} items ({named} named), {len(categories)} categories")


if __name__ == "__main__":
    build()
