"""Browser pages for the Simtec 75 calibrations.

    python3 -m tools.simtec_mappack serve [--port 8770] [--phone]   ->  http://127.0.0.1:8770

/          plain-language pages (explain.py, web/explain.*): what each part does, what differs between two files
/details   the map viewer/editor (web/index.html), the Linux alternative to TunerPro

Read-only towards the repo: edits live in the browser until you ask for a review (item diff + safety checks +
build.py stubs) or download a checksum-fixed copy. Nothing is ever sent to the car from here.
"""
from __future__ import annotations

import base64
import gzip
import json
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

from . import definition, diff, explain

WEB = Path(__file__).resolve().parent / "web"
ROOT = definition.ROOT
SIMTEC = definition.SIMTEC
STATIC = {"/": ("explain.html", "text/html"), "/explain.css": ("explain.css", "text/css"),
          **{f"/{n}.js": (f"{n}.js", "text/javascript") for n in ("calc", "charts", "scenes", "scenes_drive", "scenes_engine", "scenes_around", "scenes_program", "explain")},
          "/details": ("index.html", "text/html")}
IMAGES = {".webp": "image/webp", ".png": "image/png", ".jpg": "image/jpeg"}
MAX_BODY = 1 << 20
_DEF_BYTES_CACHE: tuple[int, bytes, bytes] | None = None


def _def_bytes() -> tuple[bytes, bytes]:
    """Cached (raw, gzip) bytes for definition.json so mobile clients don't wait on re-compression."""
    global _DEF_BYTES_CACHE
    mt = definition.DEF_PATH.stat().st_mtime_ns
    if _DEF_BYTES_CACHE and _DEF_BYTES_CACHE[0] == mt:
        return _DEF_BYTES_CACHE[1], _DEF_BYTES_CACHE[2]
    raw = definition.DEF_PATH.read_bytes()
    gz = gzip.compress(raw, 5)
    _DEF_BYTES_CACHE = (mt, raw, gz)
    return raw, gz


class _Server(ThreadingHTTPServer):
    request_queue_size = 64
    daemon_threads = True


def bin_sources() -> dict[str, Path]:
    out = {}
    for k, f in definition.VARIANTS.items():
        out[f"{k} {f} (SPS{', this car stock' if k == 'SA' else ', Z18XER' if k == 'WA' else ''})"] = definition.SPS / f
    for p in sorted((SIMTEC / "custom/out").glob("*.dr")):
        out[f"custom {p.name}"] = p
    for p in sorted((SIMTEC / "backups").glob("*_cal.bin")):
        out[f"backup {p.name[:17]} (car read)"] = p
    return out


def bin_data(name: str) -> bytes | None:
    """A calibration by its name in the details view, or `sha:<start>` for one opened on the front page."""
    if name.startswith("sha:"):
        return explain.file_bytes(name[4:])
    src = bin_sources().get(name)
    return diff.load_bin(src) if src else None


