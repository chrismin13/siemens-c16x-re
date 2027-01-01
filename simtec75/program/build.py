#!/usr/bin/env python3
"""Builds the changed ECU program and calibrations that use it. Nothing here talks to an ECU.

    python3 ecu/simtec75/program/build.py            # out/O758301C_p3.BIN and out/SA58300A_<cal>_p3.dr
    python3 ecu/simtec75/program/build.py --list     # patch listing
"""
import argparse
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SIMTEC = HERE.parent
REPO = SIMTEC.parent
sys.path[:0] = [str(REPO), str(SIMTEC / "tools"), str(HERE)]

from patches import CAL, CODE, FW, OFFSET, PAGE, PATCHES  # noqa: E402
import lint  # noqa: E402
import simtec_cks  # noqa: E402
import simtec_maps as sm  # noqa: E402
from simtec_emu.asm import assemble  # noqa: E402

STOCK = SIMTEC / "sps/O758301C.BIN"
BASE = 0x90010
VERSION = "p3"
KEEP_OUT = ((0x90000, 0x91000), (0x9099C, 0x90A5F), (0xA3000, 0xA88B5))      # checksum records and variant bytes, Level-2 tables, library and Level-2 code

# Values for the new items. Reasons and simulations: README.md
VALUES = {
    # p1/p2 air lead (kept switchable; in p3 Ford-style Damping Air Reserve handles tip-in air pre-fill cleanly via spark)
    "al_on": 0,
    "al_cap": 1500,
    "al_rpm": [25, 38, 50, 63, 94, 125, 156, 188],                          # 800 1216 1600 2016 3008 4000 4992 6016 rpm
    "al_up": [24, 24, 20, 16, 8, 4, 0, 0],
    "al_dn": [0, 0, 0, 0, 0, 0, 0, 0],
    "pp_on": 1,
    "cs_on": 0, "cs_grid": 10 * 128, "cs_near": 64, "ch_on": 1, "ch_rep": 100,                     # clicks 2 km/h stock, held jumps in tens every 1 s
    "ct_on": 1, "ct_hold": 300,                                                                   # 3 s
    "fl_dly": 3,
    "oh_on": 1, "oh_hi": 210, "oh_lo": 206, "oh_deb": 200, "oh_every": 1000, "oh_id": 0x279,      # 109.5 and 106.5 C, after 2 s, every 10 s
    "oh_chime": [0x20, 3, 0x3C, 5, 0x7F], "oh_lamp": 1, "oh_gauge": 0xFF,
    "tl_on": 2, "tl_id": 0x7F0,
    "tl_a": [0xE15A, 0xE4E6, 0xE55E, 0xE4D6], "tl_b": [0xD3B4, 0xD788, 0xCB34, 0xFDBE],
    # Idle support (p2 core + p3 anti-stacking & low-RPM spark cushion; 576 = 18 Nm keeps >120 counts L2 margin even at 20 C 60 Nm clutch dump)
    "ls_on": 1, "ls_up": 8, "ls_dn": 12, "ls_kp": 51, "ls_kd": 32, "ls_band": 60, "ls_imax": 576, "ls_pdmax": 576, "ls_fade": 4,
    "ls_nostack": 1, "ls_ns_gain": 32,
    "ls_res_max": 192, "ls_res_rpm": 1250, "ls_res_ped": 30,                                      # 6.0 Nm below 850 rpm, fades to 0 by 1250 rpm / 12% pedal
    # p3 Phase 1: Ford-style 10 ms pedal sampling + 4x fine 10-bit bottom pedal (0..23.5% travel)
    "p10_on": 1, "pf_on": 1, "pf_max": 60,
    # p3 Phase 1: S-curve jerk limiter (continuous everywhere; 64 = 2.0 Nm/10 ms^2 cuts jerk ~4x while keeping 100 ms firm tip-in) + Ford SIM29 C1 Damping Air Reserve
    "sc_on": 1, "sc_band": 192, "sc_min": 112, "sc_jerk": 64,
    "dr_on": 1, "dr_rpm": [25, 38, 50, 63, 94, 125, 156, 188], "dr_cap": [16, 16, 14, 11, 7, 3, 0, 0], "dr_scale": 32,
    # p3 Phase 1: Ford SIM29 C2 hot-oil exhaust cam park protection (106 C <= 1408 rpm, 135 C anywhere)
    "op_on": 1, "op_lo": 146, "op_hi": 175, "op_rpm": 44,
    # p3 Phase 2: Silky fuel-cut re-entry, coast idle-I freeze, transient load catches
    # Note: ac_on defaults to 0 because Opel's factory ac_compressor_ctrl already pre-leads A/C torque by 700 ms before clutch close
    # with a built-in 130% inrush boost (m_ac_torque_on_fade = 83/64) and 0 ms filter lag into v_tq_loss (0xE646).
    "fc_on": 1, "fc_step": 40,                                                                    # 1.25 Nm/10 ms (~160 ms smooth re-entry)
    "iz_on": 1, "iz_band": 10,                                                                    # freeze neg idle I > idle_target + 100 rpm while rolling
    "fi_on": 1, "fi_nm": 4,                                                                       # +4.0 Nm decaying ~0.9 s fan relay pre-inrush pulse
    "el_on": 1, "el_nm": 4,                                                                       # up to +4.0 Nm fast catch on >0.4 V (>=0.5 V) electrical dip
    "ac_on": 0, "ac_cap": 8,                                                                      # OFF by default (stock 700 ms pre-lead + 130% boost already handles A/C); live-toggleable
    # p3 Phase 2: Cold-only post-start high-idle glide + KOEO oil-temp bug fix
    "cg_on": 1, "cg_rpm": 160, "cg_sec": 20, "cg_ect": 124,                                       # +160 rpm over 20 s when ECT < 45 C (capped <=1150 rpm)
    "oi_on": 1,
    # p3 Phase 2: Cruise control upgrades (shift survival, smooth Cancel glide-off, 10 ms smoothing)
    "cr_sh_on": 1, "cr_cl_max": 350, "cr_so_on": 1, "cr_sm_on": 1, "cr_so_rate": 25,
    # p3 Phase 2: Starting & mechanical care (delayed crank pre-prime, safe oil-prime with flashing cluster MIL)
    "opm_on": 1, "pp_dly_on": 1, "pp_dly_t": 150, "pp_idle_thr": 180,
    # p3 Phase 2: Rich 4 Hz HS-CAN telemetry + flight recorder, $3D live RAM tuning, optional VVT cam lead (OFF by default)
    "tr_on": 1, "lv_on": 1, "vl_on": 0, "vl_gain": 24,
}
# Per-calibration overrides so the generic stock 105 C thermostat build does not false-alarm in normal traffic
# (stock 105 C fan stages are 108/110/112/114/116 C, vs 98/100/105 C on the 96 C mechanical thermostat build).
CAL_OVERRIDES = {
    "v12_stock_tstat": {
        "oh_hi": 219, "oh_lo": 215,                                                               # 116.25 C on / 113.25 C off (above fan stages 1-3)
        "op_lo": 152,                                                                             # 112 C low-RPM oil cam park (vs 106 C on 96 C stat)
    },
    "v13_stock_tstat": {
        "oh_hi": 219, "oh_lo": 215,                                                               # 116.25 C on / 113.25 C off (above fan stages 1-3)
        "op_lo": 152,                                                                             # 112 C low-RPM oil cam park (vs 106 C on 96 C stat)
    },
}
# With Damping Air Reserve + S-curve active, keep v12/v13's tuned Normal tip-in ramps at 1.0x (no blind 1.4x stretching).
RAMPS = 1.0
CRUISE = ((0x708AA, 2 * 128),             # c_cru_tap_step: clicks stock 2 km/h (held button jumps in tens via ch_on)
          (0x70894, 35 * 128))            # c_cru_tap_delta_max, stock 20 km/h: room for three jumps ahead of the car
