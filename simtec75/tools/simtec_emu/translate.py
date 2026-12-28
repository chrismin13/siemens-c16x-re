"""Turns the ECU's program into C, so that the firmware runs as compiled code instead of instruction by instruction (cpu.py builds and loads it).

A translated function is the code reachable from its entry by jumps. Every instruction becomes a call of its handler in c166_ops.h, the same one
the interpreter uses, with the operands as constants; the compiler folds the rest. Only the control flow is written here. All CPU state stays in
`S.mem`, so a function can stop at any instruction and leave the rest to the interpreter (c166.c, `until`): that happens for instructions that
change DPP1-3, CP or SP, for jumps to unknown places, and shortly before the instruction limit (looked at in every loop and at every call).

    python3 -m tools.simtec_emu.translate              # how much is translated, and what is left to the interpreter
"""
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
BASE, TASKS, CP0 = 0x90010, 0x92EF8, 0xF290
# Roots: what the simulations call directly, and the tasks they run. Anything else is interpreted; `python3 -m tools.simtec_emu.check
# interpreted` counts it.
EXTRA = (0xC4A38, 0xD06A0, 0xC4C08, 0xC4CF2, 0xC5C16, 0xD5812, 0xA51E8, 0xD2758, 0xD23EE,
         0xC4300, 0xC46B0, 0xCE07A, 0xD5634, 0xDB2D2, 0xDB586, 0xDB732, 0xB5022)            # started by software timers (engineloop.TIMERS)
IDS = (0x3D, 0x3E, 0x2A, 0x2B, 0x58, *range(0x80, 0x89), 0x51, 0x76, 0x89, 0x8A, 0x8B, 0x15, 0x16, 0x8C, 0x8D, 0x02, 0x03, 0x17, 0x6F)
OPS = {int(a, 16): b for a, b in re.findall(r"X\((0x[0-9A-F]{2}), (op_\w+\(PASS[^)]*\))\)", (HERE / "c166_ops.h").read_text())}
for _h in range(16):
    if _h < 8:
        OPS |= {_h << 4 | lo: f"op_{_h}{lo}(PASS)" for lo in range(10)}
    OPS |= {_h << 4 | 0xE: f"op_bclr(PASS, {_h})", _h << 4 | 0xF: f"op_bset(PASS, {_h})"}
for _op in (0x44, 0x45):
    del OPS[_op]
STATIC = {h << 4 | lo for h in range(8) for lo in (2, 3, 4, 5)} | {0x82, 0x92, 0xA2, 0xB2, 0x84, 0xA4, 0x94, 0xB4, 0xC2, 0xD2, 0xC5, 0xD5, 0xF2, 0xF3, 0xF6, 0xF7, 0xD6}      # operand [mem]
WORD = {h << 4 | lo for h in range(8) for lo in (2, 4)} | {0x82, 0x92, 0xA2, 0xB2, 0x84, 0x94, 0xC5, 0xD5, 0xF2, 0xF6, 0xD6}
REG = {h << 4 | lo for h in range(8) for lo in range(2, 8)} | {0xC2, 0xD2, 0xC5, 0xD5, 0xE6, 0xE7, 0xF2, 0xF3, 0xF6, 0xF7, 0xC6, 0xD6, 0xEC, 0xFC}                          # b1 names a register
DPPS = (0x1C, 0x1D, 0x24, 3)
OWN = {0x01, 0x02, 0x03, 0x04, 0x08, 0x09}                                # DPP1-3, CSP, CP, SP as short register numbers
FOUR = {h << 4 | lo for h in range(8) for lo in (2, 3, 4, 5, 6, 7, 10)} | {0x82, 0x84, 0x86, 0x87, 0x8A, 0x92, 0x94, 0x96, 0x97, 0x9A, 0xA2, 0xA4, 0xA5, 0xA6, 0xA7, 0xAA, 0xB2, 0xB4, 0xB5, 0xB6,
        0xB7, 0xBA, 0xC2, 0xC4, 0xC5, 0xC6, 0xCA, 0xD2, 0xD4, 0xD5, 0xD6, 0xD7, 0xDA, 0xE2, 0xE4, 0xE6, 0xE7, 0xEA, 0xF2, 0xF3, 0xF4, 0xF6, 0xF7, 0xFA}
