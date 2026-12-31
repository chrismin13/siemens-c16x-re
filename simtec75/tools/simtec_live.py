#!/usr/bin/env python3
"""Live on-the-fly RAM tuning & trip flight recorder for Simtec 75 custom program p3.

Talks standard KWP2000 over HS-CAN (OP-COM):
  - $27 01/02 security unlock (using simtec_seedkey)
  - $23 ReadMemoryByAddress to inspect 0xD780-0xD7FF
  - $3D WriteMemoryByAddress to tweak p3's 64-byte live RAM overlay (0xD7C0-0xD7FF) while running
  - $3D 00 00 00 00 to reload clean flash defaults immediately (key-off also reloads defaults)

Examples:
    python3 -m tools.simtec_live --params
    python3 -m tools.simtec_live -p /dev/ttyUSB0 list
    python3 -m tools.simtec_live -p /dev/ttyUSB0 set vl_on=1 sc_jerk=24 fc_step=35
    python3 -m tools.simtec_live -p /dev/ttyUSB0 diff
    python3 -m tools.simtec_live -p /dev/ttyUSB0 save my_session.json --bake SA58300A_v12_p3_tuned.dr
    python3 -m tools.simtec_live -p /dev/ttyUSB0 log 0xE15A 0xE4E6 0xE58A 0xE58C 0xD3B8 0xE4D6 0xCB34 0xFDBE
    python3 -m tools.simtec_live -p /dev/ttyUSB0 reset
    python3 -m tools.simtec_live -p /dev/ttyUSB0 flight
"""
import argparse
import datetime
import json
import sys
from pathlib import Path

# Keep live-overlay layout in sync with ecu/simtec75/program/patches.py (0xD7C0-0xD7FF)
LIVE_BASE = 0xD7C0
LIVE_SIZE = 64

