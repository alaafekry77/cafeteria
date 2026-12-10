"""Tiny launcher: compiles the C++ engine (if needed), starts it, and serves the web UI.
Usage:  python server.py [port]      then open http://localhost:8000
Hosting: set PORT (and HOST=0.0.0.0) as environment variables; the browser is only opened for local runs.
"""
import http.server, os, shutil, subprocess, sys, threading, webbrowser

ROOT = os.path.dirname(os.path.abspath(__file__))
EXE = os.path.join(ROOT, "build", "engine" + (".exe" if os.name == "nt" else ""))
PORT = int(sys.argv[1]) if len(sys.argv) > 1 else int(os.environ.get("PORT", 8000))
HOST = os.environ.get("HOST", "127.0.0.1")
LOCAL = HOST in ("127.0.0.1", "localhost")


def build_engine():
    if os.path.exists(EXE):
        return
    if not shutil.which("g++"):
        sys.exit("g++ not found. Install a C++ compiler (g++ / MinGW) and run again.")
    os.makedirs(os.path.dirname(EXE), exist_ok=True)
    print("Compiling C++ engine ...")
    subprocess.check_call(["g++", "-std=c++17", "-O2", os.path.join(ROOT, "engine", "main.cpp"), "-o", EXE])


class Engine:
    """Keeps ONE engine process alive so the orders/state live inside the C++ program."""
    def __init__(self):
        self.proc = subprocess.Popen([EXE], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, bufsize=1)
        self.lock = threading.Lock()

    def ask(self, command):
        command = command.replace("\n", " ").replace("\r", " ")
        with self.lock:
            self.proc.stdin.write(command + "\n")
            self.proc.stdin.flush()
            return self.proc.stdout.readline().strip()


class Handler(http.server.BaseHTTPRequestHandler):
    engine = None

    def _send(self, code, body, ctype):
        data = body if isinstance(body, bytes) else body.encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path in ("/", "/index.html"):
            with open(os.path.join(ROOT, "ui", "index.html"), encoding="utf-8") as f:
                self._send(200, f.read(), "text/html; charset=utf-8")
        elif self.path.startswith("/assets/"):
            name = os.path.basename(self.path.split("?")[0])
            ctype = {"png": "image/png", "jpg": "image/jpeg", "svg": "image/svg+xml"}.get(name.rsplit(".", 1)[-1].lower())
            path = os.path.join(ROOT, "ui", "assets", name)
            if ctype and os.path.isfile(path):
                with open(path, "rb") as f:
                    self._send(200, f.read(), ctype)
            else:
                self._send(404, "not found", "text/plain")
        else:
            self._send(404, "not found", "text/plain")

    def do_POST(self):
        if self.path != "/api":
            return self._send(404, "not found", "text/plain")
        length = int(self.headers.get("Content-Length", 0))
        command = self.rfile.read(length).decode("utf-8")
        self._send(200, Handler.engine.ask(command), "application/json")

    def log_message(self, *args):
        pass


if __name__ == "__main__":
    build_engine()
    Handler.engine = Engine()
    server = http.server.ThreadingHTTPServer((HOST, PORT), Handler)
    url = f"http://localhost:{PORT}"
    print(f"Campus Cafeteria running at {url}  (Ctrl+C to stop)", flush=True)
    if LOCAL:
        threading.Timer(0.8, lambda: webbrowser.open(url)).start()
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