# Accesses through a pointer: which register (N or M, the halves of b1; I = M & 3), offset (None: the word after the instruction), 16 bit, write.
POINTER = {h << 4 | 8: [("I", 0, 1, 0)] for h in range(8)} | {h << 4 | 9: [("I", 0, 0, 0)] for h in range(8)} | {
    0x84: [("M", 0, 1, 1)], 0xA4: [("M", 0, 0, 1)], 0x94: [("M", 0, 1, 0)], 0xB4: [("M", 0, 0, 0)], 0x88: [("M", -2, 1, 1)], 0x89: [("M", -1, 0, 1)], 0x98: [("M", 0, 1, 0)], 0x99: [("M", 0, 0, 0)],
    0xA8: [("M", 0, 1, 0)], 0xA9: [("M", 0, 0, 0)], 0xB8: [("M", 0, 1, 1)], 0xB9: [("M", 0, 0, 1)], 0xC4: [("M", None, 1, 1)], 0xD4: [("M", None, 1, 0)], 0xE4: [("M", None, 0, 1)], 0xF4: [("M", None, 0, 0)],
    **{op: [("M", 0, 1, 0), ("N", 0, 1, 1)] for op in (0xC8, 0xD8, 0xE8)}, **{op: [("M", 0, 0, 0), ("N", 0, 0, 1)] for op in (0xC9, 0xD9, 0xE9)}}
# Flags: which ones an instruction needs, and which it leaves alone. As in c166_ops.h; anything not named here sets all of them without looking.
N, C, V, Z, E, ALL = 1, 2, 4, 8, 16, 31
CONDITION = (0, Z | E, Z, Z, V, V, N, N, C, C, Z | N | V, Z | N | V, N | V, N | V, Z | C, Z | C)
MOVES = {0x84, 0xA4, 0x94, 0xB4, 0x88, 0x89, 0x98, 0x99, 0xA8, 0xA9, 0xB8, 0xB9, 0xC8, 0xD8, 0xE8, 0xC9, 0xD9, 0xE9, 0xC4, 0xD4, 0xE4, 0xF4, 0xC0, 0xD0, 0xC2, 0xD2, 0xC5, 0xD5, 0xE0, 0xE1, 0xE6, 0xE7, 0xF0, 0xF1,
         0xF2, 0xF3, 0xF6, 0xF7, 0xEC, 0xFC}
NONE = {0xC6, 0xD6, 0xCC, 0xA5, 0xA7, 0xB5}
# Registers R0-R15: read, set, partly set (bytes and bits). n m: words in the halves of b1; h l: bytes there; i: M & 3; r s: b1 as `reg`, word or byte;
# q p: words of the bit addresses in b1 and b2.
REGISTERS = {
    **{h << 4 | lo: v for h in range(8) for lo, v in enumerate(("nm n", "hl  h", "r r", "s  s", "r", "s", "r r", "s  s"))}, 0x40: "nm", 0x41: "hl", 0x42: "r", 0x43: "s", 0x46: "r", 0x47: "s",
    **{h << 4 | lo: "q  q" for h in range(16) for lo in (14, 15)}, 0x0A: "q  q", 0x1A: "q  q", 0x0B: "nm", 0x1B: "nm", 0x4B: "n", 0x5B: "n", 0x6B: "n", 0x7B: "n",
    **dict.fromkeys((0x0C, 0x2C, 0x4C, 0x6C, 0xAC), "nm n"), **dict.fromkeys((0x1C, 0x3C, 0x5C, 0x7C, 0xBC), "m m"), 0x2B: "m n", 0x2A: "qp", **dict.fromkeys((0x3A, 0x4A, 0x5A, 0x6A, 0x7A), "qp  p"),
    **{h << 4 | lo: "m m" for h in range(8, 12) for lo in (0, 2, 6)}, 0x81: "n n", 0x91: "n n", 0xA1: "h  h", 0xB1: "h  h",
    0x84: "m", 0xA4: "m", 0x94: "m", 0xB4: "m", 0x88: "nm m", 0x89: "hm m", 0x98: "m nm", 0x99: "m m h", 0xA8: "m n", 0xA9: "m  h", 0xB8: "nm", 0xB9: "hm", 0xC8: "nm", 0xC9: "nm", 0xD8: "nm n", 0xD9: "nm n",
    0xE8: "nm m", 0xE9: "nm m", 0xC4: "nm", 0xD4: "m n", 0xE4: "hm", 0xF4: "m  h", 0xC0: "h m", 0xD0: "h m", 0xC2: " r", 0xD2: " r", 0xC5: "s", 0xD5: "s", 0xE0: " m", 0xE1: "  l", 0xE6: " r", 0xE7: "  s",
    0xF0: "m n", 0xF1: "l  h", 0xF2: " r", 0xF3: "  s", 0xF6: "r", 0xF7: "s", 0xC6: "r r", 0xD6: "r r", 0xEC: "r", 0xFC: " r", 0xCC: "", 0xA5: "", 0xA7: "", 0xB5: ""}