class H(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, *a):
        pass

    def _send(self, code, body: bytes, ctype="application/json", extra=None, pre_gz: bytes | None = None):
        if pre_gz is not None and "gzip" in self.headers.get("Accept-Encoding", ""):
            body = pre_gz
            extra = {**(extra or {}), "Content-Encoding": "gzip"}
        elif len(body) > 50_000 and "gzip" in self.headers.get("Accept-Encoding", ""):
            body = gzip.compress(body, 5)
            extra = {**(extra or {}), "Content-Encoding": "gzip"}
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        for k, v in (extra or {}).items():
            self.send_header(k, v)
        self.end_headers()
        self.wfile.write(body)

    def _json(self, obj, code=200):
        self._send(code, json.dumps(obj).encode())

    def do_GET(self):
        u = urlparse(self.path)
        q = parse_qs(u.query)
        if u.path in STATIC:
            f, ctype = STATIC[u.path]
            return self._send(200, (WEB / f).read_bytes(), ctype + "; charset=utf-8")
        if u.path.startswith("/img/"):
            f = explain.DIR / "img" / Path(u.path).name
            if f.suffix not in IMAGES or not f.is_file():
                return self._json({"error": "no such picture"}, 404)
            return self._send(200, f.read_bytes(), IMAGES[f.suffix])
        if u.path == "/api/def":
            raw, gz = _def_bytes()
            return self._send(200, raw, pre_gz=gz)
        if u.path == "/api/explain":
            try:
                return self._json(explain.bundle())
            except ValueError as e:  # a typing mistake in a text file: say which, the page shows it
                return self._json({"error": str(e)}, 500)
        if u.path == "/api/files":
            return self._json(explain.public(explain.files()))
        if u.path == "/api/file":
            data = explain.file_bytes(q.get("sha", [""])[0])
            return self._send(200, data, "application/octet-stream") if data else self._json({"error": "unknown file"}, 404)
        if u.path == "/api/bins":
            up = [f"sha:{e['sha'][:12]}" for e in explain.files() if e["group"] == "loaded"]
            return self._json(list(bin_sources()) + up)
        if u.path == "/api/bin":
            data = bin_data(q.get("name", [""])[0])
            return self._send(200, data, "application/octet-stream") if data else self._json({"error": "unknown bin"}, 404)
        return self._json({"error": "not found"}, 404)

    def _body(self) -> bytes | None:
        """The request body, or None after an error reply. Other web pages must not be able to post here."""
        origin = self.headers.get("Origin")
        if origin and urlparse(origin).netloc != self.headers.get("Host"):
            self._json({"error": "request from another page"}, 403)
            return None
        try:
            n = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            n = -1
        if not 0 <= n <= MAX_BODY:
            self.close_connection = True
            self._json({"error": "The file is too big for a calibration."}, 413)
            return None
        return self.rfile.read(n)

    def do_POST(self):
        u = urlparse(self.path)
        body = self._body()
        if body is None:
            return None
        if u.path == "/api/load":
            try:
                return self._json(explain.upload(parse_qs(u.query).get("name", ["file"])[0], body))
            except explain.BadFile as e:
                return self._json({"error": str(e)}, 400)
        try:
            req = json.loads(body or b"{}")
            if not isinstance(req, dict):
                raise ValueError
        except ValueError:
            return self._json({"error": "bad request"}, 400)
        if u.path == "/api/question":
            if req.get("remove") is not None:
                return self._json({"ok": explain.remove_question(req["remove"])})
            return self._json(explain.ask(*(req.get(k) or "" for k in ("where", "title", "text", "a", "b"))))
        a = bin_data(str(req.get("base", "")))
        if not a:
            return self._json({"error": "unknown base bin"}, 400)
        b = base64.b64decode(req.get("data", ""))
        if len(b) != definition.CAL_LEN:
            return self._json({"error": "bad length"}, 400)
        if u.path == "/api/review":
            rep = diff.diff(a, b)
            fixed = diff.fix(b)
            return self._json(dict(report=rep, markdown=diff.markdown(rep, str(req["base"]), "edited"),
                                   stubs=diff.stubs(rep, b), check_before_fix=diff.check(b),
                                   check_after_fix=diff.check(fixed)))
        if u.path == "/api/fixed":
            fixed = diff.fix(b)
            return self._send(200, fixed, "application/octet-stream",
                              {"Content-Disposition": 'attachment; filename="edited_checksum_fixed.dr"'})
        return self._json({"error": "not found"}, 404)


def serve(host="127.0.0.1", port=8770, phone=False):
    srv = _Server(("0.0.0.0" if phone else host, port), H)
    print(f"Simtec 75 calibration pages: http://localhost:{port}  (Ctrl+C to stop)")
    if phone:
        from tools.ecudash.server import lan_urls
        print("On the phone, in the same Wi-Fi or hotspot (anyone in that network can open it):")
        print("\n".join(f"  {x}" for x in lan_urls(port)[1:]) or "  no network found")
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
