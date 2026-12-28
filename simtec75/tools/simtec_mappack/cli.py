"""Simtec 75 map pack. See docs/SIMTEC75_MAPPACK.md.

    python3 -m tools.simtec_mappack build                   # definition JSON + XDF from ecu/simtec75/re
    python3 -m tools.simtec_mappack serve [--port 8770] [--phone]   # browser pages: plain explanations, /details = viewer/editor
    python3 -m tools.simtec_mappack explain-check           # mistakes in the explanations, what is not explained yet
    python3 -m tools.simtec_mappack show <name|addr> [--bin f]
    python3 -m tools.simtec_mappack find <text>
    python3 -m tools.simtec_mappack diff <a> <b> [--md out.md] [--stubs]
    python3 -m tools.simtec_mappack check <bin> [--fix] [--out fixed.dr]
    python3 -m tools.simtec_mappack tunerpro-check [--export export.txt]   # TunerPro RT (Wine) reads the XDF correctly
    python3 -m tools.simtec_mappack stats
    python3 -m tools.simtec_mappack open [--cat Torque] [--partly]   # everything that is still unclear, and what is missing
"""
from __future__ import annotations

import argparse
import collections
import sys
from pathlib import Path

from . import definition, diff, xdf


def cmd_build(a):
    d = definition.build()
    definition.save(d)
    p = xdf.write(d)
    items = d["items"]
    c = collections.Counter(it["kind"] for it in items)
    named = collections.Counter(it["kind"] for it in items if it.get("name"))
    print(f"{len(items)} items -> {definition.DEF_PATH.relative_to(definition.ROOT)}, {p.relative_to(definition.ROOT)}")
    for k in sorted(c):
        print(f"  {k:7} {c[k]:5}  named {named[k]}")


def _find(d, key):
    k = key.lower()
    for it in d["items"]:
        if it["id"] == k.removeprefix("0x") or (it.get("name") or "").lower() == k or it["title"].lower() == k:
            return it
    try:
        a = int(k, 16)
        for it in d["items"]:
            if it["addr"] <= a <= it["end"]:
                return it
    except ValueError:
        pass
    return None


def cmd_show(a):
    d = definition.load()
    it = _find(d, a.item)
    if not it:
        sys.exit(f"no item {a.item!r} (try: find)")
    blob = diff.load_bin(Path(a.bin)) if a.bin else (definition.SPS / "SA58300A.dr").read_bytes()
    print(xdf.describe(it))
    cells = diff._cells(blob, it)
    fmt = lambda eq, v: diff._fmt(eq, v)
    ca, ra = it.get("col_axis"), it.get("row_axis")
    head = [fmt(ca["eq"], v) for v in diff._axis(blob, ca)] if ca else [str(i) for i in range(it["cols"])]
    rl = [fmt(ra["eq"], v) for v in diff._axis(blob, ra)] if ra else [str(i) for i in range(it["rows"])]
    w = max(7, max(len(x) for x in head + [fmt(it["eq"], v) for v in cells]) + 1)
    print()
    if it["kind"] != "scalar":
        print(" " * 9 + "".join(h.rjust(w) for h in head))
    for r in range(it["rows"]):
        row = cells[r * it["cols"]:(r + 1) * it["cols"]]
        print((rl[r] if it["kind"] != "scalar" else "value").rjust(9) + "".join(fmt(it["eq"], v).rjust(w) for v in row))


def cmd_find(a):
    d = definition.load()
    q = a.text.lower()
    for it in d["items"]:
        hay = " ".join([it["title"], it.get("comment") or "", " ".join(it.get("readers", [])), it["category"]]).lower()
        if q in hay:
            print(f"{it['addr']:05X}  {it['kind']:6} {it['category'][:18]:18} {it['title']}")


def cmd_diff(a):
    A, B = diff.load_bin(Path(a.a)), diff.load_bin(Path(a.b))
    rep = diff.diff(A, B)
    md = diff.markdown(rep, Path(a.a).name, Path(a.b).name)
    if a.md:
        Path(a.md).write_text(md)
        print(f"wrote {a.md}")
    else:
        print(md)
    if a.stubs:
        print("\n# CalPatcher calls for ecu/simtec75/custom/build.py (fill in GROUP, COMPLAINTS and REASON):")
        print("\n".join(diff.stubs(rep, B)))
    if rep["errors"]:
        sys.exit(1)


def cmd_check(a):
    blob = Path(a.bin).read_bytes()
    marker = b""
    if len(blob) == definition.CAL_LEN + 4:
        blob, marker = blob[:definition.CAL_LEN], blob[definition.CAL_LEN:]
    probs = diff.check(blob)
    print("\n".join(probs) if probs else "OK: size, IDs, main CRC and Level-2 sum")
    if a.fix and probs:
        fixed = diff.fix(blob)
        left = diff.check(fixed)
        out = Path(a.out or a.bin)
        out.write_bytes(fixed + (marker if out == Path(a.bin) else b""))
        print(f"fixed checksums -> {out}" + (f"; still: {left}" if left else ""))
        if left:
            sys.exit(1)
    elif probs:
        sys.exit(1)


