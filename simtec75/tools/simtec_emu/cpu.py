"""Runs subroutines of the real ECU program (`O758301C.BIN` or a patched copy) with a calibration, on the PC.

    from tools.simtec_emu.cpu import Cpu
    c = Cpu()                       # stock program and stock calibration
    c["E15A"] = 1200                # RAM word by hex address (c.b[0xCADA] for a byte, c.s["D704"] for a signed word)
    c.call(0xC577A)                 # returns R4

No peripherals and no interrupts: the caller fills the RAM a task reads.

The stock program runs as compiled C (translate.py, some 10 times quicker), everything else in the interpreter c166.c. Which of the two is at
work never changes a result, the RAM is the same to the last byte (test_speed.py). In a patched program only the changed functions are
interpreted. That is checked when code is loaded, so put code in memory with `load()`, not through `c.b`.
Built with gcc on first use (under a minute) and kept in ~/.cache/simtec_emu. SIMTEC_INTERPRET=1 in the environment: interpreter only.
"""
import ctypes
import fcntl
import hashlib
import os
import subprocess
import sys
import tempfile
import weakref
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path

HERE = Path(__file__).resolve().parent


def _find_roots() -> tuple[Path, Path]:
    p = Path(__file__).parent
    for anc in (p, *p.parents):
        if (anc / "ecu/simtec75/sps").is_dir():
            return anc, anc / "ecu/simtec75"
        if (anc / "simtec75/sps").is_dir():
            return anc, anc / "simtec75"
    simtec = HERE.parents[1]
    return simtec.parent, simtec


REPO, SIMTEC = _find_roots()
PROGRAM = SIMTEC / "sps/O758301C.BIN"
CALIBRATION = SIMTEC / "sps/SA58300A.dr"
PROG_BASE, CAL_BASE = 0x90010, 0x70000
ERRORS = {1: "unknown instruction", 2: "ran too long", 3: "write to flash", 4: "TRAP", 5: "word access at an odd address", 6: "a pointer used the flags or changed a CPU register in translated code (try SIMTEC_INTERPRET=1)"}
GCC = ["gcc", "-O2", "-fPIC", "-fno-strict-aliasing", "-ffp-contract=off", "-fvisibility=hidden", "-Wall"]
PARTS = 16


class Machine(ctypes.Structure):
    """S in machine.h."""
    _fields_ = [("mem", ctypes.c_uint8 * 0x100000), ("seen", ctypes.c_uint8 * 0x100000), ("changed", ctypes.c_uint8 * 4096),
                ("count", ctypes.c_uint64), ("stop_count", ctypes.c_uint64), ("soft_count", ctypes.c_uint64), ("fault_pc", ctypes.c_uint32), ("error", ctypes.c_uint32),
                ("track", ctypes.c_int32), ("interpret", ctypes.c_int32), ("pc", ctypes.c_uint32),
                ("ext_n", ctypes.c_int32), ("ext_kind", ctypes.c_int32), ("extr_n", ctypes.c_int32), ("ext_base", ctypes.c_uint32)]


def cache_folder() -> Path:
    p = Path(os.environ.get("XDG_CACHE_HOME", Path.home() / ".cache")) / "simtec_emu"
    p.mkdir(parents=True, exist_ok=True)
    return p


def _hash(*parts):
    h = hashlib.sha256()
    for p in parts:
        h.update(p if isinstance(p, bytes) else p.encode())
    return h.hexdigest()[:16]


def _translated(cache: Path, program: bytes) -> list[str]:
    """Object files of the translated program."""
    key = _hash(program, *((HERE / f).read_bytes() for f in ("translate.py", "c166_ops.h", "machine.h")), " ".join(GCC))
    done = cache / f"program-{key}"
    if not done.exists():
        from . import translate
        print("simtec_emu: compiling the ECU program once, takes under a minute", file=sys.stderr, flush=True)
        tmp = Path(tempfile.mkdtemp(dir=cache))
        files = [tmp / f"p{i}.c" for i in range(PARTS + 1)]
        for f, text in zip(files, translate.generate(program, PARTS)):
            f.write_text(text)
        with ThreadPoolExecutor(min(4, os.cpu_count() or 1)) as pool:            # 200 MB each
            list(pool.map(lambda f: subprocess.run([*GCC, "-Wno-unused", "-I", str(HERE), "-c", str(f), "-o", str(f.with_suffix(".o"))], check=True), files))
        for f in files:
            f.unlink()
        tmp.chmod(0o755)
        tmp.rename(done)
    return sorted(map(str, done.glob("*.o")))


