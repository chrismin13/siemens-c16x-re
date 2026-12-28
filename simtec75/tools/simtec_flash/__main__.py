"""Command line for the Simtec 75 calibration flasher. See tools/simtec_flash/__init__.py and docs/SIMTEC75_FLASH.md."""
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
from .image import CUSTOM_OUT, ROOT, STOCK_CAL, check_image, check_sha, load, sha256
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


def _image(path: str, sha: str | None = None) -> bytes:
    img = load(path)
    wrong = check_sha(img, sha)
    problems = ([wrong] if wrong else []) + check_image(img)
    if problems:
        sys.exit("image rejected:\n  - " + "\n  - ".join(problems))
    return img


def build_sim(args, log):
    from .sim import Faults, SimEcu, SimLink
    cal = load(args.car_cal) if args.car_cal else None
    ecu = SimEcu(cal=cal, engine_running=args.engine_running, volts=args.volts)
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
            faults.power_cut_after.append((lambda cid, d, e: d[:7] == bytes.fromhex("06368007000002"), 0.7, 2.0))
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

    def common(p, port=True):
        if port:
            p.add_argument("-p", "--port", default="/dev/ttyUSB0")
            p.add_argument("--byte-delay", type=float, default=0.002,
                           help="pause between bytes to the OP-COM, s (0.002 = the proven ~38 ms per frame on HS-CAN)")
            p.add_argument("--no-low-latency", action="store_true")
            p.add_argument("--cf-opcode", type=lambda s: int(s, 0), default=0x90,
                           help="OP-COM transmit opcode for consecutive frames (0x90 = the proven one)")
        p.add_argument("--block", type=int, default=256, help="data bytes per $36 transfer (GM's utility hints 504)")
        p.add_argument("--no-readback", action="store_true", help="skip reading the calibration back after flashing")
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
    p.add_argument("--image", default=str(CUSTOM_OUT / "SA58300A_custom_v10_stock_tstat.dr"),
                   help="only used as realistic data bytes")
    p = sub.add_parser("flash", help="flash a calibration image (backs up the current one first)")
    common(p)
    p.add_argument("--image", required=True)
    sha_opt(p)
    p = sub.add_parser("restore", help="flash the newest backup of this car back")
    common(p)
    p.add_argument("--backup", help="a specific backup file instead of the newest")
    p.add_argument("--stock", action="store_true", help="flash the stock GlobalTIS SA58300A instead of a backup")
    sha_opt(p)
    p = sub.add_parser("recover", help="ECU stuck in the boot loader: flash an image through the cold entry")
    common(p)
    p.add_argument("--image", help="default: the newest backup, else stock SA58300A")
    sha_opt(p)
    p = sub.add_parser("finish", help="the write completed but the verify was lost: verify only (no erase, no write)")
    common(p)
    p.add_argument("--image", required=True, help="the image that was written (for the read-back comparison)")
    sha_opt(p)
    p = sub.add_parser("simulate", help="run flash (or recover) against the simulated ECU, on a virtual clock")
    common(p, port=False)
    p.add_argument("--image", default=str(CUSTOM_OUT / "SA58300A_custom_v10_stock_tstat.dr"))
    sha_opt(p)
    p.add_argument("--car-cal", help="calibration the simulated car starts with (default stock)")
    p.add_argument("--fault", action="append",
                   help="power-cut-download, power-cut-erase, lost-reply, noack, lost-frame (repeatable)")
    p.add_argument("--frame-time", type=float, default=0.038)
    p.add_argument("--engine-running", action="store_true")
    p.add_argument("--volts", type=float, default=12.6)
    p.add_argument("--recover-after", action="store_true", help="if the flash fails, run recover as the user would")
    p.add_argument("--rehearse", action="store_true", help="simulate the rehearsal instead of the flash")
    args = ap.parse_args(argv)
    sha = getattr(args, "sha", None)
    if sha is not None:
        # Before the OP-COM is opened. A restore/recover that picks its own backup is checked once it is known, below.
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
            ok = P.finish(s, _image(args.image, sha), readback=not args.no_readback)
        elif args.cmd == "recover":
            if args.image:
                path = Path(args.image)
            else:
                path = P.latest_backup(None) or STOCK_CAL
            log.note(f"recovery image {path}")
            ok = P.recover(s, _image(str(path), sha), confirm, block=args.block, readback=not args.no_readback)
        if not ok:
            rc = 1
    except FlashError as e:
        log.note(f"STOPPED: {e}")
        if e.stranded:
            log.note(P.STRANDED_HELP)
        rc = 2 if e.stranded else 1
    except (TpError, LinkError) as e:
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
            print(f"[sim] ECU mode {ecu.mode}, calibration marker {'valid' if f.cal_valid() == 1 else 'NOT valid'}, "
                  f"calibration == image: {bytes(f.cal[:len(load(args.image))]) == load(args.image)}")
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
