"""Plain-language pages: python3 -m unittest tools.simtec_mappack.test_explain"""
from __future__ import annotations

import json
import re
import shutil
import subprocess
import tempfile
import threading
import unittest
import urllib.error
import urllib.request
from http.server import ThreadingHTTPServer
from pathlib import Path

from . import definition, dtypes, explain, programs, server

D = definition.load()
STOCK = (definition.SPS / "SA58300A.dr").read_bytes()


class Texts(unittest.TestCase):
    def test_no_mistakes(self):
        self.assertEqual(explain.problems(D), [])

    def test_everything_we_changed_is_explained_with_a_reason(self):
        cov = explain.coverage(D)
        self.assertEqual(cov["changed_unexplained"], {})
        self.assertEqual(cov["no_reason"], [])

    def test_quotes_are_word_for_word(self):
        checked = 0
        for n in explain.notes():
            for q in n.get("quote", []):
                p = explain.ROOT / q["source"]
                if not p.is_file():
                    continue
                src = p.read_text()
                self.assertIn(q["said"], re.sub(r"\s+", " ", src), n["id"])
                checked += 1
        if not checked:
            self.skipTest("private drive transcripts / feedback.json not present in this checkout")

    def test_versions_do_not_belong_in_explanations(self):
        self.assertTrue(explain.VERSION_WORDS.search("since v6"))
        self.assertFalse(explain.VERSION_WORDS.search("above 7 km/h"))

    def test_programs_cover_all_patches_and_items_with_plain_english(self):
        ts = explain.topics()
        tids = {t["id"] for t in ts}
        sids = {f"{t['id']}/{s['id']}" for t in ts for s in t["setting"]}
        self.assertEqual(programs.problems(tids, sids), [])
        data = programs.load()
        vids = [v["id"] for v in data["versions"]]
        self.assertEqual(vids, ["stock", "p2", "p3"])
        self.assertGreaterEqual(len(data["features"]), 20)
        by_id = {f["id"]: f for f in data["features"]}
        # Live-decoded numbers from real companion calibrations match p2 vs p3
        p2_ls = {k["label"]: k["value"] for k in by_id["idle_support"]["by_prog"]["p2"]["knobs"]}
        p3_ls = {k["label"]: k["value"] for k in by_id["idle_support"]["by_prog"]["p3"]["knobs"]}
        self.assertEqual(p2_ls["Max slow help"], "20 Nm")
        self.assertEqual(p3_ls["Max slow help"], "18 Nm")
        self.assertEqual(by_id["air_lead"]["by_prog"]["p2"]["state"], "on")
        self.assertEqual(by_id["air_lead"]["by_prog"]["p3"]["state"], "off")
        self.assertEqual(by_id["vvt_cam_lead"]["by_prog"]["p3"]["state"], "off")
        # Every feature has a dedicated interactive visual in web/scenes_program.js and nitty-gritty detail
        psc_src = (server.WEB / "scenes_program.js").read_text()
        psc_ids = set(re.findall(r"^PSCENE\.(\w+)\s*=", psc_src, re.M))
        self.assertEqual(psc_ids, set(by_id))
        for fid, f in by_id.items():
            self.assertTrue(f.get("detail"), f"missing detail for {fid}")
        # /api/explain bundle includes programs
        b = explain.bundle()
        self.assertIn("programs", b)
        self.assertEqual(len(b["programs"]["features"]), len(data["features"]))


class Files(unittest.TestCase):
    def test_other_layout_is_refused(self):
        other = [p for p in definition.SPS.glob("T*.dr")]
        self.assertTrue(other)
        for p in other:
            with self.assertRaisesRegex(explain.BadFile, "laid out differently"):
                explain.read_calibration(p.read_bytes(), D)
        names = {e["file"] for e in explain.files(D)}
        self.assertFalse(names & {p.name for p in other})

    def test_not_a_calibration(self):
        with self.assertRaisesRegex(explain.BadFile, "not a calibration"):
            explain.read_calibration(b"hello", D)
        with self.assertRaises(explain.BadFile):
            explain.read_calibration(bytes(definition.CAL_LEN), D)

    def test_car_backup_with_marker_is_the_same_file(self):
        self.assertEqual(explain.read_calibration(STOCK + b"\x5a\xa5\x5a\xa5", D), STOCK)

    def test_one_entry_per_content_and_one_on_the_car(self):
        fs = explain.files(D)
        self.assertEqual(len(fs), len({e["sha"] for e in fs}))
        if explain.CHANGELOG.is_file():
            self.assertEqual(sum(e["on_car"] for e in fs), 1, "docs/APPLIED_MODIFICATIONS.md: active engine row not found")


