"""Check how TunerPro RT reads the generated XDF, using its "File > Export Data To Text File" output.

    python3 -m tools.simtec_mappack tunerpro-check export.txt [--bin ecu/simtec75/sps/SA58300A.dr]

`drive()` produces that export headlessly: TunerPro RT under Wine on an Xvfb display, driven with xdotool
(see docs/SIMTEC75_MAPPACK.md). The comparison itself needs only the text file: every table and scalar TunerPro
printed is matched by title to the definition and its values are recomputed independently from the bin.
"""
from __future__ import annotations

import os
import re
import subprocess
import time
from pathlib import Path

from . import definition, dtypes, xdf


def parse_export(path: Path) -> dict:
    """{title: dict(kind='table', cols=[...], rows=[(rowlabel, [cells])], units) | dict(kind='scalar', value)}."""
    out, cur = {}, None
    lines = Path(path).read_text(errors="replace").splitlines()
    i = 0
    while i < len(lines):
        ln = lines[i]
        if ln.startswith("TABLE: "):
            title = ln[7:].rstrip()
            cur = out[title] = dict(kind="table", cols=None, rows=[], units="")
            i += 1
            continue
        if ln.startswith("SCALAR: "):
            body = ln[8:]
            m = re.match(r"^(.*?)\s{2,}(-?[\d.]+)\s*(.*)$", body)
            if m:
                out[m.group(1).rstrip()] = dict(kind="scalar", value=float(m.group(2)), units=m.group(3).strip())
            cur = None
            i += 1
            continue
        if cur is not None:
            if ln.startswith("  Cell Units:"):
                cur["units"] = ln.split(":", 1)[1].strip()
            elif re.match(r"^\s+[-\d.]+(\s+[-\d.]+)*\s*$", ln):
                # keep the text: wide values run together in TunerPro's fixed-width export, so cells are split later
                # with the item's known number of decimals
                if cur["cols"] is None:
                    cur["cols"] = ln
                else:
                    label, _, rest = ln.strip().partition(" ")
                    cur["rows"].append((label, rest))
        i += 1
    return out


def _nums(text: str, dec: int) -> list[float]:
    if dec == 0:
        return [float(x) for x in text.split()]
    return [float(x) for x in re.findall(r"-?\d+\.\d{%d}" % dec, text)]


def _val(eq, raw):
    return eval(eq.replace("X", f"({raw})"), {"__builtins__": {}})


def compare(export: Path, blob: bytes, d: dict | None = None) -> tuple[int, list[str]]:
    """Return (items checked, problems)."""
    d = d or definition.load()
    exp = parse_export(export)
    problems, checked = [], 0
    for it in d["items"]:
        title = xdf.title(it)
        e = exp.get(title)
        if e is None:
            problems.append(f"{title}: missing from export")
            continue
        dec = xdf._decimals(it["eq"])
        tol = 0.5 * 10 ** -dec + 1e-6
        raw = dtypes.read(blob, it["addr"] - definition.BASE, it["dtype"], it["rows"] * it["cols"])
        vals = [_val(it["eq"], r) for r in raw]
        checked += 1
        if it["kind"] == "scalar":
            if e["kind"] != "scalar" or abs(e["value"] - vals[0]) > tol:
                problems.append(f"{title}: scalar {e.get('value')} != {vals[0]}")
            continue
        grid = [vals[r * it["cols"]:(r + 1) * it["cols"]] for r in range(it["rows"])]
        got = [_nums(cells, dec) for _, cells in e["rows"]]
        if len(got) != it["rows"]:
            problems.append(f"{title}: {len(got)} rows exported, {it['rows']} expected")
            continue
        ok = lambda g: all(len(a) == len(b) and all(abs(x - y) <= tol for x, y in zip(a, b)) for a, b in zip(g, grid))
        if not (ok(got) or ok(got[::-1])):
            problems.append(f"{title}: cell values differ")
            continue
        ca = it.get("col_axis")
        if ca:
            ax = [_val(ca["eq"], r) for r in dtypes.read(blob, ca["addr"] - definition.BASE, ca["dtype"], ca["n"])]
            atol = 0.5 * 10 ** -xdf._decimals(ca["eq"]) + 1e-6
            cols = _nums(e["cols"], xdf._decimals(ca["eq"])) if e["cols"] else []
            if len(cols) != len(ax) or any(abs(x - y) > max(atol, 0.0051) for x, y in zip(cols, ax)):
                problems.append(f"{title}: column axis {cols[:4]} != {ax[:4]}")
    return checked, problems


