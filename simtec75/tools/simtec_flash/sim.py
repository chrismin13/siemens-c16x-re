"""Simulated Simtec 75 (application + CAN boot loader) on a virtual clock, for testing the flasher without a car.

The boot-loader model follows the disassembly (ecu/simtec75/re/notes/15_boot.md, symbols/15_boot.tsv):
- start decision (bl_start_select 0x88000): program marker, calibration marker, ID blocks -> application, else boot loader;
- cold boot loader: $27 refused with NRC 37 for ~12 s (bl_sec_delay_*), then per-ECU fixed seed / GM variant 0x0A key;
- entry from the application ($28, $A5 01, $A5 03): RAM kept, so security and 0xFD02 bit 13 survive;
- session timer 5.07 s, reloaded only by $27/$28/$3E/$A5; expiry drops security, download enable and any download;
  it ticks in bl_main_loop, so a (blocking) erase pauses it, while the verify CRC runs in the loop and does not;
- $34 00 <size24>; $36 80 <addr24> <mode> (1 program, 2 calibration, 5 verify); $36 00 <echo3> <data>;
- erase overwrites the old marker with 0000 0000 first, then erases the sector; the verify writes the marker only if
  the marker is blank, the CRC is right and the ID blocks match; $A2 reports 00/01/02; $20 resets (SRST);
- the verify answers 78, then stays silent until the CRCs are done (8.0 s on the car, longer than the 5.07 s session);
  a session expiry drops it (the first flash on 2026-12-18). A functional $3E reloads the session and leaves the
  pending verify alone (the car answered 76 on its own during the keepalive); a physical request replaces it in this
  model; asking the verify again while it is pending does not restart the CRC (0x8AD5C);
- ISO-TP: flow control 30 00 00, 1 s consecutive-frame timeout, a wrong sequence number drops the message;
- flash cells only go from 1 to 0 when programmed; only an erase sets them back to FF.

Anything the flasher does that the real ECU would refuse, or that a calibration flash must never do (program erase,
$3B, writes outside the calibration), is recorded in `SimEcu.violations`. Faults (lost frames, missing OP-COM acks,
lost replies, power cuts) are injected through `Faults`.
"""
from dataclasses import dataclass, field

from .. import simtec_cks
from ..simtec_seedkey import keygen

from .image import CAL_BASE, CAL_LEN, CAL_MARKER, PROG_MARKER, STOCK_CAL, STOCK_PROGRAM, masked_equal
from .link import ECU_RX, ECU_TX, FUNC_TX

SEED = 0x910C
VIN = b"W0L0AHL4870000000"
BOOT_ID = b"111O7A20" * 3          # boot 0x3FE8, three copies (forum dump; our car's start check passes, so it matches)


@dataclass
class Timing:
    app_resp: float = 0.048         # application answers ~48 ms after a request (05_0aa.md)
    boot_resp: float = 0.012        # boot loader answers on its next 10 ms tick
    app_sec_delay: float = 11.0     # $27 refused for ~11 s after power-up
    boot_sec_delay: float = 12.0    # 11 ticks after the first tick in the cold boot loader
    session: float = 5.07           # 0x1FB ticks of 10 ms
    ncr: float = 1.0                # 1000 ticks of 1 ms
    a5_enter: float = 0.3           # monitor handshake, shutdown, jump into the boot loader
    erase: float = 1.5              # 64 KB sector erase
    crc: float = 8.0                # verify: CRC of program (40 B per loop pass) + calibration; > 5.07 s on the car
    reset: float = 0.3              # SRST / power-up to first answer
    cf_gap: float = 0.001           # ECU consecutive frames, when the tester asks for STmin 0


