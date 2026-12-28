"""python3 -m unittest tools.simtec_emu.test_replay"""
import unittest

from tools.calsim import engine
from tools.calsim.cases import Row
from tools.simtec_emu import replay


class FlywheelTest(unittest.TestCase):
    def test_cut_drops_faster_with_the_clutch_down(self):
        """High blip torque is gone within about 70 ms with the clutch down, and trails for 400 ms in gear."""
        rows = [Row(2500, 255, 20, 120, 100, 100, 0, 0)] * 25 + [Row(2500, 0, 20, 120, -20, -20, 0, 1)] * 20
        gear, neutral = (replay.flywheel(engine.load("v4"), rows, [100.0] * 25 + [-20.0] * 20, [100.0] * 45, 0.0, k) for k in (replay.CUT_ENTRY, replay.CUT_ENTRY_NEUTRAL))
        self.assertGreater(gear[35], 20)
        self.assertLessEqual(neutral[35], -15)

    def test_cut_engine_makes_no_torque(self):
        """The recorded cut flag outlasts the start of a press by a few rows; torque must not follow the request there."""
        rows = [Row(2000, 0, 20, 120, 0, 0, 0, 1)] * 20 + [Row(2000, 255, 20, 120, 0, 0, 0, 1)] * 5 + [Row(2000, 255, 20, 120, 0, 0, 0, 0)] * 60
        want = [-20.0] * 20 + [100.0] * 65
        y = replay.flywheel(engine.load("v4"), rows, want, want, 1.0)
        self.assertEqual(max(y[:25]), -20)
        self.assertLess(max(y[25:30]), -12)          # and the cylinders need a moment to fire again
        self.assertGreater(y[-1], 60)


if __name__ == "__main__":
    unittest.main()
