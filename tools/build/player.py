# player.py - G2 prototype (docs/proposals/g2_one_tree.md): builds the PLAYER boot.exe and bsp_r4.dll from this repository alone, with exactly the commands,
# flags and link order that autotrain's xbuild (autotrain/compile_tree.py + autotrain/build.py link) used for B10.11, then compares with the freeze of the same tree (B10.13 = train G20).
#   python -B tools/build/player.py [--jobs 8] [guest] [core] [stage] [overlay] [modules] [runtime] [lib] [renderer] [link] [compare]   (no step = all)
# Inputs (all inside the repository; out/prebuilt only holds env64.txt, the MSVC environment):
#   src/x64             = auto/B1013 3754c05f9 (B10.13) merged with history (step B, g2b); holds clean/own, clean/port.py, runtime, eh, imports, d3d9,
#                         patches, boot, renderer. G2_TREE=vendor/autotrain_x G2_REF=G17 rebuilds B10.11 from the old archive copy (auto/X 207a4e870)
#   vendor/bsp_src/src  = world_readers_x64 25d6bca (the BSP_SRC that port.py turns into clean/gen_src)
#   vendor/src32/src    = 05203d8 (BSP_SRC32: ocean + shared, read by renderer/build.py)
#   guest               = tools/lifter/patches/image.py -> out/bsp_guest.exe (= 0d5fa0cd..); reads the game's exe BSP_GAME_EXE (default assets/ref/bsp_hybrid.exe)
#   core                = tools/build/core_c.py gen k2 compile lib -> game_core.lib (d16f2960.. sources minus the 27,815 K2 dead functions = the K2 lib of B10.16/B10.17)
#   out/prebuilt        = env64.txt (MSVC 14.44.35207, SDK 10.0.26100.0)
# Everything is written under out/player. The staged tree has a path of the same length as the reference tree, so the one __FILE__ string that ends up in
# boot.exe (gen_src/dll/features/subai.cpp) has the same length and every later byte keeps its place.
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import base64, concurrent.futures as F, glob, hashlib, json, os, re, shutil, struct, subprocess, sys, threading, time
import sys as _s, os as _o; _s.path.insert(0, _o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '.')); import nowin   # no console windows (tools/build/nowin.py)
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
REF_TREE = 'C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain_x'   # kept literal (19/12 MOD consolidate): out/player/tree is padded to this length, the old path stays valid through the MOD\agents junction
TREE = REPO + '/' + os.environ.get('G2_TREE', 'src/x64')                                            # the tree that is built
REF_FREEZE = _OPS + r'\agents\sub\autotrain\obj\trains\%s\freeze' % os.environ.get('G2_REF', 'G24')   # B10.15
def ref_pdb():
    """the PDB path written into the reference boot.exe (B10.11/13: trains\\X\\freeze, B10.15: trains\\G24\\freeze); kept so the debug directory matches"""
    try: return re.search(rb'[A-Za-z]:\\[ -~]{1,240}?\\boot\.pdb(?=\0)', open(REF_FREEZE + '\\boot.exe', 'rb').read()).group().decode()
    except (OSError, AttributeError): return 'boot.pdb'