def registers(op, b1, b2):
    """(read, set, partly set) as bit masks of R0-R15. A register that is partly set is read, too."""
    if op < 0x80 and op & 15 in (8, 9):
        w = op & 1 == 0
        what = (("i" if b1 & 8 else "") + ("n" if w else "h"), ("n" if w and op >> 4 != 4 else "") + ("i" if b1 & 12 == 12 else ""), "" if w or op >> 4 == 4 else "h")
    else:
        what = (REGISTERS[op] + "  ").split(" ")[:3]
    n, m = b1 >> 4, b1 & 15
    number = {"n": n, "m": m, "h": n >> 1, "l": m >> 1, "i": m & 3, "r": m if n == 15 else None, "s": m >> 1 if n == 15 else None, "q": m if n == 15 else None, "p": b2 & 15 if b2 >> 4 == 15 else None}
    out = [sum(1 << r for r in {number[k] for k in w} - {None}) for w in what]
    return out[0] | out[2], out[1], out[2]


class Function:
    def __init__(self, image: bytes, entry: int):
        self.image, self.entry, self.used, self.stops, self.dpp0 = image, entry, set(), {}, False
        refused = set()
        while not self.scan(refused):
            pass

    def b(self, a):
        return self.image[a - BASE] if 0 <= a - BASE < len(self.image) else None

    def w(self, a):
        return self.b(a) | self.b(a + 1) << 8

    def scan(self, refused):
        """Follow the code. Returns False if an EXTx window is jumped into: then that EXTx is refused and the scan starts again."""
        self.ins, self.leaders, self.windows, self.loops, self.tables = {}, {self.entry}, {}, set(), {}
        todo = [(self.entry, None)]
        while todo:
            a, win = todo.pop()
            while True:
                if a in self.ins:
                    if self.ins[a][3] != win:
                        refused |= {x[3] for x in (win, self.ins[a][3]) if x}
                        return False
                    self.leaders.add(a) if win is None else None
                    break
                raw = [self.b(a + i) for i in range(4)]
                if None in raw:
                    self.ins[a] = ("stop", [0] * 4, [], win, "outside the program")
                    break
                op, b1, b2, b3 = raw
                n, after = 4 if op in FOUR else 2, None
                nxt, seg = a & 0xFF0000 | a + n & 0xFFFF, a & 0xFF0000
                rel = lambda b: seg | nxt + 2 * (b - 256 if b > 127 else b) & 0xFFFF                        # noqa: B023, E731
                word, lo, cc = b2 | b3 << 8, op & 15, b1 >> 4
                kind, to, ends = "op", [], False
                if lo == 13:
                    kind, to, ends = "jump", [rel(b1)], op >> 4 == 0
                elif op in (0x8A, 0x9A, 0xAA, 0xBA):
                    kind, to = "bit", [rel(b2)]
                elif op == 0xEA:
                    kind, to, ends = "jump", [seg | word], cc == 0
                elif op == 0xFA:
                    kind, to, ends = "jump", [b1 << 16 | word], True
                elif op == 0x9C:
                    kind, to, ends = "switch", self.table(a, b1), True
                    if not to or cc:
                        kind = "stop"
                elif op in (0xCA, 0xAB, 0xBB, 0xDA, 0xE2):
                    kind = "call"
                elif op in (0xCB, 0xDB, 0xEB):
                    kind, ends = "return", True
                elif op in (0xD1, 0xD7, 0xDC):
                    k, num = b1 >> 6, (b1 >> 4 & 3) + 1
                    if win or a in refused:
                        kind = "stop"
                    elif op == 0xD1:
                        after = (-1, None, 1, a, num) if k & 2 else None
                    else:
                        base = None if op == 0xDC else (word & 0x3FF) << 14 if k & 1 else (word & 0xFF) << 16
                        after = (k & 1, base, k >> 1, a, num)
                    kind = kind if kind == "stop" else "ext"
                elif op not in OPS:
                    kind = "stop"
                if win and kind != "stop" and (kind in ("switch", "call", "return") or to) and win[4] > 1:
                    refused.add(win[3])
                    return False
                if kind == "op":
                    if self.touches(op, b1, b2, b3, word, win):
                        kind = "stop"
                    elif win:
                        after = win[:4] + (win[4] - 1,) if win[4] > 1 else None
                elif win and kind == "ext":
                    kind = "stop"
                self.ins[a] = (kind, raw, to, win, "")
                self.used |= set(range(a, a + n))
                if kind == "stop":
                    self.stops[a] = bytes(raw).hex()
                    break
                for t in to:
                    self.leaders.add(t)
                    if t <= a:
                        self.loops.add(t)
                    todo.append((t, None))
                if ends:
                    break
                if to:
                    self.leaders.add(nxt)
                if nxt < a and not after:                                   # runs over the end of the segment
                    self.leaders.add(nxt)
                    self.loops.add(nxt)
                a, win = nxt, after
        inside = {a for a, i in self.ins.items() if i[3]}
        if inside & self.leaders:
            refused |= {self.ins[a][3][3] for a in inside & self.leaders}
            return False
        return True

    def touches(self, op, b1, b2, b3, word, win):
        """Does it name a register that translated code takes for constant, or an address that can only be an error?"""
        ext = win and win[2]
        if op in REG and not ext and b1 == 0:
            self.dpp0 = True
        if op in REG and not ext and b1 in OWN:
            return True
        if op in STATIC and (win is None or win[0] < 0 or win[1] is not None):
            a = DPPS[word >> 14] * 0x4000 + (word & 0x3FFF) if win is None or win[0] < 0 else win[1] + (word & 0x3FFF if win[0] else word)
            if a == 0xFE00:
                self.dpp0 = True
            return a & 1 and op in WORD or CP0 <= a < CP0 + 32 or 0xFE01 <= a < 0xFE0A or 0xFE10 <= a < 0xFE14
        return False

    def table(self, a, reg):
        """Targets of `cmp r,#n; jmp ugt,default; shl r,#1; add r,#table; mov r,[r]; jmpi [r]`."""
        r = reg & 15
        if self.w(a - 2) != (r << 4 | r) << 8 | 0xA8 or self.b(a - 6) != 0x06 or self.b(a - 5) != 0xF0 | r or self.w(a - 8) != (0x10 | r) << 8 | 0x5C:
            return []
        at = self.w(a - 4)
        if at >> 14 != 2:
            return []
        at = 0x90000 | at & 0x3FFF
        for back in range(10, 22, 2):                                       # the bound is a few instructions earlier
            p = a - back
            op, b1 = self.b(p), self.b(p + 1)
            if op in (0x46, 0x47) and b1 >> 4 == 15:
                n = self.w(p + 2) if op == 0x46 else self.b(p + 2)
            elif op in (0x48, 0x49) and not b1 & 8:
                n = b1 & 7
            else:
                continue
            if n < 64:
                self.tables[a] = [a & 0xFF0000 | self.w(at + 2 * i) for i in range(n + 1)]
                self.used |= set(range(at, at + 2 * n + 2))
                return self.tables[a]
        return []

    def ranges(self):
        out, s = [], sorted(self.used)
        for a in s:
            if out and out[-1][1] == a:
                out[-1][1] = a + 1
            else:
                out.append([a, a + 1])
        return out

    def called(self, a, raw):
        op, b1, b2, b3 = raw
        seg, word = a & 0xFF0000, b2 | b3 << 8
        return {0xCA: seg | word, 0xDA: b1 << 16 | word, 0xE2: seg | word, 0xBB: seg | a + 2 + 2 * (b1 - 256 if b1 > 127 else b1) & 0xFFFF}.get(op)

    def flags(self, a, live, enter):
        """Flags needed before the instruction at a, if `live` are needed after it. enter: those that functions need when they are called."""
        kind, (op, b1, b2, b3), to, win, _ = self.ins[a]
        if kind == "call" and self.called(a, self.ins[a][1]) in enter:
            return enter[self.called(a, self.ins[a][1])] | (live | CONDITION[b1 >> 4] if op == 0xCA and b1 >> 4 else 0)
        if kind in ("stop", "return", "switch", "call"):
            return ALL
        if kind == "ext":
            return live
        if kind == "jump":
            return live | CONDITION[op >> 4 if op & 15 == 13 else 0 if op == 0xFA else b1 >> 4]
        if op in REG and b1 == 0x88 or (op & 15 in (14, 15) or kind == "bit" or op in (0x0A, 0x1A)) and b1 == 0x88 or op & 15 == 10 and 0x2A <= op <= 0x7A and 0x88 in (b1, b2):
            return ALL                                                      # names PSW
        if op in STATIC and (win or (b2 | b3 << 8) & 0xFFFE == 0xFF10):
            return ALL
        if kind == "bit":
            return live if op < 0xA0 else 0
        if op in MOVES:
            return live & (C | V)
        if op in NONE:
            return live
        return C | Z if op >> 4 in (1, 3) and op & 15 < 10 else 0

    def needed(self, enter=()):
        """{address: flags somebody still looks at before they are set again}, before each instruction. Where the function ends, all."""
        need, again = dict.fromkeys(self.ins, 0), True
        while again:
            again = False
            for a in sorted(self.ins, reverse=True):
                later = 0
                for t in self.after(a):
                    later |= need[t]
                n = self.flags(a, later, enter)
                if n != need[a]:
                    need[a], again = n, True
        return need

    def after(self, a):
        """Where the program can be after the instruction at a, inside this function."""
        kind, raw, to, _, _ = self.ins[a]
        ends = kind in ("stop", "return", "switch") or kind == "jump" and (raw[0] in (0x0D, 0xFA) or raw[0] == 0xEA and raw[1] >> 4 == 0)
        return to if ends else [*to, a & 0xFF0000 | a + (4 if raw[0] in FOUR else 2) & 0xFFFF]

    def touched(self, a):
        """Registers (read, set, partly set) by the instruction at a, calls without what the called function does."""
        kind, (op, b1, b2, _), _, _, _ = self.ins[a]
        if kind == "op":
            return registers(op, b1, b2)
        word, bit = 1 << (b1 & 15), 1 << (b1 & 15) if b1 >> 4 == 15 else 0
        if kind == "switch" or kind == "ext" and op == 0xDC or op == 0xAB:
            return word, 0, 0
        if kind == "bit":
            return bit, 0, bit if op >= 0xA0 else 0
        return (bit, 0, 0) if op == 0xE2 else (0, bit, 0) if op == 0xEB else (0, 0, 0)

    def kept(self):
        """Three dicts of register masks by address: read later on (before the instruction), possibly different from memory (before), changed by it."""
        use = {a: self.touched(a) for a in self.ins}
        changed = {a: u[1] | u[2] for a, u in use.items()}
        dirty, todo = dict.fromkeys(self.ins, 0), sorted(self.ins, reverse=True)
        while todo:
            a = todo.pop()
            kind, (op, b1, _, _), *_ = self.ins[a]
            called = kind == "call" and (op not in (0xCA, 0xAB) or b1 >> 4 == 0)            # whatever the condition: then they have gone back
            d = changed[a] | (0 if called else dirty[a])
            for t in self.after(a):
                if d & ~dirty[t]:
                    dirty[t] |= d
                    todo.append(t)
        live, again = dict.fromkeys(self.ins, 0), True
        while again:
            again = False
            for a in sorted(self.ins, reverse=True):
                later = 0
                for t in self.after(a):
                    later |= live[t]
                n = use[a][0] | dirty[a] | later & ~use[a][1]
                if n != live[a]:
                    live[a], again = n, True
        return live, dirty, changed

    def c(self, number, enter):
        """The C function. R0-R15 and the flags are in local variables. They come from memory (regs_in) at the entry and after a call, those that are read
        later; they go back (regs_out) before a call and at every exit, those that may have been changed since."""
        at = sorted(self.ins)
        lead = {a for a in self.leaders if a in self.ins}
        size = lambda a: 4 if self.ins[a][1][0] in FOUR else 2                                              # noqa: E731
        follow = lambda a: a & 0xFF0000 | a + size(a) & 0xFFFF                                              # noqa: E731
        ends = lambda a: self.ins[a][0] in ("stop", "return", "switch") or self.ins[a][1][0] in (0x0D, 0xFA) or self.ins[a][1][0] == 0xEA and self.ins[a][1][1] >> 4 == 0      # noqa: E731

        def left(a):                                                        # instructions from a to the end of its count block
            n = 0
            while a in self.ins and self.ins[a][0] != "stop":
                n += 1
                if ends(a) or self.ins[a][0] in ("call", "jump", "bit"):
                    break
                a = follow(a)
                if a in lead:
                    break
            return n
        out = [f"static int f_{self.entry:06x}(S *s) {{ F local = {{.dpp0 = {int(self.dpp0)}}}, *const f = &local; u32 X = 0; int r; flags_in(s, f);"]
        if at[0] != self.entry:
            out.append(f"goto L_{self.entry:06x};")
        need, (live, dirty, changed) = self.needed(), self.kept()
        out[0] += f" regs_in(s, f, {live[self.entry]});"
        fresh = True                                                        # a new count block starts here
        for a in at:
            kind, raw, to, win, _ = self.ins[a]
            op, b1, b2, b3 = raw
            if a in lead:
                out.append(f"L_{a:06x}:;")
                fresh = True
                if a in self.loops:
                    out.append(f"NEARLY(0x{a:06x}, {need[a]}, {dirty[a]});")
            if fresh and (n := left(a)):
                out.append(f"s->count += {n};")
            fresh = False
            if win is None:
                state = "-1, 0, 0"
            else:
                state = f"{win[0]}, {'X' if win[1] is None and win[0] >= 0 else hex(win[1] or 0)}, {win[2]}"
            args, nxt = f"s, f, {state}, 0x{b1:02x}, 0x{b2:02x}, 0x{b3:02x}", follow(a)
            window = f"s->ext_kind = {max(win[0], 0)}; s->ext_base = {state.split(',')[1]}; s->ext_n = {win[4] if win[0] >= 0 else 0}; s->extr_n = {win[4] if win[2] else 0};" if win else ""      # the interpreter goes on inside the EXTx window
            if kind == "stop":
                out.append(f"{window} STOP(0x{a:06x}, 31, {dirty[a]});")
                fresh = True
            elif kind == "op":
                call = OPS[op].replace("PASS", args)
                if op < 0x80 and op & 15 in (8, 9):
                    call = call.replace("(", "p(" if b1 & 8 else "i(", 1)
                where, odd = f"phys_(s, f, {', '.join(state.split(', ')[:2])}, (u16)", []
                if op in POINTER and (op >= 0x80 or b1 & 8):
                    places = [f"{where}(rgw(s, f, {dict(N=b1 >> 4, M=b1 & 15, I=b1 & 3)[r]}) + {b2 | b3 << 8 if off is None else off}))" for r, off, _, _ in POINTER[op]]
                    odd = [f"unusual({x}, {word}, {write})" for x, (_, _, word, write) in zip(places, POINTER[op])]
                    if need[a] != ALL:
                        window = f"if ({' || '.join(f'{x} >> 1 == PSW >> 1' for x in places)}) {{ regs_out(s, f, {dirty[a]}); return fail(s, 0x{a:06x}, 0x{a:06x}, 0, SFR_PTR); }} {window}"
                if op in STATIC and win and win[0] >= 0 and win[1] is None:         # the segment or page is not known before
                    odd.append(f"unusual({where}{b2 | b3 << 8}), 0, {int(op & 15 in (4, 5) and op != 0x84 and op != 0xA4 or op in (0xF6, 0xF7))})")
                if op == 0xFC:
                    odd.append("EMPTY(2)")
                if odd:
                    out.append(f"if ({' || '.join(odd)}) {{ s->count -= {left(a)}; {window} STOP(0x{a:06x}, {need[a]}, {dirty[a]}); }}")
                out.append(call + ";")
                out.append(f"CHECK(0x{a:06x}, 0x{nxt:06x}, {left(a) - 1}, {dirty[a] | changed[a]});")            # the compiler drops it where nothing can go wrong
            elif kind == "ext":
                if op == 0xDC:
                    out.append(f"X = (u32)(rgw(s, f, {b1 & 15}) & {'0x3FF) << 14' if b1 >> 6 & 1 else '0xFF) << 16'};")
            elif kind == "jump":
                cc = op >> 4 if op & 15 == 13 else 0 if op == 0xFA else b1 >> 4
                out.append(f"if (COND({cc})) goto L_{to[0]:06x};" if cc else f"goto L_{to[0]:06x};")
                fresh = True
            elif kind == "bit":
                h, q = op >> 4, b3 >> 4
                xr = win[2] if win else 0
                get = f"int v = getbitw_(s, f, {xr}, {b1}) >> {q} & 1;"
                want = "v" if h in (8, 10) else "!v"
                if h < 10:
                    out.append(f"{{ {get} if ({want}) goto L_{to[0]:06x}; }}")
                else:
                    out.append(f"{{ {get} if ({want}) setbit_(s, f, {xr}, {b1}, {q}, !v); setf(s, f, v, 0, 0, !v, 0); if ({want}) goto L_{to[0]:06x}; }}")
                fresh = True
            elif kind == "switch":
                cases = " ".join(f"case 0x{t & 0xFFFF:x}: goto L_{t:06x};" for t in sorted(set(to)))
                out.append(f"switch (rgw(s, f, {b1 & 15})) {{ {cases} }} STOP(0x{a & 0xFF0000:x} | rgw(s, f, {b1 & 15}), 31, {dirty[a]});")
            elif kind == "call":
                far, target = op == 0xDA, self.called(a, raw)
                pushes = (f"push(s, f, getregw_(s, f, 0, {b1})); " if op == 0xE2 else "") + (f"push2(s, f, 0x{nxt >> 16:x}, 0x{nxt & 0xFFFF:x});" if far else f"push(s, f, 0x{nxt & 0xFFFF:x});")
                cc = b1 >> 4 if op in (0xCA, 0xAB) else 0
                regs = f"{dirty[a]}, {live[nxt]}"
                if target is None:
                    go = f"CALL_R(0x{a & 0xFF0000:x} | rgw(s, f, {b1 & 15}), 0x{nxt:06x}, {regs});"
                elif target in number:
                    go = f"CALL(f_{target:06x}, {number[target]}, 0x{target:06x}, 0x{nxt:06x}, {regs}, {enter[target]});"
                else:
                    go = f"CALL_R(0x{target:06x}, 0x{nxt:06x}, {regs});"
                body = f"{{ u16 sp = m16(s, SPR); {pushes} {go} }}"
                out.append(f"if (COND({cc})) {body}" if cc else body)
                fresh = True
            elif kind == "return":
                out.append(f"if (EMPTY({2 if op == 0xCB else 4})) {{ s->count -= 1; STOP(0x{a:06x}, 31, {dirty[a]}); }}")
                if op == 0xCB:
                    out.append(f"s->pc = 0x{a & 0xFF0000:x} | pop(s, f);")
                elif op == 0xDB:
                    out.append("s->pc = pop2(s);")
                else:
                    out.append(f"{{ u16 ip = pop(s, f), v = pop(s, f); setregw_(s, f, 0, {b1}, v); movf(s, f, v, 1); s->pc = 0x{a & 0xFF0000:x} | ip; }}")
                out.append(f"regs_out(s, f, {dirty[a] | changed[a]}); flags_out(s, f); return f->dpp0 && m16(s, DPP) != DPP0 ? ELSEWHERE : DONE;")
            if not ends(a):
                if nxt not in self.ins:
                    raise AssertionError(f"{a:06x} runs on into nothing")
                if at[at.index(a) + 1] != nxt if a != at[-1] else True:
                    self.leaders.add(nxt)
                    out.append(f"goto L_{nxt:06x};")
                    if f"L_{nxt:06x}:;" not in out and nxt not in lead:
                        lead.add(nxt)
                        return self.c(number, enter)                               # the label was missing: once more
        return "\n".join(out) + "\n}\n"


