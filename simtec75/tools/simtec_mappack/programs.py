"""Plain-language data for ECU program versions (Factory, p2, p3) and their features.

Numbers are read live from the actual program binaries (O758301C*.BIN) and their companion
calibration files (SA58300A_*_p*.dr), using the item layout defined in ecu/simtec75/program/patches.py.
Plain-English descriptions live in ecu/simtec75/explain/programs.toml.
"""
from __future__ import annotations

import hashlib
import importlib.util
import re
import tomllib
from pathlib import Path

from . import definition

ROOT = definition.ROOT
SIMTEC = definition.SIMTEC
EXPLAIN_DIR = SIMTEC / "explain"
PROG_DIR = SIMTEC / "program"
TOML_PATH = EXPLAIN_DIR / "programs.toml"

# Hex addresses / raw 6-digit flash offsets must never leak into plain-English prose
HEX_PROSE_RE = re.compile(r"\b0x[0-9a-fA-F]{2,}\b|\b0[a-f][0-9a-f]{4}\b")

_PATCHES_CACHE = None


def _load_patches():
    """Import ecu/simtec75/program/patches.py without mutating sys.path."""
    global _PATCHES_CACHE
    if _PATCHES_CACHE is not None:
        return _PATCHES_CACHE
    p = PROG_DIR / "patches.py"
    if not p.is_file():
        return None
    spec = importlib.util.spec_from_file_location("_simtec_program_patches", p)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    _PATCHES_CACHE = mod
    return mod


def _live_item_names() -> set[str]:
    """Calibration item names copied into p3's live RAM overlay (0xD7C0-0xD7FF)."""
    mod = _load_patches()
    if not mod:
        return set()
    src = mod.RAM_CLEAR.source
    names = set(re.findall(r"\[(\w+)\]\s*\n\s*movb?\s+\[lv_\w+\]", src))
    if "tl_a" in src and "lv_tl_a" in src:
        names |= {"tl_a", "tl_b"}
    return names


def _item_map() -> dict[str, object]:
    mod = _load_patches()
    if not mod:
        return {}
    return {it.name: it for patch in mod.PATCHES for it in patch.items}


def _decode_raw(cal: bytes, item):
    """Read raw integer or list of integers for a patches.Item from a 61,424-byte calibration."""
    ofs = item.address - definition.BASE
    k = item.kind
    if k == "b":
        v = cal[ofs]
        if item.name == "oh_gauge":
            return v
        return None if v == 0xFF else v
    if k == "w":
        v = int.from_bytes(cal[ofs:ofs + 2], "little")
        return None if v == 0xFFFF else v
    if k == "axis":
        n = cal[ofs]
        if n == 0xFF or n == 0 or ofs + 1 + n > len(cal):
            return None
        return list(cal[ofs + 1:ofs + 1 + n])
    if k == "bytes":
        # Length inferred from build values or patches; read until known size
        # All byte arrays in patches.py have fixed sizes: al_up/al_dn/dr_cap = 8, oh_chime = 5
        n = 5 if item.name == "oh_chime" else 8
        raw = list(cal[ofs:ofs + n])
        return None if all(b == 0xFF for b in raw) else raw
    if k == "words":
        raw = [int.from_bytes(cal[ofs + 2 * i:ofs + 2 * i + 2], "little") for i in range(4)]
        return None if all(w == 0xFFFF for w in raw) else raw
    return None


def _fmt_num(x: float, decimals: int = 1) -> str:
    if abs(x - round(x)) < 1e-6:
        return f"{int(round(x)):,}"
    s = f"{x:,.{decimals}f}".rstrip("0").rstrip(".")
    return s


