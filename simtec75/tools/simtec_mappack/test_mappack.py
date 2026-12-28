"""Tests for the Simtec 75 map pack: python3 -m unittest tools.simtec_mappack.test_mappack"""
from __future__ import annotations

import struct
import unittest

try:
    from tools import simtec_maps
except ImportError:
    from simtec75.tools import simtec_maps

from . import definition, diff, xdf

D = definition.build()
SA = (definition.SPS / "SA58300A.dr").read_bytes()
PROG = (definition.SPS / "O758301C.BIN").read_bytes()
V2 = (definition.SIMTEC / "custom/out/SA58300A_custom_v2.dr").read_bytes()


def far_at(addr):
    off, page = struct.unpack_from("<HH", PROG, addr - 0x90010)
    return page * 0x4000 + (off & 0x3FFF)


class Layout(unittest.TestCase):
    def test_ids_and_titles_unique(self):
        self.assertEqual(len({i["id"] for i in D["items"]}), len(D["items"]))
        self.assertEqual(len({i["title"] for i in D["items"]}), len(D["items"]))

    def test_items_do_not_overlap(self):
        last = None
        for it in sorted(D["items"], key=lambda i: i["addr"]):
            if last and it["addr"] <= last["end"]:
                # same address read with two widths (u8 and u16 scalar) is allowed
                self.assertTrue(it["kind"] == last["kind"] == "scalar" and it["addr"] == last["addr"],
                                f"{last['title']} overlaps {it['title']}")
            last = it if not last or it["end"] > last["end"] else last

    def test_descriptor_maps_match_program_pointers(self):
        """Independent of cal_map.tsv: the descriptor in the program points at the data and the axes we use."""
        n = 0
        for it in D["items"]:
            ds = it["descriptor"]
            if it["kind"] not in ("map1d", "map2d") or not ds or "," in ds or not ds.startswith("9"):
                continue
            d = int(ds, 16)
            self.assertEqual(far_at(d), it["addr"], it["title"])
            if it["kind"] == "map2d":
                self.assertEqual(far_at(d + 4), it["row_axis"]["count_addr"], it["title"])
                self.assertEqual(far_at(d + 8), it["col_axis"]["count_addr"], it["title"])
            else:
                self.assertEqual(far_at(d + 4), it["col_axis"]["count_addr"], it["title"])
            n += 1
        self.assertGreater(n, 300)

    def test_a_start_up_constant_never_replaces_the_signal(self):
        for title, axis in (("m_idle_target_base", "col_axis"), ("m_fc_exit_rpm32", "row_axis")):
            self.assertEqual(next(i for i in D["items"] if i["title"] == title)[axis]["input"], "0xcb55")

    def test_axis_counts_and_sizes(self):
        for it in D["items"]:
            for key in ("row_axis", "col_axis"):
                ax = it.get(key)
                if ax:
                    cnt = SA[ax["count_addr"] - 0x70000] if ax["dtype"] == "u8" else \
                        struct.unpack_from("<H", SA, ax["count_addr"] - 0x70000)[0]
                    self.assertEqual(cnt, ax["n"], it["title"])
            if it["kind"] in ("map1d", "map2d") and not any(f.startswith("size-mismatch") for f in it["flags"]):
                self.assertEqual(it["rows"] * it["cols"] * (2 if it["dtype"].endswith("16") else 1), it["size"], it["title"])

    def test_pedal_map_values_match_simtec_maps(self):
        it = next(i for i in D["items"] if i.get("name") == "m_ped_man_sport_moving")
        _, xa, ya, data = simtec_maps.load("w2", 0x92220)
        self.assertEqual(diff._axis(SA, it["row_axis"]), xa)
        self.assertEqual(diff._axis(SA, it["col_axis"]), ya)
        cells = diff._cells(SA, it)
        self.assertEqual([cells[r * it["cols"]:(r + 1) * it["cols"]] for r in range(it["rows"])], data)
        self.assertEqual(it["col_axis"]["unit"], "%")
        self.assertEqual(it["row_axis"]["unit"], "rpm")

    def test_known_axis_inputs(self):
        it = next(i for i in D["items"] if i.get("name") == "m_idle_pd_gear")
        self.assertIn("gear-axis", it["flags"])
        rpm32 = [ax for i in D["items"] for ax in (i.get("row_axis"), i.get("col_axis")) if ax and ax["input"] == "0xcada"]
        self.assertTrue(rpm32 and all(ax["eq"] == "X*32" for ax in rpm32))

    def test_tables_without_a_descriptor_have_the_shape_the_code_reads(self):
        by = {i["id"]: i for i in D["items"]}
        flow = by["71d3c"]
        self.assertEqual((flow["kind"], flow["dtype"], flow["rows"], flow["cols"]), ("array", "u16", 1, 4))
        self.assertEqual(diff._cells(SA, flow), [6210, 5715, 5217, 4969])
        for i, target in (("74b24", "0xd63c"), ("74b48", "0xd508")):
            it = by[i]
            self.assertEqual((it["kind"], it["dtype"], it["rows"], it["cols"]), ("map2d", "u8", 6, 6))
            self.assertEqual((it["row_axis"]["input"], it["col_axis"]["input"]), ("0xcb19", target))

    def test_halved_cam_differences_are_0_75_degrees_per_count(self):
        for n in ("c_cam_drift_stab_half", "c_cam_readapt_abort_half", "c_cam_err_deadband"):
            self.assertEqual(next(i for i in D["items"] if i["title"] == n)["eq"], "X*0.75", n)

    def test_level3_ranges_flagged(self):
        for r in D["level3"]:
            hit = [i for i in D["items"] if i["addr"] <= r["hi"] and r["lo"] <= i["end"]]
            for i in hit:
                self.assertIn("level3-qa", i["flags"], i["title"])