WATCH = '--word-watch' in sys.argv[1:]                                     # test build that finds every reader of a word that moved into a 64-bit owner (own/shared/word_watch.h); all its output lies apart
sys.path.insert(0, REPO + '/tools/native64'); import word_watch
OUT = REPO + ('/out/pwatch' if WATCH else '/out/player'); T = OUT + '/tree'; T += '_' * (len(REF_TREE) - len(T)); assert len(T) == len(REF_TREE)
FREEZE = OUT + '/freeze'
# 17/12 lane B: -h/--help prints usage and exits; unknown flags or steps stop here (agents ran "player.py --help" and got a real full build)
ALL_STEPS = ('gen', 'names', 'abi', 'guest', 'core', 'stage', 'overlay', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link', 'compare')
OVERRIDE_FLAG = '--while-playing=I_AM_THE_OWNER'   # owner only: build while the game runs. The long spelling is on purpose (no accidental use by a worker)
COMPILE_STEPS = ('core', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link')   # steps that run a compiler or the linker
def _check_args(av):
    if any(x in ('-h', '--help', '/?', 'help') for x in av):
        print(''.join(l[2:] if l.startswith('# ') else '' for l in open(__file__, encoding='utf-8').read().split('\n# Inputs')[0].splitlines(True)[:4]).strip())
        print('flags: --jobs N, --check-jobs N, --fresh, --no-checks (release builds: only the build guards run, see BUILD_GUARDS), --changed BASE (only the checks whose inputs changed since BASE; bookkeeping checks warn; e.g. player.py names abi --changed origin/main), --only REGEX, --experiment, --word-watch (a test build into out/pwatch: tools/native64/word_watch.py), --max-wait MINUTES (give up waiting for the owner to stop playing); steps: ' + ' '.join(ALL_STEPS) + ' (no step = all)'); sys.exit(0)
    i = 0
    while i < len(av):
        x = av[i]
        if x in ('--jobs', '--check-jobs', '--only', '--max-wait', '--changed'):
            if i + 1 >= len(av): sys.exit('player.py: %s needs a value (try --help)' % x)
            i += 2; continue
        if x in ('--experiment', '--fresh', '--word-watch', '--selftest-freeze', '--selftest-yield', '--no-checks') or x == OVERRIDE_FLAG: i += 1; continue
        if x.startswith('-'): sys.exit('player.py: unknown flag %s (try --help); nothing was built' % x)
        if x not in ALL_STEPS: sys.exit('player.py: unknown step %s (try --help); nothing was built' % x)
        i += 1
_check_args(sys.argv[1:])
args = sys.argv[1:]; J = int(args[args.index('--jobs') + 1]) if '--jobs' in args else 8; J = min(J, 8)
# --only REGEX: build only the module units whose name matches (re.search), for an agent checking its own modules: steps names, stage, overlay, modules;
#   no lib/link (the other objects may be stale); no heavy-build lock. Without --only every build that compiles modules/core takes the heavy-build lock.
ONLY = re.compile(args[args.index('--only') + 1]) if '--only' in args else None
_opt = {args[args.index(o) + 1] for o in ('--jobs', '--check-jobs', '--only', '--max-wait', '--changed') if o in args}   # --experiment: see heavy_lock()
STEPS = [a for a in args if not a.startswith('--') and a not in _opt] or (['gen', 'names', 'stage', 'overlay', 'modules'] if ONLY else ['gen', 'names', 'abi', 'guest', 'core', 'stage', 'overlay', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link', 'compare'])
if ONLY and any(s in STEPS for s in ('lib', 'link')): sys.exit('--only builds some modules: lib/link would use stale objects of the others')
HIDDEN, IDLE, LOW = 0x08000000, 0x40, 0x4000
SLOTS = threading.Semaphore(J)
PLAY_SLOTS = threading.Semaphore(2)                                       # while the owner plays: 2 compilers of this build (idle priority as always)
COMMON = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=REPO, capture_output=True, text=True).stdout.strip() or REPO + '/.git'
MAIN = os.path.dirname(COMMON).replace('\\', '/')                          # the main checkout (local.json, tools/build/playing.py of the owner's PC)
_play = [0.0, False]
def owner_playing():
    """tools/build/playing.py of the main checkout, asked at most every 30 s: exit 1 = game closed; 0 (plays) and 2 (error) count as playing"""
    if time.time() - _play[0] > 30:
        p = MAIN + '/tools/build/playing.py'
        _play[1] = os.path.exists(MAIN + '/local.json') and subprocess.run([sys.executable, '-B', p], capture_output=True, creationflags=HIDDEN).returncode != 1
        _play[0] = time.time()
    return _play[1]
def wait_owner_stops(steps, max_wait_min=None, override=False, poll=60, say=print, sleep=time.sleep, ask=None):
    """20/12 tidy: the guard "do not compile or link while the owner plays" lives HERE, so it holds however player.py is started (build.sh, lane workers, by hand).
    Only a build with a compile/link step waits: polls every `poll` s (one line per wait) until playing.py (main checkout) answers 1 = closed; with max_wait_min
    it gives up (exit 3) instead of waiting for ever. override (--while-playing=I_AM_THE_OWNER) skips the wait: for the owner only. Returns seconds waited."""
    if not any(s in COMPILE_STEPS for s in steps): return 0
    if override: say('player.py: --while-playing given: building while the owner may play (owner override)'); return 0
    ask = ask or (lambda: (_play.__setitem__(0, 0.0), owner_playing())[1])
    t0 = time.time()
    while ask():
        waited = time.time() - t0
        if max_wait_min is not None and waited >= max_wait_min * 60: sys.exit('player.py: owner still playing after %.0f min (--max-wait): nothing was built' % (waited / 60))
        say('player.py: owner is playing (or playing.py cannot tell): waiting %ds before a compile/link step, %.0f min so far' % (poll, waited / 60)); sleep(poll)
    return time.time() - t0
# Heavy-build lock (17/12): one heavy build (core / all modules / link) at a time for every worktree; a Windows file lock in the shared .git folder,
# gone with the process. Priority: a PRODUCT build (default: what lane B packs) comes first. A build started with --experiment (measurements, trials)
# does not take the lock while a product build waits, and yields it at the next unit boundary when one starts waiting (in-flight cl runs finish,
# the lock is released, it waits until no product build waits, then goes on). Waiters announce themselves in .git/bsp_heavy_build.wait/<pid>.txt
# (locked while they live: a dead waiter does not count); the lock text and player.log say who waits since when.
# B20.9: the long one-program steps (core_c.py, renderer, bink64, link) yield too (heavy_run: the step's processes are suspended, not lost), and
# every step start is a boundary. Test: python -B tools/build/player.py --selftest-yield (a 12 s step vs a fake product waiter; plant: no looking).
KIND = 'experiment' if '--experiment' in args else 'product'
WAITDIR = COMMON + '/bsp_heavy_build.wait'; LOCKFILE = COMMON + '/bsp_heavy_build.lock'
YIELD_POLL, YIELD_GRACE = 2.0, 15.0               # heavy_run: s between looks at the waiters; s the yielded lock is left free for the product build
_lockf, _gate, _count, _active, _paused = [None], threading.Lock(), threading.Lock(), [0], [False]
def _try(f):
    import msvcrt
    f.seek(0)
    try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); return True
    except OSError: return False
def _unlock(f):
    import msvcrt
    f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)
def _text(f, b):
    """the text of a lock/waiter file after byte 0 (byte 0 is the locked byte: Windows refuses to read a locked range)"""
    if os.fstat(f.fileno()).st_size: f.truncate(1)
    else: f.write(b'#')
    f.write(b); f.flush()
def _alive(pid):
    """the process pid runs (Windows: OpenProcess + exit code STILL_ACTIVE)"""
    import ctypes
    k = ctypes.windll.kernel32; k.OpenProcess.restype = ctypes.c_void_p; h = k.OpenProcess(0x1000, False, pid)   # PROCESS_QUERY_LIMITED_INFORMATION
    if not h: return False
    code = ctypes.c_ulong(); ok = k.GetExitCodeProcess(ctypes.c_void_p(h), ctypes.byref(code)); k.CloseHandle(ctypes.c_void_p(h))
    return bool(ok) and code.value == 259
def _tree(pid):
    """pid and every process below it (toolhelp snapshot)"""
    import ctypes, ctypes.wintypes as w
    class PE(ctypes.Structure):
        _fields_ = [('dwSize', w.DWORD), ('cntUsage', w.DWORD), ('pid', w.DWORD), ('heap', ctypes.c_size_t), ('module', w.DWORD), ('threads', w.DWORD),
                    ('parent', w.DWORD), ('prio', ctypes.c_long), ('flags', w.DWORD), ('exe', ctypes.c_char * 260)]
    k = ctypes.windll.kernel32; k.CreateToolhelp32Snapshot.restype = ctypes.c_void_p
    snap = k.CreateToolhelp32Snapshot(2, 0); e = PE(); e.dwSize = ctypes.sizeof(PE); kids = {}
    ok = k.Process32First(ctypes.c_void_p(snap), ctypes.byref(e))
    while ok: kids.setdefault(e.parent, []).append(e.pid); ok = k.Process32Next(ctypes.c_void_p(snap), ctypes.byref(e))
    k.CloseHandle(ctypes.c_void_p(snap)); out = [pid]; i = 0
    while i < len(out): out += [c for c in kids.get(out[i], []) if c not in out and c != out[i]]; i += 1
    return out
def _pause(pids, on):
    import ctypes
    k = ctypes.windll.kernel32; k.OpenProcess.restype = ctypes.c_void_p; nt = ctypes.windll.ntdll
    for p in pids:
        h = k.OpenProcess(0x0800, False, p)                                # PROCESS_SUSPEND_RESUME
        if h: (nt.NtSuspendProcess if on else nt.NtResumeProcess)(ctypes.c_void_p(h)); k.CloseHandle(ctypes.c_void_p(h))
def _pause_tree(pid):
    """suspend pid and all below it; a child started meanwhile is caught by the second look. Returns the pids to resume"""
    done = []
    for _ in range(3):
        new = [p for p in _tree(pid) if p not in done]
        if not new: break
        _pause(new, True); done += new
    return done
def waiters():
    """live waiters [(kind, text)] of the heavy-build lock, not this process"""
    out = []
    for n in os.listdir(WAITDIR) if os.path.isdir(WAITDIR) else []:
        if n == '%d.txt' % os.getpid() or not re.fullmatch(r'\d+\.txt', n) or not _alive(int(n[:-4])): continue   # done_<pid>.txt, a dead pid's file
        try:
            with open(WAITDIR + '/' + n, 'a+b') as f:
                free = False
                for _ in range(3):                                         # B20.9: another process's waiters() holds byte 0 for a moment while it looks:
                    if _try(f): _unlock(f); free = True; break             # only a file locked on three looks is a live waiter (stale files of 17.12 had
                    time.sleep(0.05)                                       # counted as product builds, 22.12)
                if free: continue                                          # nobody holds it: a dead waiter's file
                f.seek(1); text = f.read(400).decode('utf-8', 'replace').strip(' \0\n'); m = re.search(r'\b(product|experiment)\b', text)   # byte 0 = the lock
                out.append((m[1] if m else 'product', text))                   # unknown text counts as product (fail safe)
        except OSError: pass
    return out
def heavy_lock():
    os.makedirs(WAITDIR, exist_ok=True); since = time.time(); said = ''
    me = open(WAITDIR + '/%d.txt' % os.getpid(), 'a+b'); _try(me); _text(me,
              ('%s %s pid %d waiting since %s\n' % (KIND, REPO, os.getpid(), time.strftime('%d.%m %H:%M:%S'))).encode()); me.flush()
    f = open(LOCKFILE, 'a+b')
    while True:
        blocked = KIND == 'experiment' and any(k == 'product' for k, _ in waiters())
        if not blocked and _try(f): break
        f.seek(1); holder = f.read(300).decode('utf-8', 'replace').strip()
        why = 'a product build waits: ' + '; '.join(x for k, x in waiters() if k == 'product') if blocked else 'held by ' + holder
        if why != said: log('heavy-build lock: %s build waits (%.0f s): %s' % (KIND, time.time() - since, why)); said = why
        time.sleep(5)
    _unlock(me); me.close()
    try: os.replace(WAITDIR + '/%d.txt' % os.getpid(), WAITDIR + '/done_%d.txt' % os.getpid())   # moved, not deleted; overwritten next time
    except OSError: pass
    _text(f, ('%s %s pid %d since %s (waited %.0f s)\n' % (KIND, REPO, os.getpid(), time.strftime('%d.%m %H:%M:%S'), time.time() - since)).encode())
    if time.time() - since > 5: log('heavy-build lock taken after %.0f s' % (time.time() - since))
    _lockf[0] = f; return f
def unit_boundary():
    """an experiment build gives the heavy-build lock to a waiting product build here (between two cl runs)"""
    if KIND != 'experiment' or not (_paused[0] or _lockf[0] is not None and any(k == 'product' for k, _ in waiters())): return
    with _gate:                                                            # the other threads stop at the gate meanwhile
        if _lockf[0] is not None and not any(k == 'product' for k, _ in waiters()): return
        _paused[0] = True
        while _active[0]: time.sleep(1)                                    # the units already running finish
        drop_helpers('yielded to a product build')                         # 18/12: the product build gets the helper too (it found it busy)
        log('heavy-build lock: experiment yields to a product build'); _unlock(_lockf[0]); _lockf[0].close(); _lockf[0] = None
        time.sleep(15); heavy_lock(); _paused[0] = False                    # the product build takes it; we wait until it is done and nobody waits
def heavy_run(cmd, text=False, **kw):
    """subprocess.run(cmd, capture_output=True) of a long step that runs in one program (core_c.py, renderer/build.py, bink64, link).
    B20.9: unit_boundary() sits only between the modules' cl runs, so an experiment build in its core step (core_c.py: gen, k2, compile, lib, 10-15 min)
    kept the lock while the B20.8 product build waited 808 s (22.12 23:25). Here an experiment build looks every YIELD_POLL s: when a product build waits,
    the step's process tree is suspended, the lock is given up, and when the lock is ours again the tree goes on where it stopped (no work lost)"""
    if KIND != 'experiment' or _lockf[0] is None: return subprocess.run(cmd, capture_output=True, text=text, **kw)
    import tempfile
    with tempfile.TemporaryFile() as o, tempfile.TemporaryFile() as e:
        p = subprocess.Popen(cmd, stdout=o, stderr=e, **kw)
        while True:
            try: p.wait(timeout=YIELD_POLL); break
            except subprocess.TimeoutExpired: pass
            if _lockf[0] is None or not any(k == 'product' for k, _ in waiters()): continue
            tree = _pause_tree(p.pid)
            log('heavy-build lock: experiment yields to a product build in the middle of %s (%d processes paused)' % (os.path.basename(cmd[2] if len(cmd) > 2 and cmd[1] == '-B' else cmd[0]), len(tree)))
            _unlock(_lockf[0]); _lockf[0].close(); _lockf[0] = None
            try: time.sleep(YIELD_GRACE); heavy_lock()
            finally: _pause(tree, False)
            log('heavy-build lock: experiment goes on')
        o.seek(0); e.seek(0); out, err = o.read(), e.read()
    if text: out, err = out.decode('utf-8', 'replace'), err.decode('utf-8', 'replace')
    return subprocess.CompletedProcess(cmd, p.returncode, out, err)
def log(*a):
    s = time.strftime('%H:%M:%S ') + ' '.join(map(str, a)); print(s, flush=True); open(OUT + '/player.log', 'a').write(s + '\n')

def robocopy(a, b, *more):
    r = subprocess.run(['robocopy', a.replace('/', '\\'), b.replace('/', '\\'), '/MIR', '/NFL', '/NDL', '/NJH', '/NJS', '/NP', '/R:1', '/W:1', *more], capture_output=True)
    if r.returncode >= 8: sys.exit('robocopy %s: %s' % (a, r.stdout.decode('mbcs', 'replace')[-800:]))
KEEP_DIRS, KEEP_FILES = ('obj', 'clean/obj', 'clean/gen_src', 'clean/wrap', 'game_core'), ('clean/clean.lib', 'proto/env64.txt')
def mirror_keep(src, dst, dirs=KEEP_DIRS, files=KEEP_FILES):
    """robocopy /MIR src -> dst that leaves dst's build outputs (dirs, files) alone. 22/12 fastbuild: a full path in /XD only matches the side it
    names; the old call named dst only, so when src had the same folder (an ignored src/x64/obj or clean/obj left by checks run in the source tree)
    robocopy mirrored it and purged every kept object: all 3,231 module units, 50 runtime units and the renderer compiled again on every build
    ('why recompiled: 3231 new'). Both sides are named now: src's copy is not mirrored, dst's is not purged (tools/build/test_stage_keep.py)."""
    both = lambda rels: [(r + '/' + x).replace('/', '\\') for x in rels for r in (src, dst)]
    robocopy(src, dst, '/XD', *both(dirs), '/XF', *both(files))
def stage():
    mirror_keep(TREE, T)
    sys.path.insert(0, REPO + '/tools/build'); import stage_bsp_src; stage_bsp_src.stage(OUT + '/bsp_src')   # one tree: src/game through src/game/vendor_map.tsv (vendor/bsp_src retired 18/12)
    robocopy(REPO + '/vendor/src32/src', OUT + '/src32/src')
    sys.path.insert(0, REPO + '/tools/build'); import core_c
    for src, dst in ((core_c.LIB, 'game_core/game_core.lib'), (REPO + '/out/bsp_guest.exe', 'obj/bsp_guest.exe'), (REPO + '/out/prebuilt/env64.txt', 'proto/env64.txt')):
        os.makedirs(os.path.dirname(T + '/' + dst), exist_ok=True)
        if not os.path.exists(src): sys.exit('missing %s: run the steps guest and core first' % src)
        if not os.path.exists(T + '/' + dst) or open(T + '/' + dst, 'rb').read() != open(src, 'rb').read(): shutil.copy2(src, T + '/' + dst)
    log('staged', T)

def guest():
    """bsp_guest.exe = the game's exe + every run-time code change of bsp_ultra.dll (tools/lifter/patches/image.py); kept when up to date"""
    exe = os.environ.get('BSP_GAME_EXE', REPO + '/assets/ref/bsp_hybrid.exe')
    if not os.path.exists(exe): sys.exit('guest: the game exe %s is missing: set BSP_GAME_EXE (bsp_hybrid.exe, MD5 70602C3A..)' % exe)
    e = dict(os.environ, BSP_GAME_EXE=exe); p = REPO + '/tools/lifter/patches/image.py'
    if subprocess.run([sys.executable, '-B', p, '--check'], env=e, capture_output=True).returncode:
        r = subprocess.run([sys.executable, '-B', p], env=e, capture_output=True, creationflags=HIDDEN | IDLE)
        log('guest', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-400:]); r.returncode and sys.exit('image.py failed')
    log('guest: out/bsp_guest.exe sha256', hashlib.sha256(open(REPO + '/out/bsp_guest.exe', 'rb').read()).hexdigest()[:16])

# ---- input stamps (buildfarm 17/12): a step whose inputs did not change since its last good run is skipped. Inputs are a SUPERSET of what the step
# reads (whole folders); a file's sha1 is remembered by (size, mtime) in out/player/stat_sha.json, so a stamp costs a directory walk, not a full read.
_stat = [None]
def stat_sha(p):
    if _stat[0] is None:
        try: _stat[0] = json.load(open(OUT + '/stat_sha.json'))
        except (OSError, ValueError): _stat[0] = {}
    try: st = os.stat(p)
    except OSError: return 'missing'
    e = _stat[0].get(p)
    if e and e[0] == st.st_size and e[1] == st.st_mtime_ns: return e[2]
    h = hashlib.sha1(open(p, 'rb').read()).hexdigest(); _stat[0][p] = [st.st_size, st.st_mtime_ns, h]; return h
def stamp(paths, extra=''):
    """sha1 over every file below the given folders/files (sorted names + contents) and extra text"""
    parts = [extra]
    for q in paths:
        if os.path.isfile(q): parts.append(q + '=' + stat_sha(q)); continue
        for dp, dn, fs in os.walk(q):
            dn[:] = sorted(d for d in dn if d not in ('.git', '__pycache__')); parts += [os.path.join(dp, f) + '=' + stat_sha(os.path.join(dp, f)) for f in sorted(fs) if not f.endswith('.pyc')]
    try: json.dump(_stat[0] or {}, open(OUT + '/stat_sha.json', 'w'))
    except OSError: pass
    return hashlib.sha1('\n'.join(parts).encode()).hexdigest()
