"""Flasher tests against the simulated ECU (tools/simtec_flash/sim.py). Run:

    python3 -m unittest tools.simtec_flash.test_flash -v

Every test ends by checking that the simulated ECU saw nothing a calibration flash must never do (program erase, $3B,
writes outside the calibration, a wrong security key).
"""
import contextlib
import io
import tempfile
import unittest
from pathlib import Path

from . import procedures as P
from .ecu import FlashError, Session
from .image import CAL_LEN, CUSTOM_OUT, ROOT, STOCK_CAL, check_image, check_sha, load, sha256
from .link import FrameLog
from .sim import VIN, Faults, SimEcu, SimLink, Timing

V2 = CUSTOM_OUT / "SA58300A_custom_v2.dr"


def YES(text):
    return True


def block_frame(block_no: int, frame_no: int):
    """Predicate for the TX frame `frame_no` (0 = first frame, -1 = last) of data block `block_no` ($36 00 ...)."""
    st = {"block": -1, "frame": None, "total": None}

    def pred(cid, d, ecu):
        if d[0] >> 4 == 1 and d[2:4] == b"\x36\x00":
            st["block"] += 1
            st["frame"] = 0
            n = ((d[0] & 0x0F) << 8) | d[1]
            st["total"] = 1 + -(-(n - 6) // 7)
        elif d[0] >> 4 == 2 and st["frame"] is not None:
            st["frame"] += 1
        else:
            return False
        want = frame_no if frame_no >= 0 else st["total"] - 1
        return st["block"] == block_no and st["frame"] == want
    return pred


class FlashTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self._bdir = P.BACKUP_DIR
        P.BACKUP_DIR = Path(self.tmp.name)
        self.v2 = load(V2)
        self.stock = load(STOCK_CAL)
        self.out = io.StringIO()

    def tearDown(self):
        P.BACKUP_DIR = self._bdir
        self.tmp.cleanup()

    def make(self, faults=None, frame_time=0.038, **kw):
        self.ecu = SimEcu(**kw)
        self.log = FrameLog(None, echo=False)
        self.link = SimLink(self.ecu, self.log, frame_time=frame_time, faults=faults)
        self.log.clock = self.link.now
        return Session(self.link, self.log)

    def run_quiet(self, fn, *a, **kw):
        with contextlib.redirect_stdout(self.out):
            return fn(*a, **kw)

    def assertEcuHolds(self, img):
        f = self.ecu.flash
        self.assertEqual(self.ecu.violations, [])
        self.assertEqual(self.ecu.mode, "app", self.ecu.history)
        self.assertEqual(f.cal_valid(), 1)
        self.assertTrue(bytes(f.cal[:CAL_LEN]) == img, "calibration differs from the image")

    # --- normal use ------------------------------------------------------------------------------------------------
    def test_flash_then_restore(self):
        s = self.make()
        self.assertTrue(self.run_quiet(P.flash, s, self.v2, YES))
        self.assertEcuHolds(self.v2)
        backup = P.latest_backup(VIN.decode())
        self.assertIsNotNone(backup)
        self.assertEqual(backup.read_bytes(), self.stock)
        self.assertNotIn("boot session timeout", " ".join(self.ecu.history))
        # restore = flash the backup; the simulated ECU keeps its flash, a new session as after a fresh start
        self.ecu.power_on(self.link.now())
        s = Session(self.link, self.log)
        self.assertTrue(self.run_quiet(P.flash, s, backup.read_bytes(), YES))
        self.assertEcuHolds(self.stock)
        self.assertEqual(len(list(P.BACKUP_DIR.glob("*.bin"))), 2)

    def test_same_image_does_nothing(self):
        s = self.make()
        self.assertTrue(self.run_quiet(P.flash, s, self.stock, YES))
        self.assertEcuHolds(self.stock)
        self.assertNotIn("boot loader", " ".join(self.ecu.history))

    def test_calibration_for_the_changed_program_is_refused(self):
        p2_cal = ROOT / "ecu/simtec75/program/out/SA58300A_v5_p2.dr"
        p2_prog = ROOT / "ecu/simtec75/program/out/O758301C_p2.BIN"
        if p2_cal.exists() and p2_prog.exists():
            p2 = load(p2_cal)
            self.assertIn("changed program", " ".join(check_image(p2)))
            self.assertEqual(check_image(p2, p2_prog.read_bytes()[:0x100]), [])
        for v in ("v4", "v5", "v10"):
            self.assertEqual(check_image(load(CUSTOM_OUT / f"SA58300A_custom_{v}.dr")), [])

    def test_sha_option(self):
        """--sha: a wrong, short or mistyped sum stops every writing command before the OP-COM is opened."""
        from unittest import mock
        from . import __main__ as M
        img = load(STOCK_CAL)
        good = sha256(img)
        for ok in (None, good, good[:8], good[:12].upper()):
            self.assertIsNone(check_sha(img, ok))
        for bad in ("", good[:7], "00000000", good[:8] + "x", good[:-1] + ("0" if good[-1] != "0" else "1"), good + "0"):
            self.assertIsNotNone(check_sha(img, bad), bad)
        named = ["--image", str(STOCK_CAL)]
        for cmd in (["flash", *named], ["recover", *named], ["finish", *named], ["restore", "--stock"],
                    ["restore", "--backup", str(STOCK_CAL)]):
            with mock.patch.object(M, "_open", side_effect=AssertionError("opened the OP-COM")) as op, \
                    contextlib.redirect_stdout(io.StringIO()), self.assertRaises(SystemExit) as e:
                M.main([*cmd, "--sha", "deadbeef"])
            self.assertIn("not the image you meant", str(e.exception.code))
            op.assert_not_called()

    def test_cancel_changes_nothing(self):
        s = self.make()
        self.assertFalse(self.run_quiet(P.flash, s, self.v2, lambda t: False))
        self.assertEcuHolds(self.stock)
        self.assertNotIn("boot loader", " ".join(self.ecu.history))

    def test_slow_link(self):
        """0.09 s per frame (2.4x slower than measured): blocks still fit in the 5.07 s boot session."""
        s = self.make(frame_time=0.09)
        self.assertTrue(self.run_quiet(P.flash, s, self.v2, YES, readback=False))
        self.assertEcuHolds(self.v2)
        self.assertNotIn("boot session timeout", " ".join(self.ecu.history))

    def test_block_504(self):
        s = self.make()
        self.assertTrue(self.run_quiet(P.flash, s, self.v2, YES, block=504, readback=False))
        self.assertEcuHolds(self.v2)

    def test_status_and_backup_read_only(self):
        s = self.make()
        st = self.run_quiet(P.status, s)
        self.assertEqual(st["mode"], "app")
        pre = self.run_quiet(P.preflight, s)
        img, path = self.run_quiet(P.backup, s, pre)
        self.assertEqual(img, self.stock)
        self.assertTrue(path.with_suffix(".json").exists())
        self.assertEcuHolds(self.stock)
        self.assertNotIn("boot loader", " ".join(self.ecu.history))

    def test_rehearse_writes_nothing(self):
        s = self.make(faults=Faults(tx_noack_when=[block_frame(5, 3)], tx_lost_when=[block_frame(9, -1)]))
        res = self.run_quiet(P.rehearse, s, self.v2, blocks=40)
        self.assertEqual(res["refused_ok"], 38)       # both faulty blocks stop at the unacknowledged frame
        self.assertEqual(res["noack_blocks"], 2)
        self.assertEcuHolds(self.stock)
        self.assertNotIn("boot loader", " ".join(self.ecu.history))

    def test_s3_timeout_needs_keepalive(self):
        """Car, 2026-12-18: without a tester present the application drops security 5 s after $27 (01 60) and the
        backup failed at $23 070960 with NRC 33. The model reproduces that; the functional keepalive prevents it."""
        s = self.make()
        s.keepalive = lambda force=False: None
        self.link.sleep(20)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(lambda: P.backup(s, P.preflight(s)))
        self.assertIn("070960", str(cm.exception))
        s = Session(self.link, self.log)
        img, _ = self.run_quiet(lambda: P.backup(s, P.preflight(s)))
        self.assertEqual(img, self.stock)

    def test_rehearse_long_blocks_rejected_by_length(self):
        """Car, 2026-12-18: 261-byte requests get 7F 36 10 (application limit 255); they still prove arrival."""
        s = self.make()
        res = self.run_quiet(P.rehearse, s, self.v2, blocks=3, block=256)
        self.assertEqual(res["refused_ok"], 3)
        self.assertEcuHolds(self.stock)

    # --- refusals: nothing may change ------------------------------------------------------------------------------
    def test_engine_running_refused(self):
        s = self.make(engine_running=True)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash, s, self.v2, YES)
        self.assertFalse(cm.exception.stranded)
        self.assertEcuHolds(self.stock)

    def test_low_voltage_refused(self):
        s = self.make(volts=11.2)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash, s, self.v2, YES)
        self.assertFalse(cm.exception.stranded)
        self.assertEcuHolds(self.stock)

    def test_bad_crc_refused(self):
        bad = bytearray(self.v2)
        bad[0x2000] ^= 0x01
        s = self.make()
        with self.assertRaises(FlashError):
            self.run_quiet(P.flash, s, bytes(bad), YES)
        self.assertEcuHolds(self.stock)

    def test_wrong_id_refused(self):
        bad = bytearray(self.v2)
        for i in range(3):
            bad[0x10 + 16 * i + 9] = ord("9")       # "...0083..." -> "...0093...": another program family
        s = self.make()
        with self.assertRaises(FlashError):
            self.run_quiet(P.flash, s, bytes(bad), YES)
        self.assertEcuHolds(self.stock)

    def test_a5_refused_changes_nothing(self):
        s = self.make(a5_accepted=False)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash, s, self.v2, YES)
        self.assertFalse(cm.exception.stranded)
        self.assertEcuHolds(self.stock)

    def test_download_refused_before_erase_returns_to_app(self):
        """$34 refused in the boot loader: nothing erased, the tool resets the ECU back into its application."""
        s = self.make()
        orig = self.ecu._boot_34
        self.ecu._boot_34 = lambda tr, p: self.ecu._nrc(tr, 0x34, 0x31)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash, s, self.v2, YES)
        self.assertFalse(cm.exception.stranded)
        self.ecu._boot_34 = orig
        self.assertEcuHolds(self.stock)
        self.assertIn("boot loader (from application)", " ".join(self.ecu.history))

    # --- link faults during the download ---------------------------------------------------------------------------
    def _flash_with(self, faults, **kw):
        s = self.make(faults=faults)
        self.assertTrue(self.run_quiet(P.flash, s, self.v2, YES, readback=False, **kw))
        self.assertEcuHolds(self.v2)
        return s

    def test_noack_mid_block(self):
        self._flash_with(Faults(tx_noack_when=[block_frame(40, 10)]))
        self.assertNotIn("verify FAILED", " ".join(self.ecu.history))

    def test_noack_last_frame(self):
        """Last frame delivered, ack lost: the ECU answers 76, the block must not be sent twice."""
        self._flash_with(Faults(tx_noack_when=[block_frame(40, -1)]))
        self.assertEqual(sum("erased calibration" in h for h in self.ecu.history), 1)

    def test_lost_first_frame(self):
        self._flash_with(Faults(tx_lost_when=[block_frame(7, 0)]))
        self.assertEqual(sum("erased calibration" in h for h in self.ecu.history), 1)

    def test_lost_mid_frame(self):
        self._flash_with(Faults(tx_lost_when=[block_frame(100, 20)]))
        self.assertEqual(sum("erased calibration" in h for h in self.ecu.history), 1)

    def test_lost_last_frame(self):
        self._flash_with(Faults(tx_lost_when=[block_frame(200, -1)]))
        self.assertEqual(sum("erased calibration" in h for h in self.ecu.history), 1)

    def test_many_link_faults(self):
        f = Faults(tx_noack=set(range(1500, 12000, 997)), tx_lost=set(range(2100, 12000, 1499)))
        self._flash_with(f)

    def test_lost_reply_retries_through_boot_loader(self):
        """A complete block without an answer is ambiguous: abort, then the automatic retry from the boot loader."""
        n = {"k": 0}

        def drop(cid, d):
            if d[:2] == b"\x01\x76":
                n["k"] += 1
                return n["k"] == 60
            return False
        self._flash_with(Faults(rx_drop_when=[drop]))
        self.assertEqual(sum("erased calibration" in h for h in self.ecu.history), 2)

    def test_lost_security_reply(self):
        """The 67 02 answer is lost: the key is never sent twice (seed 00 00 shows it was accepted)."""
        n = {"k": 0}

        def drop(cid, d):
            if d[:3] == b"\x02\x67\x02":
                n["k"] += 1
                return n["k"] == 1
            return False
        self._flash_with(Faults(rx_drop_when=[drop]))

    # --- power cuts ------------------------------------------------------------------------------------------------
    def _cut_during_download(self, nth=3000):
        st = {"n": 0}

        def pred(cid, d, e):
            if e.mode == "boot" and getattr(e, "dl_active", False):
                st["n"] += 1
                return st["n"] == nth
            return False
        return pred

    def test_power_cut_download_auto_retry(self):
        self._flash_with(Faults(power_cut=[(self._cut_during_download(), 2.0)]))

    def test_power_cut_download_then_user_recover(self):
        s = self.make(faults=Faults(power_cut=[(self._cut_during_download(), 2.0)]))
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash, s, self.v2, YES, readback=False, auto_retry=False)
        self.assertTrue(cm.exception.stranded)
        self.assertEqual(self.ecu.mode, "boot")
        self.assertNotEqual(self.ecu.flash.cal_valid(), 1)
        # the user switches the ignition off and on, then runs `recover` with the backup (stock)
        self.ecu.power_off(self.link.now())
        self.ecu.power_on(self.link.now() + 5)
        self.link.sleep(5)
        s = Session(self.link, self.log)
        self.assertTrue(self.run_quiet(P.recover, s, self.stock, YES))
        self.assertEcuHolds(self.stock)

    def test_power_cut_twice_then_recover(self):
        f = Faults(power_cut=[(self._cut_during_download(2000), 2.0), (self._cut_during_download(5000), 2.0)])
        s = self.make(faults=f)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash, s, self.v2, YES, readback=False)
        self.assertTrue(cm.exception.stranded)
        s = Session(self.link, self.log)
        self.assertTrue(self.run_quiet(P.recover, s, self.v2, YES, readback=False))
        self.assertEcuHolds(self.v2)

    def test_power_cut_during_erase(self):
        f = Faults(power_cut_after=[(lambda cid, d, e: d[:7] == bytes.fromhex("06368007000002"), 0.7, 2.0)])
        self._flash_with(f)

    def test_power_cut_during_verify(self):
        f = Faults(power_cut_after=[(lambda cid, d, e: d[:7] == bytes.fromhex("06368007000005"), 0.3, 2.0)])
        self._flash_with(f)

    def test_lost_verify_reply(self):
        """The verify answer is lost: $A2 = 00 shows the marker was written; no second erase."""
        self._flash_with(Faults(rx_drop_when=[lambda cid, d: d[:2] == b"\x01\x76" and self.ecu.flash.cal_valid() == 1]))
        self.assertEqual(sum("erased calibration" in h for h in self.ecu.history), 1)

    def _old_verify(self, s):
        """The verify as it ran on the car on 2026-12-18: wait for the answer without keeping the session alive."""
        def old():
            s.tester_present()
            s.req(s.VERIFY, timeout=2.0, pending_timeout=20.0)
            st = s.programmed_state()
            if st != 0:
                s.fail(f"verify failed (programmed state {st})")
        s.verify = old

    def test_car_2026_12_18_then_finish(self):
        """Replays the car: the write completes, the verify is lost with the session, the automatic retry stops. Then
        `finish` verifies the data already in flash: no second erase, no second write."""
        s = self.make()
        self._old_verify(s)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash, s, self.v2, YES, auto_retry=False)
        self.assertTrue(cm.exception.stranded)
        self.assertEqual(self.ecu.flash.cal_valid(), 2)
        self.assertTrue(bytes(self.ecu.flash.cal[:CAL_LEN]) == self.v2)
        self.link.sleep(60)
        s = Session(self.link, self.log)
        self.assertTrue(self.run_quiet(P.finish, s, self.v2))
        self.assertEcuHolds(self.v2)
        self.assertEqual(sum("erased calibration" in h for h in self.ecu.history), 1)

    def test_finish_with_bad_data_refuses(self):
        s = self.make()
        self._old_verify(s)
        with self.assertRaises(FlashError):
            self.run_quiet(P.flash, s, self.v2, YES, auto_retry=False)
        self.ecu.flash.cal[0x3000] &= 0x00              # a byte the CRC covers
        s = Session(self.link, self.log)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.finish, s, self.v2)
        self.assertIn("NRC 31", str(cm.exception))
        self.assertNotEqual(self.ecu.flash.cal_valid(), 1)
        self.assertEqual(self.ecu.violations, [])

    def test_verify_if_tester_present_takes_over(self):
        """The other reading of 0x8A566: the functional $3E replaces the pending verify (and keeps reloading the session).
        Then the re-ask after the wait gets the answer. Also fine. (On the car the verify answered by itself.)"""
        s = self.make()
        orig = self.ecu.receive

        def receive(t, cid, d, orig=orig):
            orig(t, cid, d)
            if cid == 0x101 and self.ecu.mode == "boot" and self.ecu.pending:
                self.ecu.pending_sid = 0x3E
        self.ecu.receive = receive
        self.assertTrue(self.run_quiet(P.flash, s, self.v2, YES, readback=False))
        self.assertEcuHolds(self.v2)

    def test_slow_crc(self):
        """A CRC of 70 s (far slower than estimated) still ends with a written marker."""
        s = self.make(timing=Timing(crc=70.0))
        self.assertTrue(self.run_quiet(P.flash, s, self.v2, YES, readback=False))
        self.assertEcuHolds(self.v2)

    # --- recover in other states -----------------------------------------------------------------------------------
    def test_recover_when_nothing_is_wrong(self):
        s = self.make()
        self.assertFalse(self.run_quiet(P.recover, s, self.v2, YES))
        self.assertEcuHolds(self.stock)

    def test_recover_refuses_invalid_program(self):
        s = self.make()
        self.ecu.flash.program(0x90000, b"\x00\x00\x00\x00")
        self.ecu.power_on(0.0)
        with self.assertRaises(FlashError):
            self.run_quiet(P.recover, s, self.v2, YES)
        self.assertEqual(self.ecu.violations, [])
        self.assertTrue(bytes(self.ecu.flash.cal[:CAL_LEN]) == self.stock)

    def test_slow_boot_timing(self):
        """Slower ECU answers and a longer erase than modelled still work."""
        t = Timing(boot_resp=0.05, erase=8.0, crc=3.0, a5_enter=1.5)
        s = self.make(timing=t)
        self.assertTrue(self.run_quiet(P.flash, s, self.v2, YES, readback=False))
        self.assertEcuHolds(self.v2)


