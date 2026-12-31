"""Command line for the Simtec 75 calibration & program flasher. See tools/simtec_flash/__init__.py and docs/SIMTEC75_FLASH.md."""
import argparse
import sys
import time
from datetime import datetime
from pathlib import Path

try:
    from opcom_linux import KeepAwake
except ImportError:
    from ..keep_awake import KeepAwake

from . import procedures as P
from .ecu import FlashError, Session
from .image import (CUSTOM_OUT, PROG_LEN, ROOT, STOCK_CAL, STOCK_PROGRAM, ImageError, check_image, check_pair,
                    check_program, check_sha, load, load_program, make_route_d_program, parse_variant, program_id,
                    sha256)
from .isotp import TpError
from .link import FrameLog, LinkError


def _log_path(cmd: str) -> Path:
    now = datetime.now()
    d = ROOT / "traces" / f"{now:%Y-%m-%d}_ecu_flash"
    d.mkdir(parents=True, exist_ok=True)
    return d / f"{now:%H%M%S}_{cmd}.log"


def _open(args, log):
    from .link import OpComLink
    return OpComLink(args.port, log, byte_delay=args.byte_delay, low_latency=not args.no_low_latency,
                     cf_opcode=args.cf_opcode)


def _image(path: str, sha: str | None = None, prog_head: bytes | None = None) -> bytes:
    img = load(path)
    wrong = check_sha(img, sha)
    problems = ([wrong] if wrong else []) + check_image(img, prog_head)
    if problems:
        sys.exit("image rejected:\n  - " + "\n  - ".join(problems))
    return img


def _program(path: str, sha: str | None = None) -> bytes:
    prog = load_program(path)
    wrong = check_sha(prog, sha)
    problems = ([wrong] if wrong else []) + check_program(prog)
    if problems:
        sys.exit("program rejected:\n  - " + "\n  - ".join(problems))
    return prog


def _variant(raw: str | None) -> int | None:
    if raw is None:
        return None
    try:
        return parse_variant(raw)
    except ImageError as e:
        sys.exit(str(e))


def build_sim(args, log):
    from .sim import Faults, SimEcu, SimLink
    cal = load(args.car_cal) if args.car_cal else None
    prog = load_program(args.car_prog) if getattr(args, "car_prog", None) else None
    allow_prog = bool(getattr(args, "prog", None))
    ecu = SimEcu(cal=cal, prog=prog, engine_running=args.engine_running, volts=args.volts, allow_program=allow_prog)
    faults = Faults()
    n_frames = 0x70000 // 7      # rough frame count, for placing faults "mid-download"
    for f in args.fault or []:
        if f == "power-cut-download":
            seen = {"n": 0}

            def pred(cid, d, e, seen=seen):
                if e.mode == "boot" and getattr(e, "dl_active", False):
                    seen["n"] += 1
                    return seen["n"] == 3000
                return False
            faults.power_cut.append((pred, 2.0))
        elif f == "power-cut-erase":
            faults.power_cut_after.append((
                lambda cid, d, e: d[:7] in (bytes.fromhex("06368007000002"), bytes.fromhex("06368009001001")),
                0.7, 2.0,
            ))
        elif f == "lost-reply":
            seen = {"n": 0}

            def rpred(cid, d, seen=seen):
                if d[:2] == b"\x01\x76":
                    seen["n"] += 1
                    return seen["n"] == 50
                return False
            faults.rx_drop_when.append(rpred)
        elif f == "noack":
            faults.tx_noack.update(range(1500, n_frames, 997))
        elif f == "lost-frame":
            faults.tx_lost.update(range(2000, n_frames, 1499))
        else:
            sys.exit(f"unknown fault {f}")
    return ecu, SimLink(ecu, log, frame_time=args.frame_time, faults=faults)


