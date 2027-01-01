"""Build-time safety linter for custom Simtec 75 program patches (`patches.py`).

Runs automatically on every `build.py` invocation and in `tools.simtec_emu.test_emu`,
adding zero bytes to the ECU binary. Enforces the defensive rules in `INVARIANTS.md` §5:

  1. Zero odd-address word memory ops (C167 traps immediately on odd word access).
  2. Strict per-patch RAM write allow-list outside the dedicated 128 B scratchpad (0xD780-0xD7FF).
  3. Every `divu rN` must be guarded against a zero divisor immediately beforehand.
  4. All true loops (cycles in the CFG) must be conditional and strictly bounded by a counter/pointer update.
  5. Strict DAG call graph across patch routines (zero direct or mutual recursion).
  6. Static `push`/`pop` user-stack balance across every reachable path and `rets`.
  7. Protected-region keep-out (boot/header, scheduler, Level-2 monitor, OBD security/reprog) & flash budget.
  8. Calibration item alignment (no odd-address word items) and zero slot overlaps.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SIMTEC = HERE.parent
REPO = SIMTEC.parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))
if str(REPO) not in sys.path:
    sys.path.insert(0, str(REPO))

from patches import CAL, CODE, FW, OFFSET, PAGE, PATCHES, RAM, RAM_END  # noqa: E402

FREE_FLASH_END = 0xE8000
CAL_FREE_END = 0x78000

# Protected program regions that custom hooks must never touch:
#   - 0x90000-0x91000: header, checksum range list, variant bytes, Level-2 tables
#   - 0x97800-0x98500: sys_main, stack init, scheduler & watchdog dispatcher
#   - 0xA3000-0xA88B5: math/map library & Level-2 torque/pedal safety monitor
#   - 0xAD000-0xAD2A4: KWP2000 $27 security access & session/reprogramming dispatch
#   - 0xDFA10-0xDFA82: sys_reprog_enter ($A5 03 bootloader handoff)
PROTECTED_RANGES = (
    (0x90000, 0x91000, "header/checksum/L2 tables"),
    (0x97800, 0x98500, "sys_main/scheduler/watchdog"),
    (0xA3000, 0xA88B5, "math library & Level-2 monitor"),
    (0xAD000, 0xAD2A4, "KWP2000 $27/session dispatch"),
    (0xDFA10, 0xDFA82, "bootloader reprogramming handoff"),
)

# Explicit per-patch allow-list of stock RAM/SFR addresses that direct writes may modify.
# Anything outside [RAM, RAM_END) not listed here fails the build immediately.
ALLOWED_STOCK_WRITES: dict[str, set[int]] = {
    "ram_clear": {0xCBD4},  # stock instruction replaced at 0xDCD78 (movb [0xcbd4],zeros)
    "air_lead": set(),
    "pump_prime": {FW["v_pump_prime_tmr"]},
    "cruise_snap": {FW["v_cru_cmd_raw"], FW["v_cru_tap_count"], FW["v_cru_press_tmr"], FW["mdl"]},
    "clutch_start": {
        FW["v_pump_prime_tmr"], FW["v_cyl_cut_pattern"],
        FW["v_inj_skip_req"], FW["v_start_prime_qty"], FW["v_inj_quantity"],
    },
    "fan_lead": set(),
    "heat_and_log": {FW["v_can_tx_ptr"]},
    "idle_support": {FW["v_tq_min"], FW["v_idle_tq_i"], FW["v_idle_i_acc_lo"], FW["v_idle_i_acc"]},
    "pedal_fine_10ms": {
        FW["v_pedal_pos"], FW["v_pedal_demand"], FW["v_standstill_blend"],
        FW["v_rpm_f_ped_a"], FW["v_rpm_f_ped_b"], FW["v_sport_blend"], FW["mdl"],
    },
    "scurve_and_reserve": {
        FW["v_tq_damped"], FW["v_tq_damped_prev"], FW["v_tq_ind_req"], FW["v_tq_damp_lag"], FW["mdl"],
    },
    "vvt_oil_park": set(),
    "cold_glide_and_oil": {FW["v_idle_target"], FW["v_rpm_idle_ratio"]},
    "cruise_plus": {
        FW["v_cru_flags"], FW["v_clutch_flags"], FW["v_cru_demand"],
        FW["v_gear"], FW["v_trans_mode"], FW["v_cru_ratio_engaged"],
    },
    "vvt_cam_lead": {FW["v_cam_load"]},
    "live_tune": {FW["v_diag_len"], FW["v_diag_nrc"]},
}

WORD_MEM_OPS = {"mov", "add", "sub", "cmp", "and", "or", "xor"}
ZERO_SKIP_JUMPS = {"eq", "z", "ule", "c", "ult"}
NONZERO_OK_JUMPS = {"ne", "nz", "ugt"}


class LintError(RuntimeError):
    """Raised when one or more build-time safety rules are violated."""


def _symbols(patches) -> dict[str, int]:
    out = dict(FW, page=PAGE)
    for p in patches:
        for i in p.items:
            out[i.name] = 0x4000 | (OFFSET + i.at)
            out[i.name + "_ofs"] = OFFSET + i.at
    return {k.lower(): v for k, v in out.items()}


def _parse_patch(source: str):
    """Parse patch assembly into [(line_no, op, args, raw_line)] and {label: instr_idx}."""
    instrs: list[tuple[int, str, list[str], str]] = []
    labels: dict[str, int] = {}
    for line_no, raw in enumerate(source.splitlines(), 1):
        s = raw.split(";")[0].strip().lower()
        m = re.match(r"(\w+):\s*(.*)", s)
        if m:
            labels[m[1]] = len(instrs)
            s = m[2]
        if s:
            op, _, rest = s.partition(" ")
            args = [a.strip() for a in rest.split(",")] if rest else []
            instrs.append((line_no, op, args, raw.strip()))
    return instrs, labels


def _resolve(tok: str, syms: dict[str, int]) -> int | None:
    t = tok.strip("[]#")
    if re.fullmatch(r"r\d+|rl\d+|rh\d+|zeros", t):
        return None
    if t in syms:
        return syms[t]
    if t.startswith("0x"):
        return int(t, 16)
    if re.fullmatch(r"-?\d+", t):
        return int(t)
    return None


def _item_size(item, values: dict | None = None) -> int:
    if item.kind == "b":
        return 1
    if item.kind == "w":
        return 2
    val = item.off if item.off is not None else (values or {}).get(item.name)
    if val is None:
        return 2 if item.kind == "words" else 1
    return len(item.encode(val))


def _cfg_successors(instrs, labels) -> list[list[int]]:
    succ: list[list[int]] = []
    n = len(instrs)
    for idx, (_line, op, args, _raw) in enumerate(instrs):
        if op == "rets":
            succ.append([])
        elif op == "jmp" and args[0] == "uc":
            t = labels.get(args[1])
            succ.append([t] if t is not None else [])
        elif op in ("jmp", "jb", "jnb"):
            t = labels.get(args[1])
            out = [idx + 1] if idx + 1 < n else []
            if t is not None:
                out.append(t)
            succ.append(out)
        else:
            succ.append([idx + 1] if idx + 1 < n else [])
    return succ


def _can_reach(succ: list[list[int]], start: int, goal: int) -> bool:
    seen, stack = set(), [start]
    while stack:
        cur = stack.pop()
        if cur == goal:
            return True
        if cur in seen:
            continue
        seen.add(cur)
        stack.extend(succ[cur])
    return False


def _divu_is_guarded(instrs, labels, idx: int, reg: str, syms: dict[str, int]) -> bool:
    """True when `divu reg` at `idx` is preceded by a nonzero constant or zero-skip branch."""
    aliases = {reg}
    for back in range(idx - 1, max(-1, idx - 14), -1):
        _, op, args, _ = instrs[back]
        # Track simple register alias (`mov r12, r4`)
        if op == "mov" and args[0] in aliases:
            if re.fullmatch(r"r\d+", args[1]):
                aliases.add(args[1])
            elif args[1].startswith("#"):
                imm = _resolve(args[1], syms)
                if imm:
                    return True
        # Pattern 1: `cmp r, #0` + branch skipping divu (eq/z/ule/c) OR jumping to ok past early rets (ne/nz/ugt)
        if op == "cmp" and args[0] in aliases and args[1] in ("#0", "zeros"):
            for j in range(back + 1, idx):
                _, jop, jargs, _ = instrs[j]
                if jop != "jmp":
                    continue
                tgt = labels.get(jargs[1])
                if tgt is None:
                    continue
                if jargs[0] in ZERO_SKIP_JUMPS and tgt > idx:
                    return True
                if jargs[0] in NONZERO_OK_JUMPS and j < tgt <= idx:
                    # Fallthrough between j+1..tgt-1 must terminate (`rets` or `jmp uc`) before reaching tgt
                    fall_ops = [instrs[k][1] for k in range(j + 1, tgt)]
                    if any(fo == "rets" for fo in fall_ops) or any(
                        instrs[k][1] == "jmp" and instrs[k][2][0] == "uc" for k in range(j + 1, tgt)
                    ):
                        return True
        # Pattern 2: `cmp <other>, r` + `jmp nc/uge` past divu (when r == 0, unsigned other >= 0 always jumps)
        if op == "cmp" and len(args) == 2 and args[1] in aliases:
            for j in range(back + 1, idx):
                _, jop, jargs, _ = instrs[j]
                if jop == "jmp" and jargs[0] in ("nc", "uge"):
                    tgt = labels.get(jargs[1])
                    if tgt is not None and tgt > idx:
                        return True
    return False


def lint_patches(patches=PATCHES, listing=None, values: dict | None = None) -> dict:
    """Run all static safety checks. Raises LintError on any violation; returns summary stats."""
    if values is None:
        import build
        values = build.VALUES

    errors: list[str] = []
    syms = _symbols(patches)
    stats = {
        "patches": len(patches),
        "instructions": 0,
        "conditional_branches": 0,
        "backwards_loops": 0,
        "divisions": 0,
        "stock_writes_checked": 0,
        "total_code_bytes": 0,
    }

    # 1. Calibration item alignment & overlap checks
    cal_owner: dict[int, str] = {}
    for p in patches:
        for item in p.items:
            addr = item.address
            sz = _item_size(item, values)
            if item.kind in ("w", "words") and (addr & 1):
                errors.append(f"{p.name}: calibration item {item.name} ({item.kind}) at odd address 0x{addr:05X}")
            if addr < CAL or addr + sz > CAL_FREE_END:
                errors.append(f"{p.name}: calibration item {item.name} (0x{addr:05X}+{sz}) outside free calibration space")
            for a in range(addr, addr + sz):
                if a in cal_owner:
                    errors.append(f"{p.name}: calibration item {item.name} overlaps {cal_owner[a]} at 0x{a:05X}")
                cal_owner[a] = f"{p.name}.{item.name}"

    # 2. Protected-region hook checks & code budget
    for p in patches:
        for hook, old, _entry in p.hooks:
            if len(bytes.fromhex(old)) != 4:
                errors.append(f"{p.name}: hook 0x{hook:06X} does not replace a 4-byte instruction")
            for lo, hi, desc in PROTECTED_RANGES:
                if lo - 4 < hook < hi:
                    errors.append(f"{p.name}: hook 0x{hook:06X} touches protected region {desc} (0x{lo:06X}-0x{hi:06X})")

    if listing is not None:
        end_addr = CODE
        for name, _hooks, at, code, _labels in listing:
            stats["total_code_bytes"] += len(code)
            end_addr = max(end_addr, at + len(code))
            if at < CODE or at + len(code) > FREE_FLASH_END:
                errors.append(f"{name}: assembled code 0x{at:06X}-0x{at + len(code):06X} outside free flash")
        stats["code_end"] = end_addr

    # 3. Parse patches and map routine labels for accurate call-graph recursion check
    parsed = {}
    routine_names: set[str] = set()
    for p in patches:
        instrs, labels = _parse_patch(p.source)
        parsed[p.name] = (instrs, labels)
        for _, _, entry in p.hooks:
            routine_names.add(entry)
        for lbl in labels:
            if lbl.startswith("pub_"):
                routine_names.add(lbl)

    call_edges: dict[str, set[str]] = {}

    for p in patches:
        instrs, labels = parsed[p.name]
        succ = _cfg_successors(instrs, labels)
        stats["instructions"] += len(instrs)
        allowed = ALLOWED_STOCK_WRITES.get(p.name)
        if allowed is None:
            errors.append(f"{p.name}: missing entry in lint.ALLOWED_STOCK_WRITES (must explicitly document stock writes)")
            allowed = set()

        for idx, (line_no, op, args, raw) in enumerate(instrs):
            # 3a. Odd-address direct word memory operands
            if op in WORD_MEM_OPS:
                for tok in args:
                    if tok.startswith("[") and tok.endswith("]"):
                        addr = _resolve(tok, syms)
                        if addr is not None and (addr & 1):
                            errors.append(f"{p.name}:{line_no}: odd-address word access in `{raw}` (0x{addr:04X})")

            # 3b. Direct RAM write allow-list
            dst_addr = None
            if op in ("bset", "bclr"):
                dst_addr = _resolve(args[0].split(".")[0], syms)
            elif op in ("mov", "movb") and args and args[0].startswith("[") and args[0].endswith("]"):
                inner = args[0][1:-1]
                if not re.fullmatch(r"r\d+", inner):
                    dst_addr = _resolve(args[0], syms)
            if dst_addr is not None and not (RAM <= dst_addr < RAM_END):
                stats["stock_writes_checked"] += 1
                if dst_addr not in allowed:
                    errors.append(f"{p.name}:{line_no}: unapproved stock RAM write to 0x{dst_addr:04X} in `{raw}`")

            # 3c. Every `divu rN` must have a zero-divisor guard immediately before it
            if op == "divu":
                stats["divisions"] += 1
                if not _divu_is_guarded(instrs, labels, idx, args[0], syms):
                    errors.append(f"{p.name}:{line_no}: `divu {args[0]}` without preceding zero-divisor guard")

            # 3d. Branches & true CFG loops
            if op in ("jmp", "jb", "jnb"):
                cond = args[0] if op == "jmp" else op
                tgt_lbl = args[1]
                tgt = labels.get(tgt_lbl)
                if cond != "uc":
                    stats["conditional_branches"] += 1
                if tgt is None:
                    errors.append(f"{p.name}:{line_no}: unresolved jump target `{tgt_lbl}`")
                elif tgt <= idx and _can_reach(succ, tgt, idx):
                    stats["backwards_loops"] += 1
                    if op == "jmp" and cond == "uc":
                        errors.append(f"{p.name}:{line_no}: unconditional backwards loop `{raw}` (potential infinite loop)")
                    else:
                        body_ops = {instrs[k][1] for k in range(tgt, idx)}
                        if not (body_ops & {"add", "sub"}):
                            errors.append(f"{p.name}:{line_no}: backwards loop `{raw}` has no counter/pointer update in body")

        # 3e. Static push/pop user-stack depth consistency + per-routine call-graph collection
        entries = list(dict.fromkeys([entry for _, _, entry in p.hooks] + [l for l in labels if l.startswith("pub_")]))
        seen_depth: dict[int, int] = {}
        for entry in entries:
            if entry not in labels:
                errors.append(f"{p.name}: missing entry label `{entry}`")
                continue
            work = [(labels[entry], 0)]
            visited_here: set[int] = set()
            while work:
                pc, depth = work.pop()
                if pc >= len(instrs):
                    errors.append(f"{p.name}: path from `{entry}` falls off end of patch without `rets`")
                    continue
                if pc in seen_depth and seen_depth[pc] != depth:
                    errors.append(
                        f"{p.name}:{instrs[pc][0]}: inconsistent stack depth ({seen_depth[pc]} vs {depth}) at `{instrs[pc][3]}`"
                    )
                    continue
                seen_depth[pc] = depth
                if pc in visited_here:
                    continue
                visited_here.add(pc)
                line_no, op, args, raw = instrs[pc]
                if op == "calls" and args[0] in routine_names:
                    call_edges.setdefault(entry, set()).add(args[0])
                if op == "push":
                    work.append((pc + 1, depth + 1))
                elif op == "pop":
                    if depth <= 0:
                        errors.append(f"{p.name}:{line_no}: stack underflow `pop` at `{raw}`")
                    else:
                        work.append((pc + 1, depth - 1))
                elif op == "rets":
                    if depth != 0:
                        errors.append(f"{p.name}:{line_no}: `rets` with unbalanced stack depth {depth} (from `{entry}`)")
                elif op == "jmp" and args[0] == "uc":
                    tgt = labels.get(args[1])
                    if tgt is not None:
                        work.append((tgt, depth))
                elif op in ("jmp", "jb", "jnb"):
                    tgt = labels.get(args[1])
                    if tgt is not None:
                        work.append((tgt, depth))
                    work.append((pc + 1, depth))
                else:
                    work.append((pc + 1, depth))

    # 4. Acyclic routine call graph (no direct or mutual recursion)
    visiting: set[str] = set()
    visited: set[str] = set()

    def dfs(node: str, trail: list[str]):
        visiting.add(node)
        for nxt in call_edges.get(node, ()):
            if nxt in visiting:
                errors.append(f"recursive routine call cycle: {' -> '.join(trail + [nxt])}")
            elif nxt not in visited:
                dfs(nxt, trail + [nxt])
        visiting.remove(node)
        visited.add(node)

    for r in sorted(routine_names):
        if r not in visited:
            dfs(r, [r])

    if errors:
        raise LintError("p3 safety linter failed:\n  - " + "\n  - ".join(errors))
    return stats


def main():
    import build
    _, listing = build.program()
    st = lint_patches(PATCHES, listing)
    free_left = FREE_FLASH_END - st["code_end"]
    print(
        f"p3 lint OK: {st['patches']} patches, {st['instructions']} instrs "
        f"({st['total_code_bytes']} B, {free_left} B free flash left), "
        f"{st['conditional_branches']} branches, {st['backwards_loops']} bounded loops, "
        f"{st['divisions']} guarded divu, {st['stock_writes_checked']} allow-listed stock writes."
    )


if __name__ == "__main__":
    main()