# (name, offset_from_D7C0, width_bytes, max_safe_or_None, description)
PARAMS = (
    ("sc_on",      0x10, 1, 1,    "S-curve jerk limiter + soft 0 Nm lash crossing (0/1)"),
    ("sc_min",     0x11, 1, 255,  "S-curve step scale at 0 Nm (/256, default 112 = 44%)"),
    ("sc_jerk",    0x12, 1, 255,  "S-curve max torque-step change per 10 ms (1/32 Nm, default 28)"),
    ("dr_on",      0x13, 1, 1,    "Ford C1 Damping Air Reserve pre-fill (0/1)"),
    ("sc_band",    0x14, 2, 255,  "S-curve 0 Nm half-width (1/32 Nm, default 192 = +-6 Nm, max 255)"),
    ("ls_res_max", 0x16, 2, 384,  "Low-RPM anti-stall spark cushion max (1/32 Nm, default 192 = 6 Nm, max 384)"),
    ("ls_res_rpm", 0x18, 2, 2000, "Low-RPM spark cushion fade-out RPM (default 1250)"),
    ("ls_res_ped", 0x1A, 1, 100,  "Low-RPM spark cushion fade-out pedal count (default 30 = 12%)"),
    ("ls_on",      0x1B, 1, 1,    "Light-pedal idle support anti-stall (0/1)"),
    ("ls_nostack", 0x1C, 1, 1,    "Idle-I anti-stacking handoff on first pedal touch (0/1)"),
    ("ls_ns_gain", 0x1D, 1, 128,  "Idle-I anti-stacking gain (1/32 Nm per pedal count, default 32)"),
    ("pf_on",      0x1E, 1, 1,    "4x finer 10-bit bottom pedal interpolation (0/1)"),
    ("pf_max",     0x1F, 1, 60,   "Top pedal count for 4x fine interpolation (default 60 = 23.5%, max 60)"),
    ("p10_on",     0x20, 1, 1,    "10 ms pedal-to-torque sampling rate (0/1)"),
    ("al_on",      0x21, 1, 1,    "Legacy air_lead throttle overshoot (0/1, default 0)"),
    ("fc_on",      0x22, 1, 1,    "Silky fuel-cut re-entry ramp on 0-pedal coast to idle (0/1)"),
    ("fc_step",    0x23, 1, 128,  "Fuel-cut re-entry ramp step per 10 ms (1/32 Nm, default 40)"),
    ("iz_on",      0x24, 1, 1,    "Freeze negative idle-I wind-up while coasting (0/1)"),
    ("iz_band",    0x25, 1, 60,   "RPM above idle target / 10 to freeze negative idle-I (default 10 = +100 rpm)"),
    ("fi_on",      0x26, 1, 1,    "Fan relay spin-up inrush torque pulse (0/1)"),
    ("fi_nm",      0x27, 1, 8,    "Fan inrush pulse amplitude, whole Nm (default 4, max 8)"),
    ("el_on",      0x28, 1, 1,    "Fast electrical-load catch on >0.4 V (>=0.5 V) dip (0/1)"),
    ("el_nm",      0x29, 1, 8,    "Max electrical-dip catch, whole Nm (default 4, max 8)"),
    ("ac_on",      0x2A, 1, 1,    "Fast A/C compressor load lead (0/1)"),
    ("ac_cap",     0x2B, 1, 12,   "Max fast A/C load lead, whole Nm (default 8, max 12)"),
    ("cg_on",      0x2C, 1, 1,    "Cold-only post-start high-idle glide (0/1)"),
    ("cg_rpm",     0x2D, 1, 250,  "Cold-start extra RPM (default 160, max 250)"),
    ("cg_sec",     0x2E, 1, 40,   "Cold-start glide duration, seconds (default 20, max 40)"),
    ("oi_on",      0x2F, 1, 1,    "Freeze modelled oil temp while KOEO (0/1)"),
    ("cr_sh_on",   0x30, 1, 1,    "Cruise survives quick manual gear shifts (0/1)"),
    ("cr_so_on",   0x31, 1, 1,    "Cruise smooth glide-off on stalk Cancel (0/1)"),
    ("cr_sm_on",   0x32, 1, 1,    "Cruise 10 ms demand smoothing (0/1)"),
    ("cr_so_rate", 0x33, 1, 100,  "Cruise stalk Cancel glide rate x8 per 10 ms (default 25; 0=off, else min 15)"),
    ("vl_on",      0x34, 1, 1,    "Optional VVT cam load lead on tip-in (0/1, default 0)"),
    ("vl_gain",    0x35, 1, 64,   "VVT cam lead gain (default 24)"),
    ("tl_on",      0x36, 1, 2,    "100 Hz fast-log frames (0=off, 1=0x7F0, 2=0x7F0+0x7F1)"),
    ("tr_on",      0x37, 1, 1,    "4 Hz rich telemetry 0x7F2-0x7F6 + trip flight recorder (0/1)"),
    ("op_on",      0x38, 1, 1,    "Ford C2 hot-oil exhaust cam park protection (0/1)"),
    ("dr_scale",   0x39, 1, 64,   "Ford C1 Damping Air Reserve global scale /32 (default 32 = 1.0x, max 64)"),
    ("opm_on",     0x3A, 1, 1,    "Safe oil-prime Cancel mode with flashing cluster MIL (0/1)"),
    ("pp_dly_on",  0x3B, 1, 1,    "Delayed crank pre-prime after long pump idle (0/1)"),
    ("cr_cl_max",  0x3C, 2, 500,  "Cruise max clutch shift hold, 10 ms (default 350 = 3.5 s, max 500)"),
)
BY_NAME = {p[0]: p for p in PARAMS}


def _open_unlocked(port: str):
    from tools.ecu_log import HsCan
    from tools.simtec_seedkey import keygen
    h = HsCan(port)
    seed = h.request(bytes([0x27, 0x01]))
    if not seed or seed[0] != 0x67 or len(seed) < 4:
        raise SystemExit(f"$27 01 failed: {seed.hex(' ') if seed else 'no reply'}")
    key = keygen(seed[2], seed[3])
    r = h.request(bytes([0x27, 0x02, (key >> 8) & 0xFF, key & 0xFF]))
    if not r or r[0] != 0x67:
        raise SystemExit(f"$27 02 unlock failed: {r.hex(' ') if r else 'no reply'}")
    return h


def _write_3d(h, addr: int, data: bytes):
    req = bytes([0x3D, (addr >> 16) & 0xFF, (addr >> 8) & 0xFF, addr & 0xFF, len(data)]) + data
    r = h.request(req)
    if not r or r[0] != 0x7D:
        raise SystemExit(f"$3D write 0x{addr:06X} ({len(data)} B) rejected: {r.hex(' ') if r else 'no reply'}")
    return r