ONE_TOUCH_STARTER = (0x7075A, 200)        # c_starter_keyoff_abort: 2.0 s one-touch crank (safe on p3 because ct_on cuts on clutch-up)
IGNPATH_BLEND_DN = (0x70594, 8192)        # c_ignpath_blend_dn: ~80 ms spark-torque blend-down (stock 360 = 1.82 s) so Damping Air Reserve actually holds torque via spark!
TQ_RES_ON_HYST = (0x7096C, 32)            # c_tq_res_on_hyst: 1.00 Nm hysteresis on 3.00 Nm torque-reserve switch (stock 0 -> eliminates chatter as ls_res_max fades!)
TIP_IN = (0x922D8, 0x922E4, 0x922F0)      # descriptors of the pass maps, rpm x gear, u8


def names():
    out = dict(FW, page=PAGE)
    for p in PATCHES:
        for i in p.items:
            out[i.name], out[i.name + "_ofs"] = 0x4000 | (OFFSET + i.at), OFFSET + i.at
    return out


def program(patches=PATCHES):
    """The changed program, and [(name, hooks, code address, code, labels)]."""
    img, at, listing, syms = bytearray(STOCK.read_bytes()), CODE, [], names()
    for p in patches:
        code, labels = assemble(p.source, at, syms)
        if set(img[at - BASE:at - BASE + len(code)]) != {0xFF}:
            raise SystemExit(f"{p.name}: {at:06x} is not free")
        for hook, old, entry in p.hooks:
            o, old = hook - BASE, bytes.fromhex(old)
            if img[o:o + 4] != old or len(old) != 4:
                raise SystemExit(f"{p.name}: unexpected code at {hook:06x}")
            if any(a - 4 < hook < b for a, b in KEEP_OUT):
                raise SystemExit(f"{p.name}: hook inside a protected range")
            e = labels[entry]
            img[o:o + 4] = bytes((0xDA, e >> 16, e & 0xFF, e >> 8 & 0xFF))      # calls
        img[at - BASE:at - BASE + len(code)] = code
        listing.append((p.name, tuple(h for h, *_ in p.hooks), at, code, labels))
        for k, v in labels.items():
            if k.startswith("pub_"):
                syms[k] = v
        at = (at + len(code) + 15) & ~15
    lint.lint_patches(patches, listing)
    return simtec_cks.fix_bytes(bytes(img)), listing