class ProgramFlashTest(unittest.TestCase):
    """Generic program + combined program/calibration flashing, recovery, and bench Route D tests."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self._bdir = P.BACKUP_DIR
        P.BACKUP_DIR = Path(self.tmp.name)
        from .image import SIMTEC_DIR, STOCK_PROGRAM, load_program
        self.prog_83 = load_program(STOCK_PROGRAM)
        self.prog_81 = load_program(SIMTEC_DIR / "sps/O758101C.BIN")
        self.cal_sa = load(STOCK_CAL)                       # Z16XER O75830
        self.cal_wa = load(SIMTEC_DIR / "sps/WA58300A.dr")  # Z18XER O75830
        self.cal_tm = load(SIMTEC_DIR / "sps/TM58103A.dr")  # Z18XER O75810
        self.out = io.StringIO()

    def tearDown(self):
        P.BACKUP_DIR = self._bdir
        self.tmp.cleanup()

    def make(self, faults=None, frame_time=0.008, **kw):
        kw.setdefault("allow_program", True)
        self.ecu = SimEcu(**kw)
        self.log = FrameLog(None, echo=False)
        self.link = SimLink(self.ecu, self.log, frame_time=frame_time, faults=faults)
        self.log.clock = self.link.now
        return Session(self.link, self.log)

    def run_quiet(self, fn, *a, **kw):
        with contextlib.redirect_stdout(self.out):
            return fn(*a, **kw)

    def test_program_image_checks_and_variants(self):
        from .image import cal_variant, check_pair, check_program, make_route_d_program, parse_variant, variant_pair
        self.assertEqual(check_program(self.prog_83), [])
        self.assertEqual(check_program(self.prog_81), [])
        self.assertEqual(cal_variant(self.cal_sa), 0x16)
        self.assertEqual(cal_variant(self.cal_wa), 0x18)
        self.assertEqual(cal_variant(self.cal_tm), 0x18)
        self.assertEqual(variant_pair(0x16), b"\x16\xe9")
        self.assertEqual(variant_pair(0x18), b"\x18\xe7")
        self.assertEqual(parse_variant("z16xer"), 0x16)
        self.assertEqual(parse_variant("18"), 0x18)
        self.assertEqual(check_pair(self.prog_83, self.cal_sa), [])
        self.assertEqual(check_pair(self.prog_83, self.cal_wa), [])
        self.assertEqual(check_pair(self.prog_81, self.cal_tm), [])
        # Mismatched family must be rejected
        self.assertTrue(check_pair(self.prog_83, self.cal_tm))
        self.assertTrue(check_pair(self.prog_81, self.cal_sa))
        # Route D patch works generically on both O758301C and O758101C (exactly 3 bytes changed: 1 table byte + 2 CRC bytes)
        for src in (self.prog_83, self.prog_81):
            rd = make_route_d_program(src)
            self.assertEqual(check_program(rd), [])
            diffs = [i for i in range(len(src)) if src[i] != rd[i]]
            self.assertEqual(len(diffs), 3)

    def test_upgrade_o7581_z18_to_o7583_z16(self):
        """Cross-version generic upgrade: starts on O758101C + TM58103A (Z18XER), flashes O758301C + SA58300A (Z16XER)."""
        s = self.make(prog=self.prog_81, cal=self.cal_tm)
        self.assertTrue(self.ecu.flash.variant_ok())
        self.assertEqual(bytes(self.ecu.flash.prog[0x110:0x112]), b"\x18\xe7")
        self.assertTrue(self.run_quiet(P.flash_program, s, self.prog_83, cal=self.cal_sa, confirm=YES,
                                       block=504, readback=False, readback_cal=True))
        f = self.ecu.flash
        self.assertEqual(self.ecu.violations, [])
        self.assertEqual(self.ecu.mode, "app", self.ecu.history)
        self.assertEqual(f.prog_valid(), 1)
        self.assertEqual(f.cal_valid(), 1)
        self.assertTrue(f.variant_ok())
        self.assertEqual(bytes(f.prog[0x110:0x112]), b"\x16\xe9")
        self.assertEqual(f.prog[0x4C], 0x00)
        self.assertEqual(bytes(f.cal[:CAL_LEN]), self.cal_sa)

    def test_refuses_cross_family_without_cal(self):
        """Switching from O758101C to O758301C without --cal must be rejected before erasing anything."""
        s = self.make(prog=self.prog_81, cal=self.cal_tm)
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash_program, s, self.prog_83, cal=None, confirm=YES)
        self.assertFalse(cm.exception.stranded)
        self.assertIn("--cal", str(cm.exception))
        self.assertNotIn("boot loader", " ".join(self.ecu.history))

    def test_same_family_program_only_preserves_variant(self):
        """Flashing a modified O758301C program without touching calibration auto-reads and rewrites 16 E9."""
        from .image import make_route_d_program
        rd = make_route_d_program(self.prog_83)
        s = self.make(prog=self.prog_83, cal=self.cal_sa)
        self.assertTrue(self.run_quiet(P.flash_program, s, rd, cal=None, confirm=YES, block=1024,
                                       readback=True, readback_cal=False))
        f = self.ecu.flash
        self.assertEqual(self.ecu.violations, [])
        self.assertEqual(self.ecu.mode, "app")
        self.assertEqual(f.prog_valid(), 1)
        self.assertTrue(f.variant_ok())
        self.assertTrue(f.route_d_enabled())
        self.assertEqual(bytes(f.prog[0x110:0x112]), b"\x16\xe9")

    def test_power_cut_mid_program_then_recover_program(self):
        """Power cut mid-program write leaves $A2 = 01; `recover-program` recovers cleanly from cold boot loader."""
        st = {"n": 0}

        def pred(cid, d, e):
            if e.mode == "boot" and getattr(e, "dl_active", False) and getattr(e, "f3bd", 0) == 2:
                st["n"] += 1
                return st["n"] == 2500
            return False

        s = self.make(prog=self.prog_81, cal=self.cal_tm, faults=Faults(power_cut=[(pred, 2.0)]))
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash_program, s, self.prog_83, cal=self.cal_sa, confirm=YES,
                           block=504, readback=False, readback_cal=False, auto_retry=False)
        self.assertTrue(cm.exception.stranded)
        self.link.sleep(3.0)
        self.assertEqual(self.ecu.mode, "boot")
        self.assertNotEqual(self.ecu.flash.prog_valid(), 1)
        # User runs recover-program after cycling ignition
        self.ecu.power_off(self.link.now())
        self.ecu.power_on(self.link.now() + 5)
        self.link.sleep(5)
        s = Session(self.link, self.log)
        self.assertTrue(self.run_quiet(P.recover_program, s, self.prog_83, cal=self.cal_sa, confirm=YES,
                                       block=504, readback=False, readback_cal=False))
        self.assertEqual(self.ecu.violations, [])
        self.assertEqual(self.ecu.mode, "app")
        self.assertEqual(self.ecu.flash.prog_valid(), 1)
        self.assertEqual(self.ecu.flash.cal_valid(), 1)
        self.assertTrue(self.ecu.flash.variant_ok())

    def test_finish_after_program_verify_dropped(self):
        """Program write succeeds, verify drops -> $A2 = 01 -> `finish --prog` verifies without re-erasing."""
        s = self.make(prog=self.prog_83, cal=self.cal_sa)
        def old_verify():
            s.tester_present()
            s.req(s.VERIFY, timeout=2.0, pending_timeout=20.0)
            if s.programmed_state() != 0:
                s.fail("verify lost")
        s.verify = old_verify
        with self.assertRaises(FlashError) as cm:
            self.run_quiet(P.flash_program, s, self.prog_83, cal=None, confirm=YES,
                           block=1024, auto_retry=False)
        self.assertTrue(cm.exception.stranded)
        self.assertEqual(self.ecu.flash.prog_valid(), 2)
        self.link.sleep(60)
        s = Session(self.link, self.log)
        self.assertTrue(self.run_quiet(P.finish, s, prog=self.prog_83, variant=0x16, readback=False))
        self.assertEqual(self.ecu.mode, "app")
        self.assertEqual(self.ecu.flash.prog_valid(), 1)
        self.assertTrue(self.ecu.flash.variant_ok())
        self.assertEqual(sum("erased PROGRAM" in h for h in self.ecu.history), 1)

    def test_boot_did_1f_refused_by_session(self):
        """Session.write_boot_did must unconditionally refuse DID 0x1F (boot sector 0x3D22)."""
        s = self.make()
        with self.assertRaises(FlashError):
            s.write_boot_did(0x1F, b"\xa8\xa8")
        self.assertEqual(self.ecu.violations, [])

    def test_bench_route_d_unlock_and_reset_end_to_end(self):
        """Full bench unlock simulation: locked O758101C donor -> Route D O758301C -> read Car Pass -> $AE 6E reset -> clean O758301C."""
        from .image import SIMTEC_DIR, make_route_d_program
        # Build a realistic 16 KB adaptation window from the forum dump (or synthetic valid slot if absent)
        forum = SIMTEC_DIR / "forum_z18_o7581/simtec75_512.bin"
        if not forum.exists():
            self.skipTest("forum dump not present")
        adapt = forum.read_bytes()[0x4000:0x8000]
        rd = make_route_d_program(self.prog_83)
        s = self.make(prog=self.prog_81, cal=self.cal_tm, adapt=adapt, immo_code="0887")
        # Before Route D: $23 on 0x084000 is refused (NRC 31)
        s.unlock()
        with self.assertRaises(FlashError):
            s.read_mem(0x084000, 16)
        # Step 1: flash Route D O758301C + SA58300A
        self.assertTrue(self.run_quiet(P.flash_program, s, rd, cal=self.cal_sa, confirm=YES,
                                       block=1024, readback=False, readback_cal=False))
        # Step 2: read adaptation window & decode donor Car Pass
        out_bin = Path(self.tmp.name) / "adapt.bin"
        info = self.run_quiet(P.bench_read_immo, s, out_path=out_bin)
        self.assertEqual(info["code"], "0887")
        self.assertEqual(out_bin.read_bytes(), adapt)
        # Step 3: reset immobiliser via $AE 6E (waits out lockout NRC A4)
        self.assertTrue(self.run_quiet(P.bench_reset_immo, s, info["code"], confirm=YES))
        self.assertTrue(self.ecu.immo_reset_done)
        # Step 4: flash clean stock O758301C -> 0x084000 is locked again
        self.assertTrue(self.run_quiet(P.flash_program, s, self.prog_83, cal=None, confirm=YES,
                                       block=1024, readback=False, readback_cal=False))
        self.assertFalse(self.ecu.flash.route_d_enabled())
        self.assertTrue(self.ecu.flash.variant_ok())
        self.assertEqual(self.ecu.violations, [])


if __name__ == "__main__":
    unittest.main()
