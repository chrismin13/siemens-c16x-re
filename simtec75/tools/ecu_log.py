#!/usr/bin/env python3
"""Read-only engine ECU (Simtec 75) logger over the OP-COM on HS-CAN (OBD pins 6/14, 500 kbps).

Nothing here writes to the ECU: it only sends read requests (GMLAN $1A, OBD mode 01, $AA data
streaming, optionally $23 read-memory probes) and records every reply with a timestamp.

The HS-CAN setup is the one VAUX-COM uses (traces/vauxcom_engine/, docs/ECU_SIMTEC75.md §3):
    8e 02 · 84 02 · 20 22 · 20 23 · 8e 01 · 81 02   (MS-CAN uses 20 24 / 81 06)

Usage (ignition on; engine running for `log`):
    python3 -m tools.ecu_log -p /dev/ttyUSB1 ident
    python3 -m tools.ecu_log -p /dev/ttyUSB1 pids                       # which OBD mode 01 PIDs exist
    python3 -m tools.ecu_log -p /dev/ttyUSB1 log --out traces/<date>_ecu/drive.log
    python3 -m tools.ecu_log -p /dev/ttyUSB1 log --dpids 10,11,12,13,14 --out ...
    python3 -m tools.ecu_log -p /dev/ttyUSB1 probe-mem                  # does $23 work? (read-only)
    python3 -m tools.ecu_log -p /dev/ttyUSB1 loads --out traces/<date>_ecu/loads.log       # fan/battery/AC/pump, fast
    python3 -m tools.ecu_log -p /dev/ttyUSB1 drive-diag --out traces/<date>_ecu/diag.log   # torque/idle detail, slow

`loads` streams the fan state, battery voltage, AC, fuel pump command, rpm, pedal, throttle and torque several times
a second and marks every fan, AC compressor and pump change by itself: use it to catch the fan pulling the revs down.
`drive-diag` reads more of the torque and idle calculation, but takes about 1.5 s per sample.

Log format: candump-style "(epoch) hscan ID#DATA [TX]" plus "# (epoch) note" lines, like the other traces.
Press Enter during `log` to drop a marker line (e.g. "jab", "lift-off"), Ctrl+C to stop.
"""
import argparse
import json
import os
import select
import struct
import sys
import time

from .dpid_decode import DPIDS
try:
    from opcom_linux import OpCom
except ImportError:
    try:
        from common.opcom import OpCom
    except ImportError:
        from .opcom import OpCom

ECU_TX, ECU_RX, DPID_RX = 0x7E0, 0x7E8, 0x5E8
TESTER_PRESENT = (0x101, bytes.fromhex("fe013e"))

HSCAN_INIT = [
    b"\xac\x01", b"\x74", b"\x73\x01\x00\xfb", b"\x73\x02\x30\xec", b"\x73\x03",
    b"\x8e\x02", b"\x84\x02", b"\x20\x22", b"\x20\x23", b"\x8e\x01",
    b"\x81\x02",  # 500 kbps
]

# DIDs VAUX-COM reads for identification (GMLAN $1A)
IDENT_DIDS = {0x90: "VIN", 0x97: "engine", 0xCB: "part no", 0xC1: "SW version", 0xDB: "broadcast code",
              0x73: "program", 0x7B: "program date", 0x71: "family", 0x96: "cal family", 0x99: "prog date",
              0x98: "tester", 0x2E: "config word"}

# OBD mode 01 PIDs: (name, decoder)
PIDS = {
    0x04: ("load %", lambda d: d[0] * 100 / 255),
    0x05: ("coolant C", lambda d: d[0] - 40),
    0x0B: ("MAP kPa", lambda d: d[0]),
    0x0C: ("rpm", lambda d: (d[0] * 256 + d[1]) / 4),
    0x0D: ("km/h", lambda d: d[0]),
    0x0E: ("timing deg", lambda d: d[0] / 2 - 64),
    0x0F: ("IAT C", lambda d: d[0] - 40),
    0x11: ("throttle %", lambda d: d[0] * 100 / 255),
    0x45: ("rel throttle %", lambda d: d[0] * 100 / 255),
    0x47: ("throttle B %", lambda d: d[0] * 100 / 255),
    0x49: ("pedal D %", lambda d: d[0] * 100 / 255),
    0x4A: ("pedal E %", lambda d: d[0] * 100 / 255),
    0x4C: ("cmd throttle %", lambda d: d[0] * 100 / 255),
    0x5A: ("rel pedal %", lambda d: d[0] * 100 / 255),
}
DEFAULT_LOG_PIDS = [0x0C, 0x49, 0x11, 0x0D, 0x04, 0x0E, 0x4C, 0x05]

# Simtec 75 RAM variables worth reading if $23 works (docs/ECU_SIMTEC75.md §5)
RAM_VARS = {0xE16A: "idle target rpm", 0xCBC6: "speed km/h (byte)", 0xE4BE: "driver demand",
            0xE58A: "filtered torque", 0xE4E6: "torque target", 0xFDBE: "engine state bits"}