class SimFlash:
    """Flash contents the flasher can change: calibration sector 0x70000-0x7FFFF, program 0x90000-0xEFFFF,
    plus optional 16 KB adaptation/immo window at flash 0x4000-0x7FFF (aliased at CPU 0x084000-0x087FFF)."""

    def __init__(self, cal: bytes, prog_file: bytes, variant: int | None = None, adapt: bytes | None = None):
        from .image import cal_variant, variant_pair
        self.cal = bytearray(b"\xff" * 0x10000)
        self.cal[:CAL_LEN] = cal
        self.cal[CAL_LEN:CAL_LEN + 4] = CAL_MARKER
        self.prog = bytearray(b"\xff" * 0x60000)
        self.prog[0:4] = PROG_MARKER
        self.prog[0x10:0x10 + len(prog_file)] = prog_file
        self.prog[0x4C] = 0x00      # $3B 1E byte written by SPS
        v = variant if variant is not None else cal_variant(cal)
        if v is not None and self.prog[0x110:0x112] == b"\xff\xff":
            self.prog[0x110:0x112] = variant_pair(v)
        self.adapt = bytearray(adapt if adapt is not None else (b"\xff" * 0x4000))
        assert len(self.adapt) == 0x4000

    def read(self, addr: int, n: int) -> bytes:
        if 0x70000 <= addr and addr + n <= 0x80000:
            return bytes(self.cal[addr - 0x70000:addr - 0x70000 + n])
        if 0x90000 <= addr and addr + n <= 0xF0000:
            return bytes(self.prog[addr - 0x90000:addr - 0x90000 + n])
        if 0x84000 <= addr and addr + n <= 0x88000:
            return bytes(self.adapt[addr - 0x84000:addr - 0x84000 + n])
        return bytes(n)

    def program(self, addr: int, data: bytes):
        mem, base = (self.cal, 0x70000) if addr < 0x80000 else (self.prog, 0x90000)
        for i, b in enumerate(data):
            mem[addr - base + i] &= b

    def cal_valid(self) -> int:
        m = bytes(self.cal[CAL_LEN:CAL_LEN + 4])
        return 1 if m == CAL_MARKER else 2 if m == b"\xff" * 4 else 0

    def prog_valid(self) -> int:
        m = bytes(self.prog[0:4])
        return 1 if m == PROG_MARKER else 2 if m == b"\xff" * 4 else 0

    def variant_ok(self) -> bool:
        """Mirrors sys_variant_check (0d3eea): 0x90110 == ~0x90111 == cal_variant unless 0x9004C == 0xA8."""
        from .image import cal_variant
        if self.prog[0x4C] == 0xA8:
            return True
        b0, b1 = self.prog[0x110], self.prog[0x111]
        cv = cal_variant(bytes(self.cal[:0x100]))
        return cv is not None and b0 == cv and b1 == ((~b0) & 0xFF)

    def route_d_enabled(self) -> bool:
        """True if the flashed program widens the $23 boot-alias row to 0x084000 (16_immobiliser.md Route D)."""
        return bytes.fromhex("00400800ffff08000603") in self.prog

    def id_ok(self, cal_mask: int) -> bool:
        p = [bytes(self.prog[0x68 + 12 * i:0x74 + 12 * i]) for i in range(3)]
        c = [bytes(self.cal[0x10 + 16 * i:0x20 + 16 * i]) for i in range(3)]
        if not (p[0] == p[1] == p[2] and c[0] == c[1] == c[2]):
            return False
        return masked_equal(BOOT_ID, p[0], 0xFA00, 8) and masked_equal(p[0], c[0], cal_mask, 12)

    def cal_crc_ok(self) -> bool:
        _, stored, computed, _, _ = simtec_cks.check(bytes(self.cal[:CAL_LEN]))
        return stored == computed

    def prog_crc_ok(self) -> bool:
        _, stored, computed, _, _ = simtec_cks.check(bytes(self.prog[0x10:0x60000]))
        return stored == computed


@dataclass
class Faults:
    """Fault injection. Indices count the frames the tester sends (0-based) or the frames the ECU sends."""
    tx_lost: set = field(default_factory=set)        # frame never reaches the bus, no ack
    tx_noack: set = field(default_factory=set)       # frame reaches the ECU, ack lost
    rx_drop: set = field(default_factory=set)        # ECU frame lost before the tester
    power_cut: list = field(default_factory=list)    # (predicate(cid, data, ecu) -> bool, seconds off), fires once
    power_cut_after: list = field(default_factory=list)  # (predicate, delay, seconds off): cut `delay` s after the
                                                         # ECU received the matching frame, fires once
    tx_lost_when: list = field(default_factory=list) # predicates(cid, data, ecu): lose that frame, fires once each
    rx_drop_when: list = field(default_factory=list) # predicates(cid, data): drop that ECU frame, fires once each
    tx_noack_when: list = field(default_factory=list)  # predicates(cid, data, ecu): frame delivered, ack lost