# ---------------------------------------------------------------------------------------------------------------------
WINESERVER = next((p for p in ("/usr/bin/wineserver", "/usr/lib/x86_64-linux-gnu/wine/wineserver",
                                 "/usr/lib/wine/wineserver") if Path(p).exists()), "wineserver")
TP_EXE = Path.home() / ".wine-tunerpro/drive_c/Program Files (x86)/TunerPro RT/TunerPro.exe"


def _x(*args, display):
    subprocess.run(["xdotool", *args], env={**os.environ, "DISPLAY": display}, check=False)


def _focus_main(display):
    """Wine may place the main window anywhere and leaves it without focus after a dialog (there is no window
    manager): put it where drive() clicks and focus it."""
    _x("search", "--onlyvisible", "--name", "^TunerPro RT - ", "windowmove", "200", "155", "windowfocus",
       display=display)
    time.sleep(2)


def _winpath(p: Path) -> str:
    return "Z:" + str(p.resolve()).replace("/", "\\")


def drive(xdf_path: Path, bin_path: Path, out_txt: Path, display: str = ":57", shot: Path | None = None):
    """Run TunerPro RT headless (Xvfb + Wine), load XDF and bin, export all data to out_txt. Coordinates are for
    TunerPro RT 5.00.10305 at 1600x1000 with the default window placement."""
    env = {**os.environ, "DISPLAY": display, "WINEPREFIX": str(TP_EXE.parents[3]), "WINEDEBUG": "-all"}
    xv = subprocess.Popen(["Xvfb", display, "-screen", "0", "1600x1000x24"], stdout=subprocess.DEVNULL,
                          stderr=subprocess.DEVNULL)
    tp = None
    try:
        time.sleep(2)
        tp = subprocess.Popen(["wine", str(TP_EXE)], cwd=TP_EXE.parent, env=env, stdout=subprocess.DEVNULL,
                              stderr=subprocess.DEVNULL)
        time.sleep(20)
        _x("mousemove", "897", "590", "click", "1", display=display)      # nag screen: Continue
        time.sleep(4)
        _focus_main(display)
        _x("key", "ctrl+e", display=display)                              # XDF > Select XDF
        time.sleep(3)
        _x("type", "--delay", "15", _winpath(xdf_path), display=display)
        _x("key", "Return", display=display)
        time.sleep(15)
        _focus_main(display)
        _x("key", "ctrl+o", display=display)                              # File > Open Bin
        time.sleep(3)
        _x("type", "--delay", "15", _winpath(bin_path), display=display)
        _x("key", "Return", display=display)
        time.sleep(6)
        _focus_main(display)
        _x("mousemove", "219", "166", "click", "1", display=display)      # File
        time.sleep(1)
        _x("mousemove", "286", "314", "click", "1", display=display)      # Export Data To Text File
        time.sleep(3)
        if out_txt.exists():
            out_txt.unlink()
        _x("type", "--delay", "15", _winpath(out_txt), display=display)
        _x("key", "Return", display=display)
        for _ in range(60):
            time.sleep(1)
            if out_txt.exists() and out_txt.stat().st_size > 100000:
                time.sleep(3)
                break
        if shot:
            subprocess.run(["import", "-window", "root", str(shot)], env=env, check=False)
    finally:
        if tp:
            subprocess.run([WINESERVER, "-k"], env=env, check=False)
        xv.terminate()
    return out_txt.exists()