def main(argv=None):
    ap = argparse.ArgumentParser(prog="python3 -m tools.simtec_flash", description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)

    def common(p, port=True, default_block=256):
        if port:
            p.add_argument("-p", "--port", default="/dev/ttyUSB0")
            p.add_argument("--byte-delay", type=float, default=0.002,
                           help="pause between bytes to the OP-COM, s (0.002 = proven default; test lower via `rehearse`)")
            p.add_argument("--no-low-latency", action="store_true")
            p.add_argument("--cf-opcode", type=lambda s: int(s, 0), default=0x90,
                           help="OP-COM transmit opcode for consecutive frames (0x90 = the proven one)")
        p.add_argument("--block", type=int, default=default_block,
                       help="data bytes per $36 transfer (boot loader supports up to 4090; GM SPS uses 504)")
        p.add_argument("--no-readback", action="store_true", help="skip reading back after flashing")
        p.add_argument("--yes", action="store_true", help="do not ask for the typed confirmation (tests only)")
        p.add_argument("--allow-low-voltage", action="store_true")

    def sha_opt(p):
        p.add_argument("--sha", metavar="HEX", help="optional: refuse unless the image's SHA-256 starts with these digits "
                                                    "(8 or more), checked before anything is sent to the car")

    common(sub.add_parser("status", help="read-only: where the ECU is (application or boot loader), VIN, rpm, volts"))
    common(sub.add_parser("backup", help="read-only: save the car's calibration to ecu/simtec75/backups/"))

    p = sub.add_parser("rehearse", help="no writes: send real-size $36 blocks to the application's refusing $36 stub, "
                                        "to test the OP-COM transmit path and measure its speed")
    common(p)
    p.add_argument("--blocks", type=int, default=240, help="240 = the volume of a full calibration write")
    p.add_argument("--image", default=str(STOCK_CAL), help="only used as realistic data bytes")

    p = sub.add_parser("flash", help="flash a calibration image (backs up the current one first)")
    common(p)
    p.add_argument("--image", required=True)
    sha_opt(p)

    p = sub.add_parser("flash-program", help="flash a Simtec 75 program (and optional matching calibration) from any "
                                             "starting Simtec 75 software version")
    common(p, default_block=504)
    p.add_argument("--prog", required=True, help="393,200-byte Simtec 75 program image (e.g. O758301C.BIN)")
    p.add_argument("--cal", help="optional 61,424-byte matching calibration (.dr); required when switching program families")
    p.add_argument("--variant", help="engine variant for $3B FB (e.g. 16 / z16xer, 18 / z18xer; auto-detected from --cal or ECU)")
    p.add_argument("--full-prog-readback", action="store_true", help="read back all 384 KB of program via $23 after restart")
    sha_opt(p)

    p = sub.add_parser("restore", help="flash the newest backup of this car back")
    common(p)
    p.add_argument("--backup", help="a specific backup file instead of the newest")
    p.add_argument("--stock", action="store_true", help="flash the stock GlobalTIS SA58300A instead of a backup")
    sha_opt(p)

    p = sub.add_parser("recover", help="ECU stuck in the boot loader ($A2 = 02): flash a calibration through cold entry")
    common(p)
    p.add_argument("--image", help="default: the newest backup, else stock SA58300A")
    sha_opt(p)

    p = sub.add_parser("recover-program", help="ECU stuck in the boot loader ($A2 = 01 or 02): flash program (+ optional cal)")
    common(p, default_block=504)
    p.add_argument("--prog", required=True, help="393,200-byte Simtec 75 program image")
    p.add_argument("--cal", help="optional matching calibration (.dr)")
    p.add_argument("--variant", help="engine variant for $3B FB (auto-detected from --cal if given)")
    p.add_argument("--full-prog-readback", action="store_true", help="read back all 384 KB of program via $23 after restart")
    sha_opt(p)

    p = sub.add_parser("finish", help="the write completed but verify was lost: verify only (no erase, no write)")
    common(p)
    p.add_argument("--image", help="calibration image that was written (for read-back comparison)")
    p.add_argument("--prog", help="program image that was written (required when $A2 = 01)")
    p.add_argument("--variant", help="engine variant for $3B FB if finishing a program flash")
    sha_opt(p)

    p = sub.add_parser("unlock-patch", help="offline: create a Route D patched copy of any Simtec 75 program so $23 can "
                                            "read 0x084000-0x087FFF on a locked bench ECU (16_immobiliser.md)")
    p.add_argument("--prog", default=str(STOCK_PROGRAM), help="input program image (default stock O758301C.BIN)")
    p.add_argument("-o", "--out", required=True, help="output path for the Route D patched program")

    p = sub.add_parser("read-immo", help="bench: read 16 KB adaptation/immo window (0x084000-0x087FFF) from a Route D "
                                         "ECU and decode its VIN and Car Pass")
    common(p)
    p.add_argument("-o", "--out", help="save 16 KB adaptation dump to this path")

    p = sub.add_parser("immo-reset", help="BENCH SPARE ECU ONLY: send $AE 6E with the spare's Car Pass to reset/virginise it")
    common(p)
    p.add_argument("--carpass", required=True, help="4-digit Car Pass of the spare ECU on the bench")

    p = sub.add_parser("simulate", help="run flash / flash-program (or recover) against the simulated ECU on a virtual clock")
    common(p, port=False)
    p.add_argument("--image", default=str(CUSTOM_OUT / "SA58300A_custom_v10_stock_tstat.dr"))
    p.add_argument("--prog", help="simulate flashing a program image (and --cal if given)")
    p.add_argument("--cal", help="optional target calibration when simulating --prog")
    p.add_argument("--variant", help="optional engine variant when simulating --prog")
    sha_opt(p)
    p.add_argument("--car-cal", help="calibration the simulated ECU starts with (default stock)")
    p.add_argument("--car-prog", help="program the simulated ECU starts with (default stock O758301C)")
    p.add_argument("--fault", action="append",
                   help="power-cut-download, power-cut-erase, lost-reply, noack, lost-frame (repeatable)")
    p.add_argument("--frame-time", type=float, default=0.038)
    p.add_argument("--engine-running", action="store_true")
    p.add_argument("--volts", type=float, default=12.6)
    p.add_argument("--recover-after", action="store_true", help="if the flash fails, run recover as the user would")
    p.add_argument("--rehearse", action="store_true", help="simulate the rehearsal instead of the flash")

    args = ap.parse_args(argv)

    # Offline subcommand (needs no OP-COM)
    if args.cmd == "unlock-patch":
        src = _program(args.prog)
        patched = make_route_d_program(src)
        out_path = Path(args.out)
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_bytes(patched)
        print(f"wrote Route D patched {program_id(patched)} to {out_path} (sha256 {sha256(patched)[:16]}...)")
        return 0

    sha = getattr(args, "sha", None)
    if sha is not None:
        if getattr(args, "prog", None):
            print(f"--sha matches {args.prog} ({sha256(_program(args.prog, sha))[:16]}...)")
        else:
            named = getattr(args, "image", None) or getattr(args, "backup", None) or (STOCK_CAL if getattr(args, "stock", False) else None)
            if named:
                print(f"--sha matches {named} ({sha256(_image(str(named), sha))[:16]}...)")

    if args.cmd == "simulate":
        import tempfile
        P.BACKUP_DIR = Path(tempfile.mkdtemp(prefix="simtec_flash_sim_"))
        log = FrameLog(None, echo=True)
        ecu, link = build_sim(args, log)
        log.clock = link.now
        args.yes = True
    else:
        path = _log_path(args.cmd)
        log = FrameLog(str(path), echo=True)
        print(f"log: {path}")
        try:
            link = _open(args, log)
        except (LinkError, OSError, RuntimeError) as e:
            sys.exit(f"OP-COM: {e}")
    s = Session(link, log)
    confirm = P.confirm_yes if args.yes else P.confirm_tty
    rc = 0
    t0 = time.monotonic()
    ok = True
    awake = KeepAwake("Working on the engine ECU, do not interrupt")
    try:
        if args.cmd != "simulate":
            awake.start(log.note)
        if args.cmd == "status":
            P.status(s)
        elif args.cmd == "rehearse":
            res = P.rehearse(s, load(args.image), blocks=args.blocks, block=min(args.block, 250))
            ok = res["refused_ok"] == res["blocks"]
        elif args.cmd == "backup":
            if s.detect_mode() != "app":
                raise FlashError("the ECU application is not answering (see `status`)")
            pre = P.preflight(s, allow_low_voltage=True)
            P.backup(s, pre)
        elif args.cmd == "simulate" and args.rehearse:
            res = P.rehearse(s, load(args.image), block=min(args.block, 250))
            ok = res["refused_ok"] == res["blocks"]
        elif args.cmd == "flash-program" or (args.cmd == "simulate" and args.prog):
            prog = _program(args.prog, sha)
            cal = load(args.cal) if args.cal else None
            var = _variant(args.variant)
            if cal is not None:
                problems = check_pair(prog, cal, var)
                if problems:
                    sys.exit("image pair rejected:\n  - " + "\n  - ".join(problems))
            full_prog_rb = getattr(args, "full_prog_readback", False)
            try:
                ok = P.flash_program(s, prog, cal=cal, variant=var, confirm=confirm, block=args.block,
                                     readback=full_prog_rb, readback_cal=not args.no_readback,
                                     allow_low_voltage=args.allow_low_voltage)
            except FlashError as e:
                if args.cmd == "simulate" and args.recover_after and e.stranded:
                    log.note("[sim] the user now runs `recover-program`")
                    s = Session(link, log)
                    ok = P.recover_program(s, prog, cal=cal, variant=var, confirm=confirm, block=args.block,
                                           readback=full_prog_rb, readback_cal=not args.no_readback)
                else:
                    raise
        elif args.cmd in ("flash", "simulate"):
            img = _image(args.image, sha)
            try:
                ok = P.flash(s, img, confirm, block=args.block, readback=not args.no_readback,
                             allow_low_voltage=args.allow_low_voltage)
            except FlashError as e:
                if args.cmd == "simulate" and args.recover_after and e.stranded:
                    log.note("[sim] the user now runs `recover` with the same image")
                    s = Session(link, log)
                    ok = P.recover(s, img, confirm, block=args.block, readback=not args.no_readback)
                else:
                    raise
        elif args.cmd == "restore":
            if args.stock:
                path = STOCK_CAL
            elif args.backup:
                path = Path(args.backup)
            else:
                vin = s.vin() if s.detect_mode() == "app" else None
                path = P.latest_backup(vin)
                if path is None:
                    raise FlashError("no backup found for this car; use --stock or --backup")
            log.note(f"restoring {path}")
            img = _image(str(path), sha)
            ok = P.flash(s, img, confirm, block=args.block, readback=not args.no_readback,
                         allow_low_voltage=args.allow_low_voltage)
        elif args.cmd == "finish":
            prog = _program(args.prog, sha if args.prog else None) if args.prog else None
            img = load(args.image) if args.image else None
            var = _variant(args.variant)
            ok = P.finish(s, img=img, prog=prog, variant=var, readback=not args.no_readback)
        elif args.cmd == "recover":
            if args.image:
                path = Path(args.image)
            else:
                path = P.latest_backup(None) or STOCK_CAL
            log.note(f"recovery image {path}")
            ok = P.recover(s, _image(str(path), sha), confirm, block=args.block, readback=not args.no_readback)
        elif args.cmd == "recover-program":
            prog = _program(args.prog, sha)
            cal = load(args.cal) if args.cal else None
            var = _variant(args.variant)
            ok = P.recover_program(s, prog, cal=cal, variant=var, confirm=confirm, block=args.block,
                                   readback=args.full_prog_readback, readback_cal=not args.no_readback)
        elif args.cmd == "read-immo":
            out_p = Path(args.out) if args.out else None
            P.bench_read_immo(s, out_path=out_p)
        elif args.cmd == "immo-reset":
            immo_confirm = P.confirm_yes if args.yes else (lambda text: P.confirm_tty(text, word="RESET-IMMO"))
            ok = P.bench_reset_immo(s, args.carpass, confirm=immo_confirm)
        if not ok:
            rc = 1
    except FlashError as e:
        log.note(f"STOPPED: {e}")
        if e.stranded:
            log.note(P.STRANDED_HELP)
        rc = 2 if e.stranded else 1
    except (TpError, LinkError, ImageError) as e:
        log.note(f"STOPPED (link): {e}")
        if s.stranded:
            log.note(P.STRANDED_HELP)
        rc = 2 if s.stranded else 1
    except KeyboardInterrupt:
        log.note("interrupted by the user")
        if s.stranded:
            log.note(P.STRANDED_HELP)
        rc = 2 if s.stranded else 130
    finally:
        if args.cmd == "simulate":
            f = ecu.flash
            print(f"[sim] virtual time {link.now() / 60:.1f} min, {link.tx_count} frames sent, "
                  f"real {time.monotonic() - t0:.1f} s")
            print(f"[sim] ECU mode {ecu.mode}, prog marker {'valid' if f.prog_valid() == 1 else 'NOT valid'}, "
                  f"cal marker {'valid' if f.cal_valid() == 1 else 'NOT valid'}, variant_ok={f.variant_ok()}")
            print(f"[sim] violations: {ecu.violations or 'none'}")
            for h in ecu.history:
                print(f"[sim]   {h}")
        try:
            link.close()
        except Exception:
            pass
        awake.stop()
        log.close()
    return rc


if __name__ == "__main__":
    sys.exit(main())