@lru_cache(maxsize=1)
def library():
    """The compiled emulator, one per process. Its state is in the Machine of each Cpu."""
    cache = cache_folder()
    program, own = PROGRAM.read_bytes(), [HERE / "c166.c", HERE / "plant.c"]
    lib = cache / f"emu-{_hash(program, *(f.read_bytes() for f in [*own, HERE / 'translate.py', HERE / 'c166_ops.h', HERE / 'machine.h']), ' '.join(GCC))}.so"
    if not lib.exists():
        with open(cache / "lock", "w") as lock:                 # a pool of workers must not build it eight times
            fcntl.flock(lock, fcntl.LOCK_EX)
            if not lib.exists():
                tmp = lib.with_suffix(f".{os.getpid()}.tmp")
                subprocess.run([*GCC, "-fno-builtin-pow", "-shared", "-o", str(tmp), *map(str, own), *_translated(cache, program), "-lm"], check=True)
                os.replace(tmp, lib)
    so = ctypes.CDLL(str(lib))
    so.run.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_int, ctypes.c_uint32]
    so.check_code.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_uint32, ctypes.c_uint32]
    for f in (so.air_step, so.engine_step):
        f.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
    so.reference = program
    return so


class EmulatorError(RuntimeError):
    pass


class _Address(dict):
    """Hex text -> address."""
    def __missing__(self, a):
        self[a] = v = int(a, 16)
        return v


ADDRESS = _Address()


class _Words:
    """Memory as words by address (int or hex text)."""
    def __init__(self, memory):
        self.b, self._w = memory, memoryview(memory).cast("B").cast("H")

    def __getitem__(self, a):
        if a.__class__ is str:
            a = ADDRESS[a]
        return self.b[a] | self.b[a + 1] << 8 if a & 1 else self._w[a >> 1]

    def __setitem__(self, a, v):
        if a.__class__ is str:
            a = ADDRESS[a]
        if a & 1:
            self.b[a], self.b[a + 1] = v & 0xFF, v >> 8 & 0xFF
        else:
            self._w[a >> 1] = v & 0xFFFF


class _Signed(_Words):
    def __getitem__(self, a):
        v = super().__getitem__(a)
        return v - 65536 if v > 32767 else v


COV_BASE, COV_SIZE = 0xE0C00, 0x7400
_COV_ENABLED = os.environ.get("SIMTEC_COVERAGE", "0") != "0"
_COV_BUF = bytearray(COV_SIZE)
_COV_CPUS: weakref.WeakSet = weakref.WeakSet()


def enable_coverage(reset: bool = True) -> None:
    global _COV_ENABLED
    _COV_ENABLED = True
    if reset:
        _COV_BUF[:] = bytes(COV_SIZE)


def _merge_seen(seen) -> None:
    chunk = bytes(seen[COV_BASE:COV_BASE + COV_SIZE])
    for i, b in enumerate(chunk):
        if b:
            _COV_BUF[i] |= b


def collect_coverage() -> bytes:
    """Return accumulated `seen` coverage flags for 0xE0C00..0xE7FFF across all Cpu runs."""
    for c in list(_COV_CPUS):
        _merge_seen(c.seen)
    return bytes(_COV_BUF)


class Cpu(_Words):
    def __init__(self, program: bytes | None = None, calibration: bytes | None = None):
        self.lib = library()
        self.machine = Machine()
        self.machine.interpret = os.environ.get("SIMTEC_INTERPRET", "0") != "0"
        self.at = ctypes.addressof(self.machine)
        self.seen = self.machine.seen
        if _COV_ENABLED:
            self.machine.track = 1
            _COV_CPUS.add(self)
        super().__init__(self.machine.mem)
        self.s = _Signed(self.b)                                # not of self: a cycle would keep 2 MB per finished simulation until Python looks for cycles
        self.plant = None                                       # what native.py keeps for the loop around this CPU
        self.load(PROG_BASE, program or self.lib.reference)
        self.load(CAL_BASE, calibration or CALIBRATION.read_bytes())
        for a, v in ((0xFE00, 0x1C), (0xFE02, 0x1D), (0xFE04, 0x24), (0xFE06, 3), (0xFE10, 0xF290), (0xFE12, 0xF290), (0xFF1C, 0), (0xFF1E, 0xFFFF)):
            self[a] = v             # DPP0-3, CP, SP, ZEROS, ONES
        self.r(0, 0xE090)             # user stack (0xE012-0xE090)

    def __del__(self):
        if _COV_ENABLED and hasattr(self, "seen"):
            _merge_seen(self.seen)

    def load(self, addr: int, data: bytes):
        ctypes.memmove(self.at + addr, data, len(data))
        if addr + len(data) > PROG_BASE:
            self.lib.check_code(self.at, self.lib.reference, PROG_BASE, len(self.lib.reference))

    def r(self, n, v=None):
        a = self[0xFE10] + 2 * n
        if v is None:
            return self[a]
        self[a] = v

    def bit(self, word, n, v=None):
        w = self[word]
        if v is None:
            return w >> n & 1
        self[word] = w | 1 << n if v else w & ~(1 << n)

    @property
    def instructions(self):
        return self.machine.count

    def call(self, addr, *args, near=False, limit=200000):
        """Call a subroutine with R12, R13, ... and return R4."""
        for i, v in enumerate(args):
            self.r(12 + i, v & 0xFFFF)
        if self.lib.run(self.at, addr, near, limit):
            raise self.error(addr)
        return self.r(4)

    def error(self, addr):
        e, pc = self.machine.error, self.machine.fault_pc
        return EmulatorError(f"{ERRORS[e]} at {pc:06x} in {addr:06x}: {bytes(self.b[pc:pc + 4]).hex()}")