def cmd_tunerpro(a):
    from . import tunerpro
    blob = (definition.SPS / "SA58300A.dr").read_bytes()
    exp = Path(a.export) if a.export else None
    if exp is None:
        # always the same folder: TunerPro opens its last bin when it starts, and stops with an error if that is gone
        tmp = tunerpro.TP_EXE.parents[3] / "simtec_check"
        tmp.mkdir(exist_ok=True)
        (tmp / "SA58300A.bin").write_bytes(blob)
        exp = tmp / "export.txt"
        print(f"running TunerPro RT under Wine/Xvfb in {tmp} ...")
        if not tunerpro.drive(xdf.XDF_PATH, tmp / "SA58300A.bin", exp, shot=tmp / "tunerpro.png"):
            sys.exit("TunerPro export failed (see the screenshot in the temp folder)")
    n, probs = tunerpro.compare(exp, blob)
    print(f"{n} items compared with TunerPro's export: {len(probs)} problem(s)")
    print("\n".join(probs[:50]))
    sys.exit(1 if probs else 0)


def cmd_stats(a):
    d = definition.load()
    items = d["items"]
    maps = [i for i in items if i["kind"] in ("map1d", "map2d")]
    axes = [ax for i in maps for ax in (i.get("row_axis"), i.get("col_axis")) if ax]
    print(f"items {len(items)}: maps {len(maps)} (named {sum(1 for i in maps if i.get('name'))}), scalars "
          f"{sum(1 for i in items if i['kind'] == 'scalar')} (named "
          f"{sum(1 for i in items if i['kind'] == 'scalar' and i.get('name'))}), arrays "
          f"{sum(1 for i in items if i['kind'] == 'array')}")
    print(f"axes {len(axes)}: input known {sum(1 for x in axes if x['input'] != '?')}, physical unit "
          f"{sum(1 for x in axes if x['unit'] != 'raw')}; values with units {sum(1 for i in items if i['unit'] != 'raw')}")
    print(f"{'by category':32} {'items':>7}" + "".join(f"{k:>9}" for k in definition.CLARITY))
    c = collections.Counter(i["category"] for i in items)
    n = collections.Counter((i["category"], i["clarity"]) for i in items)
    for k, v in c.most_common():
        print(f"  {k:30} {v:7}" + "".join(f"{n[k, q] or '-':>9}" for q in definition.CLARITY))
    print(f"  {'all':30} {len(items):7}" + "".join(f"{sum(i['clarity'] == q for i in items):9}" for q in definition.CLARITY))
    f = collections.Counter(x for i in items for x in i["flags"])
    print("flags:", dict(f.most_common()))


def cmd_open(a):
    want = ("unclear", "partly") if a.partly else ("unclear",)
    n = 0
    for it in definition.load()["items"]:
        if it["clarity"] in want and a.cat.lower() in it["category"].lower():
            n += 1
            print(f"{it['addr']:05X} [{it['clarity']}] {it['title']} ({it['category']}): {it['comment'] or '-'}")
            for x in it["open"]:
                print(f"        {x}")
    print(f"{n} items")


def main(argv=None):
    p = argparse.ArgumentParser(prog="python3 -m tools.simtec_mappack", description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = p.add_subparsers(dest="cmd", required=True)
    sp.add_parser("build", help="regenerate definition JSON and XDF").set_defaults(f=cmd_build)
    s = sp.add_parser("show", help="print one item")
    s.add_argument("item")
    s.add_argument("--bin")
    s.set_defaults(f=cmd_show)
    s = sp.add_parser("find", help="search titles, comments, readers")
    s.add_argument("text")
    s.set_defaults(f=cmd_find)
    s = sp.add_parser("diff", help="item-level diff with safety checks")
    s.add_argument("a")
    s.add_argument("b")
    s.add_argument("--md")
    s.add_argument("--stubs", action="store_true")
    s.set_defaults(f=cmd_diff)
    s = sp.add_parser("check", help="checksums and IDs (simtec_flash rules)")
    s.add_argument("bin")
    s.add_argument("--fix", action="store_true")
    s.add_argument("--out")
    s.set_defaults(f=cmd_check)
    s = sp.add_parser("tunerpro-check", help="verify TunerPro RT reads the XDF like the definition")
    s.add_argument("--export", help="existing TunerPro text export (skips running TunerPro)")
    s.set_defaults(f=cmd_tunerpro)
    sp.add_parser("stats", help="coverage summary").set_defaults(f=cmd_stats)
    s = sp.add_parser("open", help="list what is still unclear and what is missing")
    s.add_argument("--cat", default="", help="only this category (part of the name)")
    s.add_argument("--partly", action="store_true", help="also the partly clear items")
    s.set_defaults(f=cmd_open)
    s = sp.add_parser("serve", help="browser pages: plain explanations and the map viewer")
    s.add_argument("--port", type=int, default=8770)
    s.add_argument("--host", default="127.0.0.1")
    s.add_argument("--phone", action="store_true", help="also open it to other devices in the same network")
    s.set_defaults(f=lambda a: __import__(f"{__package__}.server", fromlist=["serve"]).serve(a.host, a.port, a.phone))
    s = sp.add_parser("explain-check", help="check the plain-language texts and list what still needs explaining")
    s.set_defaults(f=lambda a: sys.exit(__import__(f"{__package__}.explain", fromlist=["cli"]).cli(a)))
    a = p.parse_args(argv)
    a.f(a)