def kept_step(name, inputs, extra, outputs=()):
    """(skip?, new stamp): skip when the inputs and the step's outputs are what its last good run left"""
    st = stamp(inputs, extra + '|' + '|'.join(o + '=' + stat_sha(o) for o in outputs)); f = OUT + '/stamp_' + name + '.txt'
    return (os.path.exists(f) and open(f).read() == st), st
def save_step(name, inputs, extra, outputs=()):
    open(OUT + '/stamp_' + name + '.txt', 'w').write(stamp(inputs, extra + '|' + '|'.join(o + '=' + stat_sha(o) for o in outputs)))

CORE_IN = lambda: [REPO + '/tools/checks/retired_network.tsv', REPO + '/tools/checks/retired_network_sites.tsv', REPO + '/tools/lifter', REPO + '/src/x64/k2', REPO + '/src/runtime/x32lift.h', REPO + '/docs/proposals/step10/unreachable_lifted.txt', REPO + '/out/bsp_guest.exe',
                   REPO + '/out/prebuilt', REPO + '/tools/build/core_c.py', REPO + '/tools/build/core_d16f.py']
def core():
    """game_core.lib from tools/lifter (tools/build/core_c.py: gen_all + gen_more, compile with the GEN flags, lib); objects are kept when unchanged.
    buildfarm 17/12: the whole step is skipped when its inputs (CORE_IN, the X32/K2/NP variables) and game_core.lib are as after its last good run"""
    sys.path.insert(0, REPO + '/tools/build'); import core_c as _cc
    extra = repr(J) + repr(sorted((k, v) for k, v in os.environ.items() if k.startswith(('X32', 'K2_', 'NP', 'GUEST64', 'REF_K2', 'BSP_WORD_WATCH'))))
    skip, _ = kept_step('core', CORE_IN(), extra, [_cc.LIB])
    if skip: log('core kept: inputs and game_core.lib unchanged since its last run'); return
    r = heavy_run([sys.executable, '-B', REPO + '/tools/build/core_c.py', '--jobs', str(J), 'gen', 'k2', 'compile', 'lib', 'compare'], cwd=REPO, creationflags=HIDDEN | IDLE)
    log('core', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-900:]); r.returncode and sys.exit('core_c.py failed')
    save_step('core', CORE_IN(), extra, [_cc.LIB])

def port_module():
    os.environ['BSP_SRC'] = (OUT + '/bsp_src').replace('/', '\\'); os.environ['BSP_SRC32'] = OUT + '/src32'
    sys.path.insert(0, T + '\\clean'); sys.argv = ['port.py']; os.chdir(T)
    import port                                                                # the vendored port.py (auto/X 207a4e870 + the G2 entries() fix)
    return port

# ---- the compiler, as autotrain/cache.py ran it (command unchanged, /sourceDependencies added in front) but without the shared cache
_fsha = {}
def file_sha(p):
    """sha1 of a file, remembered per (path, size, mtime) for this run"""
    try: st = os.stat(p)
    except OSError: return 'missing'
    k = (p.lower(), st.st_size, st.st_mtime_ns)
    if k not in _fsha: _fsha[k] = hashlib.sha1(open(p, 'rb').read()).hexdigest()
    return _fsha[k]
# Name tables: headers every unit includes that only declare one name per line (exe.tsv -> addresses.h: 89 changes in 3 days; k3_direct.h: every K3 batch).
# A unit's key holds only the table lines whose name occurs in the unit's own text (source + its other headers) + the table's other lines: a new or changed
# name recompiles the units that use it, not all 3,900. An unused constexpr / extern declaration emits nothing, so a kept object is the one cl would make.
TABLES = ('/own/exe/addresses.h', '/own/shared/k3_direct.h')
_tab, _tok = {}, {}
def table(p):
    """(lines that are not one name, {name: [entry text]}) of a name table, per content"""
    k = file_sha(p)
    if (p, k) not in _tab:
        fixed, names, ns = [], {}, []
        for l in open(p, encoding='latin1'):
            s = l.split('//')[0].strip() if not l.lstrip().startswith('#') else l.strip()
            m = re.match(r'namespace (\w+) \{$', s)
            if m: ns.append(m[1]); continue
            if s == '}' and ns: ns.pop(); continue
            m = re.match(r'inline constexpr \w+ (\w+) = (.+);$', s) or re.match(r'void (k3_[0-9A-F]{8})\(x32::Cpu& c\); extern const x32::Fn k3a_\w+;$', s)
            if m: names.setdefault(m[1], []).append('::'.join(ns) + '::' + s)
            elif s: fixed.append(s)
        _tab[(p, k)] = (hashlib.sha1('\n'.join(fixed).encode()).hexdigest(), names)
    return _tab[(p, k)]
def tokens(p):
    k = (p, file_sha(p))
    if k not in _tok: _tok[k] = frozenset(re.findall(rb'[A-Za-z_]\w*', open(p, 'rb').read())) if os.path.exists(p) else frozenset()
    return _tok[k]
_pchdeps = {}                                                         # .pch path -> the note of its /Yc compile (its headers are the units' headers too)
def deps_sha(note, whole=False, parts_out=None):
    """the headers (and pch) one compile read, from cl's /sourceDependencies note: their contents now (name tables: only the names the unit uses).
    whole: a /Yc compile (the precompiled header) hashes every header it read in full, name tables too: its units later see the names it froze
    (#pragma once), so a table line no header of the pch itself names must still remake it (B10.48: stale addresses.h in pre_x64.h.pch)"""
    try: d = json.load(open(note))['Data']
    except (OSError, ValueError, KeyError): return None
    files = set(d.get('Includes', []))
    if d.get('PCH'):
        pn = _pchdeps.get(os.path.normcase(os.path.abspath(d['PCH'])))
        try: files |= set(json.load(open(pn))['Data'].get('Includes', [])) if pn else {d['PCH']}
        except (OSError, ValueError, KeyError): files.add(d['PCH'])
    own = [f for f in files if not any(t in f.replace('\\', '/').lower() for t in TABLES) and 'program files' not in f.lower() and 'windows kits' not in f.lower()]
    words = set().union(*(tokens(f) for f in own + ([d['Source']] if d.get('Source') else [])))
    parts = []
    for f in sorted(files):
        if not whole and any(t in f.replace('\\', '/').lower() for t in TABLES):
            fixed, names = table(f); used = sorted(e for w in words for e in names.get(w.decode('latin1'), ()))
            parts.append(f + '=' + fixed + '+' + hashlib.sha1('\n'.join(used).encode()).hexdigest())
        else: parts.append(f + '=' + file_sha(f))
    if parts_out is not None: parts_out.extend(parts)
    return hashlib.sha1('\0'.join(parts).encode()).hexdigest()
def own_parts(parts):
    """the parts of deps_sha that name our files (toolchain headers left out): kept in the .key to say later which header made a unit compile again"""
    return {p.split('=', 1)[0]: p.split('=', 1)[1] for p in parts if 'program files' not in p.lower() and 'windows kits' not in p.lower()}
WHY = {'units': {}, 'headers': {}}                                     # 17/12 buildfarm: why each cl run happened (logged after the modules, out/player/why.json)
def why(o, old, key, cmd_src, note, yc):
    """reason a kept object could not be used: 'new', 'command', 'source', or the headers whose content changed (old .key line 4 vs now)"""
    if len(old) < 4: r = ['new' if not old[0] else 'old key (no parts kept)']
    elif old[2].split(' ')[0] != cmd_src[0]: r = ['command']
    elif old[2].split(' ')[1] != cmd_src[1]: r = ['source']
    else:
        parts = []; deps_sha(note, yc, parts); now = own_parts(parts); before = json.loads(old[3])
        r = sorted(f for f in set(now) | set(before) if now.get(f) != before.get(f)) or ['toolchain header']
    with _count:
        WHY['units'][os.path.basename(o)] = r
        for f in r: WHY['headers'][f] = WHY['headers'].get(f, 0) + 1
def no_notes(command, src):
    """the key of a unit without a /sourceDependencies note: 'no-notes' only for an assembler unit that includes nothing (its command and text are
    its whole input); a cl unit whose note is missing never counts as kept (21/12: an object kept without its headers could hide a broken unit)"""
    if command[0].lower().endswith('ml64.exe') and not re.search(rb'^\s*include\b', open(src, 'rb').read(), re.M | re.I): return 'no-notes'
    return 'no note: compile again'
STATS = {'cached': 0, 'ran': 0}                                        # compile_cmd: cl runs saved / done
TIMES = []                                                             # (seconds, source) of every cl run: the slowest are logged after the modules
class Result:
    def __init__(s, code, out=b'', err=b''): s.returncode, s.stdout, s.stderr = code, out, err
def compile_cmd(command, cwd, env):
    batch.checkpoint()
    if WATCH and command[0].lower().endswith('cl.exe'): command = command[:1] + word_watch.flags(next(c for c in command[1:] if c.lower().endswith('.cpp') and c[0] != '/')) + command[1:]
    if HELPERS and any(c[:3] == '/Yc' for c in command): [h.pch_async(command, cwd) for h in list(HELPERS)]   # every helper makes its own .pch (same command); units go there when it is done
    text_only = '/E' in command
    obj = next((c[3:] for c in command if c[:3] == '/Fo'), None)
    key = hashlib.sha1('\0'.join(command).encode()).hexdigest()
    yc = any(c[:3] == '/Yc' for c in command)                           # the pch build: its headers are hashed whole (deps_sha)
    if not text_only and obj:
        src = next(c for c in command[1:] if c.lower().endswith(('.cpp', '.asm')) and c[0] != '/'); src = src if os.path.isabs(src) else os.path.join(cwd, src)
        key = hashlib.sha1((key + '\0' + hashlib.sha1(open(src, 'rb').read()).hexdigest()).encode()).hexdigest()
        o = obj if os.path.isabs(obj) else os.path.join(cwd, obj)
        fp = next((c[3:] for c in command if c[:3] == '/Fp'), None)
        if fp and any(c[:3] == '/Yc' for c in command): _pchdeps[os.path.normcase(os.path.abspath(os.path.join(cwd, fp)))] = os.path.join(OUT, 'notes', key + '.json')
        # .key = command + source text, then the headers the last compile read (a header-only change, e.g. K3's *_calls.h, must recompile)
        cmd_src = (hashlib.sha1('\0'.join(command).encode()).hexdigest(), hashlib.sha1(open(src, 'rb').read()).hexdigest())
        old = open(o + '.key').read().split('\n') if os.path.exists(o) and os.path.exists(o + '.key') else ['']
        if old[0] == key and len(old) > 1 and old[1] == (deps_sha(os.path.join(OUT, 'notes', key + '.json'), yc) or no_notes(command, src)): STATS['cached'] += 1; return Result(0)
        why(o, old, key, cmd_src, os.path.join(OUT, 'notes', key + '.json'), yc)
    pre = None                                                           # 16/12: the /E text of a module (port.py entries) is kept too: same command + source + headers = no cl run
    if text_only and command[0].lower().endswith('cl.exe'):
        src = next((c for c in command[1:] if c.lower().endswith('.cpp') and c[0] != '/'), None)
        if src:
            src = src if os.path.isabs(src) else os.path.join(cwd, src)
            key = hashlib.sha1((key + '\0E\0' + hashlib.sha1(open(src, 'rb').read()).hexdigest()).encode()).hexdigest(); pre = os.path.join(OUT, 'pre', key)
            if os.path.exists(pre + '.txt') and os.path.exists(pre + '.key') and open(pre + '.key').read() == (deps_sha(os.path.join(OUT, 'notes', key + '.json')) or 'none'):
                STATS['cached'] += 1; return Result(0, open(pre + '.txt', 'rb').read())
    os.makedirs(OUT + '/notes', exist_ok=True)
    unit_boundary()
    with _gate, _count: _active[0] += 1                                  # (the gate is closed while an experiment yields)
    try: return _compile_run(command, cwd, env, text_only, obj, key, pre)
    finally:
        with _count: _active[0] -= 1