PROLOGUE = """/* Written by translate.py from the ECU's program. Do not edit. */
#define AOT 1
#include "c166_ops.h"
/* The interpreter goes on at `at`. need: the flags that are looked at again before they are set; the others are not worth keeping up to date.
 * regs: R0-R15 that may differ from memory. */
#define STOP(at, need, regs) do { regs_out(s, f, regs); return leave(s, at, flags_of(f, need)); } while (0)
/* Fewer bytes on the stack than an instruction takes: R0-R15 come above it, and they are in local variables. */
#define EMPTY(bytes) UNLIKELY(m16(s, SPR) + bytes > CP0)
#define NEARLY(at, need, regs) do { if (UNLIKELY(s->count >= s->soft_count)) STOP(at, need, regs); } while (0)
#define CHECK(at, next, rest, regs) do { if (UNLIKELY(f->fault)) { regs_out(s, f, regs); return fail(s, at, next, rest, f->fault); } } while (0)
/* A call that ends early (hand-over) is finished by the interpreter, then the translated caller goes on. */
#define AFTER(ret, back) if (UNLIKELY(r == HAND_OVER)) r = finish(s, ret, sp); if (UNLIKELY(r)) return r; if (UNLIKELY(s->pc != ret)) return ELSEWHERE; flags_in(s, f); regs_in(s, f, back)
/* need: the flags that fn reads before it sets them */
#define CALL(fn, i, target, ret, regs, back, need) regs_out(s, f, regs); \
    if (UNLIKELY(s->changed[i] || s->count >= s->soft_count || (f->dpp0 && m16(s, DPP) != DPP0))) { flags_out(s, f); r = instead(s, target, ret, sp); } \
    else { if (need) s->mem[PSW] = (s->mem[PSW] & ~(need)) | flags_of(f, need); r = fn(s); } AFTER(ret, back)
#define CALL_R(target, ret, regs, back) s->pc = target; regs_out(s, f, regs); flags_out(s, f); r = until(s, ret, sp); AFTER(ret, back)
"""


