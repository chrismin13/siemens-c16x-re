"""Shared loading for the v5 design study (see ../DESIGN_v5.md). Decoded drives are cached in the temp folder."""
import pickle
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO))
from tools.drivelog.signals import Signals  # noqa: E402

S = Path(tempfile.gettempdir()) / "ehuconnect_v5_study"
S.mkdir(exist_ok=True)
R = REPO / "traces/drives"
SES = ["2026-12-18_2012_stock", "2026-12-18_2303_v2-2", "2026-12-18_2330_v2", "2026-12-19_0059_v2", "2026-12-19_1725_v2",
       "2026-12-19_1842_v2", "2026-12-20_1923_v2", "2026-12-20_2052_v2", "2026-12-21_0151_v3", "2026-12-21_1954_v3"]


def load(n):
    f = S / (n + ".pkl")
    if f.exists():
        with f.open("rb") as h:
            return pickle.load(h)
    s = Signals.load(R / n / "ecu.log")
    with f.open("wb") as h:
        pickle.dump(s, h)
    return s