def _compile_run(command, cwd, env, text_only, obj, key, pre):
    yc = any(c[:3] == '/Yc' for c in command)
    real = command[:1] + (['/sourceDependencies', os.path.join(OUT, 'notes', key + '.json')] if command[0].lower().endswith('cl.exe') else []) + command[1:]
    h = remote_slot() if HELPERS and not text_only and obj and command[0].lower().endswith('cl.exe') and not any(c[:3] == '/Yc' for c in command) else None
    if h:                                                                # a helper compiles it (same cl, same paths); None = failed there: compile here
        r = h.run(real, cwd, next(c for c in command[1:] if c.lower().endswith('.cpp') and c[0] != '/'))
        if r == 'ok': STATS['remote'] = STATS.get('remote', 0) + 1; r = Result(0)
        elif r == 'check': r = None; CHECK.append((h, obj))            # spot check: compile here too, compare below
        else: r = None
    else: r = None
    if r is None:
      with SLOTS:
        play = PLAY_SLOTS if owner_playing() else None
        if play: play.acquire()
        try: t0 = time.time(); r = subprocess.run(real, cwd=cwd, env=env, stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN | IDLE); TIMES.append((time.time() - t0, ('/E ' if text_only else '') + next((c for c in command[1:] if c.lower().endswith(('.cpp', '.asm')) and c[0] != '/'), command[-1])))
        finally:
            if play: play.release()
      spot(obj, cwd)
    STATS['ran'] += 1
    if not text_only and obj and not r.returncode:
        parts = []; d = deps_sha(os.path.join(OUT, 'notes', key + '.json'), yc, parts) or 'no-notes'
        src = next(c for c in command[1:] if c.lower().endswith(('.cpp', '.asm')) and c[0] != '/'); src = src if os.path.isabs(src) else os.path.join(cwd, src)
        open((obj if os.path.isabs(obj) else os.path.join(cwd, obj)) + '.key', 'w').write(key + '\n' + d + '\n' + hashlib.sha1('\0'.join(command).encode()).hexdigest() + ' ' +
            hashlib.sha1(open(src, 'rb').read()).hexdigest() + '\n' + json.dumps(own_parts(parts), separators=(',', ':')))   # lines 3-4: for why()
    d = deps_sha(os.path.join(OUT, 'notes', key + '.json')) if pre else None   # kept only with a header list: without it a header change could not be seen
    if pre and d and not r.returncode and r.stdout:
        os.makedirs(os.path.dirname(pre), exist_ok=True); open(pre + '.txt', 'wb').write(r.stdout); open(pre + '.key', 'w').write(d)
    return Result(r.returncode, r.stdout, r.stderr)

# ---- helper PCs (17/12): local.json "helpers": [{"name", "ssh": [...], "worker", "root", "wine", "prefix", "jobs", "maxload"}] (machine names stay
# out of git; this worktree's local.json first, else the main checkout's). Each runs tools/build/remote_cl.py under Wine 11 with main's own cl binaries,
# the staged tree at the same absolute paths (C: mirror) and main's computer name (env COMPUTERNAME, sent at start, never stored): MSVC hashes
# anonymous-namespace names from it, so the objects are byte-identical to main's (buildfarm 17/12: 3,118/3,118). The tree goes as a delta: the
# helper says which files it lacks (sha1). Objects come back into this cache. Fail closed: the 1st-3rd and every 100th remote object of a helper is
# compiled here too and compared BYTE FOR BYTE; one difference = the build stops (exit 1).
HELPERS, CHECK, FATAL = [], [], []
SKIP_SEND = ('.obj', '.pch', '.key', '.lib', '.exe', '.dll', '.pdb', '.remote', '.res', '.ilk', '.exp', '.map', '.zip')
def tree_manifest():
    """{C: path of every source file of the staged tree: sha1} (binaries and objects left out; file_sha remembers by size + time)"""
    out = {}
    for dp, dn, fs in os.walk(T):
        dn[:] = [d for d in dn if d not in ('.git',)]
        for f in fs:
            if not f.lower().endswith(SKIP_SEND): p = os.path.join(dp, f).replace('/', '\\'); out[p] = stat_sha(p)   # (size, mtime) cache kept between builds
    try: json.dump(_stat[0] or {}, open(OUT + '/stat_sha.json', 'w'))
    except OSError: pass
    return out
class Helper:
    def __init__(s, cfg, env, md5, tree):
        s.name, s.cfg, s.n, s.lock, s.wait, s.res = cfg['name'], cfg, 0, threading.Lock(), {}, {}
        s.slots = threading.Semaphore(cfg.get('jobs', 8)); s.pchs = set(); s.done = 0; s.ok = False; s.why = None; s.sent = 0; s.ram = None; s.pch_busy = 0; s.dead = False
        try: s.handshake(cfg, env, md5, tree)
        except Exception as e: s.ok = False; s.why = ['sync failed (%s: %s), compiling here' % (type(e).__name__, str(e)[:200])]
        if not s.ok and getattr(s, 'p', None):
            try: s.p.kill()
            except OSError: pass
        if s.ok: threading.Thread(target=s.reader, daemon=True).start()
    def answer(s):
        """next JSON line of the worker; other lines (shell or ssh noise on stdout) are skipped; EOF = no answer"""
        for line in s.p.stdout:
            if line.lstrip().startswith(b'{'): return json.loads(line)
        return {'ok': False, 'why': ['no answer (worker ended)']}
    def handshake(s, cfg, env, md5, tree):
        """18/12 (lane E: an old player.py streamed a tar into the two-hop ssh and died): every failure here - broken pipe, garbage, no answer,
        a busy helper, more than cfg['handshake_s'] (default 600 s) - leaves the helper unused and the build compiles here"""
        s.p = subprocess.Popen(cfg['ssh'] + ['nice -n 19 python3 -u %s %s %s %s %d %s %s %s' % (cfg['worker'], cfg['root'], cfg['wine'], cfg['prefix'], cfg.get('jobs', 8), cfg.get('maxload', 0),
                                                                                           cfg.get('shm', '-'), cfg.get('shm_cap_gb', 6))],
                               stdin=subprocess.PIPE, stdout=subprocess.PIPE, creationflags=HIDDEN)
        timer = threading.Timer(cfg.get('handshake_s', 600), s.p.kill); timer.daemon = True; timer.start()
        try:
            s.p.stdin.write((json.dumps({'proto': 2, 'env': env, 'md5': md5, 'host': os.environ.get('COMPUTERNAME', ''), 'tree': tree}) + '\n').encode()); s.p.stdin.flush()
        except OSError: pass                                         # a busy/refusing worker answers and exits before reading: read its answer
        a = s.answer()
        if 'need' not in a: s.why = a.get('why') or ['refused']; return
        if a['need']:
            import tarfile, io
            buf = io.BytesIO()
            with tarfile.open(fileobj=buf, mode='w:gz', compresslevel=1) as tf:
                for w in a['need']: tf.add(w, arcname=w[3:].replace('\\', '/'))
            s.p.stdin.write((json.dumps({'tar': base64.b64encode(buf.getvalue()).decode()}) + '\n').encode()); s.p.stdin.flush()
        a = s.answer(); timer.cancel()
        s.ok = bool(a.get('ok')); s.why = a.get('why'); s.sent = a.get('sent', 0); s.ram = a.get('ram') or 'no (%s)' % a.get('disk_why')
    def reader(s):
        try:
            for line in s.p.stdout:
                if not line.lstrip().startswith(b'{'): continue
                d = json.loads(line); s.res[d['id']] = d; s.wait.pop(d['id']).set()
        except Exception as e: log('helper', s.name, 'stream broken (%s), the rest compiles here' % type(e).__name__)
        finally:
            if s in HELPERS: HELPERS.remove(s)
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
        try:
            d = s.send(real, cwd, [src if os.path.isabs(src) else os.path.join(cwd, src)])
        finally: s.slots.release()
        if not d or d['rc']:
            if d: log('helper', s.name, 'unit failed there, compiled here:', os.path.basename(src), d['out'][-200:].strip())
            return None
        with s.lock: s.done += 1; check = s.done in (1, 2, 3) or s.done % 100 == 0
        for w, b in d['files'].items():
            if w.lower().endswith('.obj') and check: w = w + '.remote'   # spot check: the local compile writes the object, then compares
            open(w, 'wb').write(base64.b64decode(b))
        return 'check' if check else 'ok'
def drop_helpers(why):
    """close every helper session (the worker syncs back and frees its lock); later units compile here"""
    for h in list(HELPERS):
        HELPERS.remove(h) if h in HELPERS else None
        try: h.p.stdin.close()
        except (OSError, ValueError): pass
        log('helper', h.name, 'closed:', why)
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
    for d in ([REPO] if REPO.lower() != MAIN.lower() else []) + [MAIN]:
        if os.path.exists(d + '/local.json'):
            c = json.load(open(d + '/local.json'))
            if 'helpers' in c or d == MAIN: return c.get('helpers', [])
    return []
def start_helpers(port):
    cfg = helper_config()
    if not cfg or ONLY: return
    if not os.environ.get('COMPUTERNAME'): log('helpers NOT used: no COMPUTERNAME'); return
    d = os.path.dirname(port.CL); md5 = {d + '\\' + f: hashlib.md5(open(d + '\\' + f, 'rb').read()).hexdigest() for f in ('cl.exe', 'c1.dll', 'c1xx.dll', 'c2.dll')}
    env = {k: v for k, v in port.env.items() if k.upper() in ('INCLUDE', 'LIB')}
    t0 = time.time(); tree = tree_manifest(); log('helpers: tree manifest %d files %.0f s' % (len(tree), time.time() - t0))
    for c in cfg:
        t0 = time.time(); h = Helper(c, env, md5, tree)
        log('helper', c['name'], 'tree delta %d files, %.0f s,' % (h.sent, time.time() - t0), ('ready, RAM folder: %s' % h.ram) if h.ok else 'NOT used: %s' % h.why)
        if h.ok: HELPERS.append(h)

