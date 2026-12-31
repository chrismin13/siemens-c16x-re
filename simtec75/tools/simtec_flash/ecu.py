"""Simtec 75 diagnostic and programming steps (application and CAN boot loader), on top of isotp.Tester.

The sequence and every check come from the disassembly (ecu/simtec75/re/notes/15_boot.md, 13_0dc.md §5, 05_0aa.md):

  application:  $27 01/02 (GM variant 0x0A; refused with NRC 37 for ~11 s after power-up)
                $28            engine must be stopped; silences the ECU's normal frames
                $A5 01         engine must be stopped
                $A5 03         no reply; the ECU shuts its outputs off and jumps into the boot loader (RAM kept, so the
                               unlock and the download enable survive)
  boot loader:  $34 00 00 EF F0                    request download, size of the calibration
                $36 80 07 00 00 02                 erase the calibration sector (old marker destroyed first) -> 7F 36 78, 76
                $36 00 <addr echo> <data> ...      the ECU writes at its own address counter
                $36 80 07 00 00 05                 verify: CRC + ID blocks; only then the start marker is written
                $A2                                00 = program and calibration valid
                $20                                software reset into the normal start decision
  cold boot loader (stuck after a failed flash): $27 (refused ~12 s after power-up), $28, $A5 01, $A5 03, then as above.

The boot loader drops the session (security, download enable, any download in progress) after 5.07 s without $27, $28,
$3E or $A5. $36 does not count, so a tester present goes before every data block.
"""
from ..simtec_seedkey import keygen

from .image import (CAL_BASE, CAL_LEN, CAL_MARKER, CAL_MARKER_ADDR, PROG_BASE, PROG_FLAG_ADDR, PROG_LEN,
                    PROG_MARKER, PROG_VARIANT_ADDR, variant_pair)
from .isotp import Tester, TpError
from .link import ECU_RX


class FlashError(Exception):
    """A step failed. `stranded` tells whether the ECU may now be in the boot loader without a valid calibration."""

    def __init__(self, msg: str, stranded: bool = False):
        super().__init__(msg)
        self.stranded = stranded


def _nrc(r: bytes | None) -> str:
    if r is None:
        return "no reply"
    if len(r) >= 3 and r[0] == 0x7F:
        return f"NRC {r[2]:02X}"
    return r.hex(" ")