class SimEcu:
    BOOT_3B_TABLE = {
        0x1E: (1, 0x9004C),
        0x98: (10, 0x9012B),
        0x99: (4, 0x90135),
        0xFB: (2, 0x90110),
    }

    def __init__(self, cal: bytes | None = None, prog: bytes | None = None, engine_running: bool = False,
                 volts: float = 12.6, timing: Timing | None = None, a5_accepted: bool = True,
                 allow_program: bool = False, adapt: bytes | None = None, immo_code: str | None = None,
                 immo_lockout: float = 15.0):
        cal = cal if cal is not None else STOCK_CAL.read_bytes()
        prog = prog if prog is not None else STOCK_PROGRAM.read_bytes()
        self.flash = SimFlash(cal, prog, adapt=adapt)
        self.timing = timing or Timing()
        self.engine_running = engine_running
        self.volts = volts
        self.a5_accepted = a5_accepted
        self.allow_program = allow_program
        self.immo_code = immo_code
        self.immo_lockout = immo_lockout
        self.immo_reset_done = False
        self.out: list = []          # (t, seq, cid, data)
        self.events: list = []       # (t, seq, fn)
        self._seq = 0
        self.violations: list[str] = []
        self.history: list[str] = []
        self.mode = "off"
        self.power_on(0.0)

    # --- scheduling ------------------------------------------------------------------------------------------------
    def _at(self, t: float, fn):
        self._seq += 1
        self.events.append((t, self._seq, fn))
        self.events.sort()

    def _emit(self, t: float, data: bytes):
        self._seq += 1
        self.out.append((t, self._seq, ECU_RX, (data + b"\x55" * 8)[:8]))
        self.out.sort()

    def next_time(self) -> float:
        ts = [e[0] for e in self.events] + [o[0] for o in self.out]
        return min(ts) if ts else float("inf")

    def run_until(self, t: float):
        while self.events and self.events[0][0] <= t:
            te, _, fn = self.events.pop(0)
            self._expire(te)
            fn(te)
        self._expire(t)

    def pop_output(self, upto: float):
        if self.out and self.out[0][0] <= upto:
            t, _, cid, d = self.out.pop(0)
            return t, cid, d
        return None

    # --- power and start decision ----------------------------------------------------------------------------------
    def power_on(self, t: float):
        self.out.clear()
        self.events.clear()
        self.rx_state = "idle"
        self.busy_until = 0.0
        self.tx_pending: list = []
        f = self.flash
        if f.prog_valid() == 1 and f.cal_valid() == 1 and f.id_ok(0xFC00):
            self._app_init(t)
        else:
            self._boot_cold(t)

    def power_off(self, t: float):
        self.mode = "off"
        self.out.clear()
        self.events.clear()
        self.history.append(f"{t:.2f} power off")

    def _app_init(self, t: float):
        self.mode = "app"
        self.t_on = t
        self.s3_deadline = None                 # S3: 5 s after $27 / $3E; expiry drops security and $28, sends 01 60
        self.unlocked = False
        self.sec_tries = 0
        self.a5_sub = 0
        self.comm_disabled = False
        self.history.append(f"{t:.2f} application")

    def _boot_cold(self, t: float):
        self.mode = "boot"
        self.sec = False                      # 0xF433 bit 2
        self.reprog = 1                       # 0xF454
        self.gate_at = t + self.timing.boot_sec_delay
        self.sec_tries = 0
        self.fd02_15 = self.fd02_13 = False
        self.f445 = 0
        self.dl_armed = False                 # v_bl_flags 0x100 (after $34)
        self.dl_active = False                # v_bl_flags 0x200 (after $36 setup)
        self.f3bd = 0
        self.session_deadline = None          # c17c = 0: no timeout until the first reload
        self.size = 0
        self._diag_init()
        self.history.append(f"{t:.2f} boot loader (cold)")

    def _boot_from_app(self, t: float):
        self.mode = "boot"
        self.sec = self.unlocked
        self.reprog = 2 if self.unlocked else 1
        self.gate_at = self.t_on + self.timing.app_sec_delay
        self.fd02_15 = False                  # diag_session_init: fd02 = 0x2000
        self.fd02_13 = True
        self.f445 = self.a5_sub
        self.dl_armed = self.dl_active = False
        self.f3bd = 0
        self.session_deadline = t + self.timing.session
        self.size = 0
        self._diag_init()
        self.history.append(f"{t:.2f} boot loader (from application)")

    def _diag_init(self):
        # Diagnostic task state (0x8A566): a handler that answers 78 sets 0xFD02 bit 2 and is re-dispatched every 10 ms
        # with whatever SID is current (0xF436). A new request replaces that SID ("hijack"); a session expiry zeroes
        # 0xFD02 and so drops the pending request. The CRC results (0xF3B0) survive both.
        self.pending = False
        self.pending_sid = None
        self.crc_done_at = None

    def _expire(self, t: float):
        if self.mode == "app" and self.s3_deadline is not None and t >= self.s3_deadline:
            self.history.append(f"{self.s3_deadline:.2f} application S3 timeout (01 60)")
            self.unlocked = False
            self.comm_disabled = False
            self.a5_sub = 0
            self._emit(self.s3_deadline, b"\x01\x60")
            self.s3_deadline = None
        if self.mode == "boot" and self.pending and self.pending_sid == 0x3E and self.session_deadline is not None:
            self.session_deadline = max(self.session_deadline, t + 0.01)   # re-dispatched $3E reloads c17c each pass
        if self.mode == "boot" and self.session_deadline is not None and t >= self.session_deadline:
            self.history.append(f"{self.session_deadline:.2f} boot session timeout")
            self.pending = False
            self.pending_sid = None
            self.sec = False
            self.reprog = 1
            self.fd02_13 = self.fd02_15 = False
            self.f445 = 0
            self.dl_armed = self.dl_active = False
            self.f3bd = 0
            self.session_deadline = None
        if self.rx_state == "rx" and t - self.rx_last > self.timing.ncr:
            self.rx_state = "idle"

    def _reload(self, t: float):
        self.session_deadline = t + self.timing.session

    # --- transport -------------------------------------------------------------------------------------------------
    def receive(self, t: float, cid: int, d: bytes):
        self.run_until(t)
        if self.mode == "off" or t < self.busy_until:
            return
        if cid == FUNC_TX:
            if len(d) >= 3 and d[0] == 0xFE and d[1] >= 1 and d[2] == 0x3E:
                if self.mode == "boot":
                    self._reload(t)               # car 2026-12-18: the pending verify survives it and answers
                elif self.mode == "app" and self.s3_deadline is not None:
                    self.s3_deadline = t + 5.0
            return
        if cid != ECU_TX or not d:
            return
        pci = d[0] >> 4
        if pci == 0:
            if self.rx_state != "busy":
                self._request(t, bytes(d[1:1 + (d[0] & 0x0F)]))
        elif pci == 1:
            if self.rx_state == "busy":
                return
            self.rx_len = ((d[0] & 0x0F) << 8) | d[1]
            self.rx_buf = bytearray(d[2:8])
            self.rx_seq = 1
            self.rx_last = t
            self.rx_state = "rx"
            self._emit(t + 0.001, bytes([0x30, 0x00, 0x00]))
        elif pci == 2:
            if self.rx_state != "rx":
                return
            if d[0] & 0x0F != self.rx_seq:
                self.rx_state = "idle"              # tp_reset: message dropped
                self.history.append(f"{t:.2f} CF out of sequence, message dropped")
                return
            self.rx_buf.extend(d[1:8])
            self.rx_seq = (self.rx_seq + 1) & 0x0F
            self.rx_last = t
            if len(self.rx_buf) >= self.rx_len:
                self.rx_state = "idle"
                self._request(t, bytes(self.rx_buf[:self.rx_len]))
        elif pci == 3 and self.tx_pending:
            stmin = d[2] / 1000.0 if d[2] <= 0x7F else 0.001
            gap = max(stmin, self.timing.cf_gap)
            for i, cf in enumerate(self.tx_pending):
                self._emit(t + gap * (i + 1), cf)
            self.tx_pending = []

    def _reply(self, t: float, p: bytes):
        if len(p) <= 7:
            self._emit(t, bytes([len(p)]) + p)
            return
        self._emit(t, bytes([0x10 | (len(p) >> 8), len(p) & 0xFF]) + p[:6])
        seq, self.tx_pending = 1, []
        for off in range(6, len(p), 7):
            self.tx_pending.append(bytes([0x20 | seq]) + p[off:off + 7])
            seq = (seq + 1) & 0x0F

    def _nrc(self, t: float, sid: int, nrc: int):
        self._reply(t, bytes([0x7F, sid, nrc]))

    def _request(self, t: float, p: bytes):
        if self.mode == "app":
            self._app(t, p)
        elif self.mode == "boot":
            self._boot(t, p)

    # --- application -----------------------------------------------------------------------------------------------
    def _app(self, t: float, p: bytes):
        tr = t + self.timing.app_resp
        sid = p[0]
        if len(p) > 0xFF:                     # diag_rx_indication 0x0AD5CC: > 255 bytes -> NRC 10 (seen on the car)
            return self._nrc(tr, sid, 0x10)
        stopped = not self.engine_running
        if sid == 0x01 and len(p) == 2:
            if p[1] == 0x00:
                self._reply(tr, bytes.fromhex("4100BE3FA813"))
            elif p[1] == 0x0C:
                rpm = 800 * 4 if self.engine_running else 0
                self._reply(tr, bytes([0x41, 0x0C, rpm >> 8, rpm & 0xFF]))
            else:
                self._nrc(tr, sid, 0x31)
        elif sid == 0x1A and len(p) == 2:
            self._reply(tr, b"\x5a\x90" + VIN) if p[1] == 0x90 else self._nrc(tr, sid, 0x31)
        elif sid == 0x3E:
            if self.s3_deadline is not None:
                self.s3_deadline = t + 5.0
            self._reply(tr, b"\x7e")
        elif sid == 0x20:
            self.comm_disabled = False
            self._reply(tr, b"\x60")
        elif sid == 0xA2:
            self._reply(tr, b"\xe2\x00")
        elif sid == 0x27:
            self._sec(tr, p, t >= self.t_on + self.timing.app_sec_delay, app=True)
        elif sid == 0x23:
            self._app_23(tr, p)
        elif sid == 0x28:
            if len(p) != 1:
                self._nrc(tr, sid, 0x12)
            elif not stopped:
                self._nrc(tr, sid, 0x22)
            else:
                self.comm_disabled = True
                if self.s3_deadline is None:
                    self.s3_deadline = t + 5.0
                self._reply(tr, b"\x68")
        elif sid == 0xA5:
            if len(p) != 2:
                self._nrc(tr, sid, 0x12)
            elif not self.comm_disabled:
                self._nrc(tr, sid, 0x22)
            elif p[1] in (1, 2):
                if stopped:
                    self.a5_sub = p[1]
                    self._reply(tr, b"\xe5")
                else:
                    self._nrc(tr, sid, 0x22)
            elif p[1] == 3 and self.a5_sub in (1, 2):
                if self.a5_accepted:
                    self._at(t + self.timing.a5_enter, self._boot_from_app)   # no reply
            else:
                self._nrc(tr, sid, 0x22)
        elif sid in (0x34, 0x36):
            self._nrc(tr, sid, 0x22)          # the application's $34/$36 always refuse
        elif sid == 0xAE and len(p) == 7 and p[1] == 0x6E:
            if not stopped:
                self._nrc(tr, sid, 0x22)
            elif t < self.t_on + self.immo_lockout:
                self._nrc(tr, sid, 0xA4)
            elif self.immo_code is not None and p[3:7] == self.immo_code.encode("ascii"):
                self.immo_code = None
                self.immo_reset_done = True
                self.history.append(f"{t:.2f} immobiliser reset ($AE 6E)")
                self._reply(tr, b"\xee\x6e")
            else:
                self.violations.append(f"wrong $AE 6E code {p[3:7].hex()}")
                self._nrc(tr, sid, 0x35)
        else:
            self._nrc(tr, sid, 0x11)

    def _app_23(self, tr: float, p: bytes):
        if len(p) != 6:
            return self._nrc(tr, 0x23, 0x12)
        addr = int.from_bytes(p[1:4], "big")
        n = p[5]
        if not 1 <= n <= 0xFB:
            return self._nrc(tr, 0x23, 0x12)
        end = addr + n - 1
        ram = (0xC000 <= addr and end <= 0xCC80) or (0xCCFC <= addr and end <= 0xFFFF)
        adapt = 0x84000 <= addr and end <= 0x87FFF and self.flash.route_d_enabled()
        secured = (0x70000 <= addr and end <= 0x7FFFF) or (0x90000 <= addr and end <= 0xEFFFF) or adapt
        if ram:
            data = bytearray(n)
            if addr <= 0xCD3A <= end:
                data[0xCD3A - addr] = round(self.volts * 10)
            return self._reply(tr, b"\x63" + p[1:4] + bytes(data))
        if secured:
            if not self.unlocked:
                return self._nrc(tr, 0x23, 0x33)
            return self._reply(tr, b"\x63" + p[1:4] + self.flash.read(addr, n))
        self._nrc(tr, 0x23, 0x31)

    def _sec(self, tr: float, p: bytes, gate_open: bool, app: bool):
        unlocked = self.unlocked if app else self.sec
        if not gate_open:
            return self._nrc(tr, 0x27, 0x37)
        if len(p) == 2 and p[1] == 0x01:
            seed = 0 if unlocked else SEED
            return self._reply(tr, bytes([0x67, 0x01, seed >> 8, seed & 0xFF]))
        if len(p) == 4 and p[1] == 0x02 and not unlocked:
            if int.from_bytes(p[2:4], "big") == keygen(SEED):
                if app:
                    self.unlocked = True
                    self.s3_deadline = tr + 5.0
                else:
                    self.sec = True
                    self.reprog = 2
                    self._reload(tr)
                return self._reply(tr, b"\x67\x02")
            self.sec_tries += 1
            self.violations.append(f"wrong security key {p[2:4].hex()}")
            return self._nrc(tr, 0x27, 0x35)
        self._nrc(tr, 0x27, 0x12)

    # --- boot loader -----------------------------------------------------------------------------------------------
    def _boot(self, t: float, p: bytes):
        tr = t + self.timing.boot_resp
        sid = p[0]
        if self.pending and sid != 0x36:
            self.pending_sid = sid                # the new request replaces the pending one
        if sid == 0x27:
            self._sec(tr, p, t >= self.gate_at, app=False)
        elif sid == 0x3E:
            if len(p) == 1:
                self._reload(t)
                self._reply(tr, b"\x7e")
            else:
                self._nrc(tr, sid, 0x12)
        elif sid == 0x28:
            if len(p) == 1:
                self.fd02_15 = True
                self._reload(t)
                self._reply(tr, b"\x68")
            else:
                self._nrc(tr, sid, 0x12)
        elif sid == 0xA5:
            if len(p) != 2:
                self._nrc(tr, sid, 0x12)
            elif not self.fd02_15:
                self._nrc(tr, sid, 0x22)
            elif p[1] in (1, 2):
                self.f445 = p[1]
                self._reply(tr, bytes([0xE5, p[1]]))   # car 2026-12-18: the boot loader echoes the sub-function
            elif p[1] == 3 and self.f445 in (1, 2):
                self.fd02_13 = True
                self._reload(t)                # no reply (0xFD02 bit 6)
                self.f445 = 3
            else:
                self._nrc(tr, sid, 0x22)
                self.f445 = p[1]
        elif sid == 0xA2:
            f = self.flash
            st = 1 if f.prog_valid() != 1 else (0 if f.cal_valid() == 1 else 2)
            self._reply(tr, bytes([0xE2, st]))
        elif sid == 0x20:
            if self.fd02_13:
                self.power_off(t)              # SRST: no reply, RAM lost
                self.mode = "resetting"
                self._at(t + self.timing.reset, self.power_on)
            else:
                self._nrc(tr, sid, 0x22)
        elif sid == 0x34:
            self._boot_34(tr, p)
        elif sid == 0x36:
            self._boot_36(t, tr, p)
        elif sid == 0x3B:
            self._boot_3b(t, tr, p)
        else:
            self._nrc(tr, sid, 0x11)

    def _boot_3b(self, t: float, tr: float, p: bytes):
        if not self.allow_program:
            self.violations.append(f"$3B sent in the boot loader: {p.hex()}")
            return self._nrc(tr, 0x3B, 0x31)
        if not self.fd02_13:
            return self._nrc(tr, 0x3B, 0x22)
        if len(p) < 2:
            return self._nrc(tr, 0x3B, 0x12)
        did = p[1]
        if did == 0x1F:
            self.violations.append("$3B 1F (boot sector 0x3D22) sent!")
            return self._nrc(tr, 0x3B, 0x31)
        if did not in self.BOOT_3B_TABLE:
            return self._nrc(tr, 0x3B, 0x31)
        need_len, addr = self.BOOT_3B_TABLE[did]
        if len(p) != 2 + need_len:
            return self._nrc(tr, 0x3B, 0x12)
        if not self.sec or self.reprog != 2:
            return self._nrc(tr, 0x3B, 0x22)
        self.flash.program(addr, p[2:])
        self.history.append(f"{t:.2f} boot $3B {did:02X} = {p[2:].hex()} -> {addr:#07x}")
        self._reply(tr, bytes([0x7B, did]))

    def _boot_34(self, tr: float, p: bytes):
        self.dl_armed = False
        if not self.fd02_13 or self.dl_active:
            return self._nrc(tr, 0x34, 0x22)
        if not self.sec:
            return self._nrc(tr, 0x34, 0x22)   # permission 0x04 (diag_service_check)
        if len(p) != 5 or p[1] != 0:
            return self._nrc(tr, 0x34, 0x12)
        self.dl_armed = True
        self.size = int.from_bytes(p[2:5], "big")
        self._reply(tr, b"\x74")

    def _boot_36(self, t: float, tr: float, p: bytes):
        if not self.fd02_13 or not self.dl_armed:
            self.dl_active = False
            return self._nrc(tr, 0x36, 0x22)
        if len(p) >= 2 and p[1] == 0x80:
            if len(p) != 6:
                return self._nrc(tr, 0x36, 0x12)
            addr = int.from_bytes(p[2:5], "big")
            mode = p[5]
            if mode == 5:
                if self.pending:                  # asked again while pending: no CRC restart (0x8AD5C)
                    self.pending_sid = 0x36
                    if self.crc_done_at is not None and t >= self.crc_done_at:
                        self._verify_done(tr)
                    return                        # otherwise silent until the CRCs are done
                self.crc_done_at = t + self.timing.crc
                self.pending, self.pending_sid = True, 0x36
                self._emit(tr, b"\x03\x7f\x36\x78")
                self._at(self.crc_done_at, self._crc_event)
                return
            if mode not in (1, 2):
                self.dl_active = False
                return self._nrc(tr, 0x36, 0x31)
            if mode == 1 and not self.allow_program:
                self.violations.append("program erase requested ($36 mode 1)")
            if self.reprog != 2 or self.f3bd != 0:
                return self._nrc(tr, 0x36, 0x85)
            # erase: invalidate the marker first, then the sector goes blank after the erase time
            if mode == 2:
                if self.flash.cal_valid() == 1:
                    self.flash.program(0x7EFF0, b"\x00\x00\x00\x00")
            else:
                if self.flash.prog_valid() == 1:
                    self.flash.program(0x90000, b"\x00\x00\x00\x00")
            self._emit(tr, b"\x03\x7f\x36\x78")
            self.rx_state = "busy"
            erase_t = self.timing.erase * (4.0 if mode == 1 else 1.0)
            self.busy_until = t + erase_t
            # The erase blocks bl_main_loop, which is where the 10 ms session tick lives; the 1 ms time base catches up
            # at most ~0.17 s afterwards (16-bit T1), so the session timer is in effect paused during the erase.
            if self.session_deadline is not None:
                self.session_deadline += erase_t
            self._at(t + erase_t, lambda te: self._erase_done(te, mode, addr))
            return
        if not self.dl_active or len(p) < 5 or p[1] != 0x00:
            self.dl_active = False
            return self._nrc(tr, 0x36, 0x12)
        data = p[5:]
        if len(data) > self.remain:
            self.dl_active = False
            return self._nrc(tr, 0x36, 0x31)
        lo, hi = (0x70000, 0x7EFEF) if self.f3bd == 1 else (0x90010, 0xEFFFF)
        if not (lo <= self.addr and self.addr + len(data) - 1 <= hi):
            self.dl_active = False
            return self._nrc(tr, 0x36, 0x31)
        if not self.allow_program and (self.addr < 0x70000 or self.addr + len(data) > 0x7EFF0):
            self.violations.append(f"write outside the calibration at {self.addr:#x}")
        self.flash.program(self.addr, data)
        self.addr += len(data)
        self.remain -= len(data)
        if self.remain == 0:
            self.dl_active = False
            self.f3bd = 0
        self._reply(tr, b"\x76")

    def _erase_done(self, t: float, mode: int, addr: int):
        if mode == 2:
            self.flash.cal[:] = b"\xff" * 0x10000
            lo, hi, kind = 0x70000, 0x7EFEF, 1
        else:
            self.flash.prog[:] = b"\xff" * 0x60000
            lo, hi, kind = 0x90010, 0xEFFFF, 2
        self.rx_state = "idle"
        self.history.append(f"{t:.2f} erased {'calibration' if mode == 2 else 'PROGRAM'}")
        if lo <= addr and addr + self.size - 1 <= hi:
            self.f3bd = kind
            self.addr = addr
            self.remain = self.size
            self.dl_active = True
            self._reply(t + 0.002, b"\x76")
        else:
            self._nrc(t + 0.002, 0x36, 0x31)

    def _crc_event(self, t: float):
        if self.mode == "boot" and self.pending and self.pending_sid == 0x36:
            self._verify_done(t + 0.01)

    def _verify_done(self, t: float):
        self.pending, self.pending_sid = False, None
        f = self.flash
        if f.cal_valid() == 2 and f.cal_crc_ok() and f.id_ok(0xFCE0):
            f.cal[CAL_LEN:CAL_LEN + 4] = CAL_MARKER
        if f.prog_valid() == 2 and f.prog_crc_ok() and f.id_ok(0xFCE0):
            f.prog[0:4] = PROG_MARKER
        ok = f.cal_valid() == 1 and f.prog_valid() == 1 and f.id_ok(0xFCE0)
        self.history.append(f"{t:.2f} verify {'OK' if ok else 'FAILED'}")
        self._reply(t + 0.002, b"\x76" if ok else b"\x7f\x36\x31")