class HsCan:
    def __init__(self, port: str, logf=None, filters: list[int] | None = None):
        self.op = OpCom(port)
        self.logf = logf
        self.t0 = time.monotonic()
        iface, fw = self.op.init_interface()
        self.note(f"OP-COM {iface} fw {fw}")
        for seq in HSCAN_INIT:
            resp, _ = self.op.cmd(seq, timeout=0.5)
            if resp is None:
                raise RuntimeError(f"OP-COM HS-CAN init step {seq.hex()} timed out")
        masks = [0xFFFFFFFF, 0xFFFFFFFF]
        flt = list(filters) if filters is not None else [DPID_RX, 0, ECU_RX, 0, 0x101, 0x100]
        while len(flt) < 6:
            flt.append(0)
        self.op.cmd(b"\x83\x01" + struct.pack("<I", masks[0]))
        self.op.cmd(b"\x83\x02" + struct.pack("<I", masks[1]))
        for idx, cid in enumerate(flt[:6], start=3):
            self.op.cmd(bytes([0x83, idx]) + struct.pack("<I", cid))
        self.op.cmd(b"\x82\x03")
        self.op.cmd(b"\x82\x01")
        self.last_tp = 0.0
        self.on_frame = None  # callback(cid, data) for every received frame

    # --- logging -----------------------------------------------------------------------
    def note(self, text: str):
        print(text, flush=True)
        if self.logf:
            self.logf.write(f"# ({time.time():.6f}) {text}\n")
            self.logf.flush()

    def _log(self, cid: int, d: bytes, tx: bool = False, ok: bool = True):
        if self.logf:
            sfx = (" TX" if ok else " TX NOACK") if tx else ""
            self.logf.write(f"({time.time():.6f}) hscan {cid:03X}#{d.hex().upper()}{sfx}\n")

    def _rx(self, frames):
        for cid, d in frames:
            self._log(cid, d)
            if self.on_frame:
                self.on_frame(cid, d)

    def send(self, cid: int, d: bytes):
        resp, buffered = self.op.send_can(cid, d)
        self._log(cid, d, tx=True, ok=resp is not None)
        self._rx(buffered)
        return buffered

    def pump(self, duration: float):
        """Read and log frames for `duration` seconds."""
        self._rx(self.op.read_can_for(duration))

    def tester_present(self, every: float = 2.0):
        if time.monotonic() - self.last_tp >= every:
            self.send(*TESTER_PRESENT)
            self.last_tp = time.monotonic()

    # --- requests ----------------------------------------------------------------------
    def request(self, payload: bytes, timeout: float = 0.5) -> bytes | None:
        """Single-frame ISO-TP request to the ECU; handles single/multi-frame replies. Logs everything."""
        assert len(payload) <= 7
        req_sid = payload[0]
        pos_sid = req_sid + 0x40
        result = bytearray()
        state = {"len": None, "done": False}

        def matches(data: bytes) -> bool:
            if not data:
                return False
            if data[0] == 0x7F:
                return len(data) >= 2 and data[1] == req_sid
            if data[0] != pos_sid:
                return False
            if req_sid in (0x01, 0x1A) and len(payload) >= 2:
                return len(data) >= 2 and data[1] == payload[1]
            if req_sid == 0x23 and len(payload) >= 4:
                # Simtec 75 only accepts the 24-bit form 23 <a2> <a1> <a0> <len16>; the reply echoes the address:
                # 63 <a2> <a1> <a0> <data...>. Replies come ~50 ms late, so the echo is what pairs them.
                return len(data) >= 4 and data[1:4] == payload[1:4]
            return True

        def handle(cid, d):
            if cid != ECU_RX or not d or state["done"]:
                return
            pci = d[0] >> 4
            if pci == 0:
                sf = d[1:1 + (d[0] & 0x0F)]
                if len(sf) >= 3 and sf[0] == 0x7F and sf[1] == req_sid and sf[2] == 0x78:  # response pending
                    return
                if not matches(sf):
                    return
                result[:] = sf
                state["done"] = True
            elif pci == 1:
                if not matches(d[2:8]):
                    return
                state["len"] = ((d[0] & 0x0F) << 8) | d[1]
                result[:] = d[2:8]
                self.send(ECU_TX, bytes.fromhex("30000a0000000000"))
            elif pci == 2 and state["len"] is not None:
                result.extend(d[1:8])
                if len(result) >= state["len"]:
                    del result[state["len"]:]
                    state["done"] = True

        prev = self.on_frame

        def chained(cid, d):
            handle(cid, d)
            if prev:
                prev(cid, d)

        self.on_frame = chained
        try:
            self.send(ECU_TX, bytes([len(payload)]) + payload + b"\x55" * (7 - len(payload)))
            deadline = time.monotonic() + timeout
            while not state["done"] and time.monotonic() < deadline:
                self._rx(self.op.read_can_for(0.02))
        finally:
            self.on_frame = prev
        return bytes(result) if state["done"] else None

    def close(self, stop_dpids: bool = False):
        try:
            if stop_dpids:
                self.request(b"\xaa\x00", timeout=0.3)
        finally:
            self.op.close()

    def read_mem(self, addr: int, size: int, timeout: float | None = None) -> bytes | None:
        """Read `size` contiguous bytes (1..251) from Simtec 75 RAM via $23 (24-bit form, no security)."""
        assert 1 <= size <= 251
        if timeout is None:
            timeout = max(0.8, 0.5 + (size // 7 + 1) * 0.025)
        r = self.request(bytes([0x23]) + addr.to_bytes(3, "big") + bytes([0x00, size]), timeout=timeout)
        if not r or r[0] != 0x63 or len(r) < 4 + size:
            return None
        return r[4:4 + size]


# Contiguous $23 RAM blocks for `drive-diag` (compact, zero overlap with excluded immo 0xCC81..0xCCFB)
DIAG_BLOCKS = [
    ("tq_in",  0xE4BC,  44),  # E4BC..E4E7: load_tq (AC+fan+alternator), pedal_demand, blends, tq_max/min, tq_target
    ("tq_out", 0xE588,  20),  # E588..E59B: tq_ind_req, tq_damped, damp_gap
    ("idle",   0xD3B4,  46),  # D3B4..D3E1: idle P/D/I, grad_f16, pd_tq, preload, reserve
    ("rpm",    0xE15A,  30),  # E15A..E177: rpm, idle_target, idle_err_raw/err, rpm_idle_ratio, ovr_err
    ("state",  0xCBC5,  68),  # CBC5..CC08: gear, speed, eng_state, fc_exit_rpm32
    ("ped",    0xCB35,   2),  # CB35: v_pedal_pos (single-frame reply)
    ("thr",    0xD0BC,   4),  # D0BC..D0BF: thr_angle, thr_setpoint (single-frame reply)
    ("act",    0xCFF2,  12),  # CFF2..CFFD: tq_act_eff, tq_air_req_reserve
    ("flags",  0xFD3E,  18),  # FD3E..FD4F: cru_flags2, drv_flags, idle_cl_flags
    ("fan",    0xC805,   2),  # C805 fan stage, C806 fan relay bits (single-frame reply)
    ("ubatt",  0xCD3A,   1),  # battery voltage, 0.1 V/bit (single-frame reply)
]
# Slowly changing values: `drive-diag` reads one of these per cycle in turn and holds the others.
SLOW_BLOCKS = [
    ("ect",     0xCB55, 1),   # coolant
    ("ac",      0xC741, 13),  # C741 AC state .. C74D refrigerant pressure
    ("ac_load", 0xE5F6, 2),   # AC compressor load torque
    ("fan_load", 0xE632, 2),  # radiator fan load torque
    ("alt_load", 0xE614, 2),  # alternator load torque
]
ENG_STATE_NAMES = {0: "stop", 1: "start", 2: "idle", 3: "part", 4: "overrun", 5: "fuelcut"}


def _u8(b: bytes, base: int, addr: int) -> int:
    return b[addr - base]


def _u16(b: bytes, base: int, addr: int) -> int:
    return struct.unpack_from("<H", b, addr - base)[0]


def _s16(b: bytes, base: int, addr: int) -> int:
    return struct.unpack_from("<h", b, addr - base)[0]


def decode_diag_blocks(blocks: dict[str, bytes]) -> dict:
    """Decode raw $23 block replies from DIAG_BLOCKS into a flat dict of engineering values."""
    d: dict = {}
    if b := blocks.get("ped_adc"):
        d["ped1_adc"] = _u16(b, 0xE43E, 0xE43E)
        d["ped2_adc"] = _u16(b, 0xE43E, 0xE440)
    if b := blocks.get("tq_in") or blocks.get("tq_in_legacy"):
        base = 0xE4BC if "tq_in" in blocks else 0xE4BE
        if base == 0xE4BC:
            d["load_tq"] = _s16(b, base, 0xE4BC)
        d["ped_demand_pct"] = round(_u16(b, base, 0xE4BE) * 100.0 / 32768.0, 2)
        d["standstill_blend_pct"] = round(_u16(b, base, 0xE4C4) * 100.0 / 65535.0, 1)
        d["sport_blend_pct"] = round(_u16(b, base, 0xE4CA) * 100.0 / 65535.0, 1)
        d["tq_max"] = _s16(b, base, 0xE4CC)
        d["tq_min"] = _s16(b, base, 0xE4D6)
        d["min_comb"] = _s16(b, base, 0xE4D8)
        d["antistall_k_sel"] = _s16(b, base, 0xE4DA)
        d["antistall_k_f"] = _s16(b, base, 0xE4DC)
        d["antistall_k_raw"] = _s16(b, base, 0xE4DE)
        d["antistall_tq"] = _s16(b, base, 0xE4E0)
        d["tq_target"] = _s16(b, base, 0xE4E6)
    if b := blocks.get("tq_out"):
        base = 0xE588
        d["tq_ind_req"] = _s16(b, base, 0xE588)
        d["tq_damped"] = _s16(b, base, 0xE58A)
        d["tq_ind_req_b"] = _s16(b, base, 0xE58E)
        d["tq_ign_in"] = _s16(b, base, 0xE590)
        d["tq_ind_target"] = _s16(b, base, 0xE592)
        d["tq_ign_lp"] = _s16(b, base, 0xE594)
        d["standstill_reserve"] = _s16(b, base, 0xE596)
        d["tq_damp_gap"] = _s16(b, base, 0xE59A)
    if b := blocks.get("idle"):
        base = 0xD3B4
        d["idle_p"] = _s16(b, base, 0xD3B4)
        d["idle_d"] = _s16(b, base, 0xD3B6)
        d["idle_i"] = _s16(b, base, 0xD3B8)
        d["idle_pd"] = _s16(b, base, 0xD3C0)
        d["idle_preload"] = _s16(b, base, 0xD3D0)
        d["idle_reserve"] = _s16(b, base, 0xD3E0)
    if b := blocks.get("rpm"):
        base = 0xE15A
        d["rpm"] = _u16(b, base, 0xE15A)
        d["segment_4us"] = _u16(b, base, 0xE15C)
        d["idle_target"] = _u16(b, base, 0xE16A)
        d["idle_err_raw"] = _s16(b, base, 0xE16C)  # frozen above 2500 rpm unless idle control is on (0c8390)
        d["idle_err"] = _s16(b, base, 0xE170)
        d["rpm_idle_ratio"] = round(_u16(b, base, 0xE172) / 8192.0, 3)
        d["idle_ovr_err_f"] = _s16(b, base, 0xE176)
    if b := blocks.get("ped"):
        d["ped_pos_raw"] = b[0]
        d["ped_pos_pct"] = round(b[0] * 100.0 / 255.0, 2)
    if b := blocks.get("ect"):
        d["ect_c"] = round(b[0] * 0.75 - 48.0, 2)
    if b := blocks.get("state"):
        base = 0xCBC5
        d["gear"] = _u8(b, base, 0xCBC5)
        d["speed_kmh"] = _u8(b, base, 0xCBC6)
        st = _u8(b, base, 0xCC01)
        d["eng_state"] = st
        d["eng_state_name"] = ENG_STATE_NAMES.get(st, str(st))
        d["fc_exit_noac_rpm"] = _u8(b, base, 0xCC06) * 32
        d["fc_exit_rpm"] = _u8(b, base, 0xCC08) * 32
        d["pump_on"] = _u8(b, base, 0xCBD2) == 0  # 0xCBD2 = reasons to keep the fuel pump off
    if b := blocks.get("thr"):
        d["thr_angle"] = _u16(b, 0xD0BC, 0xD0BC)
        d["thr_setpoint"] = _u16(b, 0xD0BC, 0xD0BE)
    if b := blocks.get("act"):
        base = 0xCFF2
        d["tq_act_eff"] = _s16(b, base, 0xCFF2)
        d["tq_eff_q15"] = _u16(b, base, 0xCFF6)
        d["tq_act_ind"] = _s16(b, base, 0xCFF8)
        d["tq_air_req_res"] = _s16(b, base, 0xCFFC)
    if b := blocks.get("flags"):
        base = 0xFD3E
        cru2 = _u16(b, base, 0xFD3E)
        drv = _u16(b, base, 0xFD40)
        icl = _u16(b, base, 0xFD4E)
        d["flags_hex"] = {"fd3e": f"{cru2:04X}", "fd40": f"{drv:04X}", "fd4e": f"{icl:04X}"}
        d["clutch"] = bool(drv & (1 << 7))
        d["engaged"] = bool(drv & (1 << 13))
        d["flare"] = bool(drv & (1 << 15))
        d["idle_cl"] = bool(icl & (1 << 2))
        d["above_idle_exit"] = bool(cru2 & (1 << 12))
    if b := blocks.get("eng_flags"):
        engf = _u16(b, 0xFDBE, 0xFDBE)
        d["idle_state"] = bool(engf & (1 << 2))
    if b := blocks.get("fan"):
        d["fan_stage"] = b[0]
        d["fan_relays"] = b[1] & 0x0F
    if b := blocks.get("ubatt"):
        d["ubatt_v"] = round(b[0] * 0.1, 1)
    if b := blocks.get("ac"):
        d["ac_state"] = _u8(b, 0xC741, 0xC741)
        d["ac_pressure_raw"] = _u8(b, 0xC741, 0xC74D)
    for name in ("ac_load", "fan_load", "alt_load"):  # 1/32 Nm, negative = drag the ECU makes up for
        if b := blocks.get(name):
            d[f"{name}_tq"] = _s16(b, 0, 0)
    return d


# --- `loads`: fast $AA stream -----------------------------------------------------------
LOAD_DPIDS = [0x03, 0x04, 0x10, 0x11, 0x13, 0x14, 0x16]
# Two-byte reads (single-frame replies, so they can run while the $AA stream is on), one after the other
LOAD_MEMS = [(0xE632, "fan_load_tq"), (0xE614, "alt_load_tq"), (0xE5F6, "ac_load_tq"), (0xD3B8, "idle_i")]
LOAD_KEYS = {"ubatt_v", "rpm", "idle_target_rpm", "speed_kmh", "coolant_c", "iat_c", "pedal_pct",
             "throttle1_pct", "tq_actual", "tq_act_minus_tgt", "spark_adv_deg"}


def decode_load_dpid(frame: bytes) -> dict:
    """Decode one 0x5E8 DPID frame into the plain values `loads` records."""
    if len(frame) < 8 or frame[0] not in DPIDS:
        return {}
    d = {name: fn(frame, off) for off, name, fn, _ in DPIDS[frame[0]] if name in LOAD_KEYS}
    if frame[0] == 0x03:
        # 0xC806: low 4 bits = fan relays, bit (stage + 3) = fan stage, 0 = off
        d["fan_stage"] = max(0, (frame[1] >> 4).bit_length())
        d["fan_relays"] = frame[1] & 0x0F
        d["ac_compressor"] = bool(frame[3] & 1)
        d["ac_request"] = bool(frame[3] & 2)
    elif frame[0] == 0x04:
        d["ignition"] = bool(frame[1] & 1)
        d["main_relay"] = bool(frame[1] & 2)
        d["pump_on"] = bool(frame[1] & 4)
    elif frame[0] == 0x11:
        d["ac_pressure_raw"] = frame[7]
    return d


def cmd_ident(h: HsCan, _args):
    for did, name in IDENT_DIDS.items():
        r = h.request(bytes([0x1A, did]))
        if r and r[0] == 0x5A:
            v = r[2:]
            txt = v.decode("latin1") if all(32 <= b < 127 for b in v) else v.hex(" ")
            h.note(f"DID {did:02X} {name:15s} {txt}")
        else:
            h.note(f"DID {did:02X} {name:15s} -> {r.hex(' ') if r else 'no reply'}")


def cmd_pids(h: HsCan, _args):
    supported = []
    for base in (0x00, 0x20, 0x40, 0x60):
        r = h.request(bytes([0x01, base]))
        if not r or r[0] != 0x41 or len(r) < 6:
            h.note(f"PIDs {base:02X}: {r.hex(' ') if r else 'no reply'}")
            break
        bits = int.from_bytes(r[2:6], "big")
        for i in range(32):
            if bits & (1 << (31 - i)):
                supported.append(base + i + 1)
        if not bits & 1:
            break
    h.note("supported mode 01 PIDs: " + " ".join(f"{p:02X}" + (f"({PIDS[p][0]})" if p in PIDS else "") for p in supported))


def cmd_probe_mem(h: HsCan, _args):
    """GMLAN $23 ReadMemoryByAddress, 24-bit form (the only one the Simtec 75 accepts; RAM needs no security,
    except the immobiliser area 0xCC81-0xCCFB). Read-only."""
    for addr, name in RAM_VARS.items():
        r = h.request(bytes([0x23]) + addr.to_bytes(3, "big") + b"\x00\x02", timeout=0.3)
        h.note(f"$23 {addr:05X} ({name}): {r.hex(' ') if r else 'no reply'}")


def cmd_program_room(h: HsCan, args):
    """What the changed program (ecu/simtec75/program) needs to be true on the car: RAM 0xD77E-0xD7FF unused and room on the stacks. Read-only."""
    a, seen, changed, failed = 0xD77E, None, set(), 0
    end = time.monotonic() + args.duration
    while True:
        r = h.read_mem(a, 0xD800 - a)
        if r is None:
            failed += 1
        else:
            changed |= {a + i for i, (x, y) in enumerate(zip(r, seen or r)) if x != y}
            seen = r
        stack = h.read_mem(0xF988, 4)
        if time.monotonic() > end:
            break
        time.sleep(1)
    if seen is None:
        h.note("RAM not readable")
        return
    h.note(f"0xD77E-0xD7FF: {seen.hex(' ')}")
    h.note("changed: " + (" ".join(f"{x:04X}" for x in sorted(changed)) or "nothing, as expected") + (f" ({failed} reads failed)" if failed else ""))
    if stack:
        h.note(f"least free stack since the ECU woke up: system {stack[0] | stack[1] << 8}, user {stack[2] | stack[3] << 8} bytes (p2 wants 40 on each)")


IMMO_FILTERS = [0x380, 0x381, 0x480, 0x488, 0x490, 0x100]


def cmd_sniff_immo(h: HsCan, args):
    """100% passive HS-CAN hardware-filtered capture of CIM <-> ECU immobiliser frames (zero TX)."""
    t0 = time.monotonic()
    count = 0

    def on_frame(cid, d):
        nonlocal count
        count += 1
        dt = time.monotonic() - t0
        print(f"[{dt:7.3f}s] {cid:03X}#{d.hex(' ').upper()}", flush=True)

    h.on_frame = on_frame
    h.note(f"passive HS-CAN immo sniff active (filters: {', '.join(f'0x{x:03X}' for x in IMMO_FILTERS)}); duration={args.duration}s")
    deadline = (time.monotonic() + args.duration) if args.duration > 0 else None
    try:
        while deadline is None or time.monotonic() < deadline:
            h.pump(0.1)
            if h.logf:
                h.logf.flush()
    except KeyboardInterrupt:
        pass
    h.note(f"sniff stopped ({count} frames)")


def cmd_boot_check(h: HsCan, args):
    """Read-only Route D verification (16_immobiliser.md §9):
    1. $27 01 -> seed, compute key via simtec_seedkey, $27 02 -> unlock (single attempt, RAM-only).
    2. $23 read 0x003D00..0x003D2F (boot header, stored seed/key pair, hw/kernel id, 0x3D22).
    3. $23 read 0x088000 (251 B) and 0x090010 (251 B) to verify 19-bit flash aliasing against local files,
       plus 0x084000 (4 B) to verify stock window exclusion (expect NRC 0x31).
    4. Optionally (--dump-dir) dump the full readable boot regions 0x000000-0x003EFF and 0x088000-0x08FFFF.
    """
    from tools.simtec_seedkey import keygen

    h.tester_present(every=0.0)
    # Step 1: $27 01 (retry if NRC 0x37 power-on 11 s delay still active)
    seed_resp = None
    for attempt in range(12):
        h.tester_present()
        r = h.request(b"\x27\x01", timeout=0.8)
        if r and r[:3] == b"\x7f\x27\x37":
            h.note(f"$27 01 -> NRC 0x37 (power-up delay still active; waiting 2 s, {attempt + 1}/12)")
            h.pump(2.0)
            continue
        seed_resp = r
        break

    if not seed_resp:
        h.note("$27 01 -> no reply (is ignition ON?)")
        return
    h.note(f"$27 01 -> {seed_resp.hex(' ')}")
    if seed_resp[0] != 0x67 or len(seed_resp) < 4:
        h.note("unexpected $27 01 reply; stopping")
        return

    seed = int.from_bytes(seed_resp[2:4], "big")
    if seed == 0:
        h.note("seed is 00 00 (already unlocked!)")
    else:
        key = keygen(seed)
        h.note(f"seed=0x{seed:04X} -> simtec_seedkey(variant 0x0A) key=0x{key:04X}")
        key_resp = h.request(b"\x27\x02" + key.to_bytes(2, "big"), timeout=0.8)
        h.note(f"$27 02 {key:04X} -> {key_resp.hex(' ') if key_resp else 'no reply'}")
        if not key_resp or key_resp[0] != 0x67:
            h.note("security unlock did NOT succeed; stopping without retry")
            return
        h.note("UNLOCKED ($27 level 2 active)")

    # Step 2: $23 read 0x003D00..0x003D2F
    h.tester_present()
    hdr = h.read_mem(0x003D00, 0x30, timeout=2.0)
    if hdr is None:
        h.note("$23 003D00 (48 B) failed")
    else:
        h.note(f"$23 003D00..003D2F: {hdr.hex(' ')}")
        ascii_str = "".join(chr(b) if 32 <= b < 127 else "." for b in hdr)
        h.note(f"  ASCII: {ascii_str}")
        w3d00 = int.from_bytes(hdr[0:2], "little")
        stored_seed = int.from_bytes(hdr[2:4], "big")
        stored_key = int.from_bytes(hdr[4:6], "big")
        w3d22 = int.from_bytes(hdr[0x22:0x24], "little")
        h.note(f"  [3D00]=0x{w3d00:04X}  [3D02] seed=0x{stored_seed:04X} key=0x{stored_key:04X}  [3D22]=0x{w3d22:04X}")

    # Step 3: Aliasing checks
    h.tester_present()
    r84 = h.request(b"\x23\x08\x40\x00\x00\x04", timeout=0.8)
    h.note(f"$23 084000 (4 B, expect NRC 31): {r84.hex(' ') if r84 else 'no reply'}")

    h.tester_present()
    b88 = h.read_mem(0x088000, 0xFB, timeout=3.5)
    if b88 is None:
        h.note("$23 088000 (251 B) failed")
    else:
        h.note(f"$23 088000 (251 B): OK, first 32 B = {b88[:32].hex(' ')}")
        ref_boot = "ecu/simtec75/forum_z18_o7581/boot_simtec75_5.bin"
        if os.path.exists(ref_boot):
            with open(ref_boot, "rb") as f:
                f.seek(0x8000)
                ref = f.read(0xFB)
            same = sum(1 for a, b in zip(b88, ref) if a == b)
            h.note(f"  vs forum boot_simtec75_5.bin[0x8000:+251]: {same}/251 bytes match")

    h.tester_present()
    b90 = h.read_mem(0x090010, 0xFB, timeout=3.5)
    if b90 is None:
        h.note("$23 090010 (251 B) failed")
    else:
        h.note(f"$23 090010 (251 B): OK, first 32 B = {b90[:32].hex(' ')}")
        ref_prog = "ecu/simtec75/sps/O758301C.BIN"
        if os.path.exists(ref_prog):
            with open(ref_prog, "rb") as f:
                ref = f.read(0xFB)
            same = sum(1 for a, b in zip(b90, ref) if a == b)
            h.note(f"  vs O758301C.BIN[0:+251]: {same}/251 bytes match")

    # Step 4: Optional full readable boot dump
    if args.dump_dir:
        os.makedirs(args.dump_dir, exist_ok=True)
        for name, start, end in [
            ("boot_000000_003eff.bin", 0x000000, 0x003F00),
            ("boot_088000_08ffff.bin", 0x088000, 0x090000),
        ]:
            buf = bytearray()
            total = end - start
            h.note(f"dumping 0x{start:06X}..0x{end - 1:06X} ({total} B) -> {name}")
            addr = start
            ok = True
            while addr < end:
                h.tester_present()
                chunk = min(240, end - addr)
                data = None
                for _ in range(3):
                    data = h.read_mem(addr, chunk, timeout=3.5)
                    if data is not None:
                        break
                    h.pump(0.1)
                if data is None:
                    h.note(f"  FAILED at 0x{addr:06X}")
                    ok = False
                    break
                buf.extend(data)
                addr += chunk
                pct = len(buf) * 100 // total
                print(f"\r  {name}: {len(buf)}/{total} B ({pct}%)   ", end="", flush=True)
            print()
            if ok:
                out_path = os.path.join(args.dump_dir, name)
                with open(out_path, "wb") as f:
                    f.write(buf)
                h.note(f"  saved {out_path} ({len(buf)} B)")


def cmd_snapshot(h: HsCan, _args):
    """One-shot read-only diagnostic snapshot: pedal resting ADC, knock adaptation (240 B), temps, idle & torque."""
    h.tester_present(every=0.0)
    blocks: dict[str, bytes] = {}
    extra = [("ped_adc", 0xE43E, 4), ("eng_flags", 0xFDBE, 2)]
    for name, addr, sz in DIAG_BLOCKS + SLOW_BLOCKS + extra:
        b = h.read_mem(addr, sz)
        if b is None:
            h.note(f"WARN block {name} ({addr:05X}+{sz}) failed")
        else:
            blocks[name] = b
    oil_b = h.read_mem(0xCB19, 2)
    knk_b = h.read_mem(0xC96A, 240)
    d = decode_diag_blocks(blocks)
    if oil_b:
        d["oil_temp_c"] = oil_b[0] - 40  # modelled oil temperature: 1 degC per bit, unlike coolant
        d["oil_peak_c"] = oil_b[1] - 40

    h.note("=== PEDAL ADC & DEADZONE (cal zero=208+27=235 ADC = 1.147V; P2=104+25=129 ADC) ===")
    if "ped1_adc" in d:
        p1, p2 = d["ped1_adc"], d["ped2_adc"]
        v1, v2 = p1 * 5.0 / 1023.0, p2 * 5.0 / 1023.0
        slack1 = 235 - p1
        slack2 = 129 - p2
        h.note(
            f"Pedal 1: {p1} ADC ({v1:.3f} V, slack to 235={slack1:+d} ADC)  |  "
            f"Pedal 2: {p2} ADC ({v2:.3f} V, slack to 129={slack2:+d} ADC)  |  "
            f"v_pedal_pos={d.get('ped_pos_raw')} ({d.get('ped_pos_pct')}%)"
        )

    h.note("=== TEMPS, IDLE & TORQUE STATE ===")
    h.note(
        f"ECT={d.get('ect_c')} C  Oil={d.get('oil_temp_c')} C (peak {d.get('oil_peak_c')} C)  "
        f"RPM={d.get('rpm')}  IdleTgt={d.get('idle_target')}  Speed={d.get('speed_kmh')} km/h  "
        f"Gear={d.get('gear')}  State={d.get('eng_state_name')}({d.get('eng_state')})  "
        f"FCexit={d.get('fc_exit_rpm')} rpm"
    )
    h.note(
        f"Demand={d.get('ped_demand_pct')}% (final {d.get('demand_final_pct')}%)  "
        f"MovingMapWeight={d.get('standstill_blend_pct')}%  SportBlend={d.get('sport_blend_pct')}%"
    )
    h.note(
        f"Tq min={d.get('tq_min')}  max={d.get('tq_max')}  target={d.get('tq_target')}  "
        f"damped={d.get('tq_damped')}  act_eff={d.get('tq_act_eff')}  "
        f"thr={d.get('thr_angle')}/set={d.get('thr_setpoint')}"
    )
    h.note(
        f"Idle P={d.get('idle_p')}  D={d.get('idle_d')}  I={d.get('idle_i')}  "
        f"preload={d.get('idle_preload')}  reserve={d.get('idle_reserve')}  "
        f"Flags: clutch={d.get('clutch')} engaged={d.get('engaged')} flare={d.get('flare')} "
        f"idle_cl={d.get('idle_cl')} idle_st={d.get('idle_state')} drag={d.get('drag_reached')}"
    )

    h.note(
        f"Battery={d.get('ubatt_v')} V  Fan stage={d.get('fan_stage')}  AC state={d.get('ac_state')} "
        f"pressure={d.get('ac_pressure_raw')} raw  Pump={'on' if d.get('pump_on') else 'off'}  "
        f"Load torque: total={d.get('load_tq')} fan={d.get('fan_load_tq')} "
        f"alternator={d.get('alt_load_tq')} AC={d.get('ac_load_tq')}"
    )

    h.note("=== KNOCK ADAPTATION TABLE 0xC96A..0xCA59 (4 cyl x 60 cells; 0x80=neutral, <0x80=retard) ===")
    if knk_b is None:
        h.note("WARN knock table read failed")
    else:
        for cyl in range(4):
            cells = list(knk_b[cyl * 60:(cyl + 1) * 60])
            retarded = [(i, 0x80 - v) for i, v in enumerate(cells) if v < 0x80]
            mn, mx = min(cells), max(cells)
            max_ret = max(0, 0x80 - mn)
            h.note(
                f"Cyl {cyl + 1}: min=0x{mn:02X} (max retard={max_ret} counts)  max=0x{mx:02X}  "
                f"retarded_cells={len(retarded)}/60"
            )
            if retarded:
                top = sorted(retarded, key=lambda x: -x[1])[:12]
                h.note("   top retarded (cell:delta): " + " ".join(f"{i}:-{dl}" for i, dl in top))
        h.note("KNK_HEX " + knk_b.hex())


def cmd_drive_diag(h: HsCan, args):
    """Continuous read-only driveability logger: $23 RAM blocks (torque/idle/pedal/flags) + optional $AA DPIDs."""
    dpids = [int(x, 16) for x in args.dpids.split(",") if x] if args.dpids and not args.no_dpids else []
    dpid_count = {"n": 0}

    def on_frame(cid, d):
        if cid == DPID_RX and d:
            dpid_count["n"] += 1

    h.on_frame = on_frame
    if dpids:
        for i in range(0, len(dpids), 5):
            r = h.request(bytes([0xAA, args.rate]) + bytes(dpids[i:i + 5]))
            h.note(f"$AA {args.rate:02X} {' '.join(f'{x:02X}' for x in dpids[i:i+5])}: {r.hex(' ') if r else 'streaming'}")
    else:
        # Stop any lingering $AA stream so 5E8 bursts cannot overflow OP-COM's PIC buffer during $23 multi-frames
        h.request(b"\xaa\x00", timeout=0.3)

    jsonl_f = None
    if args.out:
        jpath = (args.out[:-4] if args.out.endswith(".log") else args.out) + ".jsonl"
        jsonl_f = open(jpath, "a")
        h.note(f"decoded stream -> {jpath}")

    h.note(f"drive-diag running (read-only $23{' + DPIDs' if dpids else ''}). Type a label + Enter for marker, Ctrl+C to stop.")
    t_start = time.monotonic()
    stdin_open = sys.stdin.isatty()
    samples = 0
    slow: dict[str, bytes] = {}
    try:
        while True:
            t0 = time.time()
            dt = time.monotonic() - t_start
            blocks: dict[str, bytes] = {}
            slow_now = SLOW_BLOCKS[samples % len(SLOW_BLOCKS)]
            for name, addr, sz in DIAG_BLOCKS + [slow_now]:
                h.tester_present()
                b = h.read_mem(addr, sz)
                if b is not None:
                    blocks[name] = b
                if stdin_open and select.select([sys.stdin], [], [], 0)[0]:
                    raw = sys.stdin.readline()
                    if not raw:
                        stdin_open = False
                    else:
                        lbl = raw.strip() or "mark"
                        h.note(f"MARK {lbl}")
                        if jsonl_f:
                            jsonl_f.write(json.dumps({"t": round(time.time(), 4), "dt": round(time.monotonic() - t_start, 3), "mark": lbl}) + "\n")
                            jsonl_f.flush()
            if slow_now[0] in blocks:
                slow[slow_now[0]] = blocks[slow_now[0]]
            d = decode_diag_blocks({**slow, **blocks})
            d["t"] = round(t0, 4)
            d["dt"] = round(dt, 3)
            samples += 1
            if jsonl_f:
                jsonl_f.write(json.dumps(d) + "\n")
                jsonl_f.flush()
            if h.logf:
                h.logf.flush()
            cl = "C" if d.get("clutch") else "-"
            en = "E" if d.get("engaged") else "-"
            fl = "F" if d.get("flare") else "-"
            print(
                f"\r#{samples:4d} {d.get('rpm',0):4d}rpm {d.get('speed_kmh',0):3d}kmh G{d.get('gear',0)} "
                f"ped {d.get('ped_pos_pct',0):5.1f}% dem {d.get('ped_demand_pct',0):5.1f}% "
                f"tgt {d.get('tq_target',0):5d} dmp {d.get('tq_damped',0):5d} act {d.get('tq_act_eff',0):5d} "
                f"I={d.get('idle_i',0):4d} {d.get('eng_state_name','?'):7s} {cl}{en}{fl} "
                f"{d.get('ubatt_v',0):4.1f}V fan{d.get('fan_stage','?')} dp={dpid_count['n']}  ",
                end="", flush=True,
            )
    except KeyboardInterrupt:
        print()
        h.note(f"stopped after {samples} samples, {dpid_count['n']} dpid frames")
    finally:
        if jsonl_f:
            jsonl_f.close()


def cmd_loads(h: HsCan, args):
    """Fast read-only log of the electrical/AC loads next to rpm: $AA stream plus single-frame $23 reads."""
    vals: dict = {}
    jsonl_f = None
    t_start = time.monotonic()
    rows = 0
    watch = {"fan_stage": "FAN stage", "ac_compressor": "AC compressor", "pump_on": "FUEL PUMP"}

    def write(row: dict):
        if jsonl_f:
            jsonl_f.write(json.dumps({"t": round(time.time(), 4), "dt": round(time.monotonic() - t_start, 3), **row}) + "\n")

    def mark(text: str):
        print()
        h.note(f"MARK {text}")
        write({"mark": text})

    def on_frame(cid, d):
        nonlocal rows
        if cid != DPID_RX or not d:
            return
        new = decode_load_dpid(d)
        for key, label in watch.items():
            if key in new and key in vals and new[key] != vals[key]:
                mark(f"{label} {vals[key]} -> {new[key]}")
        vals.update(new)
        if d[0] == 0x10:  # rpm and voltage arrive together: one row per such frame, other values held
            rows += 1
            write(vals)

    if args.out:
        jpath = (args.out[:-4] if args.out.endswith(".log") else args.out) + ".jsonl"
        jsonl_f = open(jpath, "a")
        h.note(f"decoded stream -> {jpath}")
    h.on_frame = on_frame
    stdin_open = sys.stdin.isatty()
    last_print = last_rows_t = time.monotonic()
    i = 0
    try:
        for k in range(0, len(LOAD_DPIDS), 5):
            h.request(bytes([0xAA, args.rate]) + bytes(LOAD_DPIDS[k:k + 5]), timeout=0.3)
        h.note("loads running (read-only). Fan, AC and pump changes are marked by themselves; "
               "type a label + Enter for your own marker, Ctrl+C to stop.")
        while True:
            h.tester_present()
            if args.no_mem:
                h.pump(0.05)
            else:
                addr, name = LOAD_MEMS[i % len(LOAD_MEMS)]
                i += 1
                b = h.read_mem(addr, 2, timeout=0.3)
                if b is not None:
                    vals[name] = _s16(b, 0, 0)
            if stdin_open and select.select([sys.stdin], [], [], 0)[0]:
                raw = sys.stdin.readline()
                if not raw:
                    stdin_open = False
                else:
                    mark(raw.strip() or "mark")
            now = time.monotonic()
            if now - last_print > 0.5:
                last_print = now
                if rows:
                    last_rows_t, n, rows = now, rows, 0
                    hz = n / 0.5
                else:
                    hz = 0.0
                warn = "  NO DATA (ignition on?)" if now - last_rows_t > 3 else ""
                print(
                    f"\r{vals.get('rpm', 0):5.0f}rpm (target {vals.get('idle_target_rpm', 0):4.0f}) "
                    f"{vals.get('speed_kmh', 0):3d}km/h {vals.get('ubatt_v', 0):4.1f}V fan {vals.get('fan_stage', '?')} "
                    f"AC {'on ' if vals.get('ac_compressor') else 'off'} pump {'on ' if vals.get('pump_on') else 'off'} "
                    f"{vals.get('coolant_c', 0):3d}C ped {vals.get('pedal_pct', 0):4.1f}% tq {vals.get('tq_actual', 0):4d} "
                    f"load fan {vals.get('fan_load_tq', '?')} alt {vals.get('alt_load_tq', '?')} ac {vals.get('ac_load_tq', '?')} "
                    f"{hz:3.0f}/s{warn}  ",
                    end="", flush=True,
                )
                for f in (h.logf, jsonl_f):
                    if f:
                        f.flush()
    except KeyboardInterrupt:
        print()
        h.note("stopped")
    finally:
        h.on_frame = None
        if jsonl_f:
            jsonl_f.close()


def cmd_log(h: HsCan, args):
    if args.pids is None:
        pids = DEFAULT_LOG_PIDS
    elif args.pids == "":
        pids = []
    else:
        pids = [int(x, 16) for x in args.pids.split(",") if x]
    dpids = [int(x, 16) for x in args.dpids.split(",") if x] if args.dpids else []
    mems = [int(x, 16) for x in args.mem.split(",") if x] if args.mem else []
    values: dict[str, float] = {}
    mem_vals: dict[int, bytes] = {}
    dpid_count = {"n": 0}

    def on_frame(cid, d):
        if cid == DPID_RX and d:
            dpid_count["n"] += 1

    h.on_frame = on_frame
    if dpids:
        for i in range(0, len(dpids), 5):  # single-frame requests, up to 5 DPIDs each
            r = h.request(bytes([0xAA, args.rate]) + bytes(dpids[i:i + 5]))
            h.note(f"$AA {args.rate:02X} {' '.join(f'{x:02X}' for x in dpids[i:i+5])}: {r.hex(' ') if r else 'no reply (normal for streaming)'}")
    h.note(f"logging PIDs {' '.join(f'{p:02X}' for p in pids) or 'none'} MEM {' '.join(f'{a:04X}' for a in mems) or 'none'}; Enter = marker, Ctrl+C = stop")
    last_print = 0.0
    stdin_open = sys.stdin.isatty()
    try:
        while True:
            for p in pids:
                h.tester_present()
                r = h.request(bytes([0x01, p]), timeout=0.25)
                if r and len(r) >= 3 and r[0] == 0x41 and r[1] == p and p in PIDS:
                    try:
                        values[PIDS[p][0]] = PIDS[p][1](r[2:])
                    except IndexError:
                        pass
                if stdin_open and select.select([sys.stdin], [], [], 0)[0]:
                    raw = sys.stdin.readline()
                    if not raw:
                        stdin_open = False
                    else:
                        h.note(f"MARK {raw.strip() or 'mark'}")
            for addr in mems:
                h.tester_present()
                r = h.request(bytes([0x23]) + addr.to_bytes(3, "big") + b"\x00\x02", timeout=0.3)
                if r and len(r) >= 6 and r[0] == 0x63:
                    mem_vals[addr] = r[4:6]
                if stdin_open and select.select([sys.stdin], [], [], 0)[0]:
                    raw = sys.stdin.readline()
                    if not raw:
                        stdin_open = False
                    else:
                        h.note(f"MARK {raw.strip() or 'mark'}")
            if h.logf:
                h.logf.flush()
            if time.monotonic() - last_print > 0.5:
                last_print = time.monotonic()
                txt = "  ".join(f"{k} {v:.1f}" for k, v in values.items())
                mtxt = "  ".join(f"{a:04X}={v.hex()}" for a, v in mem_vals.items())
                print(f"\r{txt}  {mtxt}  dpid frames {dpid_count['n']}   ", end="", flush=True)
    except KeyboardInterrupt:
        print()
        h.note("stopped")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-p", "--port", default="/dev/ttyUSB0")
    ap.add_argument("--out", help="log file (candump style)")
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("ident", "pids", "probe-mem", "snapshot"):
        sp = sub.add_parser(name)
        sp.add_argument("--out", default=argparse.SUPPRESS, help="log file (candump style)")
    pr = sub.add_parser("program-room", help="read-only check that the RAM and stack the changed program needs are free (engine running, best after a drive)")
    pr.add_argument("--out", default=argparse.SUPPRESS, help="log file (candump style)")
    pr.add_argument("--duration", type=float, default=60.0, help="seconds to watch (default 60)")
    bp = sub.add_parser("boot-check", help="read-only $27 unlock + $23 boot/aliasing check (+ optional boot dump)")
    bp.add_argument("--out", default=argparse.SUPPRESS, help="log file (candump style)")
    bp.add_argument("--dump-dir", help="also dump readable boot regions 0x000000-0x003EFF and 0x088000-0x08FFFF here")
    sp_immo = sub.add_parser("sniff-immo", help="passive hardware-filtered HS-CAN capture of CIM<->ECU immo frames (zero TX)")
    sp_immo.add_argument("--out", default=argparse.SUPPRESS, help="log file (candump style)")
    sp_immo.add_argument("--duration", type=float, default=0.0, help="seconds to listen (0 = until Ctrl+C)")
    dp = sub.add_parser("drive-diag", help="continuous read-only $23 torque/idle/pedal/flags + DPID logger")
    dp.add_argument("--out", default=argparse.SUPPRESS, help="log file (candump .log + decoded .jsonl)")
    dp.add_argument("--dpids", help="hex list of DPIDs to stream as well (default none: the stream can overflow the OP-COM; use `loads`)")
    dp.add_argument("--no-dpids", action="store_true", help="never stream DPIDs, even with --dpids")
    dp.add_argument("--rate", type=lambda x: int(x, 16), default=0x04, help="$AA rate byte (default 04)")
    ld = sub.add_parser("loads", help="fast fan/battery/AC/pump + rpm/pedal/torque logger, marks fan and AC changes")
    ld.add_argument("--out", default=argparse.SUPPRESS, help="log file (candump .log + decoded .jsonl)")
    ld.add_argument("--no-mem", action="store_true", help="only the $AA stream, no $23 reads of the ECU's load torques")
    ld.add_argument("--rate", type=lambda x: int(x, 16), default=0x04, help="$AA rate byte (default 04)")
    lp = sub.add_parser("log")
    lp.add_argument("--out", default=argparse.SUPPRESS, help="log file (candump style)")
    lp.add_argument("--pids", help="hex list, default " + ",".join(f"{p:02X}" for p in DEFAULT_LOG_PIDS))
    lp.add_argument("--mem", help="hex list of $23 RAM addresses (sent in the 24-bit form) to read (2 bytes each)")
    lp.add_argument("--dpids", help="hex list of GMLAN DPIDs to stream on 0x5E8 (VAUX-COM uses 02-05,10-19,1A,31,36,37)")
    lp.add_argument("--rate", type=lambda x: int(x, 16), default=0x04, help="$AA rate byte (VAUX-COM: 04)")
    args = ap.parse_args()

    logf = None
    if args.out:
        os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
        logf = open(args.out, "a")
    filters = IMMO_FILTERS if args.cmd == "sniff-immo" else None
    h = HsCan(args.port, logf, filters=filters)
    try:
        {
            "ident": cmd_ident,
            "pids": cmd_pids,
            "probe-mem": cmd_probe_mem,
            "program-room": cmd_program_room,
            "boot-check": cmd_boot_check,
            "sniff-immo": cmd_sniff_immo,
            "snapshot": cmd_snapshot,
            "drive-diag": cmd_drive_diag,
            "loads": cmd_loads,
            "log": cmd_log,
        }[args.cmd](h, args)
    finally:
        stop_dp = args.cmd == "loads" or (args.cmd == "log" and bool(getattr(args, "dpids", None))) or (
            args.cmd == "drive-diag" and not getattr(args, "no_dpids", False)
        )
        h.close(stop_dpids=stop_dp)
        if logf:
            logf.close()


if __name__ == "__main__":
    main()