def calibration(source: bytes, values=None, patches=PATCHES, ramps=1.0, check_overheat=False):
    """Equip a base calibration with the p3 feature items (and optional ramp scaling)."""
    img, values = bytearray(source), VALUES | (values or {})
    if check_overheat and values.get("oh_on") == 1:
        # Sanity guard: overheat chime/lamp threshold must sit above fan stage 2 (ax_fan_ect_up[2] @ 0x71332)
        fan_s2_c = int.from_bytes(source[0x71332 - 0x70000:0x71334 - 0x70000], "little") * 0.75 / 4.0 - 48.0
        oh_hi_c = values["oh_hi"] * 0.75 - 48.0
        oh_lo_c = values["oh_lo"] * 0.75 - 48.0
        if oh_hi_c <= fan_s2_c or oh_lo_c >= oh_hi_c:
            raise SystemExit(
                f"overheat warning ({oh_hi_c:.2f}/{oh_lo_c:.2f} C) conflicts with base cal fan stage 2 ({fan_s2_c:.2f} C)"
            )
    for desc in TIP_IN:
        d, x, y = sm.desc(desc, 3)
        for o in range(d - 0x70000, d - 0x70000 + len(sm.axis_b(x)) * len(sm.axis_b(y))):
            img[o] = min(255, round(img[o] * ramps))
    if values["ch_on"] == 1:
        for a, v in CRUISE:
            img[a - 0x70000:a - 0x70000 + 2] = v.to_bytes(2, "little")
    if values.get("ct_on") == 1:
        a, v = ONE_TOUCH_STARTER
        img[a - 0x70000:a - 0x70000 + 2] = v.to_bytes(2, "little")
    if values.get("dr_on") == 1:
        a, v = IGNPATH_BLEND_DN
        img[a - 0x70000:a - 0x70000 + 2] = v.to_bytes(2, "little")
    if values.get("ls_on") == 1:
        a, v = TQ_RES_ON_HYST
        img[a - 0x70000:a - 0x70000 + 2] = v.to_bytes(2, "little")
    for p in patches:
        for i in p.items:
            d, o = i.encode(values[i.name]), i.address - 0x70000
            if set(img[o:o + len(d)]) != {0xFF}:
                raise SystemExit(f"{i.name}: {i.address:05x} is not free")
            img[o:o + len(d)] = d
    return simtec_cks.fix_bytes(bytes(img))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--list", action="store_true")
    p.add_argument("--cal", nargs="*", default=["v13", "v13_stock_tstat"], help="calibrations to equip, default v13 and v13_stock_tstat")
    a = p.parse_args()
    prog, listing = program()
    for name, hooks, at, code, _ in listing:
        print(f"{name}: hooks {' '.join(f'{h:06x}' for h in hooks)}, code {at:06x}-{at + len(code) - 1:06x} ({len(code)} bytes)")
        if a.list:
            print("  " + code.hex(" ", 2))
    if a.list:
        return
    out = HERE / "out"
    out.mkdir(exist_ok=True)
    (out / f"O758301C_{VERSION}.BIN").write_bytes(prog)
    for c in a.cal:
        src = SIMTEC / f"custom/out/SA58300A_custom_{c}.dr"
        (out / f"SA58300A_{c}_{VERSION}.dr").write_bytes(
            calibration(src.read_bytes(), values=CAL_OVERRIDES.get(c), ramps=RAMPS, check_overheat=True)
        )
    for f in sorted(out.glob(f"*_{VERSION}.*")):
        _, stored, computed, *_ = simtec_cks.check(f.read_bytes())
        print(f"{f.relative_to(REPO)}: CRC {'ok' if stored == computed else 'WRONG'}")


if __name__ == "__main__":
    main()