def _decode_overlay(buf: bytes) -> dict:
    out = {
        "tl_a": [int.from_bytes(buf[i:i + 2], "little") for i in range(0, 8, 2)],
        "tl_b": [int.from_bytes(buf[i:i + 2], "little") for i in range(8, 16, 2)],
    }
    for name, ofs, w, _, _ in PARAMS:
        out[name] = int.from_bytes(buf[ofs:ofs + w], "little")
    return out


def _load_build():
    prog_dir = Path(__file__).resolve().parent.parent / "program"
    if str(prog_dir) not in sys.path:
        sys.path.insert(0, str(prog_dir))
    import build
    return build


def _diff_against_defaults(cur: dict) -> dict:
    build = _load_build()
    changed = {}
    for k, v in cur.items():
        if k in build.VALUES and build.VALUES[k] != v:
            changed[k] = {"default": build.VALUES[k], "live": v}
    return changed


def _print_overlay(buf: bytes):
    cur = _decode_overlay(buf)
    print("Fast-log 0x7F0:", " ".join(f"0x{a:04X}" for a in cur["tl_a"]))
    print("Fast-log 0x7F1:", " ".join(f"0x{a:04X}" for a in cur["tl_b"]))
    print()
    for name, ofs, w, mx, desc in PARAMS:
        v = cur[name]
        print(f"  {name:11s} = {v:5d}   (0x{LIVE_BASE + ofs:04X}, {w}B, max {mx:4d})  {desc}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-p", "--port", default="/dev/ttyUSB0", help="OP-COM serial device (default /dev/ttyUSB0)")
    ap.add_argument("--params", action="store_true", help="list all live-tunable parameter names offline and exit")
    sub = ap.add_subparsers(dest="cmd")
    sub.add_parser("list", help="read and print all live RAM tuning parameters")
    sub.add_parser("diff", help="show only live RAM parameters that differ from build.py defaults")
    psv = sub.add_parser("save", help="dump live RAM parameters to JSON and optionally bake a flashable .dr calibration")
    psv.add_argument("output", help="JSON file to save live tuning snapshot into")
    psv.add_argument("--base", default="v12", help="base calibration name for --bake (default: v12)")
    psv.add_argument("--bake", help="optional path to write a CRC-fixed flashable .dr with these live values baked in")
    ps = sub.add_parser("set", help="write one or more live parameters (e.g. vl_on=1 sc_jerk=24)")
    ps.add_argument("pairs", nargs="+", help="name=value pairs")
    pl = sub.add_parser("log", help="swap the 8 high-speed fast-log RAM addresses (even hex words)")
    pl.add_argument("addrs", nargs=8, help="8 even RAM addresses (4 for 0x7F0, 4 for 0x7F1)")
    sub.add_parser("reset", help="reload all 64 live RAM bytes from flash defaults ($3D 00 00 00 00)")
    sub.add_parser("flight", help="read the trip flight recorder and live status summary")
    args = ap.parse_args()

    if args.params or not args.cmd:
        for name, ofs, w, mx, desc in PARAMS:
            print(f"{name:11s}  0x{LIVE_BASE + ofs:04X} ({w}B, max {mx:4d})  {desc}")
        return

    h = _open_unlocked(args.port)
    try:
        if args.cmd == "list":
            buf = h.read_mem(LIVE_BASE, LIVE_SIZE)
            if not buf or len(buf) != LIVE_SIZE:
                raise SystemExit("failed to read live RAM overlay 0xD7C0-0xD7FF")
            _print_overlay(buf)
        elif args.cmd == "diff":
            buf = h.read_mem(LIVE_BASE, LIVE_SIZE)
            if not buf or len(buf) != LIVE_SIZE:
                raise SystemExit("failed to read live RAM overlay 0xD7C0-0xD7FF")
            changed = _diff_against_defaults(_decode_overlay(buf))
            if not changed:
                print("Live RAM matches build.py defaults (no active tweaks).")
            else:
                print(f"{len(changed)} live change(s) vs build.py defaults:")
                for k, d in changed.items():
                    print(f"  {k:11s}: {d['default']} -> {d['live']}")
        elif args.cmd == "save":
            buf = h.read_mem(LIVE_BASE, LIVE_SIZE)
            if not buf or len(buf) != LIVE_SIZE:
                raise SystemExit("failed to read live RAM overlay 0xD7C0-0xD7FF")
            cur = _decode_overlay(buf)
            changed = _diff_against_defaults(cur)
            snap = {
                "saved_at": datetime.datetime.now().isoformat(timespec="seconds"),
                "changed": changed,
                "values": cur,
            }
            Path(args.output).write_text(json.dumps(snap, indent=2) + "\n")
            print(f"Saved live tuning snapshot ({len(changed)} change(s)) to {args.output}")
            for k, d in changed.items():
                print(f"  {k:11s}: {d['default']} -> {d['live']}")
            if args.bake:
                build = _load_build()
                src = build.SIMTEC / f"custom/out/SA58300A_custom_{args.base}.dr"
                merged = build.CAL_OVERRIDES.get(args.base, {}) | cur
                cal = build.calibration(src.read_bytes(), values=merged, ramps=build.RAMPS, check_overheat=True)
                Path(args.bake).write_bytes(cal)
                import hashlib
                print(f"Baked ready-to-flash calibration -> {args.bake} (sha {hashlib.sha256(cal).hexdigest()[:8]})")
        elif args.cmd == "set":
            for pair in args.pairs:
                if "=" not in pair:
                    raise SystemExit(f"expected name=value, got {pair!r}")
                name, raw = pair.split("=", 1)
                if name not in BY_NAME:
                    raise SystemExit(f"unknown parameter {name!r} (run --params to list)")
                _, ofs, w, mx, _ = BY_NAME[name]
                v = int(raw, 0)
                if v < 0 or v >= (1 << (8 * w)):
                    raise SystemExit(f"{name}: {v} does not fit in {w} byte(s)")
                _write_3d(h, LIVE_BASE + ofs, v.to_bytes(w, "little"))
                rb = h.read_mem(LIVE_BASE + ofs, w)
                got = int.from_bytes(rb, "little") if rb else None
                note = " (clamped by ECU safety ceiling)" if got is not None and got != v else ""
                print(f"{name} -> {got}{note}")
        elif args.cmd == "log":
            words = [int(a, 0) for a in args.addrs]
            if any(w & 1 for w in words):
                raise SystemExit("all fast-log RAM addresses must be even")
            payload = b"".join(w.to_bytes(2, "little") for w in words)
            _write_3d(h, LIVE_BASE, payload)
            rb = h.read_mem(LIVE_BASE, 16)
            got = [int.from_bytes(rb[i:i + 2], "little") for i in range(0, 16, 2)]
            print("0x7F0:", " ".join(f"0x{x:04X}" for x in got[:4]))
            print("0x7F1:", " ".join(f"0x{x:04X}" for x in got[4:]))
        elif args.cmd == "reset":
            _write_3d(h, 0, b"")
            print("Reloaded live RAM overlay from flash defaults.")
        elif args.cmd == "flight":
            st = h.read_mem(0xD7A8, 24)
            if not st or len(st) != 24:
                raise SystemExit("failed to read flight recorder RAM 0xD7A8-0xD7BF")
            pp_idle_s = int.from_bytes(st[0:2], "little")
            op_st = st[4]
            vrest = st[6] * 0.102
            vmin = (st[7] * 0.102) if st[7] != 0xFF else 0.0
            ect_pk = st[8] * 0.75 - 48.0 if st[8] else 0.0
            oil_pk = st[9] - 40 if st[9] else 0
            knk_pk = st[10] * 0.375
            misf_pk = st[11]
            crk_ms = int.from_bytes(st[12:14], "little") * 10
            rpm_dip = int.from_bytes(st[14:16], "little")
            lv_seq = st[19]
            lc_last = int.from_bytes(st[22:24], "little") / 32.0
            print(f"Battery pre-crank rest : {vrest:.2f} V")
            print(f"Battery crank minimum  : {vmin:.2f} V  (crank duration: {crk_ms} ms)")
            print(f"Post-start lowest RPM  : {rpm_dip if rpm_dip != 0xFFFF else 0} rpm")
            print(f"Peak coolant / oil     : {ect_pk:.1f} C / {oil_pk} C")
            print(f"Worst knock retard     : -{knk_pk:.2f} deg   | Total misfires: {misf_pk}")
            print(f"Pump idle timer        : {pp_idle_s} s   | Oil-prime state: 0x{op_st:02X}")
            print(f"Last load-catch boost  : +{lc_last:.2f} Nm   | Live-tune writes this trip: {lv_seq}")
    finally:
        h.close()


if __name__ == "__main__":
    main()
