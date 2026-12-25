# remote_cl.py - the compiler worker player.py starts on a helper PC (Linux + Wine 11 + the SAME cl binaries as the main PC, 17/12).
#   python3 -u remote_cl.py ROOT WINEBIN PREFIX JOBS [MAXLOAD [SHM [SHM_CAP_GB]]]   (stdin/stdout = JSON lines with player.py; nothing else talks to it)
# SHM (18/12): the mirror (sources only), the toolchain and the Wine prefix are copied to this RAM folder for the build and the sources synced back to
# ROOT at the end; the RAM copy is removed. Not done (build runs from ROOT) when our /dev/shm use would pass SHM_CAP_GB or a game run uses /dev/shm.
# One build at a time per helper (lock file next to this script): a second player.py gets {"ok": false} and compiles at home.
# ROOT is the helper's mirror of the main PC's C: drive (the Wine prefix maps c: to it): the staged tree and the toolchain sit at the SAME absolute paths
# as on the main PC, so every command runs unchanged and every object is byte-identical to main's (proof 17/12: 3,118/3,118 module objects).
# Protocol:
#   player.py -> {"env": {INCLUDE, LIB}, "md5": {toolchain path: md5}, "host": <main's computer name>, "tree": {C: path: sha1}}
#   worker    -> {"need": [paths missing here or with another sha1]}        (or {"ok": false, "why": [...]} when the toolchain differs)
#   player.py -> {"tar": base64 of a .tar.gz with those files, names = path below C:}   (only when "need" is not empty)
#   worker    -> {"ok": true/false, "why": [...], "sent": n}  (the tree is checked again after unpacking, the Wine computer name too)
#   then one line per unit: {"id", "cmd", "cwd", "files": {winpath: base64}} -> {"id", "rc", "out", "files": {winpath: base64}} (object + /sourceDependencies note)
# The computer name: MSVC hashes anonymous-namespace names (?A0x...) from GetComputerNameW. A small LD_PRELOAD library (built here from FAKEHOST_C on
# first use) makes gethostname/uname answer main's name, and the Wine server is restarted under it (the server fixes the name when it starts).
# The name is never written to a file: it comes in the first line and lives in this process's environment only.
# Runs at nice 19 + SCHED_IDLE; MAXLOAD: no start while the 1-minute load is higher (shared machines).
import base64, concurrent.futures as F, hashlib, io, json, os, subprocess, sys, tarfile, threading, time
ROOT, WINEBIN, PREFIX = (os.path.expanduser(a) for a in sys.argv[1:4]); JOBS = int(sys.argv[4]); MAXLOAD = float(sys.argv[5]) if len(sys.argv) > 5 else 0
SHM = sys.argv[6] if len(sys.argv) > 6 and sys.argv[6] not in ('', '-') else None; SHM_CAP = float(sys.argv[7]) if len(sys.argv) > 7 else 6.0
DISK_ROOT, DISK_PREFIX = ROOT, PREFIX
import atexit, fcntl, shutil, signal
HERE = os.path.dirname(os.path.abspath(__file__))
FAKEHOST_C = r'''
#include <string.h>
#include <stdlib.h>
#include <sys/utsname.h>
static const char *h(void) { const char *x = getenv("FAKE_HOST"); return x && *x ? x : "localhost"; }
int gethostname(char *n, size_t l) { strncpy(n, h(), l); return 0; }
int uname(struct utsname *u) { memset(u, 0, sizeof *u); strcpy(u->sysname, "Linux"); strncpy(u->nodename, h(), sizeof u->nodename - 1);
    strcpy(u->release, "6.8.0"); strcpy(u->version, "#1"); strcpy(u->machine, "x86_64"); return 0; }
'''
try: os.sched_setscheduler(0, os.SCHED_IDLE, os.sched_param(0))
except (AttributeError, OSError): pass
def unix(w): return os.path.join(ROOT, w[3:].replace('\\', '/')) if w[1:3] in (':\\', ':/') and w[0].upper() == 'C' else w
_ci = {}
def ci(p):
    """the file as Windows (and Wine) would open it: path components matched without case (HostX64 vs Hostx64)"""
    if os.path.exists(p): return p
    if p in _ci: return _ci[p]
    d, f = os.path.split(p); d = ci(d) if d and d != p else d
    try: m = next((x for x in os.listdir(d) if x.lower() == f.lower()), f)
    except OSError: m = f
    _ci[p] = os.path.join(d, m); return _ci[p]
