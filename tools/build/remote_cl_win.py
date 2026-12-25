# remote_cl_win.py - the compiler worker player.py starts on a WINDOWS helper PC (23.12: the Lenovo laptop). Same JSON protocol as remote_cl.py (proto 2).
#   python -u remote_cl_win.py ROOT JOBS [PRIORITY]   (PRIORITY: below (default) or normal; stdin/stdout = JSON lines with player.py; nothing else talks to it)
# ROOT (e.g. D:\BSP_test\cc) holds everything: ROOT\c is the mirror of the main PC's C: drive (staged tree, OUT notes, and a portable copy of main's
# cl 14.44.35207 + its include folders + the Windows Kits 10.0.26100.0 includes under ROOT\c\Program Files (x86)). Nothing is installed, no admin.
# Paths, so that every object is byte-identical to main's:
#   - the tree and OUT must keep main's absolute C: paths (the object names its own path): the worker makes ONE directory junction per build folder
#     under C:\BSP (e.g. C:\BSP\g2d_wt -> ROOT\c\BSP\g2d_wt; mklink /J needs no admin). It never writes into a folder that exists on this PC and is not
#     one of its own junctions: a tree below such a folder (e.g. C:\BSP\Battlestation Pacifics\...) is refused and the build compiles at home.
#   - the toolchain is NOT put under C:\Program Files (x86) (that needs admin): its paths are rewritten to the ROOT copy in the command, INCLUDE, PATH,
#     and back to main's (lower case, as cl writes them) in the /sourceDependencies note. The spot checks of player.py prove the objects equal.
#   - the computer name (MSVC hashes anonymous-namespace names from GetComputerNameW): env _CLUSTER_NETWORK_NAME_ = main's name, set for cl only,
#     checked at start (never written to a file).
# One build at a time (ROOT\remote_cl.lock); cl runs without a window at BELOW_NORMAL priority (or NORMAL; 23.12: IDLE starved cl for ever on the
# Lenovo, whose CPU was 100 % busy with hung sshd processes). The Lenovo locks (flights) are taken by player.py, not here.
import base64, concurrent.futures as F, ctypes, hashlib, io, json, msvcrt, os, re, subprocess, sys, tarfile, threading
ROOT = os.path.normpath(sys.argv[1]);   # D:/test/cc (a two-hop ssh through Linux eats backslashes) = D:\test\cc
JOBS = int(sys.argv[2]) if len(sys.argv) > 2 else 8
PRIO = {'normal': 0x20, 'below': 0x4000}[sys.argv[3] if len(sys.argv) > 3 else 'below']
MIRROR = ROOT + '\\c'
TC = 'c:\\program files (x86)\\'                                         # main's toolchain prefix (compared lower case)
JUNCTION_PARENTS = ('c:\\bsp',)                                           # the only folders a junction may be made in
NOWIN = 0x08000000
out = sys.stdout.buffer; out_lock = threading.Lock()
def say(d):
    with out_lock: out.write((json.dumps(d) + '\n').encode()); out.flush()
def local(w):
    """main's C: path -> the file in the mirror (Windows paths, any case)"""
    return MIRROR + '\\' + w[3:].replace('/', '\\') if w[1:3] in (':\\', ':/') and w[0].upper() == 'C' else w
def tool(w):
    """a toolchain path of main (C:\\Program Files (x86)\\...) -> the ROOT copy; other paths unchanged"""
    return local(w) if w.replace('/', '\\').lower().startswith(TC) else w
def sha1(p):
    try: return hashlib.sha1(open(p, 'rb').read()).hexdigest()
    except OSError: return None
def is_ours(p):
    """p is a junction made by us (it points into the mirror)"""
    try: return os.path.realpath(p).lower().startswith(os.path.realpath(MIRROR).lower() + '\\')
    except OSError: return False
_jl = threading.Lock(); _ok = set()
def ensure(d):
    """make main's C: folder d reachable at its own path (a junction into the mirror); returns None or why not"""
    d = os.path.normpath(d.replace('/', '\\')); low = d.lower()
    if low in _ok: return None
    with _jl:
        parts = low.split('\\')
        for i in range(2, len(parts) + 1):
            p = '\\'.join(d.split('\\')[:i])
            if os.path.exists(p):
                if is_ours(p): _ok.add(low); return None              # already inside one of our junctions
                continue
            parent = os.path.dirname(p).lower()
            if parent not in JUNCTION_PARENTS: return 'would write inside %s (exists on this PC and is not ours)' % os.path.dirname(p)
            os.makedirs(local(p), exist_ok=True)
            r = subprocess.run(['cmd', '/c', 'mklink', '/J', p, local(p)], capture_output=True, creationflags=NOWIN)
            if r.returncode or not is_ours(p): return 'mklink /J %s failed: %s' % (p, (r.stdout + r.stderr).decode('latin1')[-200:])
            _ok.add(low); return None
        return 'folder %s exists on this PC and is not ours' % d
try: first = json.loads(sys.stdin.buffer.readline() or b'{}')
except ValueError: first = {}
if 'tree' not in first or 'host' not in first:
    say({'ok': False, 'why': ['old or unknown player.py protocol (merge main: tools/build/player.py)']}); sys.exit(0)
