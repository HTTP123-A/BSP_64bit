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
import base64, concurrent.futures as F, glob, hashlib, json, os, re, shutil, struct, subprocess, sys, threading, time
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
REF_TREE = 'C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain_x'
TREE = REPO + '/' + os.environ.get('G2_TREE', 'src/x64')                                            # the tree that is built
REF_FREEZE = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\autotrain\obj\trains\%s\freeze' % os.environ.get('G2_REF', 'G24')   # B10.15
def ref_pdb():
    """the PDB path written into the reference boot.exe (B10.11/13: trains\\X\\freeze, B10.15: trains\\G24\\freeze); kept so the debug directory matches"""
    try: return re.search(rb'[A-Za-z]:\\[ -~]{1,240}?\\boot\.pdb(?=\0)', open(REF_FREEZE + '\\boot.exe', 'rb').read()).group().decode()
    except (OSError, AttributeError): return 'boot.pdb'
OUT = REPO + '/out/player'; T = OUT + '/tree'; T += '_' * (len(REF_TREE) - len(T)); assert len(T) == len(REF_TREE)
FREEZE = OUT + '/freeze'
# 17/12 lane B: -h/--help prints usage and exits; unknown flags or steps stop here (agents ran "player.py --help" and got a real full build)
ALL_STEPS = ('gen', 'names', 'abi', 'guest', 'core', 'stage', 'overlay', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link', 'compare')
def _check_args(av):
    if any(x in ('-h', '--help', '/?', 'help') for x in av):
        print(''.join(l[2:] if l.startswith('# ') else '' for l in open(__file__, encoding='utf-8').read().split('\n# Inputs')[0].splitlines(True)[:4]).strip())
        print('flags: --jobs N, --only REGEX, --experiment; steps: ' + ' '.join(ALL_STEPS) + ' (no step = all)'); sys.exit(0)
    i = 0
    while i < len(av):
        x = av[i]
        if x in ('--jobs', '--only'):
            if i + 1 >= len(av): sys.exit('player.py: %s needs a value (try --help)' % x)
            i += 2; continue
        if x == '--experiment': i += 1; continue
        if x.startswith('-'): sys.exit('player.py: unknown flag %s (try --help); nothing was built' % x)
        if x not in ALL_STEPS: sys.exit('player.py: unknown step %s (try --help); nothing was built' % x)
        i += 1
_check_args(sys.argv[1:])
args = sys.argv[1:]; J = int(args[args.index('--jobs') + 1]) if '--jobs' in args else 8; J = min(J, 8)
# --only REGEX: build only the module units whose name matches (re.search), for an agent checking its own modules: steps names, stage, overlay, modules;
#   no lib/link (the other objects may be stale); no heavy-build lock. Without --only every build that compiles modules/core takes the heavy-build lock.
ONLY = re.compile(args[args.index('--only') + 1]) if '--only' in args else None
_opt = {args[args.index(o) + 1] for o in ('--jobs', '--only') if o in args}   # --experiment: see heavy_lock()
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
# Heavy-build lock (17/12): one heavy build (core / all modules / link) at a time for every worktree; a Windows file lock in the shared .git folder,
# gone with the process. Priority: a PRODUCT build (default: what lane B packs) comes first. A build started with --experiment (measurements, trials)
# does not take the lock while a product build waits, and yields it at the next unit boundary when one starts waiting (in-flight cl runs finish,
# the lock is released, it waits until no product build waits, then goes on). Waiters announce themselves in .git/bsp_heavy_build.wait/<pid>.txt
# (locked while they live: a dead waiter does not count); the lock text and player.log say who waits since when.
KIND = 'experiment' if '--experiment' in args else 'product'
WAITDIR = COMMON + '/bsp_heavy_build.wait'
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
def waiters():
    """live waiters [(kind, text)] of the heavy-build lock, not this process"""
    out = []
    for n in os.listdir(WAITDIR) if os.path.isdir(WAITDIR) else []:
        if n == '%d.txt' % os.getpid(): continue
        try:
            with open(WAITDIR + '/' + n, 'a+b') as f:
                if _try(f): _unlock(f); continue                         # nobody holds it: a dead waiter's file
                f.seek(1); text = f.read(400).decode('utf-8', 'replace').strip(' \0\n'); m = re.search(r'\b(product|experiment)\b', text)   # byte 0 = the lock
                out.append((m[1] if m else 'product', text))                   # unknown text counts as product (fail safe)
        except OSError: pass
    return out
def heavy_lock():
    os.makedirs(WAITDIR, exist_ok=True); since = time.time(); said = ''
    me = open(WAITDIR + '/%d.txt' % os.getpid(), 'a+b'); _try(me); _text(me,
              ('%s %s pid %d waiting since %s\n' % (KIND, REPO, os.getpid(), time.strftime('%d.%m %H:%M:%S'))).encode()); me.flush()
    f = open(COMMON + '/bsp_heavy_build.lock', 'a+b')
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
        log('heavy-build lock: experiment yields to a product build'); _unlock(_lockf[0]); _lockf[0].close(); _lockf[0] = None
        time.sleep(15); heavy_lock(); _paused[0] = False                    # the product build takes it; we wait until it is done and nobody waits
def log(*a):
    s = time.strftime('%H:%M:%S ') + ' '.join(map(str, a)); print(s, flush=True); open(OUT + '/player.log', 'a').write(s + '\n')

def robocopy(a, b, *more):
    r = subprocess.run(['robocopy', a.replace('/', '\\'), b.replace('/', '\\'), '/MIR', '/NFL', '/NDL', '/NJH', '/NJS', '/NP', '/R:1', '/W:1', *more], capture_output=True)
    if r.returncode >= 8: sys.exit('robocopy %s: %s' % (a, r.stdout.decode('mbcs', 'replace')[-800:]))
def stage():
    keep = [T + '/' + d for d in ('obj', 'clean/obj', 'clean/gen_src', 'clean/wrap', 'game_core', 'clean/clean.lib', 'proto/env64.txt')]
    robocopy(TREE, T, '/XD', *[k.replace('/', '\\') for k in keep[:-2]], '/XF', *[k.replace('/', '\\') for k in keep[-2:]])
    robocopy(REPO + '/vendor/bsp_src/src', OUT + '/bsp_src')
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

def core():
    """game_core.lib from tools/lifter (tools/build/core_c.py: gen_all + gen_more, compile with the GEN flags, lib); objects are kept when unchanged"""
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/core_c.py', '--jobs', str(J), 'gen', 'k2', 'compile', 'lib', 'compare'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('core', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-900:]); r.returncode and sys.exit('core_c.py failed')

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
def deps_sha(note, whole=False):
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
    return hashlib.sha1('\0'.join(parts).encode()).hexdigest()
STATS = {'cached': 0, 'ran': 0}                                        # compile_cmd: cl runs saved / done
TIMES = []                                                             # (seconds, source) of every cl run: the slowest are logged after the modules
class Result:
    def __init__(s, code, out=b'', err=b''): s.returncode, s.stdout, s.stderr = code, out, err
def compile_cmd(command, cwd, env):
    if HELPERS and any(c[:3] == '/Yc' for c in command): [h.pch(command, cwd) for h in list(HELPERS)]   # every helper makes its own .pch (same command)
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
        if os.path.exists(o) and os.path.exists(o + '.key'):
            old = open(o + '.key').read().split('\n')
            if old[0] == key and len(old) > 1 and old[1] == (deps_sha(os.path.join(OUT, 'notes', key + '.json'), yc) or 'no-notes'): STATS['cached'] += 1; return Result(0)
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
        open((obj if os.path.isabs(obj) else os.path.join(cwd, obj)) + '.key', 'w').write(key + '\n' + (deps_sha(os.path.join(OUT, 'notes', key + '.json'), yc) or 'no-notes'))
    d = deps_sha(os.path.join(OUT, 'notes', key + '.json')) if pre else None   # kept only with a header list: without it a header change could not be seen
    if pre and d and not r.returncode and r.stdout:
        os.makedirs(os.path.dirname(pre), exist_ok=True); open(pre + '.txt', 'wb').write(r.stdout); open(pre + '.key', 'w').write(d)
    return Result(r.returncode, r.stdout, r.stderr)

# ---- helper PCs (17/12): main's local.json "helpers": [{"name", "ssh": [...], "worker", "root", "wine", "prefix", "jobs", "maxload"}] (machine names stay
# out of git). Each runs tools/build/remote_cl.py under Wine 11 with main's own cl binaries, the staged tree at the same absolute paths (C: mirror).
# Objects come back into this cache. Fail closed: the 1st-3rd and every 100th remote object of a helper is compiled here too and compared with
# tools/build/objcmp.py (normalises only the time stamp, ?A0x anonymous-namespace hash, PCH symbol); one difference = the build stops (exit 1).
HELPERS, CHECK, FATAL = [], [], []
class Helper:
    def __init__(s, cfg, env, md5):
        s.name, s.cfg, s.n, s.lock, s.wait, s.res = cfg['name'], cfg, 0, threading.Lock(), {}, {}
        s.slots = threading.Semaphore(cfg.get('jobs', 8)); s.pchs = set(); s.done = 0
        s.p = subprocess.Popen(cfg['ssh'] + ['nice -n 19 python3 -u %s %s %s %s %d %s' % (cfg['worker'], cfg['root'], cfg['wine'], cfg['prefix'], cfg.get('jobs', 8), cfg.get('maxload', 0))],
                               stdin=subprocess.PIPE, stdout=subprocess.PIPE, creationflags=HIDDEN)
        s.p.stdin.write((json.dumps({'env': env, 'md5': md5}) + '\n').encode()); s.p.stdin.flush()
        first = json.loads(s.p.stdout.readline() or b'{"ok": false, "why": ["no answer"]}')
        s.ok = first.get('ok'); s.why = first.get('why')
        if s.ok: threading.Thread(target=s.reader, daemon=True).start()
    def reader(s):
        for line in s.p.stdout:
            d = json.loads(line); s.res[d['id']] = d; s.wait.pop(d['id']).set()
        for e in list(s.wait.values()): e.set()                          # the worker ended: every waiting unit compiles here
    def send(s, cmd, cwd, files):
        with s.lock:
            s.n += 1; i = s.n; e = s.wait[i] = threading.Event()
            try: s.p.stdin.write((json.dumps({'id': i, 'cmd': cmd, 'cwd': cwd, 'files': {w: base64.b64encode(open(w, 'rb').read()).decode() for w in files}}) + '\n').encode()); s.p.stdin.flush()
            except OSError: s.wait.pop(i, None); return None
        e.wait(); return s.res.pop(i, None)
    def pch(s, command, cwd):
        fp = next(c for c in command if c[:3] == '/Fp')
        with s.lock:
            if fp in s.pchs: return
            s.pchs.add(fp)
        d = s.send(command, cwd, [command[-1]])
        if not d or d['rc']: log('helper', s.name, 'pch failed: helper off', (d or {}).get('out', '')[-300:]); HELPERS.remove(s) if s in HELPERS else None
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
def remote_slot():
    for h in HELPERS:
        if h.slots.acquire(blocking=False): return h
    return None
def spot(obj, cwd):
    """after a local compile: if this object was a spot check, compare it with the helper's copy (fail closed)"""
    if not obj or not CHECK: return
    o = obj if os.path.isabs(obj) else os.path.join(cwd, obj)
    for h, x in [c for c in CHECK if c[1] == obj]:
        CHECK.remove((h, x)); sys.path.insert(0, REPO + '/tools/build'); import objcmp
        d = objcmp.compare(o, o + '.remote') if os.path.exists(o) and os.path.exists(o + '.remote') else ['missing']
        STATS['checked'] = STATS.get('checked', 0) + 1
        if d: FATAL.append('%s: %s differs from main: %s' % (h.name, os.path.basename(o), '; '.join(d)[:300])); HELPERS.clear()
def start_helpers(port):
    cfg = json.load(open(MAIN + '/local.json')).get('helpers', []) if os.path.exists(MAIN + '/local.json') else []
    if not cfg or ONLY: return
    d = os.path.dirname(port.CL); md5 = {d + '\\' + f: hashlib.md5(open(d + '\\' + f, 'rb').read()).hexdigest() for f in ('cl.exe', 'c1.dll', 'c1xx.dll', 'c2.dll')}
    env = {k: v for k, v in port.env.items() if k.upper() in ('INCLUDE', 'LIB')}
    import tarfile, io
    for c in cfg:
        t0 = time.time()
        p = subprocess.Popen(c['ssh'] + ['mkdir -p %s && tar xzf - -C %s' % (c['root'], c['root'])], stdin=subprocess.PIPE, creationflags=HIDDEN)
        with tarfile.open(fileobj=p.stdin, mode='w|gz') as tf:                # the staged tree, at its path below C:
            tf.add(T, arcname=T[3:], filter=lambda i: None if i.name.lower().endswith(('.obj', '.pch', '.key', '.lib', '.exe', '.dll', '.pdb', '.remote')) else i)
        p.stdin.close(); p.wait()
        h = Helper(c, env, md5); log('helper', c['name'], 'tree sent %.0f s,' % (time.time() - t0), 'ready' if h.ok else 'NOT used: %s' % h.why)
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
        for name, _, error in pool.map(lambda x: port.extra(x) if x.endswith('.cpp') else port.build(x), names):
            n += 1
            if error: bad[name] = error; log('FAILED', name, error[:400])
            if n % 200 == 0: log('modules %d / %d, %.0f s' % (n, len(names), time.time() - t))
    json.dump({'bad': bad, 'pch': [p[1] for p in heads.values() if p]}, open(OUT + '/modules.json', 'w'), indent=1)
    log('modules', len(port.MOD), 'units', len(names), 'failed', len(bad), 'pch', len(heads), 'cl runs', STATS['ran'], 'kept', STATS['cached'], '%.0f s' % (time.time() - t))
    log('slowest cl runs:' + ''.join('\n  %5.0f s  %s' % (s, os.path.basename(f)) for s, f in sorted(TIMES, reverse=True)[:12]))
    if HELPERS or STATS.get('remote'): log('helpers: %d units compiled remotely, %d spot checks equal' % (STATS.get('remote', 0), STATS.get('checked', 0)))
    for h in HELPERS: h.p.stdin.close()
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
        r = compile_cmd(c, T, s['env']); return src, '' if not r.returncode else (r.stdout + r.stderr).decode('mbcs', 'replace')[-800:]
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
    r = subprocess.run([next(p + '\\lib.exe' for p in port.P if os.path.exists(p + '\\lib.exe')), '/nologo', '/OUT:' + C + '\\clean.lib', '@' + C + '\\obj\\lib.rsp'], env=port.env, capture_output=True, creationflags=HIDDEN | LOW)
    log('clean.lib', len(O), 'objects, left out:', ' '.join(NO) or 'none', r.stdout.decode('mbcs', 'replace')[-400:]); r.returncode and sys.exit('lib failed')

def link():
    os.chdir(T); s = build_space(); os.makedirs(FREEZE, exist_ok=True); mj = json.load(open(OUT + '/modules.json')); pch = mj['pch']
    if os.path.exists(FREEZE + '/build.json'): os.replace(FREEZE + '/build.json', FREEZE + '/build_prev.json')
    if mj['bad']: sys.exit('link: the last modules step had FAILED units: %s' % ' '.join(sorted(mj['bad'])))
    F_ = FREEZE.replace('\\', '/')
    line = [re.sub(r'^/(OUT|PDB|MAP):.*', lambda m: '/%s:%s/boot.%s' % (m[1], F_, {'OUT': 'exe', 'PDB': 'pdb', 'MAP': 'map'}[m[1]]), x) for x in s['L'][2:]] + pch + ['/PDBALTPATH:' + ref_pdb()]
    open(OUT + '/link.rsp', 'w').write('\n'.join('"%s"' % x for x in line)); t = time.time()
    r = subprocess.run([s['L'][0], '/nologo', '@' + OUT + '/link.rsp'], cwd=T, env=s['env'], capture_output=True, creationflags=HIDDEN | LOW)
    text = '\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
    log('link %d s, code %d' % (time.time() - t, r.returncode), text[-1500:]); r.returncode and sys.exit('link failed')
    shutil.copy2(T + '/obj/bsp_guest.exe', FREEZE + '/bsp_guest.exe')
    json.dump({'failed': [], 'units': len(json.load(open(T + '/clean/modules.json'))), 'linked': time.strftime('%d.%m %H:%M')}, open(FREEZE + '/build.json', 'w'))   # pack_player.py packs only with this

def renderer():
    os.chdir(T); r = subprocess.run([sys.executable, '-B', 'renderer/build.py'], cwd=T, env=dict(os.environ, BSP_SRC32=OUT + '/src32'), capture_output=True, creationflags=HIDDEN | IDLE)
    log('renderer code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-600:])
    if r.returncode: sys.exit('renderer failed')
    os.makedirs(FREEZE, exist_ok=True); shutil.copy2(T + '/renderer/bsp_r4.dll', FREEZE + '/bsp_r4.dll')

def abi():
    """fault sim B (tools/faultsim/abi): abi_check.py, strict by default (FS_ABI_STRICT=0 = report only): a CERTAIN layout row not in baseline.tsv stops the build"""
    strict = os.environ.get('FS_ABI_STRICT', '1') != '0'
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/faultsim/abi/abi_check.py', '--out', REPO + '/out/abi_check.tsv'] + (['--strict'] if strict else []), cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('abi code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-300:]); r.returncode and sys.exit('abi_check.py --strict failed: see out/abi_check.tsv')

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

