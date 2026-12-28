"""Frame-level CAN links for the flasher.

A link moves single CAN frames and owns the clock, so the same procedures run on the OP-COM (real time) and on the
simulator (virtual time):

    now() -> float            seconds, monotonic
    sleep(s)                  wait, keep receiving
    send(cid, data) -> bool   True once the adapter has acknowledged the frame
    recv(timeout)             next frame from the ECU as (cid, data), or None
    drain()                   drop frames already received
    close()

Every frame and note goes to a candump-style log, like the other HS-CAN traces:
    (epoch) hscan 7E0#0236800700000255 TX
    # (epoch) note
"""
import os
import struct
import time
from collections import deque

ECU_TX, ECU_RX, FUNC_TX = 0x7E0, 0x7E8, 0x101


class LinkError(Exception):
    pass


class FrameLog:
    def __init__(self, path: str | None = None, echo: bool = True, clock=time.time):
        self.f = None
        self.echo = echo
        self.clock = clock
        if path:
            os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
            self.f = open(path, "a", buffering=1)
        self.path = path

    def frame(self, cid: int, data: bytes, kind: str = ""):
        if self.f:
            sfx = f" {kind}" if kind else ""
            self.f.write(f"({self.clock():.6f}) hscan {cid:03X}#{data.hex().upper()}{sfx}\n")

    def note(self, text: str, echo: bool | None = None):
        if self.f:
            self.f.write(f"# ({self.clock():.6f}) {text}\n")
        if self.echo if echo is None else echo:
            print(text, flush=True)

    def close(self):
        if self.f:
            self.f.close()
            self.f = None


def set_low_latency(fd: int) -> bool:
    """FTDI latency timer 16 ms -> 1 ms via ASYNC_LOW_LATENCY (no sudo). Only speeds up receiving; the transmit pacing
    (byte_delay) is unchanged."""
    import fcntl
    try:
        buf = bytearray(fcntl.ioctl(fd, 0x541E, bytes(72)))  # TIOCGSERIAL
        flags = struct.unpack_from("i", buf, 16)[0]
        struct.pack_into("i", buf, 16, flags | 0x2000)       # ASYNC_LOW_LATENCY
        fcntl.ioctl(fd, 0x541F, bytes(buf))                  # TIOCSSERIAL
        return True
    except OSError:
        return False


# HS-CAN relay/bitrate setup, the one VAUX-COM uses (tools/ecu_log.py, docs/ECU_SIMTEC75.md §3)
HSCAN_INIT = [
    b"\xac\x01", b"\x74", b"\x73\x01\x00\xfb", b"\x73\x02\x30\xec", b"\x73\x03",
    b"\x8e\x02", b"\x84\x02", b"\x20\x22", b"\x20\x23", b"\x8e\x01",
    b"\x81\x02",  # 500 kbps
]


class OpComLink:
    """OP-COM USB V2 on HS-CAN (OBD pins 6/14), hardware filters set to the ECU's reply ID 0x7E8 only.

    byte_delay: pause between the bytes of one OP-COM command. 2 ms is the pacing every HS-CAN tool here has used
    (and VAUX-COM uses); shorter delays were only tried on MS-CAN and overflow the PIC's 2-byte UART FIFO when too short
    (docs/OPCOM_PROTOCOL.md §3). One CAN frame then costs ~35-40 ms.
    """

    def __init__(self, port: str, log: FrameLog, byte_delay: float = 0.002, low_latency: bool = True,
                 cf_opcode: int = 0x90):
        try:
            from opcom_linux import OpCom
        except ImportError:
            try:
                from common.opcom import OpCom
            except ImportError:
                from ..opcom import OpCom
        self.log = log
        self.cf_opcode = cf_opcode
        self.op = OpCom(port, byte_delay=byte_delay)
        iface, fw = self.op.init_interface()
        log.note(f"OP-COM {iface} fw {fw}, byte delay {byte_delay * 1000:.2f} ms")
        if low_latency and set_low_latency(self.op.fd):
            log.note("FTDI low-latency mode on (1 ms)", echo=False)
        for seq in HSCAN_INIT:
            resp, _ = self.op.cmd(seq, timeout=0.5)
            if resp is None:
                raise LinkError(f"OP-COM HS-CAN init step {seq.hex()} timed out")
        # Both receive buffers: exact match, every filter slot = 0x7E8. Nothing else reaches the PIC's two receive
        # buffers, so other modules' traffic cannot overflow it (the stalls and lost frames in OPCOM_PROTOCOL.md §1
        # all came from heavy receive load).
        for cmd in [b"\x83\x01" + struct.pack("<I", 0xFFFFFFFF), b"\x83\x02" + struct.pack("<I", 0xFFFFFFFF)] + \
                   [bytes([0x83, slot]) + struct.pack("<I", ECU_RX) for slot in range(3, 9)] + [b"\x82\x03", b"\x82\x01"]:
            resp, _ = self.op.cmd(cmd, timeout=0.5)
            if resp is None:
                raise LinkError(f"OP-COM filter/start step {cmd.hex()} timed out")
        self.rxq: deque = deque()
        self.ack_missing = 0
        self.ack_status_nonzero = 0
        self.tx_count = 0

    def now(self) -> float:
        return time.monotonic()

    def _take(self, frames):
        for cid, d in frames:
            self.log.frame(cid, d)
            if cid == ECU_RX:
                self.rxq.append((cid, bytes(d)))

    def send(self, cid: int, data: bytes, cf: bool = False) -> bool:
        self.tx_count += 1
        resp, buffered = self.op.send_can(cid, data, opcode=self.cf_opcode if cf else 0x90)
        ok = resp is not None
        self.log.frame(cid, data, "TX" if ok else "TX NOACK")
        self._take(buffered)
        if not ok:
            self.ack_missing += 1
        elif len(resp) >= 3 and resp[2] != 0:
            # The meaning of the third ack byte is not known (always 00 in every capture so far). Count it.
            self.ack_status_nonzero += 1
            self.log.note(f"OP-COM ack status byte {resp[2]:02X} for {cid:03X}", echo=False)
        return ok

    def recv(self, timeout: float):
        if self.rxq:
            return self.rxq.popleft()
        deadline = time.monotonic() + timeout
        while True:
            rem = deadline - time.monotonic()
            if rem <= 0:
                return None
            f = self.op.read_frame(min(rem, 0.05))
            if f is None or f[0] != 0x91 or len(f) < 6:
                continue
            cid, d = self.op.parse_can_rx(f)
            self.log.frame(cid, d)
            if cid == ECU_RX:
                return cid, bytes(d)

    def sleep(self, s: float):
        deadline = time.monotonic() + s
        while True:
            rem = deadline - time.monotonic()
            if rem <= 0:
                return
            f = self.op.read_frame(min(rem, 0.05))
            if f is not None and f[0] == 0x91 and len(f) >= 6:
                self._take([self.op.parse_can_rx(f)])

    def drain(self):
        self.sleep(0.0)
        self.rxq.clear()

    def close(self):
        self.op.close()