class Questions(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.old, explain.QUESTIONS = explain.QUESTIONS, Path(self.tmp.name) / "questions.json"

    def tearDown(self):
        explain.QUESTIONS = self.old
        self.tmp.cleanup()

    def test_ask_and_remove(self):
        q = explain.ask("idle/target", "Idle speed", " why? ", "Factory", "v6")
        self.assertEqual(explain.questions()[0]["text"], "why?")
        self.assertTrue(explain.remove_question(q["id"]))
        self.assertFalse(explain.remove_question(q["id"]))
        self.assertEqual(explain.questions(), [])

    def test_server(self):
        srv = ThreadingHTTPServer(("127.0.0.1", 0), server.H)
        threading.Thread(target=srv.serve_forever, daemon=True).start()
        url = f"http://127.0.0.1:{srv.server_port}"

        def req(path, data=None, **h):
            try:
                with urllib.request.urlopen(urllib.request.Request(url + path, data, h)) as r:
                    return r.status, r.read()
            except urllib.error.HTTPError as e:
                with e:
                    return e.code, e.read()
        try:
            for p in [*server.STATIC, "/api/def", "/api/explain", "/api/files", "/api/bins"]:
                self.assertEqual(req(p)[0], 200, p)
            sha = json.loads(req("/api/load?name=x.dr", STOCK)[1])["sha"]
            self.assertEqual(req("/api/file?sha=" + sha[:12])[1], STOCK)
            self.assertEqual(req("/api/bin?name=sha:" + sha[:12])[1], STOCK)
            self.assertEqual(req("/api/file?sha=")[0], 404)
            bad = req("/api/load?name=TD.dr", next(definition.SPS.glob("T*.dr")).read_bytes())
            self.assertEqual(bad[0], 400)
            self.assertIn("laid out differently", json.loads(bad[1])["error"])
            body = json.dumps(dict(where="idle/target", title="Idle speed", text="x")).encode()
            self.assertEqual(req("/api/question", body, Origin="http://evil.example")[0], 403)
            self.assertEqual(explain.questions(), [])
            self.assertEqual(req("/api/question", body, Origin=url)[0], 200)
            self.assertEqual(len(explain.questions()), 1)
        finally:
            srv.shutdown()
            srv.server_close()
            explain.UPLOADS.clear()


class Page(unittest.TestCase):
    def test_every_value_has_a_place_and_every_file_is_served(self):
        done, placed = explain.explained(), [i for ps in explain.places().values() for p in ps for i in p["items"]]
        self.assertEqual(sorted([*placed, *done]), sorted(it["title"] for it in D["items"]))
        html = (server.WEB / "explain.html").read_text()
        for f in re.findall(r'(?:src|href)="(/[^"#]+)"', html):
            self.assertTrue((server.WEB / server.STATIC[f][0]).is_file(), f)

    def test_numbers_on_the_page(self):
        node = shutil.which("node")
        if not node:
            self.skipTest("node is not installed")

        def raw(ax):
            return dtypes.read(STOCK, ax["addr"] - definition.BASE, ax["dtype"], ax["n"]) if ax else None
        want = {it["id"]: [dtypes.read(STOCK, it["addr"] - definition.BASE, it["dtype"], it["rows"] * it["cols"]),
                           raw(it.get("row_axis")), raw(it.get("col_axis"))] for it in D["items"]}
        with tempfile.NamedTemporaryFile("w", suffix=".json") as f:
            json.dump(want, f)
            f.flush()
            r = subprocess.run([node, Path(__file__).with_name("test_calc.js"), definition.DEF_PATH,
                                definition.SPS / "SA58300A.dr", f.name], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)

    def test_ramp_drawing_matches_our_model_of_the_ecu(self):
        """web/calc.js ramp() against tools/drivelog/powertrain.py Ramp (0d1538), a press or a lift at t = 0."""
        node = shutil.which("node")
        if not node:
            self.skipTest("node is not installed")
        try:
            from tools.calsim import engine
            from tools.drivelog.powertrain import Ramp
        except ImportError:
            self.skipTest("tools.calsim / tools.drivelog not present in standalone checkout")
        custom = definition.SIMTEC / "custom/out"
        for name, path, sport in (("stock", definition.SPS / "SA58300A.dr", False),
                                  ("v5", custom / "SA58300A_custom_v5.dr", True),
                                  ("v8", custom / "SA58300A_custom_v8.dr", False)):
            cal = engine.load(name, sport)
            cases = [dict(gear=g, rpm=r, pedal=p, sport=sport, loss=18, max=118, **{"from": f, "ask": a})
                     for g in (0, 1, 2, 5) for r in (1024, 1504, 2016) for p, f, a in ((10, -18, 20), (40, -12, 70), (90, 5, 118), (0, 20, -18), (0, 80, -18), (5, 110, 12))]
            with tempfile.NamedTemporaryFile("w", suffix=".json") as f:
                json.dump(cases, f)
                f.flush()
                out = subprocess.run([node, Path(__file__).with_name("test_ramp.js"), definition.DEF_PATH, path, f.name],
                                     capture_output=True, text=True, check=True).stdout
            for c, got in zip(cases, json.loads(out)):
                r = Ramp(cal.ramps, c["from"])
                want = [r.step(c["ask"], c["rpm"], c["pedal"] * 2.55, c["gear"], c["loss"], c["max"]) for _ in got[1:]]
                for i, (a, b) in enumerate(zip(got[1:], want)):
                    self.assertAlmostEqual(a, b, delta=1.0, msg=f"{name} {c} pass {i + 1}")


if __name__ == "__main__":
    unittest.main()
