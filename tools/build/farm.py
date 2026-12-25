"""farm.py - the helper PCs of a build (17/12 player.py; 23.12 moved here so core_c.py uses them too).
local.json "helpers": one entry per machine. Linux (remote_cl.py under Wine 11): {"name", "ssh": [...], "worker", "root", "wine", "prefix", "jobs", "maxload"[, "shm", "shm_cap_gb"]}.
Windows (remote_cl_win.py, 23.12: Lenovo, LG, win4060): {"name", "os": "win", "ssh", "python", "worker", "root", "jobs", "priority": below|normal, "connect_tries",
"sshguard": machine name for tools/lenovo/sshguard.py, "locks": the flight locks the helper must hold while it compiles (tools/build/helper_lock.py)}.
Every helper compiles with main's own cl binaries (md5 checked), the staged tree at main's absolute paths and main's computer name, so its objects are
byte-identical to main's. Fail closed: the 1st-3rd and every 100th object of a helper are compiled here too and compared byte for byte (spot());
one difference = FATAL, the build stops. A helper that breaks off (network, laptop gone) = its units compile here.
Caller sets farm.log, farm.KIND, farm.REPO, farm.MAIN; the lists HELPERS, CHECK, FATAL and the dict STATS are shared with the caller.
Plant: BSP_FARM_PLANT_BAD=<helper name> (or *) damages the first object that helper returns (a spot-checked one): the build must stop (FATAL)."""
import base64, concurrent.futures as F, json, os, subprocess, sys, threading, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
HIDDEN = 0x08000000 if os.name == 'nt' else 0
HELPERS, CHECK, FATAL, STATS = [], [], [], {}
log = lambda *a: print(*a, flush=True)
KIND, REPO, MAIN = 'experiment', os.path.dirname(os.path.dirname(HERE)).replace('\\', '/'), None
PLANT_BAD = os.environ.get('BSP_FARM_PLANT_BAD')

