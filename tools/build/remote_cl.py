# remote_cl.py - the compiler worker player.py starts on a helper PC (Linux + Wine 11 + the SAME cl binaries as the main PC, 17/12).
#   python3 -u remote_cl.py ROOT WINEBIN PREFIX JOBS [MAXLOAD]      (stdin/stdout = JSON lines with player.py; nothing else talks to it)
# ROOT is the helper's mirror of the main PC's C: drive (the Wine prefix maps c: to it): the staged tree and the toolchain sit at the SAME absolute paths
# as on the main PC, so every command runs unchanged. First line from player.py: {"env": {...}, "md5": {path: md5}}: the toolchain files must match
# (else the worker answers {"ok": false} and player.py does not use this helper). Then one line per unit: {"id", "cmd", "files": {winpath: base64}} ->
# {"id", "rc", "out", "files": {winpath: base64}} (the object and the /sourceDependencies note). Runs at nice 19; MAXLOAD: no start while the 1-minute
# load is higher (shared machines).
import base64, concurrent.futures as F, hashlib, json, os, subprocess, sys, threading
ROOT, WINEBIN, PREFIX = (os.path.expanduser(a) for a in sys.argv[1:4]); JOBS = int(sys.argv[4]); MAXLOAD = float(sys.argv[5]) if len(sys.argv) > 5 else 0
def unix(w): return os.path.join(ROOT, w[3:].replace('\\', '/')) if w[1:3] in (':\\', ':/') and w[0].upper() == 'C' else w
out_lock = threading.Lock()
def say(d):
    with out_lock: sys.stdout.write(json.dumps(d) + '\n'); sys.stdout.flush()
first = json.loads(sys.stdin.readline())
bad = [p for p, m in first['md5'].items() if not os.path.exists(unix(p)) or hashlib.md5(open(unix(p), 'rb').read()).hexdigest() != m]
if MAXLOAD and os.getloadavg()[0] > MAXLOAD: bad.append('load %.0f > %.0f' % (os.getloadavg()[0], MAXLOAD))
say({'ok': not bad, 'why': bad[:5]})
if bad: sys.exit(0)
env = dict(os.environ, WINEPREFIX=PREFIX, WINEDEBUG='-all', PATH=WINEBIN + ':' + os.environ['PATH']); env.update(first['env'])
def one(job):
    for w, b in job['files'].items():
        p = unix(w); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(base64.b64decode(b))
    outs = [c[3:] for c in job['cmd'] if c[:3] == '/Fo'] + [job['cmd'][i + 1] for i, c in enumerate(job['cmd']) if c == '/sourceDependencies']
    for w in outs: os.makedirs(os.path.dirname(unix(w)), exist_ok=True)
    r = subprocess.run(['nice', '-n', '19', 'wine'] + job['cmd'], env=env, capture_output=True, cwd=unix(job['cwd']) if job.get('cwd') else ROOT)
    files = {w: base64.b64encode(open(unix(w), 'rb').read()).decode() for w in outs if os.path.exists(unix(w))} if not r.returncode else {}
    say({'id': job['id'], 'rc': r.returncode, 'out': (r.stdout + r.stderr).decode('latin1')[-1500:], 'files': files})
with F.ThreadPoolExecutor(JOBS) as pool:
    for line in sys.stdin:
        if line.strip(): pool.submit(one, json.loads(line))