def functions(image: bytes, roots=None):
    """All functions that can be reached from the tasks the simulations run (or from roots), by entry address."""
    word = lambda a: image[a - BASE] | image[a - BASE + 1] << 8                                             # noqa: E731
    pointer = lambda a: word(a) | word(a + 2) << 16                                                         # noqa: E731
    if roots is None:
        roots = [pointer(TASKS + 4 * i) for i in IDS] + list(EXTRA)
    out, todo = {}, [r for r in roots if BASE <= r < BASE + len(image) and not r & 1]
    while todo:
        e = todo.pop()
        if e in out:
            continue
        f = out[e] = Function(image, e)
        todo += [t for a, i in f.ins.items() if i[0] == "call" and (t := f.called(a, i[1])) and t not in out and BASE <= t < BASE + len(image) and not t & 1]
    return {e: f for e, f in sorted(out.items()) if f.ins[e][0] != "stop"}


def generate(image: bytes, parts: int, roots=None) -> list[str]:
    """C source files. Every part is compiled on its own; a function that others call from another part is visible there."""
    fs = functions(image, roots)
    number = {e: i for i, e in enumerate(fs)}
    assert len(fs) < 4096
    enter, old = dict.fromkeys(fs, 0), None
    while enter != old:
        old, enter = enter, {e: f.needed(enter)[e] for e, f in fs.items()}
    code = {e: f.c(number, enter).replace("static int", "int", 1) for e, f in fs.items()}
    names = "".join(f"int f_{e:06x}(S *);\n" for e in fs)
    bins, sizes = [[] for _ in range(parts)], [0] * parts
    for e in sorted(code, key=lambda e: -len(code[e])):
        i = sizes.index(min(sizes))
        bins[i].append(e)
        sizes[i] += len(code[e])
    out = [PROLOGUE + names + "".join(code[e] for e in sorted(b)) for b in bins]
    ranges = [f.ranges() for f in fs.values()]
    first = [sum(map(len, ranges[:i])) for i in range(len(ranges))]
    out.append('#include "machine.h"\n' + names + f"const u32 aot_n = {len(fs)};\nconst entry_t aot_entry[] = {{" + ",".join(f"{{{e}, {k}, {len(r)}}}" for e, k, r in zip(fs, first, ranges)) + ",{0}};\n"
               "const u32 aot_range[][2] = {" + ",".join(f"{{{a}, {b}}}" for r in ranges for a, b in r) + ",{0}};\nconst translated aot_fn[] = {" + ",".join(f"f_{e:06x}" for e in fs) + ", 0};\n")
    return out


def main():
    from .cpu import PROGRAM
    fs = functions(PROGRAM.read_bytes())
    print(f"{len(fs)} functions, {sum(len(f.ins) for f in fs.values())} instructions, {len(set().union(*(f.used for f in fs.values()))) // 1024} KB of code")
    for e, f in fs.items():
        for a, raw in f.stops.items():
            print(f"  {e:06x}: interpreter from {a:06x} on ({raw})")


if __name__ == "__main__":
    main()
