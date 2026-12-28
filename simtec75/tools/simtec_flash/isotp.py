"""Tester side of ISO 15765-2 (ISO-TP) on top of a frame link, for GMLAN requests to the Simtec 75.

Kept small and explicit because the flash path depends on it:
- requests up to 4095 bytes (single frame, or first frame + flow control + consecutive frames);
- padding 0x55, like VAUX-COM and the ECU itself;
- responses as single or multi-frame; `7F <sid> 78` (response pending) extends the wait to `pending_timeout`;
- no frame is ever sent twice. If the OP-COM does not acknowledge a frame, `send` raises TpError and the caller decides.
  For a multi-frame message that is safe to recover from: if any frame is missing the boot loader drops the partial
  message after 1 s (tp_handler N_Cr timeout), and if the last frame did arrive the ECU answers normally. So waiting
  1.5 s for an answer tells the two cases apart (Session.download does this). A single frame without an
  acknowledgement may or may not have arrived; `request` still listens for its answer.
"""
from .link import ECU_RX, ECU_TX, FUNC_TX

PAD = 0x55


class TpError(Exception):
    """The request could not be sent completely (adapter did not acknowledge, no flow control, overflow)."""


def decode_stmin(b: int) -> float:
    if b <= 0x7F:
        return b / 1000.0
    if 0xF1 <= b <= 0xF9:
        return (b - 0xF0) / 10000.0
    return 0.127


class Tester:
    def __init__(self, link, log, tx: int = ECU_TX, rx: int = ECU_RX, rx_stmin: int = 0x0A, fc_timeout: float = 1.0):
        self.link = link
        self.log = log
        self.tx = tx
        self.rx = rx
        self.rx_stmin = rx_stmin    # STmin we ask the ECU for in our flow control (10 ms, as tools/ecu_log.py)
        self.fc_timeout = fc_timeout

    # --- sending ---------------------------------------------------------------------------------------------------
    def _send_frame(self, data: bytes, cf: bool = False):
        if not self.link.send(self.tx, data, cf=cf):
            raise TpError(f"OP-COM did not acknowledge frame {data.hex()}")

    def _wait_fc(self):
        deadline = self.link.now() + self.fc_timeout
        while True:
            rem = deadline - self.link.now()
            if rem <= 0:
                raise TpError("no flow control from the ECU")
            f = self.link.recv(rem)
            if f is None:
                continue
            cid, d = f
            if cid != self.rx or not d or d[0] >> 4 != 3:
                continue
            fs = d[0] & 0x0F
            if fs == 0:
                return d[1], decode_stmin(d[2])
            if fs == 1:  # wait
                deadline = self.link.now() + self.fc_timeout
                continue
            raise TpError(f"flow control status {fs} (overflow/abort) from the ECU")

    def send(self, payload: bytes):
        """Send one request. Raises TpError if it could not be sent completely."""
        n = len(payload)
        if not 1 <= n <= 4095:
            raise ValueError(f"ISO-TP payload must be 1..4095 bytes, got {n}")
        if n <= 7:
            self._send_frame(bytes([n]) + payload + bytes([PAD]) * (7 - n))
            return
        self._send_frame(bytes([0x10 | (n >> 8), n & 0xFF]) + payload[:6])
        bs, stmin = self._wait_fc()
        seq, sent_in_block, off = 1, 0, 6
        while off < n:
            if stmin:
                self.link.sleep(stmin)
            chunk = payload[off:off + 7]
            self._send_frame(bytes([0x20 | seq]) + chunk + bytes([PAD]) * (7 - len(chunk)), cf=True)
            off += 7
            seq = (seq + 1) & 0x0F
            sent_in_block += 1
            if bs and sent_in_block >= bs and off < n:
                bs, stmin = self._wait_fc()
                sent_in_block = 0

    def send_functional(self, payload: bytes):
        """Functional single frame to 0x101 with target address FE (e.g. tester present FE 01 3E)."""
        assert len(payload) <= 6
        if not self.link.send(FUNC_TX, bytes([0xFE, len(payload)]) + payload):
            raise TpError("OP-COM did not acknowledge the functional frame")

    # --- receiving -------------------------------------------------------------------------------------------------
    def recv_response(self, sid: int, timeout: float, pending_timeout: float = 30.0, match=None):
        """Wait for the reply to service `sid`: positive (sid+0x40) passing `match`, or negative `7F sid nrc`.
        Returns the payload bytes, or None on timeout. Other frames (late replies, flow control) are skipped."""
        deadline = self.link.now() + timeout
        pos = (sid + 0x40) & 0xFF

        def wanted(p: bytes) -> bool:
            if len(p) >= 2 and p[0] == 0x7F and p[1] == sid:
                return True
            return len(p) >= 1 and p[0] == pos and (match is None or match(p))

        while True:
            rem = deadline - self.link.now()
            if rem <= 0:
                return None
            f = self.link.recv(rem)
            if f is None:
                continue
            cid, d = f
            if cid != self.rx or not d:
                continue
            pci = d[0] >> 4
            if pci == 0:
                p = d[1:1 + (d[0] & 0x0F)]
                if len(p) >= 3 and p[0] == 0x7F and p[1] == sid and p[2] == 0x78:
                    deadline = self.link.now() + pending_timeout
                    continue
                if wanted(p):
                    return bytes(p)
            elif pci == 1:
                total = ((d[0] & 0x0F) << 8) | d[1]
                buf = bytearray(d[2:8])
                if not (buf[0] == pos and (match is None or match(bytes(buf)))):
                    continue
                if not self.link.send(self.tx, bytes([0x30, 0x00, self.rx_stmin]) + bytes([PAD]) * 5):
                    self.log.note("OP-COM did not acknowledge our flow control", echo=False)
                    return None
                expect = 1
                while len(buf) < total:
                    g = self.link.recv(1.0)
                    if g is None:
                        return None
                    gcid, gd = g
                    if gcid != self.rx or not gd or gd[0] >> 4 != 2:
                        continue
                    if gd[0] & 0x0F != expect:
                        self.log.note(f"consecutive frame out of sequence ({gd[0] & 0x0F} != {expect})", echo=False)
                        return None
                    buf.extend(gd[1:8])
                    expect = (expect + 1) & 0x0F
                return bytes(buf[:total])

    def request(self, payload: bytes, timeout: float = 1.0, pending_timeout: float = 30.0, match=None):
        """Send a request and return its reply (None on timeout). Raises TpError if the request was not sent."""
        self.link.drain()
        try:
            self.send(payload)
        except TpError:
            if len(payload) > 7:
                raise
            self.log.note(f"no OP-COM acknowledgement for {payload.hex()}; listening for an answer anyway", echo=False)
        return self.recv_response(payload[0], timeout, pending_timeout, match)
