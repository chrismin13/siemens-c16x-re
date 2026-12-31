"""The user-level procedures: status, backup, flash, flash_program, recover, recover_program, finish, bench immo."""
import json
import sys
import time
from datetime import datetime
from pathlib import Path

from .. import simtec_cks

from .ecu import FlashError, Session
from .image import (CAL_LEN, CAL_MARKER, CUSTOM_OUT, PROG_BASE, PROG_FLAG_ADDR, PROG_LEN, PROG_MARKER,
                    PROG_VARIANT_ADDR, ROOT, STOCK_CAL, STOCK_PROGRAM, cal_variant, check_image, check_pair,
                    check_program, diff_summary, masked_equal, prog_variant, program_compat, program_id,
                    program_id_block, sha256, variant_pair)
from .isotp import TpError

BACKUP_DIR = ROOT / ("ecu/simtec75/backups" if (ROOT / "ecu/simtec75").is_dir() else "backups")
MIN_VOLTS, WARN_VOLTS = 11.8, 12.2
STRANDED_HELP = """
The ECU is in its boot loader without a valid calibration or program. The car will not start like this, but nothing is
damaged: the boot loader is write-protected and keeps answering over the OBD port. Leave the ignition ON (or switch
it off and on again, either works) and run:

    python3 -m tools.simtec_flash recover -p <port> --image <cal.dr>
    python3 -m tools.simtec_flash recover-program -p <port> --prog <prog.BIN> [--cal <cal.dr>]

with the image you were flashing, or your backup to go back. A garage with GM SPS (MDI or Tech2) can also flash it.
"""


def _progress(label: str, clock=time.monotonic):
    """Progress line, updated every 2 % (one line per 10 % when not on a terminal)."""
    state = {"t0": None, "last": -1}
    tty = sys.stdout.isatty()
    step = 2 if tty else 10

    def show(done: int, total: int):
        if state["t0"] is None:
            state["t0"] = clock()
        pct = done * 100 // total
        if pct // step == state["last"] and done < total:
            return
        state["last"] = pct // step
        el = clock() - state["t0"]
        eta = el / done * (total - done) if done else 0
        txt = f"  {label}: {done}/{total} B ({pct}%), {el:.0f} s, ~{eta:.0f} s left"
        if tty:
            print("\r" + txt + "   ", end="" if done < total else "\n", flush=True)
        else:
            print(txt, flush=True)
    return show


def describe_image(img: bytes) -> str:
    known = {}
    if STOCK_CAL.exists():
        known[sha256(STOCK_CAL.read_bytes())] = "stock SA58300A (GlobalTIS SPS)"
    if STOCK_PROGRAM.exists():
        known[sha256(STOCK_PROGRAM.read_bytes())] = "stock O758301C (GlobalTIS SPS)"
    for p in sorted(BACKUP_DIR.glob("*.bin")) + sorted(CUSTOM_OUT.glob("*.dr")):
        known.setdefault(sha256(p.read_bytes()), p.name)
    if sha256(img) in known:
        return known[sha256(img)]
    if len(img) == PROG_LEN:
        return f"program {program_id(img)}"
    return "unknown image"


# --- status ------------------------------------------------------------------------------------------------------
def status(s: Session) -> dict:
    out = {"mode": s.detect_mode()}
    log = s.log
    if out["mode"] is None:
        log.note("no answer from the engine ECU (ignition on? OP-COM in the OBD socket?)")
        return out
    if out["mode"] == "boot":
        st = s.programmed_state()
        out["programmed_state"] = st
        meaning = {0: "program and calibration valid", 1: "program INVALID", 2: "calibration INVALID"}.get(st, "?")
        hint = "Use `recover-program` to flash a program." if st == 1 else "Use `recover` to flash a calibration."
        log.note(f"ECU is in its BOOT LOADER, $A2 = {st}: {meaning}. {hint}")
        return out
    out["vin"] = s.vin()
    out["rpm"] = s.rpm()
    out["volts"] = s.volts()
    log.note(f"application running; VIN {out['vin']}, {out['rpm']} rpm, battery {out['volts']} V")
    return out