os.makedirs(MIRROR, exist_ok=True)
_lock = open(ROOT + '\\remote_cl.lock', 'a')
try: msvcrt.locking(_lock.fileno(), msvcrt.LK_NBLCK, 1)
except OSError: say({'ok': False, 'why': ['helper busy: another build uses it']}); sys.exit(0)
bad = [p for p, m in first['md5'].items() if hashlib.md5(open(tool(p), 'rb').read() if os.path.exists(tool(p)) else b'').hexdigest() != m]
bad = ['toolchain differs or is missing: ' + os.path.basename(p) for p in bad]
host = first.get('host') or ''
if not host: bad.append('no computer name from player.py (the ?A0x hashes would differ)')
env = dict(os.environ); env.update({k: ';'.join(tool(x) for x in v.split(';')) for k, v in first['env'].items()})
cl_dir = os.path.dirname(tool(next(iter(first['md5']), '')))
env['PATH'] = cl_dir + ';' + os.environ.get('SystemRoot', 'C:\\Windows') + '\\system32'
env['_CLUSTER_NETWORK_NAME_'] = host                                     # GetComputerNameW answers this (kernelbase), for our children only
if not bad:
    probe = subprocess.run([sys.executable, '-c', 'import ctypes;b=ctypes.create_unicode_buffer(64);n=ctypes.c_ulong(64);ctypes.windll.kernel32.GetComputerNameW(b,ctypes.byref(n));print(b.value)'],
                           env=env, capture_output=True, creationflags=NOWIN).stdout.decode('latin1').strip()
    if probe.upper() != host.upper(): bad.append("the computer name seen by cl is not main's")
tree = first.get('tree', {})
if not bad and tree:
    why = ensure(os.path.commonpath([w for w in tree]))
    if why: bad.append(why)
if bad: say({'ok': False, 'why': bad[:5]}); sys.exit(0)
IDX, MAP = ROOT + '\\sha_index.json', local
import shutil
# 24.12: content reuse. A new worktree (or a new tree folder) used to send all ~12,000 files (first sync of 6 helpers > 600 s): the worker keeps
# sha_index.json {sha1: path of main} of the trees it had, and copies a needed file from another tree folder when its content is the same.
try: index = json.load(open(IDX))
except (OSError, ValueError): index = {}
reused = 0
for w, s in tree.items():
    p = MAP(w)
    if sha1(p) == s: continue
    o = index.get(s)
    if o and o != w and sha1(MAP(o)) == s:
        try: os.makedirs(os.path.dirname(p), exist_ok=True); shutil.copyfile(MAP(o), p); reused += 1
        except OSError: pass
def save_index():
    index.update({s: w for w, s in tree.items()})
    try: json.dump(index, open(IDX + '.tmp', 'w')); os.replace(IDX + '.tmp', IDX)
    except OSError: pass
need = [w for w, s in tree.items() if sha1(local(w)) != s]
say({'need': need})
if need:
    t = json.loads(sys.stdin.buffer.readline())
    with tarfile.open(fileobj=io.BytesIO(base64.b64decode(t['tar'])), mode='r:gz') as tf:
        tf.extractall(MIRROR, **({'filter': 'data'} if hasattr(tarfile, 'data_filter') else {}))
    left = [w for w in need if sha1(local(w)) != tree[w]]
    if left: say({'ok': False, 'why': ['tree not equal after the update: %d files, e.g. %s' % (len(left), left[0])]}); sys.exit(0)
save_index()
say({'ok': True, 'why': [], 'sent': len(need), 'reused': reused, 'ram': None, 'disk_why': 'Windows helper: works on its disk'})
MINE = re.compile(re.escape(json.dumps(MIRROR.lower() + '\\program files (x86)\\')[1:-1]), re.I)   # the ROOT copy as the JSON note writes it
def one(job):
    try:
        for w, b in job['files'].items():
            p = local(w); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(base64.b64decode(b))
        cmd = [tool(job['cmd'][0])] + [('/I' + tool(c[2:]) if c[:2] in ('/I', '-I') else c) for c in job['cmd'][1:]]
        outs = [c[3:] for c in job['cmd'] if c[:3] == '/Fo'] + [job['cmd'][i + 1] for i, c in enumerate(job['cmd']) if c == '/sourceDependencies']
        full = {w: os.path.join(job.get('cwd') or '', w) for w in outs}          # a relative output (core_c.py) is below the job's folder
        for w in outs:
            why = ensure(os.path.dirname(full[w]))
            if why: say({'id': job['id'], 'rc': 1, 'out': why, 'files': {}}); return
            os.makedirs(os.path.dirname(full[w]), exist_ok=True)
        r = subprocess.run(cmd, env=env, capture_output=True, stdin=subprocess.DEVNULL, cwd=job.get('cwd') or None, creationflags=NOWIN | PRIO)
        files = {}
        if not r.returncode:
            for w in outs:
                if not os.path.exists(full[w]): continue
                b = open(full[w], 'rb').read()
                if w in outs[1:]: b = MINE.sub(lambda m: json.dumps(TC)[1:-1], b.decode('utf-8')).encode('utf-8')   # the note names main's toolchain
                files[w] = base64.b64encode(b).decode()
        say({'id': job['id'], 'rc': r.returncode, 'out': (r.stdout + r.stderr).decode('latin1')[-1500:], 'files': files})
    except Exception as e:
        say({'id': job['id'], 'rc': 1, 'out': 'worker: %s: %s' % (type(e).__name__, str(e)[:300]), 'files': {}})
with F.ThreadPoolExecutor(JOBS) as pool:
    for line in sys.stdin.buffer:
        if line.strip(): pool.submit(one, json.loads(line))