class Helper:
    def __init__(s, cfg, env, md5, tree):
        s.name, s.cfg, s.n, s.lock, s.wait, s.res = cfg['name'], cfg, 0, threading.Lock(), {}, {}
        s.slots = threading.Semaphore(cfg.get('jobs', 8)); s.pchs = set(); s.done = 0; s.ok = False; s.why = None; s.sent = 0; s.ram = None; s.pch_busy = 0; s.dead = False
        s.locks = None
        if cfg.get('locks'):                                             # 23.12: a test machine (Lenovo) helps only while its flight locks are free
            import helper_lock
            s.locks = helper_lock.Locks(cfg['locks'], 'build-helper:%s:%s pid %d' % (KIND, os.path.basename(REPO), os.getpid()))
            if s.locks.why: s.why = [s.locks.why]; return
        for k in range(cfg.get('connect_tries', 1)):                     # 23.12: the Lenovo's sshd resets some connections (kex): try again
            try: s.handshake(cfg, env, md5, tree)
            except Exception as e: s.ok = False; s.why = ['sync failed (%s: %s), compiling here' % (type(e).__name__, str(e)[:200])]
            if s.ok or s.why != ['no answer (worker ended)']: break
            log('helper', s.name, 'no answer, connecting again'); time.sleep(10)
        if not s.ok and getattr(s, 'p', None):
            try: s.p.kill()
            except OSError: pass
        if not s.ok and s.locks: s.locks.release()
        if s.ok: threading.Thread(target=s.reader, daemon=True).start()
    def answer(s):
        """next JSON line of the worker; other lines (shell or ssh noise on stdout) are skipped; EOF = no answer"""
        for line in s.p.stdout:
            if line.lstrip().startswith(b'{'): return json.loads(line)
        return {'ok': False, 'why': ['no answer (worker ended)']}
    def handshake(s, cfg, env, md5, tree):
        """18/12 (lane E: an old player.py streamed a tar into the two-hop ssh and died): every failure here - broken pipe, garbage, no answer,
        a busy helper, more than cfg['handshake_s'] (default 1800 s) - leaves the helper unused and the build compiles here"""
        if cfg.get('sshguard'):                                          # a Windows test machine: the shared ssh rate limit (tools/lenovo/sshguard.py)
            sys.path.insert(0, REPO + '/tools/lenovo'); import sshguard; sshguard.take(cfg['sshguard'], 'build-helper')
        run = ('%s -u %s %s %d %s' % (cfg.get('python', 'python'), cfg['worker'], cfg['root'], cfg.get('jobs', 8), cfg.get('priority', 'below')) if cfg.get('os') == 'win' else      # 23.12: remote_cl_win.py
               'nice -n 19 python3 -u %s %s %s %s %d %s %s %s' % (cfg['worker'], cfg['root'], cfg['wine'], cfg['prefix'], cfg.get('jobs', 8), cfg.get('maxload', 0), cfg.get('shm', '-'), cfg.get('shm_cap_gb', 6)))
        s.p = subprocess.Popen(cfg['ssh'] + [run],
                               stdin=subprocess.PIPE, stdout=subprocess.PIPE, creationflags=HIDDEN)
        timer = threading.Timer(cfg.get('handshake_s', 1800), s.p.kill)   # 24.12: 600 s was too short for a first sync of 6 helpers at once; timer.daemon = True; timer.start()
        try:
            s.p.stdin.write((json.dumps({'proto': 2, 'env': env, 'md5': md5, 'host': os.environ.get('COMPUTERNAME', ''), 'tree': tree}) + '\n').encode()); s.p.stdin.flush()
        except OSError: pass                                         # a busy/refusing worker answers and exits before reading: read its answer
        a = s.answer()
        if 'need' not in a: s.why = a.get('why') or ['refused']; return
        if a['need']: s.p.stdin.write(tar_line(a['need'])); s.p.stdin.flush()
        a = s.answer(); timer.cancel()
        s.ok = bool(a.get('ok')); s.why = a.get('why'); s.sent = a.get('sent', 0); s.reused = a.get('reused', 0); s.ram = a.get('ram') or 'no (%s)' % a.get('disk_why')
    def reader(s):
        try:
            for line in s.p.stdout:
                if not line.lstrip().startswith(b'{'): continue
                d = json.loads(line); s.res[d['id']] = d; s.wait.pop(d['id']).set()
        except Exception as e: log('helper', s.name, 'stream broken (%s), the rest compiles here' % type(e).__name__)
        finally:
            if s in HELPERS: HELPERS.remove(s)
            if s.locks: s.locks.release()                               # the flight locks of a test machine go back at once
            with s.lock:
                s.dead = True                                            # send() hands no unit to a dead worker (it would wait forever)
                for e in list(s.wait.values()): e.set()                  # the worker ended: every waiting unit compiles here
    def send(s, cmd, cwd, files):
        with s.lock:
            if s.dead: return None
            s.n += 1; i = s.n; e = s.wait[i] = threading.Event()
            try: s.p.stdin.write((json.dumps({'id': i, 'cmd': cmd, 'cwd': cwd, 'files': {w: base64.b64encode(open(w, 'rb').read()).decode() for w in files}}) + '\n').encode()); s.p.stdin.flush()
            except (OSError, ValueError): s.wait.pop(i, None); return None
        e.wait(); return s.res.pop(i, None)
    def pch_async(s, command, cwd):
        """the helper builds this .pch in the background (18/12: B10.68 waited for it under the precompiled-header lock); no unit is sent meanwhile"""
        fp = next(c for c in command if c[:3] == '/Fp')
        with s.lock:
            if fp in s.pchs: return
            s.pchs.add(fp); s.pch_busy += 1
        def go():
            d = s.send(command, cwd, [command[-1]])
            if not d or d['rc']: log('helper', s.name, 'pch failed: helper off', (d or {}).get('out', '')[-300:]); HELPERS.remove(s) if s in HELPERS else None
            with s.lock: s.pch_busy -= 1
        threading.Thread(target=go, daemon=True).start()
    def run(s, real, cwd, src):
        """the unit on this helper: 'ok' (outputs written), 'check' (outputs written, the object as <obj>.remote: compile here too and call spot()),
        None (failed there or helper gone: compile here)"""
        try:
            d = s.send(real, cwd, [src if os.path.isabs(src) else os.path.join(cwd, src)])
        finally: s.slots.release()
        if not d or d['rc']:
            if d: log('helper', s.name, 'unit failed there, compiled here:', os.path.basename(src), d['out'][-200:].strip())
            return None
        fo = next((c[3:] for c in real if c[:3] == '/Fo'), None)
        if fo and fo not in d['files']:                                  # 23.12: no object came back (e.g. an old worker and a relative /Fo): compile here
            log('helper', s.name, 'no object came back, compiled here:', os.path.basename(src)); return None
        with s.lock: s.done += 1; check = s.done in (1, 2, 3) or s.done % 100 == 0
        for w, b in d['files'].items():
            b = base64.b64decode(b); w = os.path.join(cwd, w)            # (a relative output is below the unit's folder: core_c.py)
            if w.lower().endswith('.obj') and check:
                w = w + '.remote'                                        # spot check: the local compile writes the object, then compares
                if PLANT_BAD in (s.name, '*') and s.done == 1: b = b[:-1] + bytes([b[-1] ^ 0xFF]); log('helper', s.name, 'PLANT: object damaged:', os.path.basename(w))
            open(w, 'wb').write(b)
        return 'check' if check else 'ok'
