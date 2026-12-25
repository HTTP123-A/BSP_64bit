#!/usr/bin/env python3
"""ccwrap.py g++ FLAGS -c SRC -o OUT : a compiler wrapper with an object cache keyed on CONTENT (16.12 fault-sim agent 7; no ccache on the hosts).
build_judge.sh / cov_build.sh compile ~6,200 objects (+ 456 coverage copies, twice) into a NEW build directory for every build: 8.5 min of the 36-50 min gate, although ~85 % of
the sources are the same as in the last build. Here: key = md5(compiler line without -o + the source path + the source bytes); the entry lists the headers the compile read
(g++ -MD) with their md5; a hit = same key and every header still has the same md5 -> the cached object (and the compiler's stderr, which the uninit lint reads) is copied.
Miss = real compile (+ -MD), then stored. Cache: $CCW_DIR (default ~/bsp_ci/agents/faultsim/objcache). CCW_OFF=1 = plain compiler. Never deletes (prune by moving, see docs)."""
import sys, os, hashlib, json, subprocess, shutil, tempfile, time
a = sys.argv[1:]
if not os.environ.get('CCW_ON') or os.environ.get('CCW_OFF') or '-c' not in a or '-o' not in a: os.execvp(a[0], a)
C = os.environ.get('CCW_DIR') or os.path.expanduser('~/bsp_ci/agents/faultsim/objcache'); os.makedirs(C, exist_ok=True)
oi = a.index('-o'); out = a[oi + 1]; line = a[:oi] + a[oi + 2:]; ci = line.index('-c'); src = line[ci + 1]
md = lambda b: hashlib.md5(b).hexdigest()
T = os.path.expanduser('~/bsp_ci/agents/faultsim/tool')   # 25.12: the compiler's own /usr when it runs from a copy (toolbin.sh): its headers are not at /usr of this machine, so nothing was ever kept
def fmd(p):
    if p.startswith('/usr/') and os.path.exists(T + p): p = T + p
    try: return md(open(p, 'rb').read())
    except OSError: return None
try: key = md(('\0'.join(line)).encode() + b'\0' + open(src, 'rb').read())
except OSError: os.execvp(a[0], a)
mp = os.path.join(C, key + '.json'); ents = []
if os.path.exists(mp):
    try: ents = json.load(open(mp))
    except Exception: ents = []
for e in ents:
    if os.path.exists(os.path.join(C, e['obj'])) and all(fmd(p) == h for p, h in e['deps'].items()):
        shutil.copyfile(os.path.join(C, e['obj']), out)
        if e.get('err'): sys.stderr.write(open(os.path.join(C, e['err']), errors='replace').read())
        sys.exit(0)
d = tempfile.mkdtemp(prefix='ccw', dir=C); dep = os.path.join(d, 'x.d'); tmp = os.path.join(d, 'x.o')
r = subprocess.run(a[:oi] + ["-MD", "-MF", dep, "-MT", "x", "-o", tmp] + a[oi + 2:], stderr=subprocess.PIPE, text=True, errors="replace")
sys.stderr.write(r.stderr)
if r.returncode == 0 and os.path.exists(dep):
    txt = open(dep, errors='replace').read().replace('\\\n', ' '); toks = txt.split(':', 1)[1].split() if ':' in txt else []
    deps = {p: fmd(p) for p in dict.fromkeys(toks)}
    if None not in deps.values():
        oid = key + '_%d.o' % time.time_ns(); shutil.copyfile(tmp, os.path.join(C, oid)); shutil.copyfile(tmp, out); eid = None
        if r.stderr: eid = key + '_%d.err' % time.time_ns(); open(os.path.join(C, eid), 'w').write(r.stderr)
        ents = (ents + [{'obj': oid, 'deps': deps, 'err': eid}])[-6:]; json.dump(ents, open(mp + '.tmp%d' % os.getpid(), 'w')); os.replace(mp + '.tmp%d' % os.getpid(), mp)
    else: shutil.copyfile(tmp, out)
elif r.returncode == 0: shutil.copyfile(tmp, out)
shutil.rmtree(d, ignore_errors=True); sys.exit(r.returncode)