# --- rehearse ----------------------------------------------------------------------------------------------------
def rehearse(s: Session, img: bytes, blocks: int = 240, block: int = 250) -> dict:
    """Send real-size $36 data blocks to the running APPLICATION, whose $36 is a stub that always answers NRC 22
    (diag_svc_36 0x0ADDFE: movb RL1,#0x22; movb 0xF435,RL1; rets). Nothing is written anywhere. Exercises the OP-COM's
    long multi-frame transmit path exactly as the flash does and measures the time per frame. Engine may be off or idle.

    The application takes requests of at most 255 bytes (diag_rx_indication 0x0AD5CC; longer -> NRC 10 general reject,
    seen on the car 2026-12-18), hence 250-byte blocks here. The boot loader's limit is 4096 (0x8A7C8, read from our
    car), so the flash itself uses 256-1024. Any answer at all proves the whole message arrived: the ECU only answers
    once the last consecutive frame is in."""
    log = s.log
    if s.detect_mode() != "app":
        raise FlashError("the ECU application is not answering (see `status`)")
    log.note(f"rehearsal: {blocks} blocks of {block} B to the application's $36 stub (it refuses each one; "
             "nothing is written)")
    ok = noack = other = 0
    t0 = s.link.now()
    f0 = getattr(s.link, "tx_count", 0)
    show = _progress("rehearsal", s.link.now)
    for i in range(blocks):
        off = (i * block) % (len(img) - block)
        payload = b"\x36\x00" + (0x70000 + off).to_bytes(3, "big") + img[off:off + block]
        try:
            s.tp.send(payload)
        except TpError as e:
            if "flow control status" in str(e) or "no flow control" in str(e):
                raise FlashError(f"the application did not take a {block + 5}-byte message ({e}). Try a smaller "
                                 "--block for the rehearsal (the boot loader's own buffer is 4 KB).")
            noack += 1
            log.note(f"block {i}: {e}", echo=False)
            r = s.tp.recv_response(0x36, 1.5)
        else:
            r = s.tp.recv_response(0x36, 2.0)
        if r == b"\x7f\x36\x22":
            ok += 1
        elif r and r[:2] == b"\x7f\x36":
            ok += 1
            log.note(f"block {i}: answer {r.hex(' ')} (refused before the $36 stub; "
                     f"{'request longer than the 255-byte application limit' if r[2] == 0x10 else 'unexpected NRC'})")
        else:
            other += 1
            log.note(f"block {i}: answer {r.hex(' ') if r else 'none'}")
            if r and r[:2] == b"\x76":
                raise FlashError("the application ACCEPTED a $36 block: this contradicts the disassembly. Stopping.")
        show((i + 1) * block, blocks * block)
    el = s.link.now() - t0
    frames = getattr(s.link, "tx_count", 0) - f0
    per = el / frames if frames else 0
    est_cal = (CAL_LEN / block) * (1 + -(-(block + 5 - 6) // 7) + 1) * per
    prog_blk = 504
    est_prog = (PROG_LEN / prog_blk) * (1 + -(-(prog_blk + 5 - 6) // 7) + 1) * per
    res = {"blocks": blocks, "refused_ok": ok, "noack_blocks": noack, "other": other, "seconds": round(el, 1),
           "frames": frames, "s_per_frame": round(per, 4), "flash_write_estimate_s": round(est_cal),
           "program_write_estimate_s": round(est_prog)}
    log.note(f"rehearsal done: {ok}/{blocks} blocks arrived complete (refused, nothing written), {noack} with a missing "
             f"OP-COM ack, {other} without the expected answer; {frames} frames in {el:.0f} s = {per * 1000:.1f} ms per "
             f"frame. Estimates: calibration ~{est_cal / 60:.1f} min, program (504 B blocks) ~{est_prog / 60:.1f} min.")
    if ok < blocks:
        log.note("Not every block arrived cleanly. The flasher copes with this (it waits, then resends or aborts and "
                 "retries from the boot loader), but look at the log before flashing.")
    return res


# --- backup ------------------------------------------------------------------------------------------------------
def preflight(s: Session, allow_low_voltage: bool = False, require_prog_id: str | None = None) -> dict:
    """Application checks before any write. Read-only. Unlocks security (needed for $23 on flash).
    Works with any Simtec 75 program version (e.g. O758101C, O758301C, custom)."""
    log = s.log
    vin = s.vin()
    rpm = s.rpm()
    volts = s.volts()
    log.note(f"VIN {vin}, engine {rpm} rpm, battery {volts} V")
    if rpm is None or rpm > 0:
        raise FlashError("the engine must be stopped (ignition on, engine off)")
    if volts is None:
        raise FlashError("could not read the battery voltage")
    if volts < MIN_VOLTS and not allow_low_voltage:
        raise FlashError(f"battery {volts} V is below {MIN_VOLTS} V: charge it or connect a charger first")
    if volts < WARN_VOLTS:
        log.note(f"WARNING: battery {volts} V. A charger connected during the flash is strongly recommended.")
    s.unlock()
    head = s.read_program_head()
    if head[:4] != PROG_MARKER:
        raise FlashError(f"program start marker at 0x90000 is {head[:4].hex()}, expected {PROG_MARKER.hex()}")
    pid = program_id(head[0x10:])
    compat = program_compat(head[0x10:]).decode("latin1")
    pv = prog_variant(head[0x10:])
    vtxt = f"{pv:#04x}" if pv not in (None, -1) else ("blank" if pv is None else f"invalid ({head[0x110:0x112].hex()})")
    log.note(f"program {pid} (compat {compat}), start marker OK, variant 0x90110={vtxt}, flag 0x9004C={head[0x4C]:02X}")
    if require_prog_id and pid != require_prog_id:
        raise FlashError(f"program is {pid}, expected {require_prog_id}")
    return {"vin": vin, "volts": volts, "prog_head": head, "prog_id": pid, "variant": pv if pv not in (None, -1) else None}


def backup(s: Session, pre: dict, out_dir: Path | None = None) -> tuple[bytes, Path]:
    """Read the car's calibration (and its start marker) and save it, unless an identical backup exists."""
    log = s.log
    out_dir = out_dir or BACKUP_DIR
    log.note("reading the calibration from the car (about 2 minutes)")
    img, marker = s.read_calibration(progress=_progress("reading", s.link.now))
    if marker != CAL_MARKER:
        raise FlashError(f"calibration start marker is {marker.hex()}, expected {CAL_MARKER.hex()}: the boot-loader "
                         "analysis does not match this car. Stopping.")
    kind, stored, computed, _, _ = simtec_cks.check(img)
    l2s, l2c, _, _ = simtec_cks.l2_sum(img)
    if stored != computed or l2s != l2c:
        raise FlashError("the calibration read from the car fails its own checksums: the read is bad. Try again.")
    cv = cal_variant(img)
    log.note(f"calibration read OK: start marker {marker.hex()}, CRC {stored:#06x}, Level-2 sum {l2s:#010x}"
             + (f", variant {cv:#04x}" if cv is not None else ""))
    if STOCK_CAL.exists():
        n, _ = diff_summary(STOCK_CAL.read_bytes(), img)
        log.note("identical to stock SA58300A" if n == 0 else f"differs from stock SA58300A in {n} bytes")
    else:
        n = -1
    out_dir.mkdir(parents=True, exist_ok=True)
    digest = sha256(img)
    for meta in sorted(out_dir.glob("*.json")):
        m = json.loads(meta.read_text())
        if m.get("vin") == pre["vin"] and m.get("sha256") == digest:
            log.note(f"an identical backup already exists: {meta.with_suffix('.bin')}")
            return img, meta.with_suffix(".bin")
    stamp = datetime.now().strftime("%Y-%m-%d_%H%M%S")
    path = out_dir / f"{stamp}_{pre['vin']}_{digest[:8]}_cal.bin"
    path.write_bytes(img)
    path.with_suffix(".json").write_text(json.dumps({
        "vin": pre["vin"], "read_at": stamp, "program": pre["prog_id"],
        "sha256": digest, "crc": f"{stored:#06x}", "level2": f"{l2s:#010x}", "marker": marker.hex(),
        "variant": f"{cv:#04x}" if cv is not None else None,
        "identical_to_stock": n == 0, "description": describe_image(img),
    }, indent=1) + "\n")
    log.note(f"saved backup {path}")
    return img, path


def latest_backup(vin: str | None, out_dir: Path | None = None) -> Path | None:
    out_dir = out_dir or BACKUP_DIR
    best = None
    for meta in sorted(out_dir.glob("*.json")):
        m = json.loads(meta.read_text())
        if vin is None or m.get("vin") == vin:
            best = meta.with_suffix(".bin")
    return best


# --- flash (calibration only) ------------------------------------------------------------------------------------
def estimate_seconds(s: Session, block: int, total_bytes: int = CAL_LEN) -> float:
    frames = total_bytes / 7 + (total_bytes / block) * 3
    per = getattr(s.link, "frame_time", None) or 0.040
    return frames * per


def flash(s: Session, img: bytes, confirm, block: int = 256, readback: bool = True,
          allow_low_voltage: bool = False, auto_retry: bool = True) -> bool:
    """Full calibration flash from a running application. Returns True when the car runs the new image."""
    log = s.log
    mode = s.detect_mode()
    if mode is None:
        raise FlashError("no answer from the engine ECU (ignition on? OP-COM in the OBD socket?)")
    if mode == "boot":
        log.note("the ECU is already in its boot loader: switching to recovery")
        return recover(s, img, confirm, block, readback)
    pre = preflight(s, allow_low_voltage)
    problems = check_image(img, pre["prog_head"][0x10:])
    if problems:
        raise FlashError("image rejected:\n  - " + "\n  - ".join(problems))
    current, bpath = backup(s, pre)
    if current == img:
        log.note("the car already runs exactly this image; nothing to do")
        return True
    n, ranges = diff_summary(current, img)
    est = estimate_seconds(s, block, CAL_LEN)
    text = (f"\nAbout to flash the engine ECU calibration.\n"
            f"  image:   {describe_image(img)}  (sha256 {sha256(img)[:16]}...)\n"
            f"  changes: {n} bytes against what the car runs now ({ranges})\n"
            f"  backup:  {bpath}\n"
            f"  time:    about {est / 60:.1f} minutes of writing, ignition on, engine off\n"
            f"Keep the ignition on and the OP-COM plugged in until it says done. If anything interrupts it, the car will\n"
            f"not start until you run `recover`, which works the same way.\n")
    if not confirm(text):
        log.note("cancelled; nothing was changed")
        return False
    # The confirmation may have taken minutes: check again that the engine is off and security is still open.
    rpm = s.rpm()
    if rpm is None or rpm > 0:
        raise FlashError(f"engine speed now {rpm}: the engine must be stopped. Nothing was changed.")
    s.unlock()
    try:
        s.enter_boot_from_app()
        _write(s, img, block)
    except FlashError as e:
        if not e.stranded:
            _back_to_app(s)
            raise
        if not auto_retry:
            raise
        log.note("the flash stopped part-way; trying once more through the boot loader (same as `recover`)")
        return recover(s, img, lambda text: True, block, readback, quiet_confirm=True)
    if readback:
        _readback(s, img)
    return True


# --- flash_program (program-only or combined program + calibration) ----------------------------------------------
def _resolve_variant(prog: bytes, cal: bytes | None, explicit: int | None,
                     ecu_variant: int | None = None, s: Session | None = None) -> int:
    """Resolve the engine variant byte (0x16/0x18/0x20/0x22) for $3B FB, refusing ambiguity."""
    cv = cal_variant(cal) if cal is not None else None
    pv = prog_variant(prog)
    if pv == -1:
        raise FlashError("program image has an invalid variant pair at 0x90110")
    candidates = [v for v in (explicit, cv, pv if pv is not None else None) if v is not None]
    if len(set(candidates)) > 1:
        raise FlashError(f"conflicting engine variants: explicit={explicit}, cal={cv}, prog={pv}")
    if candidates:
        return candidates[0]
    if ecu_variant is not None:
        return ecu_variant
    if s is not None:
        try:
            cal_hdr = s.read_mem(0x70000, 0x82)
            v = cal_variant(cal_hdr)
            if v is not None:
                return v
        except FlashError:
            pass
    raise FlashError("could not determine engine variant (e.g. 16 for Z16XER, 18 for Z18XER): pass --cal or --variant")


def flash_program(s: Session, prog: bytes, cal: bytes | None = None, variant: int | None = None,
                  confirm=None, block: int = 504, readback: bool = False, readback_cal: bool = True,
                  allow_low_voltage: bool = False, auto_retry: bool = True) -> bool:
    """Flash a Simtec 75 program (and optionally a matching calibration) from any starting Simtec 75 software."""
    log = s.log
    confirm = confirm or confirm_tty
    problems = check_pair(prog, cal, variant) if cal is not None else check_program(prog)
    if problems:
        raise FlashError("image rejected:\n  - " + "\n  - ".join(problems))
    mode = s.detect_mode()
    if mode is None:
        raise FlashError("no answer from the engine ECU (ignition on? OP-COM in the OBD socket?)")
    if mode == "boot":
        log.note("the ECU is already in its boot loader: switching to `recover-program`")
        return recover_program(s, prog, cal=cal, variant=variant, confirm=confirm, block=block,
                               readback=readback, readback_cal=readback_cal)
    pre = preflight(s, allow_low_voltage)
    cur_prog = pre["prog_head"][0x10:]
    same_family = (program_compat(cur_prog) == program_compat(prog) and
                   masked_equal(program_id_block(cur_prog), program_id_block(prog), 0xFCE0, 12))
    if cal is None and not same_family:
        raise FlashError(
            f"ECU runs {pre['prog_id']} ({program_compat(cur_prog).decode('latin1')}) but target program is "
            f"{program_id(prog)} ({program_compat(prog).decode('latin1')}): their ID blocks do not match, so the "
            f"existing calibration would be rejected at verify. Pass a matching --cal <.dr> file too."
        )
    resolved_var = _resolve_variant(prog, cal, variant, ecu_variant=pre["variant"], s=s)
    # Back up the ECU's current calibration before any erase (fast, ~2 min or skipped if identical backup exists).
    _, bpath = backup(s, pre)
    total_bytes = PROG_LEN + (CAL_LEN if cal is not None else 0)
    est = estimate_seconds(s, block, total_bytes)
    text = (f"\nAbout to flash the engine ECU PROGRAM" + (" + CALIBRATION" if cal is not None else "") + ".\n"
            f"  current: {pre['prog_id']} (VIN {pre['vin']})\n"
            f"  program: {describe_image(prog)} ({program_id(prog)}, sha256 {sha256(prog)[:16]}...)\n"
            + (f"  cal:     {describe_image(cal)} (sha256 {sha256(cal)[:16]}...)\n" if cal is not None else
               "  cal:     kept as-is\n") +
            f"  variant: {resolved_var:#04x} ($3B FB = {variant_pair(resolved_var).hex(' ').upper()})\n"
            f"  backup:  {bpath}\n"
            f"  time:    about {est / 60:.1f} minutes of writing ({block}-byte blocks), ignition on, engine off\n"
            f"Keep the supply stable (charger / bench PSU >= 12 V) until done. If anything interrupts it, the ECU stays\n"
            f"in its write-protected boot loader and `recover-program` recovers it over CAN.\n")
    if not confirm(text):
        log.note("cancelled; nothing was changed")
        return False
    rpm = s.rpm()
    if rpm is None or rpm > 0:
        raise FlashError(f"engine speed now {rpm}: the engine must be stopped. Nothing was changed.")
    s.unlock()
    try:
        s.enter_boot_from_app()
        _write_program(s, prog, cal=cal, variant=resolved_var, block=block)
    except FlashError as e:
        if not e.stranded:
            _back_to_app(s)
            raise
        if not auto_retry:
            raise
        log.note("the program flash stopped part-way; trying once more through the boot loader (`recover-program`)")
        return recover_program(s, prog, cal=cal, variant=resolved_var, confirm=lambda t: True, block=block,
                               readback=readback, readback_cal=readback_cal, quiet_confirm=True)
    _readback_program(s, prog, cal=cal, variant=resolved_var, full_prog=readback, full_cal=readback_cal)
    return True


def _wait_mode(s: Session, seconds: float = 15.0) -> str | None:
    deadline = s.link.now() + seconds
    while True:
        mode = s.detect_mode()
        if mode is not None or s.link.now() > deadline:
            return mode
        s.link.sleep(1.0)


def recover(s: Session, img: bytes, confirm, block: int = 256, readback: bool = True,
            quiet_confirm: bool = False) -> bool:
    """ECU in the boot loader (failed or interrupted calibration flash): flash `img` through the cold boot entry."""
    log = s.log
    problems = check_image(img)
    if problems:
        raise FlashError("image rejected:\n  - " + "\n  - ".join(problems))
    s.stranded = True
    if _wait_mode(s) == "boot":
        st = s.programmed_state()
        log.note(f"boot loader, programmed state $A2 = {st}")
        if s.boot_reset():
            log.note("closed the earlier download session with a reset")
    mode = _wait_mode(s)
    if mode == "app":
        log.note("the ECU runs its application, so its calibration is valid and nothing needs recovering. "
                 "(If a flash had just failed: it stopped before the old calibration was erased.) "
                 "Use `flash` for a normal flash.")
        s.stranded = False
        return False
    if mode is None:
        raise FlashError("no answer from the engine ECU (ignition on?)", stranded=True)
    st = s.programmed_state()
    if st == 1:
        raise FlashError("the boot loader reports the PROGRAM as invalid ($A2 = 01). Use `recover-program --prog "
                         "<program.BIN> [--cal <cal.dr>]` to recover it.", stranded=True)
    if not quiet_confirm and not confirm(f"\nRecover: flash {describe_image(img)} (sha256 {sha256(img)[:16]}...) through the boot loader. "
                   f"The ECU has no valid calibration now, so this cannot make it worse.\n"):
        log.note("cancelled")
        return False
    s.enter_boot_cold()
    _write(s, img, block)
    if readback:
        _readback(s, img)
    return True


def recover_program(s: Session, prog: bytes, cal: bytes | None = None, variant: int | None = None,
                    confirm=None, block: int = 504, readback: bool = False, readback_cal: bool = True,
                    quiet_confirm: bool = False) -> bool:
    """ECU stuck in the boot loader ($A2 = 01 or 02): flash program (and optional cal) through the cold boot entry."""
    log = s.log
    confirm = confirm or confirm_tty
    problems = check_pair(prog, cal, variant) if cal is not None else check_program(prog)
    if problems:
        raise FlashError("image rejected:\n  - " + "\n  - ".join(problems))
    resolved_var = _resolve_variant(prog, cal, variant)
    s.stranded = True
    if _wait_mode(s) == "boot":
        st = s.programmed_state()
        log.note(f"boot loader, programmed state $A2 = {st}")
        if s.boot_reset():
            log.note("closed the earlier download session with a reset")
    mode = _wait_mode(s)
    if mode == "app":
        log.note("the ECU runs its application, so both program and calibration are valid. Use `flash-program` instead.")
        s.stranded = False
        return False
    if mode is None:
        raise FlashError("no answer from the engine ECU (ignition on?)", stranded=True)
    if not quiet_confirm and not confirm(
        f"\nRecover program: flash {describe_image(prog)} ({program_id(prog)}, sha256 {sha256(prog)[:16]}...)"
        + (f" + {describe_image(cal)}" if cal is not None else "")
        + f", variant {resolved_var:#04x}, through the boot loader.\n"
    ):
        log.note("cancelled")
        return False
    s.enter_boot_cold()
    _write_program(s, prog, cal=cal, variant=resolved_var, block=block)
    _readback_program(s, prog, cal=cal, variant=resolved_var, full_prog=readback, full_cal=readback_cal)
    return True


def _back_to_app(s: Session):
    """A step failed before the erase: the old contents are intact. If the ECU sits in its boot loader, reset it."""
    try:
        if s.detect_mode() == "boot":
            s.log.note("flash was not touched; resetting the ECU out of its boot loader")
            s.restart_to_app()
    except (FlashError, TpError) as e:
        s.log.note(f"could not reset it ({e}). Switch the ignition off for 30 s and on again: the car runs as before.")


def finish(s: Session, img: bytes | None = None, prog: bytes | None = None, variant: int | None = None,
           readback: bool = True) -> bool:
    """The write completed but its verify was lost (session expired during the CRC). The data is still in flash, so
    re-open the session, $34 (arms the download state the verify needs, erases nothing) and verify only."""
    log = s.log
    s.stranded = True
    mode = _wait_mode(s)
    if mode == "app":
        log.note("the ECU already runs its application; nothing to finish")
        s.stranded = False
        return False
    if mode is None:
        raise FlashError("no answer from the engine ECU (ignition on?)", stranded=True)
    st = s.programmed_state()
    log.note(f"boot loader, programmed state $A2 = {st}")
    if st == 1 and prog is None:
        raise FlashError("the boot loader reports the PROGRAM as invalid ($A2 = 01); pass --prog <program.BIN> "
                         "(and --variant / --cal if needed) to verify it.", stranded=True)
    try:
        if st != 0:
            s.enter_boot_cold()
            s.tester_present()
            dl_len = PROG_LEN if st == 1 else CAL_LEN
            r = s.req(b"\x34\x00" + dl_len.to_bytes(3, "big"))
            if r != b"\x74":
                s.fail(f"$34 refused ({r.hex(' ') if r else 'no reply'})")
            if st == 1 and variant is not None:
                s.write_boot_did(0x1E, b"\x00")
                s.write_boot_did(0xFB, variant_pair(variant))
            s.verify()
        else:
            log.note("the start marker is already valid")
            if not s.boot_reset():
                s.enter_boot_cold()
        s.restart_to_app()
    except (FlashError, TpError) as e:
        s.log.note(f"FAILED: {e}")
        raise FlashError(str(e), stranded=s.stranded) from e
    if prog is not None:
        rv = variant if variant is not None else (cal_variant(img) if img is not None else None)
        _readback_program(s, prog, cal=img, variant=rv, full_prog=False, full_cal=readback and img is not None)
    elif img is not None and readback:
        _readback(s, img)
    return True


def _write(s: Session, img: bytes, block: int):
    try:
        s.download(img, block=block, progress=_progress("writing", s.link.now))
        s.restart_to_app()
    except (FlashError, TpError, KeyboardInterrupt) as e:
        stranded = e.stranded if isinstance(e, FlashError) else s.stranded
        s.log.note(f"FAILED: {e}")
        if stranded:
            s.log.note(STRANDED_HELP)
        raise FlashError(str(e) or type(e).__name__, stranded=stranded) from e


def _write_program(s: Session, prog: bytes, cal: bytes | None, variant: int, block: int):
    try:
        s.download_program(
            prog, cal=cal, variant=variant, block=block,
            cal_progress=_progress("writing cal", s.link.now) if cal is not None else None,
            prog_progress=_progress("writing prog", s.link.now),
        )
        s.restart_to_app()
    except (FlashError, TpError, KeyboardInterrupt) as e:
        stranded = e.stranded if isinstance(e, FlashError) else s.stranded
        s.log.note(f"FAILED: {e}")
        if stranded:
            s.log.note(STRANDED_HELP)
        raise FlashError(str(e) or type(e).__name__, stranded=stranded) from e


def _readback(s: Session, img: bytes):
    s.log.note("reading the calibration back to compare (about 2 minutes, after the ~11 s security delay)")
    s.unlock(max_wait=30.0)
    back, marker = s.read_calibration(progress=_progress("reading back", s.link.now))
    if back == img and marker == CAL_MARKER:
        s.log.note("DONE: the ECU holds exactly the flashed image and its start marker.")
        s.log.note("Before starting the engine: ignition on 30 s without touching the pedal (throttle relearn), then "
                   "start and let it idle a minute. The learned fuel trims are kept.")
    else:
        n, ranges = diff_summary(img, back)
        raise FlashError(f"read-back differs in {n} bytes ({ranges}), marker {marker.hex()}")


def _readback_program(s: Session, prog: bytes, cal: bytes | None = None, variant: int | None = None,
                      full_prog: bool = False, full_cal: bool = True):
    s.log.note("verifying flashed program header" + (" + calibration" if cal is not None and full_cal else "")
               + (" + full program read-back" if full_prog else "") + " (after ~11 s security delay)")
    s.unlock(max_wait=30.0)
    head = s.read_program_head()
    if head[:4] != PROG_MARKER:
        raise FlashError(f"program start marker is {head[:4].hex()}, expected {PROG_MARKER.hex()}")
    if program_id(head[0x10:]) != program_id(prog):
        raise FlashError(f"program ID read back as {program_id(head[0x10:])!r}, expected {program_id(prog)!r}")
    if head[0x10:0x14] != prog[0:4]:
        raise FlashError(f"program CRC header read back as {head[0x10:0x14].hex()}, expected {prog[0:4].hex()}")
    if variant is not None:
        got_v = head[PROG_VARIANT_ADDR - 0x90000:PROG_VARIANT_ADDR - 0x90000 + 2]
        want_v = variant_pair(variant)
        if got_v != want_v:
            raise FlashError(f"variant pair at 0x90110 is {got_v.hex()}, expected {want_v.hex()} ($3B FB)")
    if full_prog:
        back_p, marker = s.read_program(progress=_progress("reading prog", s.link.now))
        # Mask out 0x9004C ($3B 1E) and 0x90110-0x90111 ($3B FB) when comparing against a blank-header file.
        exp_p = bytearray(prog)
        exp_p[PROG_FLAG_ADDR - PROG_BASE] = back_p[PROG_FLAG_ADDR - PROG_BASE]
        if variant is not None:
            voff = PROG_VARIANT_ADDR - PROG_BASE
            exp_p[voff:voff + 2] = variant_pair(variant)
        if back_p != bytes(exp_p) or marker != PROG_MARKER:
            n, ranges = diff_summary(bytes(exp_p), back_p, base=PROG_BASE)
            raise FlashError(f"program read-back differs in {n} bytes ({ranges}), marker {marker.hex()}")
    if cal is not None and full_cal:
        _readback(s, cal)
        return
    s.log.note(f"DONE: ECU runs {program_id(prog)}, boot CRC verified, marker OK"
               + (f", engine variant {variant:#04x} ({variant_pair(variant).hex(' ').upper()}) OK." if variant is not None else "."))


# --- bench immobiliser helpers (Route D read + $AE 6E reset) -----------------------------------------------------
def bench_read_immo(s: Session, out_path: Path | None = None) -> dict:
    """Read the 16 KB adaptation/immo window (0x084000-0x087FFF) from a bench ECU running a Route D patched program
    and decode its VIN and Car Pass via tools.simtec_immo."""
    from .. import simtec_immo
    log = s.log
    if s.detect_mode() != "app":
        raise FlashError("ECU application is not answering")
    vin = s.vin()
    s.unlock(max_wait=30.0)
    log.note("reading 16 KB adaptation/immobiliser window (0x084000-0x087FFF)")
    raw = s.read_adaptation_window(progress=_progress("reading immo", s.link.now))
    if out_path is not None:
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_bytes(raw)
        log.note(f"saved 16 KB adaptation dump to {out_path}")
    info = simtec_immo.decode_window(raw)
    log.note(f"decoded adaptation window: VIN={info.get('vin') or vin}, Car Pass={info.get('code')}, "
             f"attempts={info.get('attempts')}, reset/virgin={info.get('virgin')}")
    return info


def bench_reset_immo(s: Session, carpass: str, confirm) -> bool:
    """Bench-only immobiliser reset ($AE 6E 00 <4 digits>). NEVER run this on the car's own working ECU."""
    log = s.log
    if s.detect_mode() != "app":
        raise FlashError("ECU application is not answering")
    vin = s.vin()
    rpm = s.rpm()
    if rpm is None or rpm > 0:
        raise FlashError("engine must be stopped")
    text = (f"\nDANGER — BENCH SPARE ECU ONLY: Immobiliser reset ($AE 6E).\n"
            f"  target VIN: {vin}\n"
            f"  Car Pass:   {carpass}\n"
            f"This wipes the ECU's stored immobiliser code so a CIM can pair it. NEVER run this on your car's\n"
            f"own working ECU (it will prevent the car from starting until re-paired with Tech2/OP-COM).\n")
    if not confirm(text):
        log.note("cancelled; nothing was changed")
        return False
    s.immo_reset(carpass)
    return True


def confirm_tty(text: str, word: str = "FLASH") -> bool:
    print(text)
    try:
        return input(f"Type {word} to continue: ").strip() == word
    except EOFError:
        return False


def confirm_yes(text: str) -> bool:
    print(text)
    return True


__all__ = ["status", "preflight", "backup", "flash", "flash_program", "recover", "recover_program", "finish",
           "bench_read_immo", "bench_reset_immo", "latest_backup", "confirm_tty", "confirm_yes",
           "BACKUP_DIR", "STRANDED_HELP"]