def sha1(p):
    try: return hashlib.sha1(open(ci(p), 'rb').read()).hexdigest()
    except OSError: return None
out_lock = threading.Lock()
def say(d):
    with out_lock: sys.stdout.write(json.dumps(d) + '\n'); sys.stdout.flush()
try: first = json.loads(sys.stdin.readline() or '{}')
except ValueError: first = {}
if 'tree' not in first or 'host' not in first:          # 18/12: an old player.py (before the tree delta) or not a player at all
    say({'ok': False, 'why': ['old or unknown player.py protocol (merge main: tools/build/player.py)']}); sys.exit(0)
PLAYGUARD = os.path.join(HERE, 'playguard', 'playing_linux.py')   # 23.12: big is the owner's desktop: no compile while the owner plays there (tools/build/playing_linux.py)
def owner_plays(plants=True):
    """None = no play guard on this helper (a40, pctest); else True unless playing_linux.py answers exit 1 (free). A test plant counts only for a new start"""
    if not os.path.exists(PLAYGUARD): return None
    try: return subprocess.run([sys.executable, '-B', PLAYGUARD, '--quiet'] + ([] if plants else ['--ignore-plants']), capture_output=True, timeout=60).returncode != 1
    except (OSError, subprocess.TimeoutExpired): return True