def names():
    """tools/build/exe_names.py check (lane E): headers made from exe.tsv are current, no new raw game addresses in src/game or src/x64/clean/own"""
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/exe_names.py', 'check'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('names code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-600:])
    if r.returncode: sys.exit('exe_names.py check failed')
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/inputs_check.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('inputs code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-600:])   # IC_ numbers once each, ours match Inputs.lua
    if r.returncode: sys.exit('inputs_check.py failed')
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/k3_names_check.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('k3 names', r.returncode, r.stdout.decode('mbcs', 'replace').strip()[-300:]); r.returncode and sys.exit('k3_names_check.py failed')
    # privacy (16/12): no machine addresses, user or account names in tracked files (they would reach the published source); docs/git_scan.md lists them on purpose
    r = subprocess.run(['git', 'grep', '-nIE', '|'.join([r'10\.119\.', r'140\.118\.', r'\bngq' r'ua\b', 'M113' '09813', 'phu' 'ong@']), '--', '.', ':!docs/git_scan.md'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    hits = r.stdout.decode('utf-8', 'replace').splitlines(); log('privacy', len(hits), 'tracked lines with a machine address or account name' + ''.join('\n  ' + h[:160] for h in hits[:10]))
    if r.returncode not in (0, 1): sys.exit('privacy check: git grep failed')
    if hits: sys.exit('privacy check failed: %d tracked lines name a machine or account (see above)' % len(hits))

def films():
    """bink64.dll (LGPL, the film decoder) from imports/films/bink64 (ffmpeg files + glue): build_bink64.py in the staged tree -> freeze"""
    d = T + '/imports/films/bink64'; dll = FREEZE + '/bink64.dll'
    src = [f for f in glob.glob(d + '/**/*', recursive=True) if os.path.isfile(f) and not f.endswith('.dll')]
    if os.path.exists(dll) and os.path.getmtime(dll) > max(os.path.getmtime(f) for f in src): log('films: bink64.dll up to date'); return
    r = subprocess.run([sys.executable, '-B', d + '/build_bink64.py'], cwd=T, capture_output=True, creationflags=HIDDEN | IDLE)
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

if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True); log('steps', STEPS, 'jobs', J, 'only', ONLY.pattern if ONLY else '-')
    if 'gen' in STEPS: gen()
    if 'names' in STEPS: names()
    held = heavy_lock() if not ONLY and any(s in STEPS for s in ('core', 'modules', 'renderer', 'link')) else None
    if 'abi' in STEPS: abi()
    if 'guest' in STEPS: guest()
    if 'core' in STEPS: core()
    if 'stage' in STEPS: stage()
    port = port_module() if any(s in STEPS for s in ('overlay', 'modules', 'lib')) else None
    if 'overlay' in STEPS: port.overlay()
    if 'modules' in STEPS: modules(port)
    if 'runtime' in STEPS: runtime()
    if 'lib' in STEPS: lib(port)
    if 'renderer' in STEPS: renderer()     # before the link: boot.exe links renderer/bsp_r4static.lib (G6.3)
    if 'films' in STEPS: films()
    if 'link' in STEPS: link()
    if 'compare' in STEPS: compare()