def modules(port):
    """autotrain/compile_tree.py library(): port.overlay, one precompiled pre_x64.h per set of switches, every module and extra"""
    PRE = port.C + r'\pre_x64.h'; heads = {}; lock = threading.Lock()
    def precompiled(defines):
        key = hashlib.sha1('\0'.join(defines).encode()).hexdigest()[:16]
        with lock:
            if key in heads: return heads[key]
            folder = port.C + r'\obj\pch'; os.makedirs(folder, exist_ok=True); source, pch, obj = (folder + '\\' + key + e for e in ('.cpp', '.pch', '.obj'))
            open(source, 'w').write('// precompiled pre_x64.h\n')
            r = compile_cmd([port.CL] + [d for d in defines if not d.startswith('/FI')] + ['/Yc' + PRE, '/FI' + PRE, '/Fp' + pch, '/Fo' + obj, source], T, port.env)
            heads[key] = None if r.returncode else (pch, obj)
            if r.returncode: log('no precompiled header', r.stdout[-600:])
            return heads[key]
    def cached_cl(a):
        if '/E' not in a and '/FI' + PRE in a:
            p = precompiled([x for x in a if x[:2] != '/I' and x[:3] != '/Fo' and x[0] == '/'])
            if p: a = ['/Yu' + PRE, '/Fp' + p[0]] + a
        # (the drive rewrite of the /E text for trees outside C: is gone: vendored port.py entries() keeps #line names on any drive,
        #  tools/build/test_port_entries.py proves the same 1,746 rows for the 39 src modules)
        return compile_cmd([port.CL] + a, port.C, port.env)
    port.cl = cached_cl; os.makedirs(port.C + '/obj', exist_ok=True)
    names = list(port.MOD) + sorted({x for m in port.MOD.values() for x in m.get('extra', [])}); bad = {}; t = time.time(); n = 0
    if ONLY: names = [x for x in names if ONLY.search(x)]; log('--only: %d units' % len(names))
    start_helpers(port)
    with F.ThreadPoolExecutor(J + sum(h.cfg.get('jobs', 8) for h in HELPERS)) as pool:
        futs = [pool.submit(lambda x: port.extra(x) if x.endswith('.cpp') else port.build(x), x) for x in names]
        for fu in F.as_completed(futs):                                 # 18/12: counted as they finish (pool.map waited for the first in list order)
            name, _, error = fu.result()
            n += 1
            if error: bad[name] = error; log('FAILED', name, error[:400])
            if n % 200 == 0: log('modules %d / %d, %.0f s' % (n, len(names), time.time() - t))
    json.dump({'bad': bad, 'instruments': port.INSTRUMENTS, 'pch': [p[1] for p in heads.values() if p]}, open(OUT + '/modules.json', 'w'), indent=1)
    log('modules', len(port.MOD), 'units', len(names), 'failed', len(bad), 'pch', len(heads), 'cl runs', STATS['ran'], 'kept', STATS['cached'], '%.0f s' % (time.time() - t))
    log('slowest cl runs:' + ''.join('\n  %5.0f s  %s' % (s, os.path.basename(f)) for s, f in sorted(TIMES, reverse=True)[:12]))
    json.dump(WHY, open(OUT + '/why.json', 'w'), indent=0)
    top = sorted(WHY['headers'].items(), key=lambda x: -x[1])[:10]
    log('why recompiled (%d units):' % len(WHY['units']) + ''.join('\n  %5d  %s' % (n, f.replace('\\', '/').split('/tree_')[-1].split('/', 1)[-1] if '/tree_' in f.replace('\\', '/') else f) for f, n in top))
    WHY['units'].clear(); WHY['headers'].clear()
    if HELPERS or STATS.get('remote'): log('helpers: %d units compiled remotely, %d spot checks equal' % (STATS.get('remote', 0), STATS.get('checked', 0)))
    for h in HELPERS: h.p.stdin.close()
    drop_helpers('modules done')                                       # runtime/renderer compile here (a closed helper must not get units)
    if FATAL: sys.exit('modules: a helper object differs from main (fail closed): ' + FATAL[0])
    if bad: sys.exit('modules: %d units FAILED (%s): no lib/link/pack from this build' % (len(bad), ' '.join(sorted(bad)[:10])))   # 17/12: B10.41 had 4 FAILED units and exit 0

def build_space():
    """the head of the vendored build.py (flags, tool, rt list, link line), as compile_tree.runtime() reads it"""
    text = open(T + '/build.py').read(); space = {'__file__': T.replace('/', '\\') + '\\build.py', '__name__': 'build'}
    exec(compile(text[:text.index("os.makedirs('game_core/obj'")], 'build.py', 'exec'), space)
    exec(next(l for l in text.split('\n') if l.startswith('rt=[')), space)
    space['lib'] = 'game_core/game_core.lib'; open(T + '/clean/clean.lib', 'ab').close()
    exec(next(l for l in text.split('\n') if l.startswith("L=[tool('link.exe')")), space)
    return space
def runtime():
    os.chdir(T); s = build_space(); os.makedirs('obj/rt', exist_ok=True)
    def one(u):
        src, obj, _ = u
        c = [s['tool']('ml64.exe'), '/nologo', '/c', '/Fo' + obj, src] if src.endswith('.asm') else [s['tool']('cl.exe'), '/nologo', '/c', src, '/Fo' + obj] + s['HOST']
        r = compile_cmd(c, T, s['env'])
        if not r.returncode: return src, ''
        text = (r.stdout + r.stderr).decode('mbcs', 'replace'); errors = [l for l in text.splitlines() if ': error ' in l or ': fatal error ' in l]
        return src, '\n'.join(errors)[:800] if errors else text[-800:]   # 21/12 ww_fix: the errors first; the tail of the warnings hid "C2039 draw" behind C4163
    with F.ThreadPoolExecutor(J) as p: bad = {a: b for a, b in p.map(one, s['rt']) if b}
    for a, b in bad.items(): log('FAILED', a, b[:400])
    log('runtime units', len(s['rt']), 'failed', len(bad))
    if bad: sys.exit('runtime: %d units FAILED' % len(bad))
    if 'res' in s: s['res'](); log('resource', s['RES'], 'from obj/bsp_guest.exe')     # G6.1 (src/x64 build.py res())

def lib(port):
    """port.py lib: clean.lib = every module object in modules.json order, then the extra objects sorted. 'Committed' = present in TREE (a git checkout: tracked files only)"""
    own = {f[len('clean/'):] for f in subprocess.run(['git', '-C', TREE, 'ls-files', '-z', '--', 'clean/own'], capture_output=True, check=True).stdout.decode().split('\0') if f}
    if not own: own = {os.path.relpath(os.path.join(d, f), TREE + '/clean').replace('\\', '/') for d, _, fs in os.walk(TREE + '/clean/own') for f in fs}
    C = port.C; NO = [n for n, m in port.MOD.items() if not os.path.exists(C + '\\obj\\' + n + '.obj') or 'own' in m and 'own/' + m['own'] not in own]
    O = [C + '\\obj\\' + n + '.obj' for n in port.MOD if n not in NO] + sorted({C + '\\obj\\x_' + os.path.basename(x)[:-4] + '.obj' for n, m in port.MOD.items() if n not in NO for x in m.get('extra', [])})
    open(C + '/obj/lib.rsp', 'w').write('\n'.join('"%s"' % o for o in O))
    skip, _ = kept_step('lib', [C + '/obj/lib.rsp'] + O, '', [C + '/clean.lib'])   # buildfarm 17/12: the same objects in the same order = the same library
    if skip and not NO: log('clean.lib kept: %d objects unchanged' % len(O)); return
    r = subprocess.run([next(p + '\\lib.exe' for p in port.P if os.path.exists(p + '\\lib.exe')), '/nologo', '/OUT:' + C + '\\clean.lib', '@' + C + '\\obj\\lib.rsp'], env=port.env, capture_output=True, creationflags=HIDDEN | LOW)
    log('clean.lib', len(O), 'objects, left out:', ' '.join(NO) or 'none', r.stdout.decode('mbcs', 'replace')[-400:]); r.returncode and sys.exit('lib failed')
    save_step('lib', [C + '/obj/lib.rsp'] + O, '', [C + '/clean.lib'])

def watch_library(s):
    d = T + '/obj/watch'; os.makedirs(d, exist_ok=True); o = d + '/word_watch.obj'
    r = compile_cmd([s['tool']('cl.exe'), '/nologo', '/c', word_watch.STAGED, '/Fo' + o] + s['HOST'], T, s['env'])
    if not r.returncode: r = subprocess.run([s['tool']('lib.exe'), '/nologo', '/OUT:' + d + '/' + word_watch.LIBRARY, o], env=s['env'], capture_output=True, creationflags=HIDDEN | LOW)
    if r.returncode: sys.exit('word watch: ' + (r.stdout + r.stderr).decode('mbcs', 'replace')[-800:])
    return word_watch.link_flags(d)
def void_freeze(freeze, why):
    """21.12 (H1A1b): a failed run left the build.json of an earlier good link in the freeze, and pack_player.py packed that old freeze as the new build.
    The freeze is packable only after a run that linked and ended well: a run that is about to write into the freeze (renderer, films, link) moves build.json
    aside (build_prev.json) when it starts and says why in void.txt; finish() writes it back only when that run ended well. A run without those steps leaves
    the freeze (and its build.json) as the last good link made it."""
    if os.path.exists(freeze + '/build.json'): os.replace(freeze + '/build.json', freeze + '/build_prev.json')
    if os.path.isdir(freeze): open(freeze + '/void.txt', 'w').write('%s %s\n' % (time.strftime('%d.%m %H:%M'), why))
def freeze_problems(void=None):
    """the plant of void_freeze: a failed run must leave no build.json, and pack_player.py must refuse that freeze"""
    import tempfile
    void = void or void_freeze; bad = []
    with tempfile.TemporaryDirectory() as d:
        json.dump({'failed': [], 'instruments': [], 'units': 1, 'linked': 'earlier'}, open(d + '/build.json', 'w'))
        void(d, 'selftest: a run with link started (and then failed: finish() writes nothing)')
        if os.path.exists(d + '/build.json'): bad.append('a failed run left build.json of an earlier link')
        r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/pack_player.py', 'selftest_freeze', '--freeze', d, '--out', d + '/out'], capture_output=True, text=True, creationflags=HIDDEN)
        if r.returncode == 0 or 'no package' not in (r.stdout + r.stderr): bad.append('pack_player.py packed a freeze whose run failed: ' + (r.stdout + r.stderr)[-200:])
    return bad
def link():
    os.chdir(T); s = build_space(); os.makedirs(FREEZE, exist_ok=True); mj = json.load(open(OUT + '/modules.json')); pch = mj['pch']
    void_freeze(FREEZE, 'link started')
    if mj['bad']: sys.exit('link: the last modules step had FAILED units: %s' % ' '.join(sorted(mj['bad'])))
    F_ = FREEZE.replace('\\', '/')
    line = [re.sub(r'^/(OUT|PDB|MAP):.*', lambda m: '/%s:%s/boot.%s' % (m[1], F_, {'OUT': 'exe', 'PDB': 'pdb', 'MAP': 'map'}[m[1]]), x) for x in s['L'][2:]] + pch + ['/PDBALTPATH:' + ref_pdb()]
    if WATCH: line += watch_library(s)
    open(OUT + '/link.rsp', 'w').write('\n'.join('"%s"' % x for x in line)); t = time.time()
    r = heavy_run([s['L'][0], '/nologo', '@' + OUT + '/link.rsp'], cwd=T, env=s['env'], creationflags=HIDDEN | LOW)
    text = '\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
    log('link %d s, code %d' % (time.time() - t, r.returncode), text[-1500:]); r.returncode and sys.exit('link failed')
    if WATCH: word_watch.fits(FREEZE + '/boot.exe')
    shutil.copy2(T + '/obj/bsp_guest.exe', FREEZE + '/bsp_guest.exe')
    LINKED.append({'checks': 'skipped: --no-checks (owner decision 22.12)' if NO_CHECKS else 'run', 'failed': [], 'instruments': mj.get('instruments', []) + ['word watch'] * WATCH, 'units': len(json.load(open(T + '/clean/modules.json'))), 'linked': time.strftime('%d.%m %H:%M'), 'commit': subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=REPO, capture_output=True, text=True).stdout.strip(), 'modules_mtime': os.path.getmtime(OUT + '/modules.json')})   # build.json (commit + modules time: pack_player.py refuses a stale freeze, attack_ctl 22.12): written when the whole run ended well (finish)
LINKED = []
def finish():
    """at the end of every run (atexit): build.json (pack_player.py packs only with it) only when this run linked and nothing after it failed; else the freeze is void"""
    if FINISHED and LINKED: json.dump(LINKED[-1], open(FREEZE + '/build.json', 'w'))
    elif LINKED: void_freeze(FREEZE, 'linked, but the run of %s did not end well' % ' '.join(STEPS))