class Session:
    def __init__(self, link, log):
        self.link = link
        self.log = log
        self.tp = Tester(link, log)
        self.last_tp = -1e9
        self.stranded = False      # set once the calibration may have been erased
        # The application drops security (and $28) 5 s after the last tester present: S3 timeout, announced with an
        # unsolicited "01 60" (seen on the car 2026-12-18, 5.02 s after $27; $23 reads do not count). So while the
        # application is talking, a functional tester present (101#FE013E, no reply) goes out every 2 s, like the
        # 2026-12-13 boot dump session. In the boot loader the physical $3E before each block does that job.
        self.app_keepalive = True
        self.last_func_tp = -1e9

    def keepalive(self, force: bool = False):
        if self.app_keepalive and (force or self.link.now() - self.last_func_tp >= 2.0):
            try:
                self.tp.send_functional(b"\x3e")
            except TpError:
                self.log.note("no OP-COM acknowledgement for the functional tester present", echo=False)
            self.last_func_tp = self.link.now()

    def req(self, payload: bytes, timeout: float = 1.0, pending_timeout: float = 30.0, match=None):
        self.keepalive()
        return self.tp.request(payload, timeout=timeout, pending_timeout=pending_timeout, match=match)

    def fail(self, msg: str):
        raise FlashError(msg, stranded=self.stranded)

    # --- basics ----------------------------------------------------------------------------------------------------
    def tester_present(self) -> bool:
        for _ in range(2):
            if self.req(b"\x3e", timeout=0.5) == b"\x7e":
                self.last_tp = self.link.now()
                return True
        return False

    def detect_mode(self) -> str | None:
        """'app' (application answers OBD mode 01), 'boot' (only the boot loader's services answer), None (silent)."""
        r = self.tp.request(b"\x01\x00", timeout=0.6)
        if r and r[0] == 0x41:
            self.app_keepalive = True
            return "app"
        r = self.tp.request(b"\x3e", timeout=0.6)
        if r == b"\x7e":
            self.app_keepalive = False
            return "boot"
        return None

    def programmed_state(self) -> int | None:
        r = self.req(b"\xa2", timeout=0.6)
        return r[1] if r and len(r) >= 2 and r[0] == 0xE2 else None

    def vin(self) -> str | None:
        r = self.req(b"\x1a\x90", timeout=1.0)
        if r and r[:2] == b"\x5a\x90":
            return r[2:].decode("latin1").strip()
        return None

    def rpm(self) -> float | None:
        r = self.req(b"\x01\x0c", timeout=0.6)
        if r and len(r) >= 4 and r[:2] == b"\x41\x0c":
            return (r[2] * 256 + r[3]) / 4
        return None

    def volts(self) -> float | None:
        try:
            return self.read_mem(0xCD3A, 1)[0] / 10
        except FlashError:
            return None

    # --- security --------------------------------------------------------------------------------------------------
    def unlock(self, max_wait: float = 25.0):
        """$27 01/02. Waits out NRC 37 (power-up delay). Sends the key at most once."""
        deadline = self.link.now() + max_wait
        told = False
        while True:
            r = self.req(b"\x27\x01", timeout=1.0)
            if r is None:
                self.fail("no reply to $27 01")
            if r[:3] == b"\x7f\x27\x37":
                if self.link.now() > deadline:
                    self.fail("$27 still refused (NRC 37) after waiting")
                if not told:
                    self.log.note("waiting for the ECU's power-up delay before security access (about 11 s)")
                    told = True
                self.link.sleep(1.0)
                continue
            if r[0] != 0x67 or len(r) < 4:
                self.fail(f"$27 01 answered {_nrc(r)}")
            seed = int.from_bytes(r[2:4], "big")
            if seed == 0:
                self.log.note("security already unlocked", echo=False)
                return
            key = keygen(seed)
            r2 = self.req(b"\x27\x02" + key.to_bytes(2, "big"), timeout=1.0)
            if r2 == b"\x67\x02":
                self.log.note(f"security unlocked (seed {seed:04X}, key {key:04X})", echo=False)
                return
            if r2 is None:
                # The answer may have been lost: ask for the seed again, which is 00 00 once unlocked. Never resend the key.
                r3 = self.req(b"\x27\x01", timeout=1.0)
                if r3 == b"\x67\x01\x00\x00":
                    return
            self.fail(f"security key refused ({_nrc(r2)}); not retrying, two wrong keys lock security for a while")

    # --- memory reads (application, read-only) ---------------------------------------------------------------------
    def read_mem(self, addr: int, size: int, tries: int = 3) -> bytes:
        assert 1 <= size <= 0xFB
        a = addr.to_bytes(3, "big")
        for _ in range(tries):
            r = self.req(b"\x23" + a + bytes([0, size]), timeout=2.0, match=lambda p: p[1:4] == a)
            if r and r[0] == 0x63 and len(r) >= 4 + size:
                return r[4:4 + size]
            if r and r[0] == 0x7F:
                raise FlashError(f"$23 {addr:06X} refused: {_nrc(r)}")
            self.link.sleep(0.1)
        raise FlashError(f"$23 {addr:06X} ({size} B): no valid reply")

    def read_range(self, start: int, length: int, chunk: int = 240, progress=None) -> bytes:
        out = bytearray()
        while len(out) < length:
            n = min(chunk, length - len(out))
            out += self.read_mem(start + len(out), n)
            if progress:
                progress(len(out), length)
        return bytes(out)

    # --- programming entry -----------------------------------------------------------------------------------------
    def enter_boot_from_app(self):
        """$28, $A5 01, $A5 03, then wait for the boot loader. Nothing is changed in flash here."""
        r = self.req(b"\x28")
        if r != b"\x68":
            self.fail(f"$28 refused ({_nrc(r)}): is the engine stopped? Nothing was changed.")
        r = self.req(b"\xa5\x01")
        if not (r and r[0] == 0xE5):
            self.fail(f"$A5 01 refused ({_nrc(r)}): is the engine stopped? Nothing was changed.")
        self.app_keepalive = False                     # from here on the boot loader: physical $3E only
        self.tp.send(b"\xa5\x03")                     # no reply by design
        r = self.tp.recv_response(0xA5, 0.5)
        if r is not None:
            self.fail(f"$A5 03 answered {_nrc(r)}; nothing was changed")
        # Leave the application alone while it hands over (monitor handshake, outputs off, jump), then look.
        self.link.sleep(2.0)
        deadline = self.link.now() + 10.0
        while True:
            mode = self.detect_mode()
            if mode == "boot":
                break
            if self.link.now() > deadline:
                self.fail(f"ECU did not enter the boot loader (still answers as {mode}); nothing was changed")
            self.link.sleep(1.0)
        st = self.programmed_state()
        self.log.note(f"in the boot loader; programmed state $A2 = {st if st is None else f'{st:02X}'}")

    def enter_boot_cold(self):
        """ECU already runs its boot loader after a reset (no valid calibration): unlock, $28, $A5 01, $A5 03."""
        self.unlock(max_wait=30.0)
        r = self.req(b"\x28")
        if r != b"\x68":
            self.fail(f"boot loader $28 refused ({_nrc(r)})")
        r = self.req(b"\xa5\x01")
        if not (r and r[0] == 0xE5):                  # the boot loader answers E5 01 (car, 2026-12-18)
            self.fail(f"boot loader $A5 01 refused ({_nrc(r)})")
        self.tp.send(b"\xa5\x03")                     # no reply (0xFD02 bit 6)
        r = self.tp.recv_response(0xA5, 0.3)
        if r is not None:
            self.fail(f"boot loader $A5 03 answered {_nrc(r)}")
        self.last_tp = self.link.now()

    def boot_reset(self) -> bool:
        """$20 in the boot loader: software reset if a download session is open (no reply). Returns True if it reset."""
        r = self.req(b"\x20", timeout=0.6)
        if r is None:
            self.log.note("boot loader reset ($20)", echo=False)
            self.link.sleep(3.0)
            return True
        return False

    # --- download --------------------------------------------------------------------------------------------------
    def _request_download(self, length: int):
        if not self.tester_present():
            self.fail("boot loader does not answer tester present")
        r = self.req(b"\x34\x00" + length.to_bytes(3, "big"))
        if r and r[:2] == b"\x7f\x34" and r[2] in (0x22, 0x33):
            self.log.note(f"$34 refused ({_nrc(r)}); security access again", echo=False)
            self.unlock(max_wait=30.0)
            r = self.req(b"\x34\x00" + length.to_bytes(3, "big"))
        if r != b"\x74":
            self.fail(f"$34 request download ({length:#x} B) refused ({_nrc(r)})")

    def download_region(self, kind: str, img: bytes, block: int = 256, progress=None):
        """Erase and write either 'cal' (0x70000, mode 2) or 'prog' (0x90010, mode 1), without running verify yet."""
        if kind == "cal":
            base, length, mode, label = CAL_BASE, CAL_LEN, 2, "calibration"
        elif kind == "prog":
            base, length, mode, label = PROG_BASE, PROG_LEN, 1, "program"
        else:
            raise ValueError(f"unknown region {kind!r}")
        assert len(img) == length and 1 <= block <= 4090
        self._request_download(length)
        self.tester_present()
        self.log.note(f"erasing the {label} sector{'s' if kind == 'prog' else ''}")
        self.stranded = True    # from here on the old flash contents may be gone
        r = self.req(b"\x36\x80" + base.to_bytes(3, "big") + bytes([mode]), timeout=2.0, pending_timeout=90.0)
        if r != b"\x76":
            self.fail(f"{label} erase / setup failed ({_nrc(r)})")
        for off in range(0, length, block):
            self._block(base + off, img[off:off + block])
            if progress:
                progress(min(off + block, length), length)

    def write_boot_did(self, did: int, data: bytes):
        """Boot-loader $3B WriteDataByIdentifier (0x8AEA4). Refuses DID 0x1F (boot sector 0x3D22)."""
        if did == 0x1F:
            self.fail("refusing $3B 1F (writes boot sector 0x3D22)")
        if not self.tester_present():
            self.fail(f"no tester-present answer before $3B {did:02X}")
        r = self.req(bytes([0x3B, did]) + data, timeout=2.0, pending_timeout=10.0)
        if r != bytes([0x7B, did]):
            self.fail(f"boot $3B {did:02X} ({data.hex()}) failed ({_nrc(r)})")
        self.log.note(f"boot $3B {did:02X} = {data.hex()} OK", echo=False)

    def download(self, img: bytes, block: int = 256, progress=None):
        """Erase, write and verify the calibration. The ECU must be in the boot loader with download enabled."""
        self.download_region("cal", img, block=block, progress=progress)
        self.verify()

    def download_program(self, prog: bytes, cal: bytes | None = None, variant: int | None = None,
                         block: int = 504, cal_progress=None, prog_progress=None, write_prog_flag: bool = True):
        """Erase, write and verify a program (and optional matching calibration), plus SPS boot DIDs $3B 1E and $3B FB.
        Order follows GM SPS o7516_a3.utl: calibration (if any), program, $3B 1E / $3B FB, then verify."""
        assert len(prog) == PROG_LEN and 1 <= block <= 4090
        if cal is not None:
            self.download_region("cal", cal, block=block, progress=cal_progress)
        self.download_region("prog", prog, block=block, progress=prog_progress)
        if write_prog_flag and prog[PROG_FLAG_ADDR - PROG_BASE] == 0xFF:
            self.write_boot_did(0x1E, b"\x00")
        if variant is not None:
            voff = PROG_VARIANT_ADDR - PROG_BASE
            pair = variant_pair(variant)
            if prog[voff:voff + 2] == b"\xff\xff":
                self.write_boot_did(0xFB, pair)
            elif prog[voff:voff + 2] != pair:
                self.fail(f"program 0x90110 already holds {prog[voff:voff + 2].hex()}, cannot write {pair.hex()}")
        self.verify()

    VERIFY = b"\x36\x80" + CAL_BASE.to_bytes(3, "big") + b"\x05"

    def _verify_answer(self, timeout: float):
        """Next answer to $36 (76, or 7F 36 xx including 78) within `timeout`, else None."""
        end = self.link.now() + timeout
        while True:
            rem = end - self.link.now()
            if rem <= 0:
                return None
            f = self.link.recv(rem)
            if f is None:
                continue
            cid, d = f
            if cid != ECU_RX or not d or d[0] >> 4 != 0:
                continue
            p = bytes(d[1:1 + (d[0] & 0x0F)])
            if p[:1] == b"\x76" or p[:2] == b"\x7f\x36":
                return p

    def _keepalive_wait(self, seconds: float, first_after: float = 1.0):
        """Wait while the ECU computes its CRCs, sending a functional tester present (101#FE013E) every 2 s so the boot
        session (5.07 s) does not run out. Returns a final $36 answer if one arrives (not 78), else None."""
        end = self.link.now() + seconds
        next_tp = self.link.now() + first_after
        while self.link.now() < end:
            if self.link.now() >= next_tp:
                try:
                    self.tp.send_functional(b"\x3e")
                except TpError:
                    self.log.note("no OP-COM acknowledgement for the functional tester present", echo=False)
                next_tp += 2.0
            r = self._verify_answer(min(0.25, max(0.01, min(next_tp, end) - self.link.now())))
            if r is not None and r != b"\x7f\x36\x78":
                return r
        return None

    def verify(self, wait: float = 30.0, rounds: int = 4):
        """$36 80 07 00 00 05. The ECU answers 78 and starts the CRCs of program and calibration, which run in its main
        loop for longer than the 5.07 s boot session (car, 2026-12-18: no answer, session lost, marker not written).
        While a request is pending, any new request takes its place in the diagnostic task (0x8A566), and asking the
        verify again does not restart the CRCs (0x8AD5C). So: start it, keep the session alive with a functional tester
        present until the CRCs must be done, then ask again; the answer then comes at once. The ECU writes the start
        marker only if the CRCs and IDs are right, so asking again is harmless. $A2 = 00 afterwards is the proof."""
        self.tester_present()
        self.log.note("verifying: the ECU checks the CRCs of program and calibration (about 10-30 s)")
        self.link.drain()
        self.tp.send(self.VERIFY)
        r = self._verify_answer(2.0)
        self.log.note(f"verify started ({_nrc(r) if r != b'\x7f\x36\x78' else 'response pending'})", echo=False)
        for rnd in range(rounds):
            if r == b"\x76":
                break
            if r is not None and r != b"\x7f\x36\x78":
                break                                    # 31 = CRC/ID wrong, 22 = session lost: decided below
            # first round: the session was reloaded just before the verify; later rounds: ~2 s after the re-ask
            r = self._keepalive_wait(wait, first_after=1.0 if rnd == 0 else 0.5)
            if r is not None:
                continue
            self.log.note(f"asking for the verify result (round {rnd + 1})", echo=False)
            self.link.drain()
            self.tp.send(self.VERIFY)
            r = self._verify_answer(2.0)              # a finished CRC answers within ~20 ms
        st = self.programmed_state()
        if st == 0:
            if r != b"\x76":
                self.log.note(f"verify answer was {_nrc(r)}, but $A2 = 00: the start marker is written")
            self.log.note("verify OK: the ECU accepted the calibration and wrote its start marker")
            self.stranded = False
            return
        if r == b"\x7f\x36\x31":
            self.fail(f"verify refused (NRC 31): the CRC or ID check failed, the data in flash is not right "
                      f"(programmed state {st}). Run `recover` to write it again.")
        self.fail(f"verify did not finish ({_nrc(r)}, programmed state {st})")

    def _block(self, addr: int, data: bytes):
        payload = b"\x36\x00" + addr.to_bytes(3, "big") + data
        for attempt in range(3):
            if self.link.now() - self.last_tp > 1.0:
                if not self.tester_present():
                    self.fail(f"no tester-present answer before block {addr:#07x}")
            try:
                self.tp.send(payload)
            except TpError as e:
                # A frame was not acknowledged. If the ECU got the whole block it answers; if not, it drops the partial
                # message after 1 s. Wait long enough to know which.
                r = self.tp.recv_response(0x36, 1.5, pending_timeout=10.0)
                if r == b"\x76":
                    return
                if r is not None:
                    self.fail(f"block {addr:#07x}: {_nrc(r)}")
                self.log.note(f"block {addr:#07x} not delivered ({e}); sending it again", echo=False)
                continue
            r = self.tp.recv_response(0x36, 5.0, pending_timeout=10.0)
            if r == b"\x76":
                return
            # No answer to a complete block, or a refusal: the ECU may or may not have written it, so it is not resent.
            self.fail(f"block {addr:#07x}: {_nrc(r)}")
        self.fail(f"block {addr:#07x} could not be delivered")

    # --- leaving -----------------------------------------------------------------------------------------------------
    def restart_to_app(self):
        r = self.req(b"\x20", timeout=0.6)
        if r is not None and r[:3] == b"\x7f\x20\x22":
            # The boot session ran out (5.07 s), so $20 is refused. Open it again the cold way (security, $28, $A5):
            # nothing is written by that, it only re-enables the reset.
            self.log.note("boot session expired; opening it again to reset the ECU")
            self.enter_boot_cold()
            r = self.req(b"\x20", timeout=0.6)
        if r is not None:
            self.fail(f"$20 answered {_nrc(r)} instead of resetting")
        self.link.sleep(3.0)
        deadline = self.link.now() + 10.0
        while True:
            mode = self.detect_mode()
            if mode == "app":
                self.log.note("the ECU runs its application again")
                self.app_keepalive = True
                return
            if self.link.now() > deadline:
                self.fail(f"after the reset the ECU answers as {mode}, not the application")
            self.link.sleep(1.0)

    def read_calibration(self, progress=None) -> tuple[bytes, bytes]:
        """Application, unlocked: returns (image 0x70000-0x7EFEF, marker 0x7EFF0-0x7EFF3)."""
        b = self.read_range(CAL_BASE, CAL_LEN + 4, progress=progress)
        return b[:CAL_LEN], b[CAL_LEN:]

    def read_program_head(self) -> bytes:
        """0x90000-0x9013F (320 B): start marker, CRC, 0x9004C flag, program id, ID blocks, 0x90110 variant pair."""
        return self.read_mem(0x90000, 0xA0) + self.read_mem(0x900A0, 0xA0)

    def read_program(self, progress=None) -> tuple[bytes, bytes]:
        """Application, unlocked: returns (program 0x90010-0xEFFFF, marker 0x90000-0x90003)."""
        marker = self.read_mem(0x90000, 4)
        prog = self.read_range(PROG_BASE, PROG_LEN, progress=progress)
        return prog, marker

    def read_adaptation_window(self, progress=None) -> bytes:
        """Application, unlocked, Route D patched program: read 16 KB adaptation/immo window 0x084000-0x087FFF."""
        return self.read_range(0x084000, 0x4000, progress=progress)

    def immo_reset(self, carpass: str, max_wait: float = 40.0):
        """Bench-only $AE 6E immobiliser reset (wipes the ECU's stored Car Pass so a CIM can pair it).
        Waits out the power-up lockout (NRC A4). Sends the code AT MOST ONCE to avoid wasting attempts."""
        code = carpass.strip()
        if len(code) != 4 or not code.isdigit():
            self.fail(f"invalid Car Pass {carpass!r}: must be 4 ASCII digits")
        payload = b"\xae\x6e\x00" + code.encode("ascii")
        deadline = self.link.now() + max_wait
        told = False
        while True:
            r = self.req(payload, timeout=2.0, pending_timeout=15.0)
            if r and r[:2] == b"\xee\x6e":
                self.log.note("immobiliser reset ($AE 6E) ACCEPTED: ECU is now virgin / ready for CIM pairing")
                return
            if r == b"\x7f\xae\xa4":
                if self.link.now() > deadline:
                    self.fail("$AE 6E still refused (NRC A4 lockout) after waiting")
                if not told:
                    self.log.note("waiting for the ECU's power-up immobiliser lockout (about 15-30 s)")
                    told = True
                self.link.sleep(2.0)
                continue
            self.fail(f"$AE 6E refused ({_nrc(r)}); NOT retrying (a wrong Car Pass costs an attempt and triggers lockout)")


__all__ = ["Session", "FlashError", "CAL_MARKER", "CAL_MARKER_ADDR", "PROG_MARKER"]