if owner_plays(): say({'ok': False, 'why': ['owner playing on this helper\'s desktop: not used while the game runs (play guard)']}); sys.exit(0)   # old and new player.py: helper NOT used, compiles elsewhere
_lock = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'remote_cl.lock'), 'w')
try: fcntl.flock(_lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
except OSError: say({'ok': False, 'why': ['helper busy: another build uses it']}); sys.exit(0)
NOOBJ = ['--exclude=*.obj', '--exclude=*.pch', '--exclude=*.remote', '--exclude=*.key', '--exclude=*.lib', '--exclude=*.exe', '--exclude=*.dll', '--exclude=*.pdb']
def du(p, tree=True): r = subprocess.run(['du', '-sb'] + (NOOBJ if tree else []) + ['--exclude=dosdevices', os.path.realpath(p)], capture_output=True, text=True); return int(r.stdout.split()[0]) if r.stdout.strip() else 0   # never follow links (a Wine prefix has z: -> /)
def game_uses_shm():
    """a process of ours (lane B game runs, other farm jobs) works in /dev/shm/bsp_farm outside our RAM folder"""
    for d in os.listdir('/proc'):
        if not d.isdigit(): continue
        try:
            if os.stat('/proc/' + d).st_uid != os.getuid(): continue
            c = open('/proc/%s/cmdline' % d, 'rb').read() + b' ' + os.readlink('/proc/%s/cwd' % d).encode()
            if b'/dev/shm/bsp_farm' in c and SHM.encode() not in c: return True
        except OSError: pass
    return False
staged = []
def stage_out():
    if not staged: return
    staged.clear()
    e = dict(os.environ, WINEPREFIX=SHM + '/prefix'); subprocess.run([WINEBIN + '/wineserver', '-k'], env=e, capture_output=True)
    subprocess.run(['rsync', '-a'] + NOOBJ + ['--exclude=notes/', SHM + '/c/BSP/', DISK_ROOT + '/BSP/'], capture_output=True)   # the tree delta, kept for the next build
    shutil.rmtree(SHM, ignore_errors=True)
def build_roots():
    """the worktrees this build's file list names, below C:\\ ('BSP/w/train', 'BSP/g2d_wt'): only their mirrors go to RAM (24.12: the A40 keeps
    40+ mirrors of old worktrees; all of them = 8 GB, 600,000 files, more than 4 minutes from the disk - and over the cap, so builds ran on disk)"""
    out = set()
    for w in first['tree']:
        q = w[3:].replace('\\', '/').split('/'); n = 3 if q[0].lower() == 'bsp' and q[1:2] == ['w'] else 2
        if len(q) > n and '..' not in q: out.add('/'.join(q[:n]))
    return sorted(out)
def stage_in():
    """copy the mirrors of this build's worktrees + toolchain + prefix to SHM; returns why not, or None"""
    global ROOT, PREFIX
    if game_uses_shm(): return 'a game run uses /dev/shm'
    roots = [r for r in build_roots() if os.path.isdir(DISK_ROOT + '/' + r)]
    need = sum(du(DISK_ROOT + '/' + r) for r in roots) + sum(du(x, False) for x in (DISK_ROOT + '/Program Files (x86)', DISK_ROOT + '/users', DISK_PREFIX))
    ours = du(os.path.dirname(SHM)) if os.path.isdir(os.path.dirname(SHM)) else 0
    if (ours + need) * 1.4 > SHM_CAP * 2**30: return 'RAM folder would pass %.1f GB (ours %.1f GB + %.1f GB)' % (SHM_CAP, ours / 2**30, need / 2**30)   # x1.4: objects of the build
    shutil.rmtree(SHM, ignore_errors=True); os.makedirs(SHM + '/c')
    staged.append(1)
    os.makedirs(SHM + '/c/BSP')
    for r in roots: os.makedirs(SHM + '/c/' + r)
    for a, b in [(DISK_ROOT + '/%s/' % r, SHM + '/c/%s/' % r) for r in roots] + [(DISK_ROOT + '/Program Files (x86)/', SHM + '/c/Program Files (x86)/'), (DISK_ROOT + '/users/', SHM + '/c/users/'), (DISK_PREFIX + '/', SHM + '/prefix/')]:
        r = subprocess.run(['rsync', '-a'] + (NOOBJ + ['--exclude=notes/'] if a.startswith(DISK_ROOT + '/BSP/') else []) + ['--exclude=/dosdevices/', os.path.realpath(a) + '/', b], capture_output=True)   # links as links, no drive links; objects only left out of the tree
        if r.returncode: return 'rsync %s: %s' % (a, r.stderr.decode('latin1')[-200:])
    for x in ('windows', 'ProgramData', 'Program Files'): os.symlink(SHM + '/prefix/drive_c/' + x, SHM + '/c/' + x)
    os.makedirs(SHM + '/prefix/dosdevices'); os.symlink(SHM + '/c', SHM + '/prefix/dosdevices/c:')   # only c: (no z: -> /)
    ROOT, PREFIX = SHM + '/c', SHM + '/prefix'; return None
atexit.register(stage_out)
for _s in (signal.SIGTERM, signal.SIGHUP): signal.signal(_s, lambda *a: sys.exit(1))
t0 = time.time(); why_disk = stage_in() if SHM else 'no RAM folder configured'
if why_disk and staged: stage_out()
staged_s = time.time() - t0
bad = [p for p, m in first['md5'].items() if not os.path.exists(ci(unix(p))) or hashlib.md5(open(ci(unix(p)), 'rb').read()).hexdigest() != m]
if MAXLOAD and os.getloadavg()[0] > MAXLOAD: bad.append('load %.0f > %.0f' % (os.getloadavg()[0], MAXLOAD))
if not first.get('host'): bad.append('no computer name from player.py (the ?A0x hashes would differ)')
shim = os.path.join(HERE, 'fakehost.so')
if not bad:
    have = open(shim + '.c').read() if os.path.exists(shim + '.c') else ''
    if not os.path.exists(shim) or have != FAKEHOST_C:
        open(shim + '.c', 'w').write(FAKEHOST_C)
        r = subprocess.run(['gcc', '-shared', '-fPIC', '-O2', '-o', shim, shim + '.c'], capture_output=True)
        if r.returncode: bad.append('gcc fakehost.so: ' + r.stderr.decode('latin1')[-200:])
if bad: say({'ok': False, 'why': bad[:5]}); sys.exit(0)
tree = first.get('tree', {})
IDX, MAP = os.path.join(HERE, 'sha_index.json'), lambda w: ci(unix(w))
# 24.12: content reuse. A new worktree (or a new tree folder) used to send all ~12,000 files (first sync of 6 helpers > 600 s): the worker keeps
# sha_index.json {sha1: path of main} of the trees it had, and copies a needed file from another tree folder when its content is the same.
try: index = json.load(open(IDX))
except (OSError, ValueError): index = {}
reused = 0
for w, s in tree.items():
    p = MAP(w)
    if sha1(p) == s: continue
    o = index.get(s); src = next((x for x in (MAP(o), ci(DISK_ROOT + '/' + o[3:].replace('\\', '/'))) if sha1(x) == s), None) if o and o != w else None   # on the disk too: RAM has only this build's mirrors
    if src:
        try: os.makedirs(os.path.dirname(p), exist_ok=True); shutil.copyfile(src, p); reused += 1
        except OSError: pass
def save_index():
    index.update({s: w for w, s in tree.items()})
    try: json.dump(index, open(IDX + '.tmp', 'w')); os.replace(IDX + '.tmp', IDX)
    except OSError: pass
need = [w for w, s in tree.items() if sha1(unix(w)) != s]
say({'need': need})
if need:
    t = json.loads(sys.stdin.readline())
    with tarfile.open(fileobj=io.BytesIO(base64.b64decode(t['tar'])), mode='r:gz') as tf: tf.extractall(ROOT, **({'filter': 'data'} if hasattr(tarfile, 'data_filter') else {}))
    left = [w for w in need if sha1(unix(w)) != tree[w]]
    if left: say({'ok': False, 'why': ['tree not equal after the update: %d files, e.g. %s' % (len(left), left[0])]}); sys.exit(0)
env = dict(os.environ, WINEPREFIX=PREFIX, WINEDEBUG='-all', PATH=WINEBIN + ':' + os.environ['PATH'], LD_PRELOAD=shim, FAKE_HOST=first['host']); env.update(first['env'])
subprocess.run(['wineserver', '-k'], env=env, capture_output=True); time.sleep(1)                 # a server started without the library has another name
subprocess.run(['wineboot', '-i'], env=env, capture_output=True)
probe = subprocess.run(['wine', 'cmd', '/c', 'echo', '%COMPUTERNAME%'], env=env, capture_output=True).stdout.decode('latin1').strip().splitlines()
if not probe or probe[-1].strip().upper() != first['host'].upper(): say({'ok': False, 'why': ["the Wine computer name is not main's"]}); sys.exit(0)
save_index()
say({'ok': True, 'why': [], 'sent': len(need), 'reused': reused, 'ram': None if why_disk else '%.0f s' % staged_s, 'disk_why': why_disk})
def play_watch():
    """23.12: the owner starts to play during a build: this worker ends (its Wine processes too); player.py compiles every waiting unit at home (Helper.reader)"""
    while True:
        time.sleep(20)
        if owner_plays(plants=False):
            subprocess.run(['wineserver', '-k'], env=env, capture_output=True); stage_out(); os._exit(0)
if os.path.exists(PLAYGUARD): threading.Thread(target=play_watch, daemon=True).start()
def one(job):
    for w, b in job['files'].items():
        p = unix(w); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(base64.b64decode(b))
    outs = [c[3:] for c in job['cmd'] if c[:3] == '/Fo'] + [job['cmd'][i + 1] for i, c in enumerate(job['cmd']) if c == '/sourceDependencies']
    for w in outs: os.makedirs(os.path.dirname(os.path.join(unix(job['cwd']) if job.get('cwd') else ROOT, unix(w))), exist_ok=True)
    r = subprocess.run(['nice', '-n', '19', 'wine'] + job['cmd'], env=env, capture_output=True, cwd=unix(job['cwd']) if job.get('cwd') else ROOT)
    at = lambda w: os.path.join(unix(job['cwd']) if job.get('cwd') else ROOT, unix(w))   # 23.12: a relative output (core_c.py) is below the job's folder
    files = {w: base64.b64encode(open(at(w), 'rb').read()).decode() for w in outs if os.path.exists(at(w))} if not r.returncode else {}
    say({'id': job['id'], 'rc': r.returncode, 'out': (r.stdout + r.stderr).decode('latin1')[-1500:], 'files': files})
with F.ThreadPoolExecutor(JOBS) as pool:
    for line in sys.stdin:
        if line.strip(): pool.submit(one, json.loads(line))