def close(h, why):
    HELPERS.remove(h) if h in HELPERS else None
    try: h.p.stdin.close()
    except (OSError, ValueError): pass
    if h.locks: h.locks.release(wait=True)
    log('helper', h.name, 'closed:', why)
def drop_helpers(why):
    """close every helper session (the worker syncs back and frees its lock); later units compile here; one still connecting closes itself"""
    CLOSED[0] = True
    for h in list(HELPERS): close(h, why)
def remote_slot():
    for h in HELPERS:
        if not h.pch_busy and h.slots.acquire(blocking=False): return h
    return None
def spot(obj, cwd):
    """after a local compile: if this object was a spot check, compare it with the helper's copy byte for byte (fail closed)"""
    if not obj or not CHECK: return
    o = obj if os.path.isabs(obj) else os.path.join(cwd, obj)
    for h, x in [c for c in CHECK if c[1] == obj]:
        CHECK.remove((h, x))
        a = open(o, 'rb').read() if os.path.exists(o) else None; b = open(o + '.remote', 'rb').read() if os.path.exists(o + '.remote') else None
        STATS['checked'] = STATS.get('checked', 0) + 1
        if a is None or a != b:
            at = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b))) if a and b else -1
            FATAL.append('%s: %s differs from main (sizes %s/%s, first byte %d)' % (h.name, os.path.basename(o), len(a or b''), len(b or b''), at)); HELPERS.clear()
        else: os.remove(o + '.remote')                                  # equal: the helper's copy is not needed any more
def helper_config():
    """local.json "helpers" of this worktree, else of the main checkout"""
    for d in ([REPO] if REPO.lower() != MAIN.lower() else []) + [MAIN]:
        if os.path.exists(d + '/local.json'):
            c = json.load(open(d + '/local.json'))
            if 'helpers' in c or d == MAIN: return c.get('helpers', [])
    return []


PENDING, CLOSED, PCHS = [0], [False], []
_tars, _tlock = {}, threading.Lock()
def tar_line(need):
    """the {"tar": ...} line for these files, made once per build and shared by the helpers that need the same files (24.12: six helpers each
    packed the whole 12,000-file tree at the same time on the main PC)"""
    import tarfile, io
    key = hash(tuple(sorted(need)))
    with _tlock:
        if key not in _tars:
            buf = io.BytesIO()
            with tarfile.open(fileobj=buf, mode='w:gz', compresslevel=1) as tf:
                for w in sorted(need): tf.add(w, arcname=w[3:].replace('\\', '/'))
            _tars[key] = (json.dumps({'tar': base64.b64encode(buf.getvalue()).decode()}) + '\n').encode()
        return _tars[key]
def pch(command, cwd):
    """a /Yc command: every helper (also one that joins later) builds this .pch itself"""
    if (command, cwd) not in PCHS: PCHS.append((command, cwd))
    for h in list(HELPERS): h.pch_async(command, cwd)
def connect(cfg, env, md5, tree, join_s=90):
    """start every configured helper at the same time (each: flight locks, worker, tree delta). Returns when all are ready or after join_s;
    a helper that gets ready later (it waited for a flight to end) joins HELPERS then, unless the step is over (CLOSED: it closes itself)"""
    lock = threading.Lock(); CLOSED[0] = False
    def one(c):
        t0 = time.time(); h = None
        try:
            import bigplay; why = bigplay.play_guard(c)                        # 23.12: big only while the owner does not play there
            if why: log('helper', c['name'], 'NOT used:', why); return
            h = Helper(c, env, md5, tree)
            log('helper', c['name'], 'tree delta %d files (+%d reused from another tree there), %.0f s,' % (h.sent, getattr(h, 'reused', 0), time.time() - t0), ('ready, RAM folder: %s' % h.ram) if h.ok else 'NOT used: %s' % h.why)
            with lock:
                if h.ok and not CLOSED[0]:
                    for cmd, cwd in list(PCHS): h.pch_async(cmd, cwd)        # a late helper builds the precompiled headers first
                    HELPERS.append(h); h = None
        finally:
            with lock: PENDING[0] -= 1
            if h and h.ok: close(h, 'ready after the step was over')
    PENDING[0] = len(cfg)
    ts = [threading.Thread(target=one, args=(c,), daemon=True) for c in cfg]
    for t in ts: t.start()
    end = time.time() + join_s
    for t in ts: t.join(max(0, end - time.time()))
def pick(local):
    """a helper slot, or None with the local semaphore acquired: whichever frees first (helpers that join late get units too)"""
    while True:
        h = remote_slot()
        if h: return h
        if local.acquire(timeout=0.2 if HELPERS or PENDING[0] > 0 else None): return None