class Xdf(unittest.TestCase):
    def test_roundtrip_layout(self):
        import tempfile
        from pathlib import Path
        p = Path(tempfile.mkdtemp()) / "t.xdf"
        xdf.write(D, p)
        r = xdf.read(p)
        for it in D["items"]:
            title = xdf.title(it)
            x = r[title]
            if it["kind"] == "scalar":
                self.assertEqual(x["emb"]["addr"], it["addr"] - 0x70000)
                self.assertEqual(xdf.values(SA, x["emb"], 1), diff._cells(SA, it), title)
                continue
            z = x["z"]["emb"]
            self.assertEqual((z["addr"], z["rows"], z["cols"], z["bits"]),
                             (it["addr"] - 0x70000, it["rows"], it["cols"], 16 if it["dtype"].endswith("16") else 8))
            self.assertEqual(xdf.values(SA, z), diff._cells(SA, it))
            for axid, key in (("x", "col_axis"), ("y", "row_axis")):
                ax = it.get(key)
                if ax:
                    self.assertEqual(xdf.values(SA, x[axid]["emb"], x[axid]["n"]), diff._axis(SA, ax), title)
                    self.assertEqual(x[axid]["eq"], ax["eq"])


class Names(unittest.TestCase):
    def test_names_unique(self):
        import collections
        c = collections.Counter(it["name"] for it in D["items"] if it.get("name"))
        self.assertEqual([n for n, k in c.items() if k > 1], [])


class Clarity(unittest.TestCase):
    def test_markers(self):
        self.assertEqual(definition.split_comment("CORRECTS c_x in 09_a.tsv: gain (4); inferred: the unit; unknown: who resets it"),
                         ("gain (4)", ["Not known: who resets it", "Not proven: the unit"], False))
        self.assertEqual(definition.split_comment("[unused] padding"), ("padding", [], True))

    def test_whatever_is_not_known_says_what_is_missing(self):
        for it in D["items"]:
            self.assertIn(it["clarity"], definition.CLARITY)
            self.assertEqual(bool(it["open"]), it["clarity"] in ("partly", "unclear"), it["title"])

    def test_xdf_descriptions_fit_tunerpro(self):
        for it in D["items"]:
            text = xdf.ascii(xdf.describe(it))
            self.assertLessEqual(len(text), xdf.DESC_MAX, xdf.title(it))
            if "level3-qa" in it["flags"]:
                self.assertIn("DO NOT EDIT", text)

    def test_unclear_items_are_marked_in_the_xdf(self):
        for it in D["items"]:
            tag = xdf.CLARITY_TAGS.get(it["clarity"])
            self.assertEqual(any(f"[{t}]" in xdf.title(it) for t in xdf.CLARITY_TAGS.values()), bool(tag), it["title"])
            self.assertTrue(xdf.describe(it).startswith(definition.CLARITY[it["clarity"]]))


class Signed(unittest.TestCase):
    def test_signed_tag(self):
        it = next(i for i in D["items"] if i.get("name") == "c_antijerk_filt_a1")
        self.assertEqual(it["dtype"], "s16")
        self.assertEqual(diff._cells(SA, it), [-30540])
        lo = next(i for i in D["items"] if i.get("name") == "c_antijerk_err_min")
        self.assertEqual(diff._cells(SA, lo), [-150])

    def test_signed_stub_is_raw(self):
        b = bytearray(SA)
        b[0x0904:0x0906] = (-30000).to_bytes(2, "little", signed=True)
        st = diff.stubs(diff.diff(SA, bytes(b), D), bytes(b), D)
        self.assertTrue(any("0x70904, 35536" in s and "set_u16" in s for s in st), st)


class Diff(unittest.TestCase):
    def test_identical(self):
        rep = diff.diff(SA, SA, D)
        self.assertEqual((rep["bytes"], rep["items"], rep["errors"]), (0, [], []))

    def test_v2_has_no_errors_and_names_everything(self):
        rep = diff.diff(SA, V2, D)
        self.assertEqual(rep["errors"], [])
        self.assertFalse([w for w in rep["warnings"] if "outside every known item" in w])
        self.assertTrue(any("m_fc_reentry_steps" in w and "Z18XER" in w for w in rep["warnings"]))

    def test_level3_edit_is_an_error(self):
        b = bytearray(SA)
        b[0x75A80 - 0x70000] ^= 1
        rep = diff.diff(SA, bytes(b), D)
        self.assertTrue(any("Level-3" in e for e in rep["errors"]))

    def test_falling_axis_is_an_error(self):
        it = next(i for i in D["items"] if i.get("name") == "m_ped_man_moving")
        ax = it["row_axis"]
        b = bytearray(SA)
        struct.pack_into("<H", b, ax["addr"] + 2 - 0x70000, 65000)  # second rpm point above the third
        rep = diff.diff(SA, bytes(b), D)
        self.assertTrue(any("no longer rising" in e for e in rep["errors"]))
        self.assertTrue(any("shared with" in w for w in rep["warnings"]))

    def test_check_and_fix(self):
        b = bytearray(SA)
        b[0x7AD10 - 0x70000] ^= 0x55
        self.assertTrue(diff.check(bytes(b)))
        self.assertEqual(diff.check(diff.fix(bytes(b))), [])

    def test_stubs(self):
        rep = diff.diff(SA, V2, D)
        st = diff.stubs(rep, V2, D)
        self.assertTrue(any("m_ped_man_moving" in s and "set_u16_array" in s for s in st))


if __name__ == "__main__":
    unittest.main()