def _fmt_duration(sec: float) -> str:
    if sec >= 60 and abs(sec % 60) < 1e-6:
        m = int(round(sec // 60))
        return f"{m} min"
    return f"{_fmt_num(sec, 2)} s"


def _fmt_switch(v, on_text="On", off_text="Off") -> str | None:
    if v is None:
        return None
    return on_text if v == 1 else off_text


def _fmt_curve(rpms: list[int] | None, vals: list[int] | None, scale: float, unit: str) -> str | None:
    if not rpms or not vals or len(rpms) != len(vals):
        return None
    scaled = [v * scale for v in vals]
    if all(abs(x) < 1e-9 for x in scaled):
        return "Off (0 at all revs)"
    hi = max(scaled)
    lo_rpm = rpms[0] * 32
    zero_i = next((i for i, x in enumerate(scaled) if abs(x) < 1e-9), None)
    if zero_i is not None:
        return f"up to {_fmt_num(hi, 2)}{unit} at {lo_rpm:,} rpm, fading to 0 by {rpms[zero_i] * 32:,} rpm"
    return f"up to {_fmt_num(hi, 2)}{unit} ({lo_rpm:,}–{rpms[-1] * 32:,} rpm)"


def _format_knob(spec: dict, raw_map: dict[str, object]) -> str | None:
    """Format one human-readable knob entry defined in programs.toml from raw decoded item values."""
    fmt = spec["fmt"]
    key = spec.get("item")
    v = raw_map.get(key) if key else None
    if fmt == "switch":
        return _fmt_switch(v, spec.get("on", "On"), spec.get("off", "Off"))
    if fmt == "switch_nonzero":
        if v is None:
            return None
        return spec.get("on", "On") if v != 0 else spec.get("off", "Off")
    if fmt == "curve":
        rpms = raw_map.get(spec["rpm_item"])
        vals = raw_map.get(spec["val_item"])
        return _fmt_curve(rpms, vals, spec.get("scale", 1.0), spec.get("unit", ""))
    if fmt == "tl_streams":
        if v is None or v == 0:
            return "Off"
        if v == 1:
            return "1 fast stream (100 times/sec)"
        return "2 fast streams (100 and 80 times/sec)"
    if fmt == "chime_desc":
        if v is None:
            return None
        # [priority, sound, period, repeats, duty]
        reps = v[3] if isinstance(v, list) and len(v) >= 4 else 5
        return f"Steering column chime ({reps} beeps)"
    if fmt == "gauge_boost":
        if v is None or v == 0xFF or v == 0:
            return "Unchanged (normal gauge)"
        return f"+{v} °C nudge while warning"
    if fmt == "fast_channels":
        a, b = raw_map.get("tl_a"), raw_map.get("tl_b")
        if a is None and b is None:
            return None
        n = (len(a) if a else 0) + (len(b) if b else 0)
        return f"{n} live engine channels (revs, pull, air, idle, pedal, state)"
    if v is None:
        return None
    if fmt == "sec_10ms":
        return _fmt_duration(v * 0.01)
    if fmt == "sec_100ms":
        return "Off (no delay)" if v == 0 else _fmt_duration(v * 0.1)
    if fmt == "sec":
        return _fmt_duration(float(v))
    if fmt == "temp_ect":
        return f"{_fmt_num(v * 0.75 - 48.0, 1)} °C"
    if fmt == "temp_oil":
        return f"{v - 40} °C"
    if fmt == "kmh_q7":
        return f"{_fmt_num(v / 128.0, 1)} km/h"
    if fmt == "nm_q5":
        return f"{spec.get('prefix', '')}{_fmt_num(v / 32.0, 2)} Nm{spec.get('suffix', '')}"
    if fmt == "nm_int":
        return f"{spec.get('prefix', '')}{v} Nm{spec.get('suffix', '')}"
    if fmt == "nm_per_sec_q5":
        return f"{_fmt_num(v * 100.0 / 32.0, 1)} Nm/s"
    if fmt == "nm_per_10ms_x8":
        return f"{_fmt_num(v * 8.0 / 32.0, 2)} Nm per 0.01 s"
    if fmt == "rpm":
        return f"{spec.get('prefix', '')}{v:,} rpm{spec.get('suffix', '')}"
    if fmt == "rpm_x10":
        return f"{spec.get('prefix', '')}{v * 10:,} rpm{spec.get('suffix', '')}"
    if fmt == "rpm_x32":
        return f"{spec.get('prefix', '')}{v * 32:,} rpm{spec.get('suffix', '')}"
    if fmt == "pct_255":
        return f"{spec.get('prefix', '')}{_fmt_num(v / 2.55, 1)}%{spec.get('suffix', '')}"
    if fmt == "pct_256":
        return f"{spec.get('prefix', '')}{round(v * 100 / 256)}%{spec.get('suffix', '')}"
    if fmt == "scale_32":
        return f"{round(v * 100 / 32)}% ({_fmt_num(v / 32.0, 2)}×)"
    if fmt == "gain_4":
        return f"{_fmt_num(v / 4.0, 1)}×"
    if fmt == "kp_256":
        return f"{_fmt_num(v / 256.0, 2)} Nm per rpm below idle"
    if fmt == "kd_32":
        return f"{_fmt_num(v / 32.0, 2)} Nm per 32 rpm/s drop"
    if fmt == "int":
        return f"{spec.get('prefix', '')}{v:,}{spec.get('suffix', '')}"
    return str(v)


def _physical_val(name: str, raw, raw_map: dict[str, object]):
    """Convert one decoded raw item from patches.py into clean physical units for browser visuals."""
    if raw is None:
        return None
    if name in ("al_on", "pp_on", "cs_on", "ch_on", "fi_on", "oh_on", "oh_lamp", "tr_on", "ls_on",
                "ls_nostack", "fc_on", "iz_on", "el_on", "ac_on", "cg_on", "oi_on", "cr_sh_on",
                "cr_so_on", "cr_sm_on", "ct_on", "opm_on", "pp_dly_on", "p10_on", "pf_on",
                "sc_on", "dr_on", "op_on", "vl_on", "lv_on"):
        return 1 if raw == 1 else 0
    if name in ("ch_rep", "oh_deb", "oh_every", "cr_cl_max", "ct_hold", "pp_dly_t"):
        return round(raw * 0.01, 3)  # seconds
    if name == "fl_dly":
        return 0.0 if raw in (0, 255) else round(raw * 0.1, 2)  # seconds
    if name in ("cg_sec", "pp_idle_thr"):
        return int(raw)  # seconds
    if name in ("oh_hi", "oh_lo", "cg_ect"):
        return round(raw * 0.75 - 48.0, 2)  # deg C
    if name in ("op_lo", "op_hi"):
        return int(raw - 40)  # deg C
    if name in ("cs_grid", "cs_near"):
        return round(raw / 128.0, 2)  # km/h
    if name in ("ls_imax", "ls_pdmax", "ls_ns_gain", "fc_step", "sc_band", "sc_jerk", "ls_res_max"):
        return round(raw / 32.0, 3)  # Nm
    if name == "ls_fade":
        return round(raw * 100.0 / 32.0, 2)  # Nm/s
    if name == "cr_so_rate":
        return round(raw * 8.0 / 32.0, 3)  # Nm per 10 ms
    if name in ("fi_nm", "el_nm", "ac_cap", "cg_rpm", "ls_band", "ls_res_rpm", "tl_on", "al_cap"):
        return int(raw)
    if name == "iz_band":
        return int(raw * 10)  # rpm
    if name == "op_rpm":
        return int(raw * 32)  # rpm
    if name in ("pf_max", "ls_res_ped"):
        return round(raw / 2.55, 2)  # % pedal
    if name == "sc_min":
        return round(raw / 256.0, 4)  # fraction
    if name == "dr_scale":
        return round(raw / 32.0, 4)  # multiplier
    if name == "vl_gain":
        return round(raw / 4.0, 2)
    if name in ("al_rpm", "dr_rpm"):
        return [int(x) * 32 for x in raw]
    if name in ("al_up", "al_dn"):
        return [round(x / 32.0, 3) for x in raw]
    if name == "dr_cap":
        return [int(x) for x in raw]
    if name == "ls_kp":
        return round(raw / 256.0, 3)
    if name == "ls_kd":
        return round(raw / 32.0, 3)
    return raw


def _program_stats(stock_bin: bytes, prog_bin: bytes) -> dict:
    """High-level binary summary (no hex addresses): changed bytes and new code size."""
    if stock_bin == prog_bin:
        return dict(changed_bytes=0, new_code_bytes=0)
    changed = sum(a != b for a, b in zip(stock_bin, prog_bin))
    # Free flash region starts at 0xE0C98 (offset 0xE0C98 - 0x90010)
    free_ofs = 0xE0C98 - 0x90010
    new_code = sum(b != 0xFF for b in prog_bin[free_ofs:])
    return dict(changed_bytes=changed, new_code_bytes=new_code)


def _feature_state(feat: dict, prog_id: str, raw_map: dict[str, object]) -> str:
    """One of: 'stock' (not built into this program), 'on', 'off', 'always'."""
    in_progs = feat.get("in", [])
    if prog_id not in in_progs:
        return "stock"
    sw = feat.get("switch", "")
    if not sw:
        return "always"
    v = raw_map.get(sw)
    if v is None or v == 0:
        return "off"
    return "on"


def _raw_for_cal(cal_bytes: bytes | None, items: dict[str, object]) -> dict[str, object]:
    if not cal_bytes:
        return {}
    return {name: _decode_raw(cal_bytes, it) for name, it in items.items()}


def load() -> dict:
    """Full program comparison bundle served under /api/explain as `programs`."""
    if not TOML_PATH.is_file():
        return dict(versions=[], features=[])
    cfg = tomllib.loads(TOML_PATH.read_text())
    items = _item_map()
    live_names = _live_item_names()

    stock_entry = next((p for p in cfg["program"] if p["id"] == "stock"), None)
    stock_bytes = (SIMTEC / stock_entry["binary"]).read_bytes() if stock_entry and (SIMTEC / stock_entry["binary"]).is_file() else b""

    versions = []
    raw_by_prog: dict[str, dict[str, object]] = {}
    for p in cfg["program"]:
        bin_path = SIMTEC / p["binary"]
        cal_path = SIMTEC / p["cal"] if p.get("cal") else None
        bin_bytes = bin_path.read_bytes() if bin_path.is_file() else b""
        cal_bytes = cal_path.read_bytes() if cal_path and cal_path.is_file() else None
        raw_by_prog[p["id"]] = _raw_for_cal(cal_bytes, items) if p["id"] != "stock" else {}
        stats = _program_stats(stock_bytes, bin_bytes) if stock_bytes and bin_bytes else dict(changed_bytes=0, new_code_bytes=0)
        versions.append(dict(
            id=p["id"],
            name=p["name"],
            short=p.get("short", p["name"]),
            title=p["title"],
            status=p["status"],
            on_car=bool(p.get("on_car", False)),
            based_on=p.get("based_on", ""),
            base_cal=p.get("base_cal", ""),
            summary=p.get("summary", ""),
            cal_notes=p.get("cal_notes", []),
            tested=p.get("tested", ""),
            sha256=hashlib.sha256(bin_bytes).hexdigest()[:12] if bin_bytes else "",
            cal_sha256=hashlib.sha256(cal_bytes).hexdigest()[:12] if cal_bytes else "",
            **stats,
        ))

    features = []
    for f in cfg["feature"]:
        by_prog = {}
        for v in versions:
            pid = v["id"]
            rmap = raw_by_prog[pid]
            st = _feature_state(f, pid, rmap)
            beh = f.get("behavior", {}).get(pid)
            if not beh:
                beh = f.get("behavior", {}).get("stock", "") if st == "stock" else ""
            knobs = []
            if st != "stock":
                for k in f.get("knob", []):
                    val = _format_knob(k, rmap)
                    if val is None:
                        continue
                    item_key = k.get("item") or k.get("val_item") or ""
                    knobs.append(dict(
                        label=k["label"],
                        value=val,
                        live=bool(pid == "p3" and item_key in live_names),
                    ))
            vals = {}
            if st != "stock":
                for it_name in f.get("items", []):
                    pv = _physical_val(it_name, rmap.get(it_name), rmap)
                    if pv is not None:
                        vals[it_name] = pv
            by_prog[pid] = dict(state=st, behavior=beh, knobs=knobs, vals=vals)
        f_items = set(f.get("items", []))
        live_list = sorted(f_items & live_names)
        features.append(dict(
            id=f["id"],
            topic=f["topic"],
            title=f["title"],
            say=f["say"],
            why=f.get("why", ""),
            catch=f.get("catch", ""),
            safety=f.get("safety", ""),
            sim=f.get("sim", ""),
            detail=f.get("detail", ""),
            related=f.get("related", []),
            patches=f.get("patches", []),
            items=f.get("items", []),
            live_items=live_list,
            live=bool(live_list),
            by_prog=by_prog,
        ))
    return dict(versions=versions, features=features)


def problems(tids: set[str], sids: set[str]) -> list[str]:
    """Validate programs.toml against patches.py, topics/settings, and plain-English rules."""
    if not TOML_PATH.is_file():
        return ["programs.toml is missing"]
    cfg = tomllib.loads(TOML_PATH.read_text())
    bad: list[str] = []
    pids = [p["id"] for p in cfg.get("program", [])]
    if "stock" not in pids:
        bad.append("programs.toml: missing 'stock' program")
    for p in cfg.get("program", []):
        for k in ("id", "name", "title", "status", "binary"):
            if not p.get(k):
                bad.append(f"programs.toml: program {p.get('id')!r} missing {k}")
        if p.get("binary") and not (SIMTEC / p["binary"]).is_file():
            bad.append(f"programs.toml: program {p['id']!r} binary {p['binary']!r} does not exist")
        if p.get("cal") and not (SIMTEC / p["cal"]).is_file():
            bad.append(f"programs.toml: program {p['id']!r} cal {p['cal']!r} does not exist")

    seen_ids: set[str] = set()
    covered_patches: set[str] = set()
    covered_items: set[str] = set()
    mod = _load_patches()
    real_patches = {p.name for p in mod.PATCHES} if mod else set()
    real_items = {it.name for p in mod.PATCHES for it in p.items} if mod else set()

    for f in cfg.get("feature", []):
        fid = f.get("id", "?")
        if fid in seen_ids:
            bad.append(f"programs.toml: feature {fid!r} listed twice")
        seen_ids.add(fid)
        for k in ("id", "topic", "title", "say", "why", "safety", "in", "behavior"):
            if not f.get(k):
                bad.append(f"programs.toml: feature {fid!r} missing {k}")
        if f.get("topic") and f["topic"] not in tids:
            bad.append(f"programs.toml: feature {fid!r} uses unknown topic {f['topic']!r}")
        for r in f.get("related", []):
            if r not in tids and r not in sids:
                bad.append(f"programs.toml: feature {fid!r} links to unknown {r!r}")
        for pn in f.get("patches", []):
            if real_patches and pn not in real_patches:
                bad.append(f"programs.toml: feature {fid!r} names unknown patch {pn!r}")
            covered_patches.add(pn)
        for it in f.get("items", []):
            if real_items and it not in real_items:
                bad.append(f"programs.toml: feature {fid!r} names unknown item {it!r}")
            covered_items.add(it)
        sw = f.get("switch", "")
        if sw and real_items and sw not in real_items:
            bad.append(f"programs.toml: feature {fid!r} switch {sw!r} is not in patches.py")
        # Ensure stock + every included program has plain-English behavior
        beh = f.get("behavior", {})
        if not beh.get("stock"):
            bad.append(f"programs.toml: feature {fid!r} missing behavior.stock")
        for pid in f.get("in", []):
            if pid not in pids:
                bad.append(f"programs.toml: feature {fid!r} lists unknown program {pid!r}")
            if not beh.get(pid):
                bad.append(f"programs.toml: feature {fid!r} missing behavior.{pid}")
        # Plain-English rule: no hex addresses anywhere in user-facing text
        prose_fields = [f.get("title", ""), f.get("say", ""), f.get("why", ""), f.get("catch", ""),
                        f.get("safety", ""), f.get("sim", ""), f.get("detail", ""), *beh.values()]
        for text in prose_fields:
            m = HEX_PROSE_RE.search(str(text))
            if m:
                bad.append(f"programs.toml: feature {fid!r} contains hex address {m.group(0)!r} in plain-English text")

    if real_patches:
        for missing in sorted(real_patches - covered_patches):
            bad.append(f"programs.toml: patch {missing!r} from patches.py is not explained")
    if real_items:
        for missing in sorted(real_items - covered_items):
            bad.append(f"programs.toml: item {missing!r} from patches.py is not covered by any feature")
    return bad