def renderer():
    os.chdir(T); r = heavy_run([sys.executable, '-B', 'renderer/build.py'], cwd=T, env=dict(os.environ, BSP_SRC32=OUT + '/src32'), creationflags=HIDDEN | IDLE)
    log('renderer code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-600:])
    if r.returncode: sys.exit('renderer failed')
    os.makedirs(FREEZE, exist_ok=True); shutil.copy2(T + '/renderer/bsp_r4.dll', FREEZE + '/bsp_r4.dll')

def gen():
    """tools/build/gen.py: the generators in their fixed order (names -> K3 batches of k3/batches.txt -> exe headers); what they change is committed here
    as one 'gen:' commit (only those paths), so agents commit tools and tables and never resolve generated text by hand"""
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/gen.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    text = (r.stdout + r.stderr).decode('mbcs', 'replace').strip(); log('gen code', r.returncode, text[-900:])
    if r.returncode: sys.exit('gen.py failed')
    files = [l for l in open(REPO + '/out/gen_changed.txt').read().split('\n') if l]     # only tracked declared outputs gen.py changed (gen.py OUTPUTS)
    tracked = set(subprocess.run(['git', 'ls-files', '--'] + files, cwd=REPO, capture_output=True, text=True).stdout.split('\n')) if files else set()
    files = [f for f in files if f in tracked]                                         # never an untracked file
    if files:
        subprocess.run(['git', 'add', '--'] + files, cwd=REPO, check=True)
        c = subprocess.run(['git', 'commit', '-q', '-m', 'gen: tools/build/gen.py output (names, K3 batches, exe headers): %d files' % len(files), '--'] + files, cwd=REPO, capture_output=True, text=True)
        log('gen commit', c.returncode, (c.stdout + c.stderr).strip()[-300:]); c.returncode and sys.exit('gen: commit failed')

# --no-checks (22.12, owner: "Bo bai kiem" - check only what must be checked): a release build skips the source checks of the pool (agents run them
# before they commit: player.py names / tools/checks/*). Kept: the guards that keep wrong output out of the build itself - privacy (nothing private
# in the package), and inside the build the byte-for-byte spot checks of helper objects, the freeze guard (build.json only after a good run), FAILED units.
NO_CHECKS = '--no-checks' in sys.argv[1:]
BUILD_GUARDS = ('privacy',)
# --changed BASE (22.12, owner: start the checks only for new code, and check around it): a check runs only when a file changed since BASE (committed,
# staged or not) lies under one of its SCOPE prefixes or is its own script; unlisted checks use DEFAULT_SCOPE (any code or table change). The bookkeeping
# checks (BOOKKEEPING: counts, baselines, ratchets, tables up to date) only WARN in this mode: they never found a crash or a behaviour change.
CHANGED = args[args.index('--changed') + 1] if '--changed' in args else None
DEFAULT_SCOPE = ('src/', 'vendor/', 'assets/ref/', 'tools/checks/', 'tools/native64/', 'tools/lifter/', 'tools/faultsim/abi/')
SCOPE = {'privacy': ('',), 'sea_presets': ('src/x64/renderer/src/host_dx11/ocean_v5/', 'tools/checks/sea_shore/'), 'ocean_ps_check': ('src/x64/renderer/', 'vendor/src32/', 'src/x64/clean/own/ocean'),
         'attack_dive_gate': ('tools/attack/',), 'attack_ctl_table': ('tools/attack_ctl/', 'src/x64/clean/own/attack'),
         'mission_scripts': ('tools/checks/mission_counts.py', 'src/game/script'), 'hud_group_dots': ('src/x64/clean/own/hud',), 'hud_group_dots_selftest': ('src/x64/clean/own/hud',), 'fire_fx': ('src/x64/clean/own/fx/fire_fx', 'src/x64/clean/tests/fx/fire_fx'), 'fire_layer': ('tools/fx/fire/', 'src/x64/clean/own/fx/fire_fx', 'src/x64/clean/own/effects/kept_effects.h'),
         'unit_key': ('tools/build/',), 'pch_key': ('tools/build/',), 'inputs': ('tools/build/', 'src/x64/clean/modules.json'), 'keys': ('tools/keys/', 'tools/msl_groups/inputs_patch.lua', 'src/x64/clean/own/'), 'night_light': ('src/x64/clean/own/fx/night_light', 'src/x64/clean/tests/fx/night_light'), 'video_menu': ('src/x64/clean/own/menu/', 'src/x64/clean/tests/video_menu/', 'src/x64/renderer/src/host_dx11/bsp_r4host.cpp', 'src/x64/d3d9/ring.cpp', 'config/game/bsp_ultra.ini', 'src/game/features/settings.cpp', 'src/game/ui/gui/pause_options/'), 'dispersion': ('src/x64/clean/own/weapons/dispersion.h', 'src/x64/clean/own/weapons/gun_fire.h', 'src/x64/clean/tests/dispersion/'), 'k3_names': ('tools/build/', 'src/x64/k3/'),
         'table_cache': ('tools/checks/table_cache/', 'src/x64/clean/own/exe/', 'src/game/exe/'), 'grade_retarget': ('tools/checks/grade_retarget.py',), 'arrest': ('tools/checks/arrest_check.py', 'src/x64/clean/own/planes/arrest', 'src/x64/clean/tests/arrest/'),
         'row_import_blocks': ('tools/checks/row_import_blocks.py', 'src/x64/clean/own'),
         'menu_maps': ('tools/checks/menu_maps.py', 'src/x64/clean/own/generated_menu/xmenu5966f0c', 'src/x64/clean/own/generated_menu/xmenu58d9e0f', 'src/game/features/last3_list.h'), 'names': ('src/game/exe/', 'src/x64/clean/own/exe/', 'tools/build/exe_names.py', 'tools/lifter/names/')}
TIDY_CHECKS = ('ini_keys', 'tracked_but_ignored', 'dup_files', 'tidy_markers', 'doc_age', 'retired_readers', 'dead_code', 'dup_helpers')   # tidy2 23.12: dead_code, dup_helpers
BOOKKEEPING = set(TIDY_CHECKS) | {'native64_ratchet', 'names', 'tree_drift', 'inputs', 'k3_names', 'table_cache', 'mission_scripts', 'msl_rule_drift', 'guest_field_addr', 'host_locals', 'retired_ranges'}
def changed_files(base):
    """repo paths changed since base: commits base..HEAD, staged and unstaged edits, untracked files"""
    run = lambda *a: subprocess.run(['git', *a], cwd=REPO, capture_output=True, text=True)
    r = run('diff', '--name-only', base + '...HEAD')
    if r.returncode: sys.exit('--changed %s: git diff failed: %s' % (base, r.stderr.strip()[:300]))
    out = set(r.stdout.split('\n')) | set(run('diff', '--name-only', 'HEAD').stdout.split('\n')) | set(run('ls-files', '--others', '--exclude-standard').stdout.split('\n'))
    return sorted(f for f in out if f)
def scoped(jobs, files):
    """(jobs to run, names skipped): a check runs when a changed file lies under its scope or is one of the files of its command line"""
    run, skip = [], []
    for name, cmd in jobs:
        own = [os.path.relpath(c, REPO).replace('\\', '/') for c in cmd if isinstance(c, str) and c.startswith(REPO) and c.endswith('.py')]
        hit = any(f.startswith(p) for f in files for p in SCOPE.get(name, DEFAULT_SCOPE)) or any(f in own for f in files)
        (run if hit else skip).append((name, cmd) if hit else name)
    return run, skip
def checks(steps, missions, strict):
    jobs = []
    if 'names' in steps:
        jobs.append(('tree_drift', [REPO + '/tools/build/tree_drift.py']))
        jobs.append(('names', [REPO + '/tools/build/exe_names.py', 'check']))
        jobs.append(('guest_field_addr', [REPO + '/tools/checks/guest_field_addr.py']))
        jobs.append(('msl_rule_drift', [REPO + '/tools/checks/msl_rule_drift.py']))
        jobs.append(('hud_group_dots_selftest', [REPO + '/tools/checks/hud_group_dots.py', '--selftest']))
        jobs.append(('hud_group_dots', [REPO + '/tools/checks/hud_group_dots.py']))
        jobs.append(('grade_retarget', [REPO + '/tools/checks/grade_retarget.py', '--selftest']))
        jobs.append(('host_locals', [REPO + '/tools/checks/host_locals.py']))
        jobs.append(('retired_network', [REPO + '/tools/checks/retired_network.py', '--selftest']))
        jobs.append(('native64_ratchet', [REPO + '/tools/checks/native64_ratchet.py']))
        for _t in TIDY_CHECKS:   # tidy1 22.12: bookkeeping, WARN only (exit 0); each has a baseline and a --selftest with plants
            jobs.append((_t + '_selftest', [REPO + '/tools/checks/' + _t + '.py', '--selftest']))
            jobs.append((_t, [REPO + '/tools/checks/' + _t + '.py']))
        jobs.append(('twin_rows', [REPO + '/tools/checks/twin_rows.py']))
        jobs.append(('late_writes', [REPO + '/tools/checks/late_writes.py', '--selftest']))
        jobs.append(('fixed_limits', [REPO + '/tools/checks/fixed_limits.py']))
        jobs.append(('utf8_widen', [REPO + '/tools/checks/test_utf8_widen.py']))
        jobs.append(('kept_effects', [REPO + '/tools/checks/kept_effects.py', '--selftest']))
        jobs.append(('sea_presets', [REPO + '/tools/checks/sea_presets.py', '--selftest']))   # J3: every scene has a sea preset; shallow tint only over a bed 0 .. 20 m (WARP); 6 plants
        jobs.append(('ring_ids', [REPO + '/tools/checks/ring_ids.py', '--selftest']))   # every OP_* record op and kHostCap* bit of the game/renderer ring unique, one bit each; 3 plants (B20.8: 0x1B3 and 256 were taken twice)
        jobs.append(('runtime_writes', [REPO + '/tools/checks/runtime_writes.py', '--plant']))   # B20.9: the renderer host writes no file under g_analysis (the installed package; Linux self-test 'not in the manifest'); 4 plants
        jobs.append(('mesh_streams', [REPO + '/tools/build/mesh_streams_check.py']))   # B20.9 (usn05fix): no .mmod mesh past kMaxVertexStreams (USN05 crash, d3a_val_enemy 7 streams) in assets/models + the model overlays here
        jobs.append(('ini_sections', [REPO + '/tools/checks/ini_sections.py', '--selftest']))   # bsp_ultra.ini: whole headers, no section twice, every key C++ reads in its section; plants: the broken comment of 22.12, a section twice, a key moved
        jobs.append(('sea_motion', [REPO + '/src/x64/clean/tests/ships/sea_motion.py']))   # [heel] sea=1: hull, heading and sea bands of the war; plants: every hull the bare slope, spray without heading, every plunge as the sine
        jobs.append(('sea_table', [REPO + '/src/x64/clean/tests/ocean/sea_table.py']))   # [ocean] sea_match=1: the ships feel the Hs the picture shows (within 25 %, WMO 2-6) in every scene; plants: amplitude x3 after the match, ships by F1
        jobs.append(('effect_null_kind', [REPO + '/src/x64/clean/tests/limits/run.py', 'effect_null_kind']))
        jobs.append(('guard_proofs', [REPO + '/tools/checks/guard_proofs.py', '--selftest']))
        jobs.append(('guards', [REPO + '/src/x64/clean/tests/limits/run.py', 'effect_list_guards', 'curve_guards', 'gunnery_candidates', 'network_limits']))
        jobs.append(('local_queue', [REPO + '/src/x64/clean/tests/local_queue/run.py']))   # N1 step 5: the one queue of the local session (nested sends, outcomes, early drop, purge, lock across job threads); 13 plants
        jobs.append(('observers', [REPO + '/src/x64/clean/tests/observers/run.py']))   # H1 B2 observer registry offline (B20.3 crash: find() read a null list for a one-sided pair); 3 plants
        jobs.append(('no_client_role', [REPO + '/tools/checks/no_client_role.py', '--selftest']))   # N1 5c: nothing asks for a client session (role 2); 3 plants
        jobs.append(('host_no_sockets', [REPO + '/tools/checks/host_no_sockets.py', '--selftest']))   # N1 5d: the host of a game alone has no network I/O; 4 plants
        jobs.append(('no_network_console', [REPO + '/tools/checks/no_network_console.py', '--selftest']))   # N1 5d part 3: no network console, statistics, XLive network startup or online members alone; 6 plants
        jobs.append(('adapter_check', [REPO + '/tools/checks/adapter_check.py']))
        jobs.append(('direct_targets', [REPO + '/tools/checks/direct_targets.py', '--selftest']))
        jobs.append(('exe_receivers', [REPO + '/tools/checks/exe_receivers.py', '--selftest']))   # a model-holder exe function (71AD50) never gets a scene node (B20.0 Gun_Fire C000000D)
        jobs.append(('guest_off', [REPO + '/tools/checks/guest_off.py', '--selftest']))   # G1: the translated bodies cut from game_core.lib belong to rows that always run
        jobs.append(('owner_high', [REPO + '/tools/checks/owner_high.py', '--selftest']))
        jobs.append(('retired_ranges', [REPO + '/tools/checks/retired_ranges.py', '--selftest']))
        jobs.append(('native64_unit', [REPO + '/tools/checks/native64_unit.py', '--selftest']))
        jobs.append(('lua_handles', [REPO + '/tools/checks/lua_handles.py', '--selftest']))
        jobs.append(('lua_value_init', [REPO + '/tools/checks/lua_value_init.py', '--selftest']))   # a type ended by LuaObject_Destruct starts empty (B20.5: unfilled racks LuaValue, every mission C0000005 in releaseTracked); 4 plants
        jobs.append(('lua_arg_slot', [REPO + '/src/x64/clean/lua_arg_slot_check.py', '--plant']))   # B20.9 (usn06fix): a LuaObject handed over by value is built in its argument slot (USN06 B66DE0 fault; Windows had the same stale slot entry); plant
        jobs.append(('lua_arg_slot_tree', [REPO + '/src/x64/clean/lua_arg_slot_check.py']))
        jobs.append(('lp64', [REPO + '/src/x64/clean/lp64_check.py']))   # B20.9 (usn06fix): no bare long / guest wchar_t in the code Windows and Linux share
        jobs.append(('lp64_plant', [REPO + '/src/x64/clean/lp64_check.py', '--plant']))
        jobs.append(('shot_class_finish', [REPO + '/tools/checks/shot_class_finish.py', '--selftest']))   # our C++ keeps shot classes finished via 6EAFE0 (B20.8: long torpedo setting via classOfId, no look at +A8h, USNAS C0000005 in BombProjectile_Activate); 4 plants
        jobs.append(('attack_dive_gate', [REPO + '/tools/attack/dive_gate.py', '--selftest']))   # dive release gate replayed on the recorded attack flights; plant: ship moved
        jobs.append(('attack_ctl_table', [REPO + '/tools/attack_ctl/table_check.py', '--selftest']))   # attack_ctl table: in its historical box, flies better than the exe in sim, sim still reproduces ATK_REF2; plants: box, hand edit, empty window
        jobs.append(('arrest', [REPO + '/tools/checks/arrest_check.py', '--selftest']))   # carrier wires: catch only low and on the deck, 2.0-3.5 g within 90 m per class, N landings all stop (not fewer than the old wire), pendant pays back; 6 plants
        if missions:
            jobs.append(('mission_scripts', [REPO + '/tools/checks/mission_counts.py', '--selftest']))
        jobs.append(('menu_maps', [REPO + '/tools/checks/menu_maps.py', '--plant']))   # B20.11b dlcmap: listener 5966F0 looks up map icons on the map its page shows, every mission of the page's group has an icon (B20.11 side campaign pages read address 0 at icon 31); 4 plants
        jobs.append(('row_import_blocks', [REPO + '/tools/checks/row_import_blocks.py', '--selftest']))   # memguard 24.12: a frame block handed to an import / exe function that fills a known structure must hold it (LuaObject 20, SceneTokenizer 0x838: 91 places were short, ASan found them); 3 plants
        jobs.append(('word_watch', [REPO + '/tools/checks/word_watch_check.py']))
        jobs.append(('owned_fields', [REPO + '/tools/checks/owned_fields.py', '--selftest']))
        jobs.append(('owned_trace', [REPO + '/tools/checks/owned_trace.py', '--selftest']))
        jobs.append(('hit_types', [REPO + '/tools/native64/hit_types.py', '--check']))
        jobs.append(('port_copies', [REPO + '/tools/checks/port_copies.py', '--selftest']))
        jobs.append(('ocean_ps_check', [REPO + '/tools/checks/ocean_ps_check.py']))
        jobs.append(('fire_fx', [REPO + '/src/x64/clean/tests/fx/fire_fx.py']))   # [fire_fx]: patch cap, smoke only with fire, bend with the wind, fill budget 0.4 ms (GTX 1650, 5 ships), LOD, burn out, handles; 6 plants
        jobs.append(('fire_layer', [REPO + '/tools/fx/fire/fire_layer.py', 'plants']))   # [fire_fx] data: Effects 1120-1130 = fire_fx.h kLooks, soft, LOD, textures, kept; 9 plants
        jobs.append(('splash_foam_check', [REPO + '/tools/checks/splash_foam_check.py']))   # V6: splash foam packet = CS buffer, CS bound 32 seeds, early-out on 0 seeds; plants: --plant (7)
        jobs.append(('flak_splash', [REPO + '/src/x64/clean/tests/fx/flak_splash.py']))   # V6 [flak_splash]: caps 96 puffs / 24 columns, oldest-first recycle, LOD cull, stale slots, dye; 5 plants
        jobs.append(('night_light', [REPO + '/src/x64/clean/tests/fx/night_light.py']))   # [night] star shells only at night, flares burn out, flare / light caps, searchlight user penalty; 5 plants
        jobs.append(('inputs', [REPO + '/tools/build/inputs_check.py']))
        jobs.append(('scale_fire', [REPO + '/src/x64/clean/tests/scale_fire/run.py', '--plant']))   # flat fire, shell kinds, big-map limits on the staged gun and mount tables, 11 plants
        jobs.append(('spatial_grid', [REPO + '/src/x64/clean/tests/spatial_grid/run.py']))   # the grid's cell follows the scene's border (B20.51 IJN12 STOP: a unit at 47 km wrote outside the 150 x 150 x 400 m grid); 7 plants
        jobs.append(('scene_grid', [REPO + '/tools/checks/scene_grid.py', '--selftest']))   # scene_grid.py's rule = gw_world.h's; plants: unit beyond, border left out, border too small
        jobs.append(('menu_mouse_png', [REPO + '/tools/win4060/flights/menu_mouse.py', '--selftest']))   # a menu shot is judged only when whole (B20.51: 'image file is truncated'); 4 plants
        jobs.append(('realism', [REPO + '/src/x64/clean/tests/realism/run.py', '--plant']))   # open fire, torpedo lead and settings, submerged speed, sensors, night hold (realism.h), 6 plants
        jobs.append(('torpedo_sight', [REPO + '/src/x64/clean/tests/torpedo_sight/run.py', '--plant']))   # [realism] torpedo_wake / torpedo_detect (weapons/torpedo_sight.h): drives, ranges, tracking; 4 plants
        jobs.append(('plane_flaps', [REPO + '/src/x64/clean/tests/plane_flaps/run.py', '--plant']))   # [realism] plane_flaps / flap_flight (planes/flap_rules.h): flaps with the gear, dive brakes in the dive, travel, angles, flight; 6 plants
        jobs.append(('sub_realism', [REPO + '/src/x64/clean/tests/sub_realism/run.py', '--plant']))   # submarine battery by speed (ships/sub_realism.h), 3 plants
        jobs.append(('accel_power', [REPO + '/src/x64/clean/tests/accel_power/run.py', '--plant']))   # [realism] accel_power (ships/accel_power.h, J3): speed curves of 222 classes vs history, AI stop plan, astern, coasting; 6 plants
        jobs.append(('island_life', [REPO + '/src/x64/clean/tests/island_life/run.py', '--plant']))   # J8 island life (fx/birds.h, shaders/island_life): birds within 1.2 km of land, birds_max, scatter on bursts, sway 0 when calm; 4 plants
        jobs.append(('sinking', [REPO + '/src/x64/clean/tests/sinking/run.py', '--plant']))   # [sinking] physics: list to the flooded side, monotone, no capsize from a small flood, counter-flooding, fates; 9 plants
        jobs.append(('fire_team', [REPO + '/src/x64/clean/tests/fire_team/run.py', '--plant']))   # [crew] fire_teams (ships/fire_team.h): stations, hoses, spray, fades; 9 plants + 3 site plants
        jobs.append(('fireteam_layer', [REPO + '/tools/fx/fireteam/fireteam_layer.py', 'plants']))   # fire hose Effects 1170-1171 = fire_team.h, kept, textures; 8 plants
        jobs.append(('damage_model', [REPO + '/src/x64/clean/tests/damage_model/run.py', '--plant']))   # shell vs armour by place, angle, fuse: the simulator's 3000 cases, 12 plants
        jobs.append(('hull_decals', [REPO + '/src/x64/clean/tests/hull_decals/run.py']))   # [damage_fx] hull_decals: marks stay in the ship frame, cap, only where hit, soot, PS builds + layout; 5 plants
        jobs.append(('under_keel', [REPO + '/src/x64/clean/tests/under_keel/run.py', '--plant']))   # smart torpedoes fuzed under the keel: factors, run depth, launchers, 5 plants
        jobs.append(('msl_terrain', [REPO + '/src/x64/clean/tests/msl_terrain/run.py', '--plant']))   # missiles over the Palawan island (bsm_03): terrain following + launch gate, 6 plants
        jobs.append(('hud_readouts', [REPO + '/src/x64/clean/tests/hud_readouts/run.py', '--plant']))   # per-vehicle HUD readouts + submarine O2 (hud_readouts.h, sub_oxygen.h), 13 plants
        jobs.append(('hud_layout', [REPO + '/tools/hud/hud_layout_check.py', '--plant']))   # HUD readout plates (hud_stage layouts) inside their frame, off the game's HUD, on screen at 4:3..21:9; 9 plants
        jobs.append(('airgroup', [REPO + '/src/x64/clean/tests/airgroup/run.py', '--plant']))   # carrier air group presets (planes/airgroup.h): squadrons within the hangar, rearm time, launch-all order, profile per class, defaults for every carrier (airgroup_data.py); 5 + 2 plants
        jobs.append(('aa_rules', [REPO + '/src/x64/clean/tests/weapons/aa_rules.py']))   # [aa]: tracers, puffs, danger, spread, CIWS, merge; 4 plants
        jobs.append(('assault', [REPO + '/src/x64/clean/tests/assault/run.py', '--plant']))   # [assault] landing craft guns aim at the shore, run-in losses 11/22/38 %, 7 plants
        jobs.append(('keys', [REPO + '/tools/keys/keys_patch.py', 'check', '--selftest']))   # mod keys are Controls menu rows; defaults: no key twice in one context (plants: T on X, row gone)
        jobs.append(('sub_keys', [REPO + '/tools/msl_groups/sub_keys_patch.py', 'check', '--selftest']))   # key 5 = one missile of a missile submarine, key 1 no more (msl groups 23.12); 2 plants
        jobs.append(('dispersion', [REPO + '/src/x64/clean/tests/dispersion/run.py']))   # [realism] range dispersion: shells (V0 error) and unguided torpedoes (gyro); plants: no error, flat error
        jobs.append(('video_menu', [REPO + '/src/x64/clean/tests/video_menu/run.py']))   # Options > Graphics and effects / Realism: rows write real keys, defaults = shipped, presets never pick a missing feature, round trip, Low = laptop config; 5 plants
        jobs.append(('unit_key', [REPO + '/tools/build/test_unit_key.py']))
        jobs.append(('pch_key', [REPO + '/tools/build/test_pch_key.py']))
        jobs.append(('k3_names', [REPO + '/tools/build/k3_names_check.py']))
        jobs.append(('table_cache', [REPO + '/tools/checks/table_cache/run.py']))
        jobs.append(('lua64_natives', [REPO + '/tools/build/lua64_natives_check.py']))
        jobs.append(('release_kit', [REPO + '/tools/release/test_release.py', '--quick']))
        jobs.append(('privacy', [REPO + '/tools/checks/privacy_check.py']))
    if 'abi' in steps:
        jobs.append(('abi', [REPO + '/tools/faultsim/abi/abi_check.py', '--out', REPO + '/out/abi_check.tsv'] + (['--strict'] if strict else [])))
    return jobs

def films():
    """bink64.dll (LGPL, the film decoder) from imports/films/bink64 (ffmpeg files + glue): build_bink64.py in the staged tree -> freeze"""
    d = T + '/imports/films/bink64'; dll = FREEZE + '/bink64.dll'
    src = [f for f in glob.glob(d + '/**/*', recursive=True) if os.path.isfile(f) and not f.endswith('.dll')]
    if os.path.exists(dll) and os.path.getmtime(dll) > max(os.path.getmtime(f) for f in src): log('films: bink64.dll up to date'); return
    r = heavy_run([sys.executable, '-B', d + '/build_bink64.py'], cwd=T, creationflags=HIDDEN | IDLE)
    log('films code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-400:])
    if r.returncode: sys.exit('bink64 failed')
    os.makedirs(FREEZE, exist_ok=True); shutil.copy2(d + '/bink64.dll', dll)

# ---- comparison with the B10.11 freeze
def pe_mask(b):
    """offsets that differ between two links of the same input: COFF time stamp, checksum, debug directory time stamps, CodeView GUID + age"""
    b = bytearray(b); pe = struct.unpack_from('<I', b, 0x3C)[0]; b[pe + 8:pe + 12] = bytes(4); opt = pe + 24; b[opt + 64:opt + 68] = bytes(4)
    n = struct.unpack_from('<H', b, pe + 6)[0]; so = opt + struct.unpack_from('<H', b, pe + 20)[0]
    secs = [struct.unpack_from('<8sIIII', b, so + 40 * i) for i in range(n)]
    def off(rva):
        for name, vs, va, rs, ro in secs:
            if va <= rva < va + max(vs, rs): return ro + rva - va
    drva, dsize = struct.unpack_from('<II', b, opt + 112 + 8 * 6)
    if drva:
        d = off(drva)
        for k in range(dsize // 28):
            e = d + 28 * k; b[e + 4:e + 8] = bytes(4); typ, size, rva, ptr = struct.unpack_from('<IIII', b, e + 12)
            if typ == 2 and b[ptr:ptr + 4] == b'RSDS': b[ptr + 4:ptr + 24] = bytes(20)
            elif typ in (13, 16, 20): b[ptr:ptr + size] = bytes(size)       # POGO / repro hash / ex-dllcharacteristics: may carry a hash of the input
    return bytes(b), [(nm.rstrip(b'\0').decode(), va, rs, ro) for nm, vs, va, rs, ro in secs]
def compare():
    lines = []
    for name in ('boot.exe', 'bsp_r4.dll', 'bsp_guest.exe'):
        a, b = FREEZE + '/' + name, REF_FREEZE + '\\' + name
        if not os.path.exists(a): lines.append('%s: not built' % name); continue
        x, y = open(a, 'rb').read(), open(b, 'rb').read()
        if x == y: lines.append('%s: IDENTICAL bytes (%d)' % (name, len(x))); continue
        if len(x) != len(y): lines.append('%s: size differs %d vs reference %d' % (name, len(x), len(y))); continue
        (mx, secs), (my, _) = pe_mask(x), pe_mask(y)
        if mx == my: lines.append('%s: identical except time stamps / PDB GUID (%d bytes)' % (name, len(x))); continue
        diff = [i for i in range(len(mx)) if mx[i] != my[i]] if len(mx) < 50_000_000 else None
        if diff is None:
            import numpy as np; d = np.nonzero(np.frombuffer(mx, np.uint8) != np.frombuffer(my, np.uint8))[0]; diff = d.tolist()
        runs = [];
        for i in diff:
            if runs and i - runs[-1][1] <= 16: runs[-1][1] = i
            else: runs.append([i, i])
        lines.append('%s: %d bytes differ in %d places after masking time stamps' % (name, len(diff), len(runs)))
        for s0, s1 in runs[:12]:
            sec = next((nm for nm, va, rs, ro in secs if ro <= s0 < ro + rs), 'header')
            lines.append('   %s +%X..%X  ours %r  ref %r' % (sec, s0, s1, x[max(0, s0 - 8):s1 + 9][:90], y[max(0, s0 - 8):s1 + 9][:90]))
    open(OUT + '/compare.txt', 'w').write('\n'.join(lines) + '\n'); [log(l) for l in lines]

FINISHED = []
if __name__ == '__main__' and '--selftest-freeze' in sys.argv:
    bad = freeze_problems(); bad += [] if freeze_problems(lambda d, why: None) else ['plant not caught: a void_freeze that leaves build.json']
    print('\n'.join(bad) or 'player.py freeze selftest: ok (a failed run leaves no build.json, pack_player refuses it; 1 plant caught)'); sys.exit(1 if bad else 0)
_PRODUCT = r"""
import msvcrt, os, sys, time
wait, lock, out = sys.argv[1:4]
me = open(wait + '/%d.txt' % os.getpid(), 'a+b'); me.seek(0); msvcrt.locking(me.fileno(), msvcrt.LK_NBLCK, 1); me.write(b'#product selftest pid %d\n' % os.getpid()); me.flush()
f = open(lock, 'a+b'); t = time.time()
while True:
    f.seek(0)
    try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); break
    except OSError: time.sleep(0.2)
    if time.time() - t > 60: open(out, 'w').write('timeout'); sys.exit(1)
open(out, 'w').write('%f' % time.time())
me.seek(0); msvcrt.locking(me.fileno(), msvcrt.LK_UNLCK, 1); me.close()
try: os.replace(wait + '/%d.txt' % os.getpid(), wait + '/done_%d.txt' % os.getpid())   # as heavy_lock: moved (a reader may hold it open)
except OSError: pass
time.sleep(3); open(out, 'a').write(' %f' % time.time())
"""
def selftest_yield(plant=False):
    """B20.9: an experiment build that holds the heavy-build lock in a long one-program step (here: a ticker of 12 s) gives the lock to a product build
    that starts waiting, and its step ends complete after it. plant: the step run as before (subprocess.run, no looking) must FAIL the test"""
    import tempfile
    global KIND, WAITDIR, LOCKFILE, YIELD_GRACE, log
    d = tempfile.mkdtemp(prefix='bsp_yield_'); KIND, WAITDIR, LOCKFILE, YIELD_GRACE = 'experiment', d + '/wait', d + '/lock', 1.0
    said = []; log = lambda *a: said.append(' '.join(map(str, a)))
    heavy_lock()
    ticks = d + '/ticks.txt'
    ticker = [sys.executable, '-c', 'import time\nfor i in range(48):\n    open(%r, "a").write("%%f\\n" %% time.time()); time.sleep(0.25)' % ticks]
    res = {}
    run = (lambda: subprocess.run(ticker, capture_output=True)) if plant else (lambda: heavy_run(ticker))
    th = threading.Thread(target=lambda: res.setdefault('r', run())); th.start(); time.sleep(2)
    got = d + '/product.txt'; pr = subprocess.Popen([sys.executable, '-c', _PRODUCT, WAITDIR, LOCKFILE, got], creationflags=HIDDEN)
    th.join(90); bad = []
    if _lockf[0] is not None: _unlock(_lockf[0]); _lockf[0].close(); _lockf[0] = None
    pr.wait(90)
    t = [float(x) for x in open(ticks).read().split()]; ended = t[-1] if t else 0
    p = open(got).read().split() if os.path.exists(got) else []
    if len(t) != 48 or 'r' not in res or res['r'].returncode: bad.append('the experiment step did not finish whole (%d of 48 ticks)' % len(t))
    if len(p) != 2: bad.append('the product build never got the lock (%s)' % (p or 'no file'))
    else:
        a, b = float(p[0]), float(p[1])
        if a >= ended: bad.append('the product build got the lock only after the experiment step had ended (%.1f s later)' % (a - ended))
        elif any(a + 0.3 < x < b - 0.3 for x in t): bad.append('the experiment step went on while the product build held the lock')
    shutil.rmtree(d, ignore_errors=True)
    return bad, said
if __name__ == '__main__' and '--selftest-yield' in sys.argv:
    bad, said = selftest_yield(); print('\n'.join(said))
    pbad, _ = selftest_yield(plant=True)
    if not pbad: bad.append('plant not caught: a step run without looking at the waiters passed')
    print('\n'.join(bad) or 'player.py yield selftest: ok (an experiment build paused its 12 s step for a waiting product build and finished it after; plant (no looking) caught: %s)' % pbad[0])
    sys.exit(1 if bad else 0)
if __name__ == '__main__':
    import atexit; atexit.register(finish)
    if any(s in STEPS for s in ('renderer', 'films', 'link')): void_freeze(FREEZE, 'a run that writes into the freeze started: %s' % ' '.join(STEPS))
    if WATCH: os.environ['BSP_WORD_WATCH'] = '1'                            # core_c.py: the translated code is checked, too, in a folder of its own
    wait_owner_stops(STEPS, float(args[args.index('--max-wait') + 1]) if '--max-wait' in args else None, OVERRIDE_FLAG in args)
    os.makedirs(OUT, exist_ok=True); log('steps', STEPS, 'jobs', J, 'only', ONLY.pattern if ONLY else '-')
    from check_pool import Batch, default_width
    width = int(args[args.index('--check-jobs') + 1]) if '--check-jobs' in args else default_width(J if any(x in STEPS for x in COMPILE_STEPS) else 0)
    if not 1 <= width <= 4: sys.exit('--check-jobs must be 1 to 4')
    if 'gen' in STEPS: gen()
    held = heavy_lock() if not ONLY and any(s in STEPS for s in ('core', 'modules', 'renderer', 'link')) else None
    if 'names' in STEPS:
        import toolchain
        toolchain.env()  # Create the shared compiler environment before any readers start.
    jobs = checks(STEPS, os.path.isdir('C:/BSP/BSP_Source/out/game/scripts/missions'), os.environ.get('FS_ABI_STRICT', '1') != '0')
    if NO_CHECKS:
        skipped = [n for n, _ in jobs if n not in BUILD_GUARDS]; jobs = [j for j in jobs if j[0] in BUILD_GUARDS]
        log('--no-checks (owner 22.12 "Bo bai kiem"): %d source checks skipped, build guards kept: %s' % (len(skipped), ' '.join(n for n, _ in jobs) or '-'))
    if CHANGED and jobs:
        files = changed_files(CHANGED); jobs, skipped = scoped(jobs, files)
        import check_pool; check_pool.WARN_ONLY.update(BOOKKEEPING)
        log('--changed %s: %d files changed, %d checks run, %d skipped (%s); bookkeeping checks only warn' % (CHANGED, len(files), len(jobs), len(skipped), ' '.join(skipped) or '-'))
    if jobs: log('checks', len(jobs), 'workers', width)
    priority = IDLE if KIND == 'experiment' or OVERRIDE_FLAG in args else LOW
    with Batch(jobs, width, REPO, OUT, log, HIDDEN | priority, '--fresh' in args) as batch:
        try:
            for step, run in [('guest', guest), ('core', core), ('stage', stage)]:
                if step in STEPS:
                    batch.checkpoint(); unit_boundary()                    # B20.9: steps are boundaries too
                    run()
            batch.checkpoint()
            port = port_module() if any(s in STEPS for s in ('overlay', 'modules', 'lib')) else None
            for step in ('overlay', 'modules', 'runtime', 'lib', 'renderer', 'films'):
                if step not in STEPS: continue
                batch.checkpoint(); unit_boundary()
                if step == 'overlay': port.overlay()
                elif step == 'modules': modules(port)
                elif step == 'runtime': runtime()
                elif step == 'lib': lib(port)
                elif step == 'renderer': renderer()
                elif step == 'films': films()
        finally:
            if HELPERS: drop_helpers('build stopped')
    if 'link' in STEPS: unit_boundary(); link()
    if 'compare' in STEPS: compare()
    FINISHED.append(True)