class SimLink:
    """Virtual-time link to a SimEcu. Each frame the tester sends costs `frame_time` (the OP-COM's ~35-40 ms)."""

    def __init__(self, ecu: SimEcu, log, frame_time: float = 0.038, faults: Faults | None = None):
        self.ecu = ecu
        self.log = log
        self.frame_time = frame_time
        self.faults = faults or Faults()
        self.t = 0.0
        self.tx_index = 0
        self.rx_index = 0
        self.ack_missing = 0
        self.ack_status_nonzero = 0
        self.tx_count = 0

    def now(self) -> float:
        return self.t

    def _advance(self, t: float):
        self.ecu.run_until(t)
        self.t = max(self.t, t)

    def send(self, cid: int, data: bytes, cf: bool = False) -> bool:
        idx = self.tx_index
        self.tx_index += 1
        self.tx_count += 1
        self._advance(self.t + self.frame_time)
        for pc in list(self.faults.power_cut):
            pred, off = pc
            if pred(cid, data, self.ecu):
                self.faults.power_cut.remove(pc)
                self.ecu.power_off(self.t)
                self.ecu._at(self.t + off, self.ecu.power_on)
                self.log.note(f"[sim] power cut for {off:.1f} s", echo=False)
        lost = idx in self.faults.tx_lost
        for pred in list(self.faults.tx_lost_when):
            if pred(cid, data, self.ecu):
                self.faults.tx_lost_when.remove(pred)
                lost = True
        if not lost:
            self.ecu.receive(self.t, cid, data)
            for pc in list(self.faults.power_cut_after):
                pred, delay, off = pc
                if pred(cid, data, self.ecu):
                    self.faults.power_cut_after.remove(pc)
                    t_cut = self.t + delay
                    self.ecu._at(t_cut, lambda te, off=off: self._cut(te, off))
        ok = not lost and idx not in self.faults.tx_noack
        for pred in list(self.faults.tx_noack_when):
            if pred(cid, data, self.ecu):
                self.faults.tx_noack_when.remove(pred)
                ok = False
        self.log.frame(cid, data, "TX" if ok else "TX NOACK")
        if not ok:
            self.ack_missing += 1
        return ok

    def _cut(self, t: float, off: float):
        self.ecu.power_off(t)
        self.ecu.mode = "off"
        self.ecu._at(t + off, self.ecu.power_on)
        self.log.note(f"[sim] power cut for {off:.1f} s", echo=False)

    def recv(self, timeout: float):
        deadline = self.t + timeout
        while True:
            fr = self.ecu.pop_output(self.t)
            if fr:
                _, cid, d = fr
                idx = self.rx_index
                self.rx_index += 1
                drop = idx in self.faults.rx_drop
                for pred in list(self.faults.rx_drop_when):
                    if pred(cid, d):
                        self.faults.rx_drop_when.remove(pred)
                        drop = True
                if drop:
                    self.log.note(f"[sim] dropped ECU frame {d.hex()}", echo=False)
                    continue
                self.log.frame(cid, d)
                return cid, d
            if self.t >= deadline:
                return None
            self._advance(min(self.ecu.next_time(), deadline))

    def sleep(self, s: float):
        self._advance(self.t + s)

    def drain(self):
        while self.ecu.pop_output(self.t):
            pass

    def close(self):
        pass
