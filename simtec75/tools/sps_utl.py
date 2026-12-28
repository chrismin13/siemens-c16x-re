#!/usr/bin/env python3
"""Decode a GM SPS .utl programming script (Siemens Simtec 75 family).

A .utl is GM's high-level reprogramming *recipe* (not the firmware data). After a 0x18-byte header
("SIEMEN"...), it is a list of 16-byte records executed by index:

    +0  idx            record index (1..N)
    +1  opcode         GMLAN service id (0x27/0x34/0x3B/0x1A...) or SPS control opcode
    +2.. params        opcode-specific (DID/subfunction, data-source refs)
    +7  next           index to run on normal completion
    ..  fd <ok> ff <err>  branch targets on positive / negative response

The params reference entries in GM's parameter DB, so this shows the sequence and services, not the
literal CAN frames. Cross-reference with the ECU handlers (ecu/simtec75/re/notes/15_boot.md) for the
on-the-wire format.

    python3 -m tools.sps_utl ecu/simtec75/sps/o7516_a3.utl
"""
import sys

GMLAN = {
    0x10: "InitiateDiagnosticOperation", 0x1A: "ReadDataByIdentifier",
    0x20: "ReturnToNormalMode", 0x22: "ReadDataByParameterId",
    0x23: "ReadMemoryByAddress", 0x27: "SecurityAccess",
    0x28: "DisableNormalCommunication", 0x34: "RequestDownload",
    0x36: "TransferData", 0x3B: "WriteDataByIdentifier",
    0x3E: "TesterPresent", 0xA2: "ReadDataByPacketId",
    0xA5: "ProgrammingMode", 0xAE: "DeviceControl",
}
CTRL = {  # SPS script control opcodes (inferred from the Simtec 75 scripts)
    0x01: "session open / connect", 0xFC: "select / set flag",
    0xF1: "configure (data format / size)", 0xF2: "configure (address / region)",
    0xB0: "transfer data block", 0xFB: "retry / loop block",
    0xFF: "end of routine", 0xEE: "close session",
}


def decode(path):
    b = open(path, "rb").read()
    out = [f"# {path}  ({len(b)} bytes)",
           f"# header {b[:0x18].hex(' ')}  sig={b[4:10].decode('latin1')!r}"]
    off, n = 0x18, 0
    while off + 16 <= len(b):
        r = b[off:off + 16]
        idx, op = r[0], r[1]
        if idx == 0 and op == 0 and n > 0:
            break
        if op in GMLAN:
            label = f"$%02X %s" % (op, GMLAN[op])
        elif op in CTRL:
            label = f"0x%02X %s" % (op, CTRL[op])
        else:
            label = f"0x%02X ?" % op
        branch = ""
        for i in range(2, 13):
            if r[i] == 0xFD and r[i + 2] == 0xFF:
                branch = f"  ok->{r[i+1]:#04x} err->{r[i+3]:#04x}"
                break
        out.append(f"[{idx:02x}] {label:<36} params={r[2:7].hex(' ')} next={r[7]:#04x}{branch}")
        off += 16
        n += 1
    return "\n".join(out)


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    for p in sys.argv[1:]:
        print(decode(p))
        print()
