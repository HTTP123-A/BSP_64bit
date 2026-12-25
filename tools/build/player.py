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
import sys as _s, os as _o; _s.path.insert(0, _o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '.')); import nowin, heavy_queue, build_env   # no console windows (tools/build/nowin.py)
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
CHECKED = '--checked' in sys.argv[1:]                                     # memguard 23.12: test build that checks every load and store against null / freed / unmapped guest memory (src/x64/watch/mem_check.cpp); out/pchecked
import mem_check
INSTR = word_watch if WATCH else mem_check if CHECKED else None          # the run time a test build links in place of the compiler's (both: cl /fsanitize=kernel-address)
if WATCH and CHECKED: sys.exit('player.py: --word-watch and --checked are two test builds; take one')
OUT = REPO + ('/out/pwatch' if WATCH else '/out/pchecked' if CHECKED else '/out/player'); T = OUT + '/tree'; T += '_' * (len(REF_TREE) - len(T)); assert len(T) == len(REF_TREE)
FREEZE = OUT + '/freeze'
# 17/12 lane B: -h/--help prints usage and exits; unknown flags or steps stop here (agents ran "player.py --help" and got a real full build)
ALL_STEPS = ('gen', 'names', 'abi', 'guest', 'core', 'stage', 'overlay', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link', 'compare')
OVERRIDE_FLAG = '--while-playing=I_AM_THE_OWNER'   # owner only: build while the game runs. The long spelling is on purpose (no accidental use by a worker)
COMPILE_STEPS = ('core', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link')   # steps that run a compiler or the linker
def _check_args(av):
    if any(x in ('-h', '--help', '/?', 'help') for x in av):
        print(''.join(l[2:] if l.startswith('# ') else '' for l in open(__file__, encoding='utf-8').read().split('\n# Inputs')[0].splitlines(True)[:4]).strip())
        print('flags: --jobs N, --check-jobs N, --fresh, --no-checks (release builds: only the build guards run, see BUILD_GUARDS), --changed BASE (only the checks whose inputs changed since BASE; bookkeeping checks warn; e.g. player.py names abi --changed origin/main), --only REGEX, --experiment, --word-watch (a test build into out/pwatch: tools/native64/word_watch.py), --checked (checked-memory test build into out/pchecked: tools/native64/mem_check.py), --max-wait MINUTES (give up waiting for the owner to stop playing); steps: ' + ' '.join(ALL_STEPS) + ' (no step = all)'); sys.exit(0)
    i = 0
    while i < len(av):
        x = av[i]
        if x in ('--jobs', '--check-jobs', '--only', '--max-wait', '--changed'):
            if i + 1 >= len(av): sys.exit('player.py: %s needs a value (try --help)' % x)
            i += 2; continue
        if x in ('--experiment', '--fresh', '--word-watch', '--checked', '--selftest-freeze', '--selftest-yield', '--no-checks') or x == OVERRIDE_FLAG: i += 1; continue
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
NORMAL = 0x20
SLOTS = threading.Semaphore(J)
PLAY_SLOTS = threading.Semaphore(2)                                       # while the owner plays: 2 compilers of this build (idle priority as always)
COMMON = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=REPO, capture_output=True, text=True).stdout.strip() or REPO + '/.git'
MAIN = os.path.dirname(COMMON).replace('\\', '/')                          # the main checkout (local.json, tools/build/playing.py of the owner's PC)
BUILD_ENV = build_env.apply(MAIN, REPO)                                    # 24.12: BSP_GAME_EXE, BSP_DLSS_SDK as in a release build (local.json.release), unless the caller set them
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
# does not take the lock while a product build (24.12: or a train build) waits, and yields it at the next unit boundary when one starts waiting (in-flight cl runs finish,
# the lock is released, it waits until no product build waits, then goes on). Waiters announce themselves in .git/bsp_heavy_build.wait/<pid>.txt
# (locked while they live: a dead waiter does not count) and queue by ticket (24.12, heavy_queue.py: who is next, what older versions see);
# the lock text and player.log say who waits since when; python -B tools/build/heavy_queue.py prints the queue. Test: test_heavy_fifo.py.
# B20.9: the long one-program steps (core_c.py, renderer, bink64, link) yield too (heavy_run: the step's processes are suspended, not lost), and
# every step start is a boundary. Test: python -B tools/build/player.py --selftest-yield (a 12 s step vs a fake product waiter; plant: no looking).
KIND = 'experiment' if '--experiment' in args else 'product'
ONE_THREAD = LOW if KIND == 'experiment' else NORMAL                      # 23.12: single-threaded generator steps (gen.py, name_generated): an Idle gen got ~0 CPU for an hour (Defender busy)
WAITDIR = COMMON + '/bsp_heavy_build.wait'; LOCKFILE = COMMON + '/bsp_heavy_build.lock'
STALL_S = float(os.environ.get('BSP_HEAVY_STALL_S') or 60 * (json.load(open(MAIN + '/local.json')).get('heavy_stall_min', 10) if os.path.exists(MAIN + '/local.json') else 10))
YIELD_POLL = 2.0                                  # heavy_run: s between looks at the waiters
_lockf, _gate, _count, _active, _paused = [None], threading.Lock(), threading.Lock(), [0], [False]
_try, _unlock, _text = heavy_queue.try_lock, heavy_queue.unlock, heavy_queue.write_text
def _alive(pid): return heavy_queue.start_of(pid) is not None
def _tree(pid, skip=None):
    """pid and every process below it (toolhelp snapshot), without those named skip"""
    import ctypes, ctypes.wintypes as w
    class PE(ctypes.Structure):
        _fields_ = [('dwSize', w.DWORD), ('cntUsage', w.DWORD), ('pid', w.DWORD), ('heap', ctypes.c_size_t), ('module', w.DWORD), ('threads', w.DWORD),
                    ('parent', w.DWORD), ('prio', ctypes.c_long), ('flags', w.DWORD), ('exe', ctypes.c_char * 260)]
    k = ctypes.windll.kernel32; k.CreateToolhelp32Snapshot.restype = ctypes.c_void_p
    snap = k.CreateToolhelp32Snapshot(2, 0); e = PE(); e.dwSize = ctypes.sizeof(PE); kids = {}
    ok = k.Process32First(ctypes.c_void_p(snap), ctypes.byref(e))
    while ok:
        if e.exe != skip: kids.setdefault(e.parent, []).append(e.pid)
        ok = k.Process32Next(ctypes.c_void_p(snap), ctypes.byref(e))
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
# 24.12 (t14): the queue. heavy_queue.py says who may try the lock next (release build, train build, experiment that was interrupted, experiment; within one
# rank first come first served). The byte lock on LOCKFILE stays the only thing that keeps two builds apart, as in every older version.
TRAIN = heavy_queue.is_train(REPO)
POLL, TURN_S = 2.0, 60.0                                                # s between looks; s the lock may lie free with nobody ahead of us taking it
_passed = {}                                                            # waiters that let the free lock lie: {(pid, start): CPU time then}; no reason to yield until they move
def better():
    """texts of the live waiters this build gives the lock up for: a release build; for a private experiment a train build too"""
    if KIND != 'experiment': return []
    return [w.text for w in heavy_queue.queue(WAITDIR) if w.pid != os.getpid() and w.rank < (heavy_queue.TRAIN if TRAIN else heavy_queue.RESUMED)
            and not ((w.pid, w.start) in _passed and _passed[w.pid, w.start] == _cpu(_tree(w.pid)))]
def bypassers(queue):
    """texts of the product builds that build WITHOUT the lock (stalled holder, see below). They hold a byte lock of their own; one of an old version only
    shows by its waiter file while it has children (a real waiter has none; conhost is Windows' own)"""
    out = [heavy_queue.text_of(p) or '?' for p in (LOCKFILE + '.bypass%d' % i for i in range(9)) if heavy_queue.held(p)]
    return out + [w.text for w in queue if w.old and w.rank == heavy_queue.PRODUCT and len(_tree(w.pid, skip=b'conhost.exe')) > 1]
def give_up():
    """the lock goes to the one we yield to. We are back in the queue BEFORE it is free (24.12: a short build could end within the old 15 s pause, and a
    new experiment then started beside our paused step)"""
    me = heavy_queue.Place(WAITDIR, KIND, REPO, TRAIN, resumed=True); _unlock(_lockf[0]); _lockf[0].close(); _lockf[0] = None; return me
def heavy_lock(me=None):
    if me is None: refuse_if_busy()
    since = time.monotonic(); said = ''; me = me or heavy_queue.Place(WAITDIR, KIND, REPO, TRAIN)
    f = open(LOCKFILE, 'a+b'); watch = Stall(); free = None; looks = 0
    waited = lambda: time.monotonic() - since
    text = lambda: ('%s %s pid %d since %s (waited %.0f s) start %d%s\n' % (KIND, REPO, os.getpid(), time.strftime('%d.%m %H:%M:%S'), waited(), _START, ' train' if TRAIN else '')).encode()   # lockfix 24.12: pid + start = the holder can be checked (pids are used again)
    while True:
        others, ahead = me.look(); by = bypassers(others); busy = heavy_queue.held(LOCKFILE)
        ahead = [w for w in ahead if not any(re.search(r'\bpid %d\b' % w.pid, t) for t in by)]
        # The lock lies free and those ahead do not take it (suspended, starved, or an old version that waits for one of those): after TURN_S we go on.
        # Only the order suffers. A free lock beside a build that goes on without it does not count.
        if busy or by: free, looks = None, 0
        elif free is None: free, looks = time.monotonic(), 1
        else: looks += 1
        late = free is not None and looks > 5 and time.monotonic() - free >= TURN_S
        if (not ahead or late) and not busy and not by and _try(f):
            _text(f, text())                                             # first our name, then the look at the bypassers; bypass() does it the other way round
            by = bypassers([])
            if not by: break
            _unlock(f)
        holders = ([heavy_queue.text_of(LOCKFILE) or '?'] if busy else []) + by
        why = '; '.join(['held by ' + h for h in holders] + ['before us: ' + w.text for w in ahead]) or 'the lock was just taken'
        if why != said: log('heavy-build lock: %s%s build waits (%.0f s, ticket %d): %s' % (KIND, ' train' if TRAIN else '', waited(), me.number, why)); said = why
        idle = watch.look(holders) if KIND == 'product' else 0
        if idle >= STALL_S * (2 if ahead else 1) and bypass(holders, text()):    # 23.12: a suspended / starved holder must not hold a release build for ever
            log('heavy-build lock: the holder made no progress for %.0f min (no CPU, no log growth): %s; the product build goes on WITHOUT the lock '
                '(its waiter file stays, so the holder yields at its next step boundary if it moves again)' % (idle / 60, '; '.join(holders)))
            threading.Thread(target=late_lock, args=(f, me, text), daemon=True).start(); return None
        time.sleep(POLL)
    for w in ahead:
        _passed[w.pid, w.start] = _cpu(_tree(w.pid)); log('heavy-build lock: the lock lay free for %.0f s and this waiter did not take it, we go first: %s' % (TURN_S, w.text))
    me.leave()
    if waited() > 5: log('heavy-build lock taken after %.0f s' % waited())
    _lockf[0] = f; police(); return f
# 24.12 lockfix (owner: one build per cycle; helm2 --experiment and release B20.12 ran side by side): a release or train build that holds the lock
# suspends every other full build that runs OUTSIDE it (an older player.py does gen / guest / checks before it asks for the lock) and resumes it at its
# end (atexit) - or, when it is killed, the next player.py start resumes it (heavy_queue.resume_orphans). Builds with --only are not
# touched (single units, TRAIN.md rule 2). Test: test_heavy_serial.py (plant: the old order gen-before-lock, and no policing).
_START = heavy_queue.start_of(os.getpid()) or 0
POLICE_S = float(os.environ.get('BSP_HEAVY_POLICE_S', '20'))
_policed, _stop = {}, [False]                                           # pid -> the pids of its tree we suspended; _stop: unpolice() ran
def police(once=False):
    if KIND == 'experiment' and not TRAIN: return
    def look():
        cmd = heavy_queue._cmdlines()
        for pid in heavy_queue.unlocked_builds(WAITDIR, LOCKFILE, os.getpid(), cmd):
            if pid in _policed or _stop[0]: continue
            # review4 item 14: a train build (TRAIN, also with --experiment) freezes experiments only, never a release build that is starting up (it has
            # no waiter file yet and ranks before the train: frozen, it would wait for the whole train build)
            if (TRAIN or KIND != 'product') and '--experiment' not in cmd.get(pid, (0, ''))[1]: continue
            # review4: a build frozen in its gen / core step keeps its I/O slot, one frozen while it waits for a slot stays in front of us there: with no slot left
            # we would wait for ever for the build we froze. Such a build runs on; the next look takes it when it is out of the step.
            if not _slot_left(pid) or any(w[1] == pid for w in io_slots.waiters()): continue
            heavy_queue.record_pause(LOCKFILE, pid, os.getpid()); _policed[pid] = _pause_tree(pid)
            log('heavy-build lock: ONE BUILD AT A TIME: full build pid %d ran outside the lock: suspended until this build ends (%d processes)' % (pid, len(_policed[pid])))
    if once: return look()
    _stop[0] = False
    def loop(f0):
        while _lockf[0] is f0 and not _stop[0]:                                # only while THIS hold lasts, and never after unpolice()
            try: look()
            except Exception as e: log('heavy-build lock: police look failed: %s' % e)
            time.sleep(POLICE_S)
    threading.Thread(target=loop, args=(_lockf[0],), daemon=True).start()
    if not _policed.get('_thread'):
        _policed['_thread'] = []; import atexit; atexit.register(unpolice)
def unpolice():
    _stop[0] = True; time.sleep(0.2)
    for pid, tree in list(_policed.items()):
        if pid == '_thread': continue
        _pause(tree, False); heavy_queue.clear_pause(LOCKFILE, pid); log('heavy-build lock: build pid %d resumed' % pid); _policed.pop(pid, None)
def heavy_first(steps, only):
    """lockfix 24.12: the steps of a run that make it a heavy (full) build; the lock is taken before the first of them, gen included"""
    return not only and any(s in steps for s in heavy_queue.HEAVY_STEPS)
def refuse_if_busy():
    """BSP_HEAVY_NO_WAIT=1: an --experiment build does not queue behind a release / train build that holds or waits: exit 3 (nothing built)"""
    if KIND != 'experiment' or os.environ.get('BSP_HEAVY_NO_WAIT') != '1': return
    t = heavy_queue.text_of(LOCKFILE) if heavy_queue.held(LOCKFILE) else ''
    busy = ([t] if t and ('product' in t.split()[:1] or t.rstrip().endswith('train')) else []) + [w.text for w in heavy_queue.queue(WAITDIR, change=False) if w.rank <= heavy_queue.TRAIN]
    if busy: sys.exit('player.py: REFUSED (BSP_HEAVY_NO_WAIT=1): a release / train build runs or waits: %s; nothing was built' % '; '.join(busy))
def bypass(holders, text):
    """24.12: of two product builds behind the same stalled holder only one may go on without the lock (before, both did, and ran together). It holds
    LOCKFILE.bypass<n> until it has the lock itself; when it stalls too, the next one takes the next n. False = somebody else moved meanwhile, look again"""
    n = next((i for i in range(9) if not heavy_queue.held(LOCKFILE + '.bypass%d' % i)), None)
    b = open(LOCKFILE + '.bypass%d' % n, 'a+b') if n is not None else None
    if not b or not _try(b):
        if b: b.close()
        return False
    _text(b, text)
    now = [heavy_queue.text_of(LOCKFILE + x) or '?' for x in ['.bypass%d' % i for i in range(9) if i != n] + [''] if heavy_queue.held(LOCKFILE + x)]
    if any(t not in holders for t in now): _unlock(b); b.close(); return False
    _bypass.append(b); return True
def late_lock(f, me, text):
    """the build that went on without the lock takes it as soon as the stalled holder is gone or yields, so that no other build starts beside it"""
    while not _try(f): time.sleep(0.5)
    _text(f, text()); _lockf[0] = f; me.leave()
    for b in _bypass: _unlock(b); b.close()
    _bypass.clear()
# 23.12: stalled holder. A product build that waits looks at the holder's process tree (CPU time) and its player.log (size) every STALL_LOOK s;
# when neither moved for STALL_S (local.json "heavy_stall_min", default 10 min; env BSP_HEAVY_STALL_S for tests) it goes on without the lock.
STALL_LOOK = float(os.environ.get('BSP_HEAVY_STALL_LOOK', '60'))
_bypass = []                                                            # the open LOCKFILE.bypass<n> of a product build that goes on without the lock
class Stall:
    def __init__(s): s.key, s.idle, s.last = None, 0.0, None
    def look(s, holders):
        """seconds none of the holders has moved (0 when one moves or cannot be read)"""
        now = time.monotonic()
        if s.last is not None and now - s.last < STALL_LOOK: return s.idle
        gone = min(now - s.last, 3 * STALL_LOOK) if s.last is not None else 0; s.last = now      # 24.12: hours this PC slept are not hours the holder stood still
        keys = [s.key_of(h) for h in holders]
        if not keys or None in keys: s.key, s.idle = None, 0.0
        elif keys != s.key: s.key, s.idle = keys, 0.0
        else: s.idle += gone
        return s.idle
    def key_of(s, holder):
        m = re.search(r'\bpid (\d+)', holder)
        if not m or not _alive(int(m[1])): return None
        repo = re.match(r'\w+ (.+?) pid \d+', holder); log_ = (repo[1] if repo else '') + '/out/player/player.log'
        return int(m[1]), _cpu(_tree(int(m[1]))), os.path.getsize(log_) if os.path.exists(log_) else -1
def _cpu(pids):
    """kernel + user time (100 ns) of these processes"""
    import ctypes
    k = ctypes.windll.kernel32; k.OpenProcess.restype = ctypes.c_void_p; t = 0
    for p in pids:
        h = k.OpenProcess(0x1000, False, p)
        if not h: continue
        a, b, c, d = (ctypes.c_ulonglong() for _ in range(4))
        if k.GetProcessTimes(ctypes.c_void_p(h), ctypes.byref(a), ctypes.byref(b), ctypes.byref(c), ctypes.byref(d)): t += c.value + d.value
        k.CloseHandle(ctypes.c_void_p(h))
    return t
def unit_boundary():
    """an experiment build gives the heavy-build lock to a waiting product build here (between two cl runs)"""
    if KIND != 'experiment' or not (_paused[0] or _lockf[0] is not None and better()): return
    with _gate:                                                            # the other threads stop at the gate meanwhile
        if _lockf[0] is not None and not better(): return
        _paused[0] = True
        while _active[0]: time.sleep(1)                                    # the units already running finish
        drop_helpers('yielded to a waiting build')                         # 18/12: the product build gets the helper too (it found it busy)
        log('heavy-build lock: experiment yields to: ' + '; '.join(better()))
        heavy_lock(give_up()); _paused[0] = False                    # the product build takes it; we wait until it is done and nobody waits
def _slot_left(who=None):
    """24.12: a step paused in the core step keeps its I/O slot (io_slots.py, 2 on this PC). An experiment paused for a train and the train paused for a
    release build would hold both, and the release build would wait for a slot for ever. So we only pause here when a slot is left that no paused build holds.
    who: the build that is to be paused (default: this one). Builds suspended by police() count as paused, too (review4)"""
    who = who or os.getpid()
    pid = lambda i: int((re.search(r'\bpid (\d+)', io_slots._read(io_slots.DIR + '/slot%d.lock' % i)) or [0, 0])[1]) if io_slots._live(io_slots.DIR + '/slot%d.lock' % i) else 0
    held = [pid(i) for i in range(io_slots.N)]
    if who not in held: return True
    waiting = {w.pid for w in heavy_queue.queue(WAITDIR)} | heavy_queue.paused_pids(LOCKFILE)
    return sum(p in waiting for p in held if p != who) < io_slots.N - 1
def call_targets():
    """train 4, 25.12: every address the program can call has code (the owner's two stops, C2B50F and BF5B81: "no C++ there"). In every build that links, with
    --no-checks too: it reads the finished translation, so it starts after the step "core" and runs beside the compiler; 7 plants"""
    return subprocess.Popen([sys.executable, '-B', REPO + '/tools/checks/call_targets.py', '--selftest'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, creationflags=HIDDEN | LOW)


def call_targets_said(p):
    text = p.communicate()[0].strip(); log('call targets code %d\n%s' % (p.returncode, text[-3000:]))
    if p.returncode: sys.exit('call_targets: the program can call an address without code (above): no link')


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
            if _lockf[0] is None or not better() or not _slot_left(): continue
            tree = _pause_tree(p.pid)
            log('heavy-build lock: experiment yields to %s in the middle of %s (%d processes paused)' % ('; '.join(better()), os.path.basename(cmd[2] if len(cmd) > 2 and cmd[1] == '-B' else cmd[0]), len(tree)))
            try: heavy_lock(give_up())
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
    extra = repr(J) + repr(sorted((k, v) for k, v in os.environ.items() if k.startswith(('X32', 'K2_', 'NP', 'GUEST64', 'REF_K2', 'BSP_WORD_WATCH', 'BSP_MEM_CHECK'))))
    skip, _ = kept_step('core', CORE_IN(), extra, [_cc.LIB])
    if skip: log('core kept: inputs and game_core.lib unchanged since its last run'); return
    farmed = ['--helpers'] if helper_config() and not ONLY else []          # 23.12: the core units go to the helper PCs too (tools/build/farm.py)
    with io_slots.Slot('train' if TRAIN and KIND == 'experiment' else KIND, 'core ' + os.path.basename(REPO), log):    # 23.12: one of the machine-wide I/O slots (gen, k2, compile)
      r = heavy_run([sys.executable, '-B', REPO + '/tools/build/core_c.py', '--jobs', str(J), 'gen', 'k2', 'compile', 'lib', 'compare'] + farmed, cwd=REPO, env=dict(os.environ, BSP_BUILD_KIND=KIND), creationflags=HIDDEN | IDLE)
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
    if INSTR and command[0].lower().endswith('cl.exe'): command = command[:1] + INSTR.flags(next(c for c in command[1:] if c.lower().endswith('.cpp') and c[0] != '/')) + command[1:]
    if HCFG and any(c[:3] == '/Yc' for c in command): farm.pch(command, cwd)   # every helper makes its own .pch (same command); units go there when it is done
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
    farmed = HCFG and not text_only and obj and command[0].lower().endswith('cl.exe') and not any(c[:3] == '/Yc' for c in command)
    h = farm.pick(SLOTS) if farmed else None                             # 23.12: a helper slot or a local one, whichever frees first (None = SLOTS held)
    if h:                                                                # a helper compiles it (same cl, same paths); None = failed there: compile here
        r = h.run(real, cwd, next(c for c in command[1:] if c.lower().endswith('.cpp') and c[0] != '/'))
        if r == 'ok': STATS['remote'] = STATS.get('remote', 0) + 1; r = Result(0)
        elif r == 'check': r = None; CHECK.append((h, obj))            # spot check: compile here too, compare below
        else: r = None
    else: r = None
    if r is None:
      if h or not farmed: SLOTS.acquire()
      try:
        play = PLAY_SLOTS if owner_playing() else None
        if play: play.acquire()
        try: t0 = time.time(); r = subprocess.run(real, cwd=cwd, env=env, stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN | IDLE); TIMES.append((time.time() - t0, ('/E ' if text_only else '') + next((c for c in command[1:] if c.lower().endswith(('.cpp', '.asm')) and c[0] != '/'), command[-1])))
        finally:
            if play: play.release()
      finally: SLOTS.release()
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

# 23.12: a Windows helper ("os": "win", worker tools/build/remote_cl_win.py, "python" (default python), "priority" below|normal, no wine/prefix; "locks": flight locks it must hold, tools/build/helper_lock.py;
# "sshguard": machine name for the ssh rate limit). Its objects are spot-checked like the others.
# ---- helper PCs (17/12): local.json "helpers": [{"name", "ssh": [...], "worker", "root", "wine", "prefix", "jobs", "maxload"}] (machine names stay
# out of git; this worktree's local.json first, else the main checkout's). Each runs tools/build/remote_cl.py under Wine 11 with main's own cl binaries,
# the staged tree at the same absolute paths (C: mirror) and main's computer name (env COMPUTERNAME, sent at start, never stored): MSVC hashes
# anonymous-namespace names from it, so the objects are byte-identical to main's (buildfarm 17/12: 3,118/3,118). The tree goes as a delta: the
# helper says which files it lacks (sha1). Objects come back into this cache. Fail closed: the 1st-3rd and every 100th remote object of a helper is
# compiled here too and compared BYTE FOR BYTE; one difference = the build stops (exit 1).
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
import io_slots                                                         # 23.12: machine-wide slots for gen/core, the free-space guard
import farm                                                             # 23.12: Helper, drop_helpers, remote_slot, spot, helper_config (core_c.py uses them too)
from farm import Helper, drop_helpers, remote_slot, spot, helper_config
farm.log, farm.KIND, farm.REPO, farm.MAIN, farm.STATS = log, KIND, REPO, MAIN, STATS
HELPERS, CHECK, FATAL = farm.HELPERS, farm.CHECK, farm.FATAL
HCFG = []                                                               # the helpers configured for this step (connected or still connecting)

def start_helpers(port):
    cfg = helper_config()
    if not cfg or ONLY: return
    if not os.environ.get('COMPUTERNAME'): log('helpers NOT used: no COMPUTERNAME'); return
    d = os.path.dirname(port.CL); md5 = {d + '\\' + f: hashlib.md5(open(d + '\\' + f, 'rb').read()).hexdigest() for f in ('cl.exe', 'c1.dll', 'c1xx.dll', 'c2.dll')}
    env = {k: v for k, v in port.env.items() if k.upper() in ('INCLUDE', 'LIB')}
    t0 = time.time(); tree = tree_manifest(); log('helpers: tree manifest %d files %.0f s' % (len(tree), time.time() - t0))
    HCFG.extend(cfg); farm.connect(cfg, env, md5, tree)                  # 23.12: all helpers at the same time; late ones join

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
    with F.ThreadPoolExecutor(J + sum(c.get('jobs', 8) for c in HCFG)) as pool:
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
    drop_helpers('modules done'); HCFG.clear()                        # runtime/renderer compile here (a closed helper must not get units)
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
    d = T + '/obj/watch'; os.makedirs(d, exist_ok=True); o = d + '/' + os.path.basename(INSTR.STAGED)[:-4] + '.obj'   # word watch or mem check: the run time of the test build
    r = compile_cmd([s['tool']('cl.exe'), '/nologo', '/c', INSTR.STAGED, '/Fo' + o] + s['HOST'], T, s['env'])
    if not r.returncode: r = subprocess.run([s['tool']('lib.exe'), '/nologo', '/OUT:' + d + '/' + INSTR.LIBRARY, o], env=s['env'], capture_output=True, creationflags=HIDDEN | LOW)
    if r.returncode: sys.exit(INSTR.__name__ + ': ' + (r.stdout + r.stderr).decode('mbcs', 'replace')[-800:])
    return INSTR.link_flags(d)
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
    if INSTR: line += watch_library(s)
    open(OUT + '/link.rsp', 'w').write('\n'.join('"%s"' % x for x in line)); t = time.time()
    r = heavy_run([s['L'][0], '/nologo', '@' + OUT + '/link.rsp'], cwd=T, env=s['env'], creationflags=HIDDEN | LOW)
    text = '\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
    log('link %d s, code %d' % (time.time() - t, r.returncode), text[-1500:]); r.returncode and sys.exit('link failed')
    if INSTR: INSTR.fits(FREEZE + '/boot.exe')
    shutil.copy2(T + '/obj/bsp_guest.exe', FREEZE + '/bsp_guest.exe')
    LINKED.append({'checks': 'skipped: --no-checks (owner decision 22.12)' if NO_CHECKS else 'run', 'names': NAMES_SAID[0][:300] if NAMES_SAID else 'ok', 'failed': [], 'instruments': mj.get('instruments', []) + ['word watch'] * WATCH + ['mem check'] * CHECKED, 'units': len(json.load(open(T + '/clean/modules.json'))), 'linked': time.strftime('%d.%m %H:%M'), 'commit': subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=REPO, capture_output=True, text=True).stdout.strip(), 'modules_mtime': os.path.getmtime(OUT + '/modules.json')})   # build.json (commit + modules time: pack_player.py refuses a stale freeze, attack_ctl 22.12): written when the whole run ended well (finish)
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
    with io_slots.Slot('train' if TRAIN and KIND == 'experiment' else KIND, 'gen ' + os.path.basename(REPO), log):     # 23.12: at most local.json "io_slots" (2) I/O-heavy steps at once on this PC
        r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/gen.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | ONE_THREAD)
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
BUILD_GUARDS = ('privacy', 'frame_io')   # frame_io 25.12: a log write in a frame cost 312 ms and no flight before had shown it
# 24.12 (owner: the names limits "only go down"): from 21.12 on every build went --no-checks, so nobody saw the names check fail until 30 files were over their
# limits. It runs in those builds too, beside the compiler; it does not stop them (22.12), but the last lines of the log say so when it fails or did not run.
BUILD_WARNS = ('names',)
def without_checks(jobs):
    """--no-checks: (jobs that still run, names of the others)"""
    kept = BUILD_GUARDS + BUILD_WARNS
    return [j for j in jobs if j[0] in kept], [n for n, _ in jobs if n not in kept]
def names_notice(steps, jobs, result, why=''):
    """what the end of the log says about the names check: '' = it ran and passed. result = (code, text, seconds) of check_pool, None = it did not run"""
    if not any(s in COMPILE_STEPS for s in steps): return ''
    if result is None: return '*** NAMES CHECK NOT RUN%s: python -B tools/build/exe_names.py check ***' % (why or (' (the step "names" was not asked for)' if 'names' not in steps else ''))
    return '' if not result[0] else '*** NAMES CHECK FAILED (this build goes on, the next merge must not): %s ***' % result[1].strip()[:3000]
# --changed BASE (22.12, owner: start the checks only for new code, and check around it): a check runs only when a file changed since BASE (committed,
# staged or not) lies under one of its SCOPE prefixes or is its own script; unlisted checks use DEFAULT_SCOPE (any code or table change). The bookkeeping
# checks (BOOKKEEPING: counts, baselines, ratchets, tables up to date) only WARN in this mode: they never found a crash or a behaviour change.
CHANGED = args[args.index('--changed') + 1] if '--changed' in args else None
DEFAULT_SCOPE = ('src/', 'vendor/', 'assets/ref/', 'tools/checks/', 'tools/native64/', 'tools/lifter/', 'tools/faultsim/abi/')
SCOPE = {'privacy': ('',), 'dlss_linux': ('src/x64/renderer/', 'tools/checks/dlss_linux_check.py'), 'menu_render_keys': ('src/x64/clean/own/menu/', 'src/x64/renderer/src/host_dx11/', 'src/shared/r4_vini.h', 'tools/linux_pkg/bsp.sh', 'tools/checks/menu_render_keys.py'), 'loc_words': ('data/loc/', 'tools/loc/'), 'hardcoded_text': ('data/loc/', 'tools/loc/', 'tools/newmis/', 'src/shared/', 'src/x64/clean/own/', 'src/game/', 'src/x64/d3d9/'), 'player_text': ('src/shared/player_text.h', 'src/x64/clean/own/menu/localization_resolve_key.cpp', 'src/x64/clean/own/generated_effects/xeffects60abd0f_01.cpp', 'src/x64/clean/tests/player_text/'), 'capital_letters': ('src/x64/clean/own/text/', 'src/x64/clean/own/menu/widgets/text_lines.cpp', 'src/x64/clean/own/menu/localization_resolve_key.cpp', 'tools/loc/layout.py', 'src/x64/clean/tests/capital_letters/'), 'objective_rows': ('src/x64/clean/own/menu/objective_', 'src/x64/clean/own/generated_menu/xmenu603120o_01.cpp', 'src/x64/clean/own/generated_menu/xmenu62c2c0f_01.cpp', 'src/game/ui/gui/menu_parts/command_bar.h', 'tools/loc/objective_', 'src/x64/clean/tests/objective_rows/'), 'objective_stage': ('tools/loc/objective_stage.py',), 'sea_presets': ('src/x64/renderer/src/host_dx11/ocean_v5/', 'tools/checks/sea_shore/'), 'ocean_ps_check': ('src/x64/renderer/', 'vendor/src32/', 'src/x64/clean/own/ocean'),
         'attack_dive_gate': ('tools/attack/',), 'attack_ctl_table': ('tools/attack_ctl/', 'src/x64/clean/own/attack'),
         'mission_state': ('src/x64/d3d9/', 'src/x64/clean/own/', 'src/shared/', 'src/x64/renderer/', 'src/x64/runtime/', 'tools/checks/mission_state'),
         'mission_scripts': ('tools/checks/mission_counts.py', 'src/game/script'), 'hud_group_dots': ('src/x64/clean/own/hud', 'src/x64/clean/own/weapons/parts/weapon_groups', 'src/game/weapons/weapon/src/weapon_more4.h', 'src/x64/clean/own/lanec_scene/xscene428d30_01.cpp'), 'hud_group_dots_selftest': ('src/x64/clean/own/hud', 'src/x64/clean/own/weapons/parts/weapon_groups', 'src/game/weapons/weapon/src/weapon_more4.h', 'src/x64/clean/own/lanec_scene/xscene428d30_01.cpp'), 'binoc_view': ('src/game/camera/camera64/', 'src/game/features/camera64_exe', 'src/x64/clean/tests/binoc_view/', 'config/game/bsp_ultra.ini', 'tools/mod/validate/mmodio.py'), 'fire_fx': ('src/x64/clean/own/fx/fire_fx', 'src/x64/clean/tests/fx/fire_fx'), 'fire_layer': ('tools/fx/fire/', 'src/x64/clean/own/fx/fire_fx', 'src/x64/clean/own/effects/kept_effects.h'),
         'unit_key': ('tools/build/',), 'pch_key': ('tools/build/',), 'inputs': ('tools/build/', 'src/x64/clean/modules.json'), 'keys': ('tools/keys/', 'tools/msl_groups/inputs_patch.lua', 'src/x64/clean/own/'), 'night_light': ('src/x64/clean/own/fx/night_light', 'src/x64/clean/tests/fx/night_light'), 'msaa': ('src/x64/clean/own/menu/options/', 'src/x64/clean/tests/msaa/', 'src/x64/renderer/src/host_dx11/', 'src/x64/d3d9/ring.cpp', 'tools/linux_pkg/bsp.sh'), 'video_menu': ('src/x64/clean/own/menu/', 'src/x64/clean/tests/video_menu/', 'src/x64/renderer/src/host_dx11/bsp_r4host.cpp', 'src/x64/d3d9/ring.cpp', 'config/game/bsp_ultra.ini', 'src/game/features/settings.cpp', 'src/game/ui/gui/pause_options/'), 'dispersion': ('src/x64/clean/own/weapons/dispersion.h', 'src/x64/clean/own/weapons/gun_fire.h', 'src/x64/clean/tests/dispersion/'), 'k3_names': ('tools/build/', 'src/x64/k3/'),
         'lx_parity': ('src/x64/', 'tools/linux_pkg/bsp.sh', 'tools/checks/lx_parity'), 'lx_start': ('tools/linux_pkg/bsp.sh', 'src/x64/boot/launcher.cpp', 'src/x64/clean/tests/lx_start/'), 'lx_boot': ('src/x64/clean/linux/boot/', 'src/x64/clean/tests/lx_boot/'), 'lx_stage': ('src/x64/', ),
         'owners': ('src/x64/clean/own/shared/handles.h', 'src/x64/clean/tests/owners/'), 'quiet_memory': ('src/x64/d3d9/', 'src/x64/clean/tests/quiet_memory/'), 'read_ahead': ('src/x64/imports/linux/', 'src/x64/clean/tests/read_ahead/'), 'render_thread': ('src/x64/d3d9/', 'src/x64/clean/tests/render_thread/'),
         'lx_country': ('src/x64/imports/linux/', 'src/x64/clean/tests/lx_country/'), 'lx_picture': ('src/x64/d3d9/', 'src/x64/renderer/', 'src/x64/tests/lx_picture/'), 'host_paths': ('src/x64/runtime/', 'src/x64/imports/', 'src/x64/clean/', 'src/x64/clean/tests/host_paths/'),
         'profile_screen': ('src/x64/imports/', 'src/x64/clean/tests/profile_screen/'), 'jobs': ('src/x64/clean/jobs', 'src/x64/clean/late_fault.h', 'src/x64/d3d9/short_many.h', 'src/x64/clean/own/shared/os_sync.h', 'src/x64/clean/tests/jobs'),
         'table_cache': ('tools/checks/table_cache/', 'src/x64/clean/own/exe/', 'src/game/exe/'), 'grade_retarget': ('tools/checks/grade_retarget.py',), 'arrest': ('tools/checks/arrest_check.py', 'src/shared/entry/plane_kernel.h', 'src/shared/entry/motion_kernel.h', 'src/x64/clean/own/planes/arrest', 'src/x64/clean/tests/arrest/'),
         'frame_threads': ('tools/checks/frame_threads.py', 'tools/checks/frame_statics.tsv', 'src/x64/imports/imp_live.cpp', 'src/x64/clean/own/', 'src/x64/clean/linux/boot/main_linux.cpp', 'src/x64/renderer/src/host_dx11/', 'src/game/core/app_core/src/appc_jobs.h'),
         'thread_order': ('tools/checks/thread_order.py', 'src/shared/perf_overlay.h', 'src/x64/renderer/src/shared/perf_overlay.h', 'src/x64/imports/imp_films.cpp', 'src/x64/imports/imp_fmod.cpp', 'src/x64/renderer/src/host_dx11/bsp_r4host.cpp', 'src/x64/runtime/', 'src/x64/clean/linux/'),
         'step_lifetime': ('tools/checks/step_lifetime.py', 'src/x64/clean/own/', 'src/game/world/game_world/src/'),
         'row_import_blocks': ('tools/checks/row_import_blocks.py', 'src/x64/clean/own'),
         'star_shell_look': ('src/x64/renderer/src/host_dx11/night_light', 'src/x64/renderer/src/host_dx11/bsp_r4host_night.inl', 'src/x64/renderer/tests/night_light', 'tools/checks/star_shell_look.py', 'tools/checks/searchlight_look.py'),
         'searchlight_look': ('src/x64/renderer/src/host_dx11/night_light', 'src/x64/renderer/tests/night_light', 'tools/checks/searchlight_look.py', 'tools/win4060/flights/searchlight_judge.py'),
         'data_limits': ('tools/checks/data_limits.py', 'tools/checks/menu_maps.py', 'src/x64/clean/own/generated_menu/xmenu5966f0c', 'src/x64/clean/own/generated_menu/xmenu58d9e0f', 'src/game/features/last3_list.h', 'src/x64/clean/own/ai/formation_members_on_station.cpp', 'src/x64/clean/own/mission/archive.h', 'src/x64/clean/own/generated_script/xscript9596f0e_types.h', 'src/x64/clean/own/generated_planes/h9f89f0', 'src/x64/clean/own/planes/planes_types.h', 'src/x64/clean/own/script/types.h'),
         'linux_pkg': ('tools/linux_pkg/', 'tools/build/notices_check.py', 'src/x64/package/', 'src/x64/imports/films/bink64/', 'src/x64/clean/linux/media/media.mk'), 'ship_step': ('src/x64/clean/tests/ship_step/', 'src/x64/clean/tests/effects_twin/', 'src/x64/clean/own/ships/', 'src/x64/clean/own/ai/', 'src/x64/clean/own/script/placing', 'src/x64/clean/own/shared/', 'src/x64/clean/own/weapons/realism.h', 'src/x64/clean/own/weapons/scale_fire.h', 'src/x64/clean/port.py', 'src/x64/runtime/'),
         'check_runner': ('tools/scale_release_stage/check_runner.py',),
         'scene_validate': ('tools/checks/scene_validate.py', 'tools/checks/mode_boxes.py', 'tools/checks/scn_enum_check.py', 'tools/checks/class_refs.py', 'tools/missionkit/mklib.py', 'tools/newmis/', 'src/game/world/scene_data/'),
         'model_textures': ('tools/checks/model_textures', 'tools/scale_release_stage/texname_layer.py', 'src/game/core/vfs_asset/'),
         'mission_run': ('tools/checks/mission_run/', 'src/x64/clean/own/lua64/', 'src/x64/clean/own/script/', 'tools/missionkit/'), 'mislogic_layer': ('tools/scale_release_stage/mislogic_',),
         'mission_waits': ('tools/checks/mission_run/', 'src/x64/clean/own/lua64/', 'src/x64/clean/own/script/', 'tools/missionkit/'), 'waitfor_layer': ('tools/scale_release_stage/mislogic_', 'tools/scale_release_stage/waitfor_', 'tools/checks/mission_run/cases_waitfor/'),
         'waitfor_flights': ('tools/balance/',),
         'escort_leg': ('tools/checks/escort_leg.py', 'tools/checks/mode_boxes.py', 'tools/missionkit/mklib.py'), 'escort_layer': ('tools/scale_release_stage/escort_', 'tools/checks/mode_boxes.py'),
         'scn_enum': ('tools/checks/scn_enum_check.py', 'tools/scale_release_stage/scn_enum_layer.py', 'src/game/world/scene_data/'),
         'menu_maps': ('tools/checks/menu_maps.py', 'src/x64/clean/own/generated_menu/xmenu5966f0c', 'src/x64/clean/own/generated_menu/xmenu58d9e0f', 'src/game/features/last3_list.h'), 'names': ('src/game/exe/', 'src/x64/clean/own/exe/', 'tools/build/exe_names.py', 'tools/lifter/names/')}
SCOPE.update({_l: ('src/x64/renderer/src/host_dx11/', 'assets/shaders/', 'tools/checks/' + _l + '.py') for _l in ('sea_look', 'smoke_look', 'terrain_look')})   # lookrender
TIDY_CHECKS = ('ini_keys', 'tracked_but_ignored', 'dup_files', 'tidy_markers', 'doc_age', 'retired_readers', 'dead_code', 'dup_helpers')   # tidy2 23.12: dead_code, dup_helpers
BOOKKEEPING = set(TIDY_CHECKS) | {'check_pool', 'native64_ratchet', 'names', 'tree_drift', 'inputs', 'k3_names', 'table_cache', 'mission_scripts', 'msl_rule_drift', 'guest_field_addr', 'host_locals', 'retired_ranges'}
SCOPE['look_judge'] = ('tools/lookrender/',)
def changed_files(base):
    """repo paths changed since base: commits base..HEAD, staged and unstaged edits, untracked files"""
    run = lambda *a: subprocess.run(['git', *a], cwd=REPO, capture_output=True, text=True)
    r = run('diff', '--name-only', base + '...HEAD')
    if r.returncode: sys.exit('--changed %s: git diff failed: %s' % (base, r.stderr.strip()[:300]))
    out = set(r.stdout.split('\n')) | set(run('diff', '--name-only', 'HEAD').stdout.split('\n')) | set(run('ls-files', '--others', '--exclude-standard').stdout.split('\n'))
    return sorted(f for f in out if f)
SCOPE['film_zoom'] = ('tools/visuals/film_zoom', 'src/game/camera/', 'src/x64/clean/pre_x64.h')
SCOPE['own_includes'] = ('src/x64/clean/', 'tools/checks/own_includes.py')
SCOPE['port_sites'] = ('src/', 'tools/checks/port_sites', 'tools/linux_pkg/bsp.sh')
SCOPE['port_defines'] = ('src/x64/', 'tools/checks/port_defines.py', 'tools/build/player.py')
SCOPE['night_gates'] = ('tools/checks/night_gates.py', 'src/x64/clean/tests/day_clock/', 'src/x64/clean/own/mission/day_clock.h')
SCOPE['big_write'] = ('tools/newmis/', 'tools/missionkit/flights/', 'tools/win4060/flights/PW', 'tools/lookrender/', 'tools/linuxfly/')
def scoped(jobs, files):
    """(jobs to run, names skipped): a check runs when a changed file lies under its scope or is one of the files of its command line"""
    run, skip = [], []
    for name, cmd in jobs:
        own = [os.path.relpath(c, REPO).replace('\\', '/') for c in cmd if isinstance(c, str) and c.startswith(REPO) and c.endswith('.py')]
        hit = any(f.startswith(p) for f in files for p in SCOPE.get(name, DEFAULT_SCOPE)) or any(f in own for f in files)
        (run if hit else skip).append((name, cmd) if hit else name)
    return run, skip
SCOPE['async_log'] = ('src/x64/runtime/async_log.h', 'src/x64/tests/async_log/', 'src/x64/renderer/r4session.h')
SCOPE['frame_owner'] = ('src/x64/runtime/frame_scope.h', 'src/x64/runtime/frame_owner.h', 'src/x64/runtime/hitch_line.h', 'src/x64/runtime/import_parts.h', 'src/x64/tests/frame_owner/')
SCOPE['names_guard'] = ('tools/build/',)
SCOPE['lua_unprotected'] = ('src/x64/clean/own/lua64', 'src/x64/clean/tests/lua_handles/', 'tools/checks/lua_handles.py')
SCOPE['gone_units'] = ('src/x64/clean/own/lua64', 'src/x64/clean/own/script/screens.cpp', 'src/x64/clean/own/generated_', 'src/x64/clean/tests/dead_units/', 'src/x64/clean/tests/lua_handles/lua_host', 'src/x64/clean/tests/script_data.inc', 'tools/checks/lua_handles.py')
SCOPE['sweep'] = ('src/x64/clean/tests/sweep/', 'src/x64/clean/tests/ship_step/run.py', 'src/x64/clean/tests/effects_twin/', 'src/x64/clean/own/shared/answer_places.h', 'src/x64/clean/own/weapons/director/', 'src/x64/clean/own/generated_scene/xscene8f29a0e',
                  'src/x64/clean/own/generated_scene/xscene48a650e', 'src/x64/clean/own/generated_mixed/xshared48dfd0e', 'src/x64/clean/own/generated_ships/xships745a80e', 'src/x64/clean/own/generated_script/xscript8cc850e')
SCOPE['m3_judge'] = ('src/x64/clean/tests/m3_judge/', 'src/x64/clean/linux/boot/m3_check.py')
SCOPE['random_use'] = ('tools/', 'src/x64/clean/own/lua64/', 'src/x64/clean/linux/boot/'); SCOPE['layer_order'] = ('tools/scale_release_stage/', 'tools/loc/loctext_patch.py', 'tools/checks/layer_order.py'); SCOPE['lua_static'] = ('tools/checks/lua_static', 'tools/keys/', 'src/x64/clean/own/script/binding_text.inc'); SCOPE['scene_validate'] = ('tools/checks/scene_validate',)
SCOPE['balance_report'] = ('tools/newmis/',); SCOPE['lock_scope'] = ('tools/win4060/',); SCOPE['linux_verdict'] = ('tools/retire/',); SCOPE['player_flights'] = ('tools/linuxfly/player/', 'src/x64/clean/linux/boot/'); SCOPE['vq_check'] = ('src/', 'vendor/', 'tools/checks/vq_check.py')
SCOPE['merge_faults'] = ('',); SCOPE['merge_faults_plant'] = ('tools/checks/merge_faults.py',)
SCOPE['check_pool'] = ('tools/build/',)
def checks(steps, missions, strict):
    jobs = []
    if 'names' in steps:
        jobs.append(('tree_drift', [REPO + '/tools/build/tree_drift.py']))
        jobs.append(('names', [REPO + '/tools/build/exe_names.py', 'check']))
        jobs.append(('names_guard', [REPO + '/tools/build/test_names_guard.py']))
        jobs.append(('check_pool', [REPO + '/tools/build/test_check_pool.py']))   # 24.12: the list of these jobs = its EXPECTED (a job lost or added in a merge is named), failures stop a build, cache, order
        jobs.append(('guest_field_addr', [REPO + '/tools/checks/guest_field_addr.py']))
        jobs.append(('msl_rule_drift', [REPO + '/tools/checks/msl_rule_drift.py']))
        jobs.append(('hud_lifetime', [REPO + '/tools/checks/hud_lifetime.py', '--selftest']))
        jobs.append(('hud_group_dots_selftest', [REPO + '/tools/checks/hud_group_dots.py', '--selftest']))
        jobs.append(('hud_group_dots', [REPO + '/tools/checks/hud_group_dots.py']))
        jobs.append(('binoc_view', [REPO + '/tools/checks/binoc_view.py', '--plant']))   # binoculars: no own superstructure in front of the eye, eye on the line of sight (owner 23.12); 4 plants
        jobs.append(('grade_retarget', [REPO + '/tools/checks/grade_retarget.py', '--selftest']))
        jobs.append(('host_locals', [REPO + '/tools/checks/host_locals.py']))
        jobs.append(('retired_network', [REPO + '/tools/checks/retired_network.py', '--selftest']))
        jobs.append(('native64_ratchet', [REPO + '/tools/checks/native64_ratchet.py']))
        for _t in TIDY_CHECKS:   # tidy1 22.12: bookkeeping, WARN only (exit 0); each has a baseline and a --selftest with plants
            jobs.append((_t + '_selftest', [REPO + '/tools/checks/' + _t + '.py', '--selftest']))
            jobs.append((_t, [REPO + '/tools/checks/' + _t + '.py']))
        jobs.append(('merge_faults_plant', [REPO + '/tools/checks/merge_faults.py', '--plant']))   # t4pre 24.12: what a merge breaks without a conflict; 10 plants
        jobs.append(('temp_git', [REPO + '/tools/checks/temp_git_check.py', '--plant']))   # t4 24.12: a self-test that makes a git repository must not write into the caller's (GIT_DIR of a hook); 13 plants
        jobs.append(('merge_faults', [REPO + '/tools/checks/merge_faults.py']))
        # t4pre 24.12: self-tests that came with train 4 and that nothing ran (no game data, a second or two each)
        jobs.append(('layer_order', [REPO + '/tools/checks/layer_order.py', '--plant']))   # sweepdata before lua_fix: they repair the same lines
        jobs.append(('balance_report', [REPO + '/tools/newmis/test_balance_report.py']))
        jobs.append(('lock_scope', [REPO + '/tools/win4060/lock_scope_check.py', '--plant']))
        jobs.append(('linux_verdict', [REPO + '/tools/retire/linux_verdict.py', '--selftest']))
        jobs.append(('player_flights', [REPO + '/tools/linuxfly/player/player_check.py', '--selftest']))   # review5 25.12: the flights of a player's way (Accept, the game's own quit): the judge and the steps they are made of
        jobs.append(('vq_check', [REPO + '/tools/checks/vq_check.py', '--plant']))   # 24.12: two branches changed direct page calls and nobody ran this
        jobs.append(('twin_rows', [REPO + '/tools/checks/twin_rows.py']))
        jobs.append(('twin_plants', [REPO + '/tools/checks/twin_plants.py', '--selftest']))   # 24.12: every planted fault of the twin tests still fits its text, one owner line per function; 7 plants
        jobs.append(('late_writes', [REPO + '/tools/checks/late_writes.py', '--selftest']))
        jobs.append(('kept_by_address', [REPO + '/tools/checks/kept_by_address.py', '--selftest']))   # review5 25.12: every table keyed by the address of a game object says what empties it at the end of a mission; 5 plants
        jobs.append(('moved_objects', [REPO + '/tools/checks/moved_objects.py', '--selftest']))   # elevsave 25.12: an object that a list may know by its address is built in the argument slot, never copied there word by word; 4 plants
        jobs.append(('fixed_limits', [REPO + '/tools/checks/fixed_limits.py']))
        jobs.append(('utf8_widen', [REPO + '/tools/checks/test_utf8_widen.py']))
        jobs.append(('kept_effects', [REPO + '/tools/checks/kept_effects.py', '--selftest']))
        jobs.append(('sea_presets', [REPO + '/tools/checks/sea_presets.py', '--selftest']))   # J3: every scene has a sea preset; shallow tint only over a bed 0 .. 20 m (WARP); 6 plants
        jobs.append(('readback_wait', [REPO + '/tools/checks/readback_wait.py']))   # no Map in play that waits for the GPU (Linux: every 30th frame 13-67 ms late); 2 plants
        jobs.append(('frame_io', [REPO + '/tools/checks/frame_io_check.py']))   # no file write, flush or open reached from a frame function (one frame of 329 ms was a log line); in every build, also --no-checks; 7 plants
        jobs.append(('fixed_sleeps', [REPO + '/tools/checks/fixed_sleeps.py']))   # every fixed sleep over 2 ms is in a table with its thread and reason (78 long frames of the owner were one Sleep(100) in the unit gallery); 6 plants
        jobs.append(('windows_macros', [REPO + '/tools/checks/windows_macros.py']))   # a name in our headers that windows.h makes a macro (near, far, small): fine on Linux, no Windows build
        jobs.append(('insert_answers', [REPO + '/tools/checks/insert_answers.py']))   # an insertion of the game answers 12 bytes; 8 bytes for it = a write over the caller's saved registers (25.12: 1 start of 16 stopped)
        jobs.append(('insert_answers_plant', [REPO + '/tools/checks/insert_answers.py', '--plant']))
        jobs.append(('sun_post', [REPO + '/tools/checks/sun_post.py']))   # every pass drawn with the shared vertex shader reads the registers it writes; the sun glare drawn on WARP; 6 plants (24.12: no glare for weeks)
        jobs.append(('ring_ids', [REPO + '/tools/checks/ring_ids.py', '--selftest']))   # every OP_* record op and kHostCap* bit of the game/renderer ring unique, one bit each; 3 plants (B20.8: 0x1B3 and 256 were taken twice)
        jobs.append(('runtime_writes', [REPO + '/tools/checks/runtime_writes.py', '--plant']))   # B20.9: the renderer host writes no file under g_analysis (the installed package; Linux self-test 'not in the manifest'); 4 plants
        jobs.append(('depth_pack', [REPO + '/tools/checks/depth_pack.py', '--plant']))   # horizonline 24.12: no depth shader stores 20 km and more as distance 0 (smoke and clouds cut out in a strip); 3 plants
        jobs.append(('cb_slots', [REPO + '/tools/checks/cb_slots.py', '--plant']))   # shimmer 25.12: one owner per pixel shader constant slot
        jobs.append(('groundbias', [REPO + '/tools/scale_release_stage/groundbias_layer.py', '--selftest']))   # runwayfix 25.12: no runway or road close over the terrain without lift or depth bias (BSM06, Midway flickered from 700 m on); 6 plants
        jobs.append(('depth_from_w', [REPO + '/tools/checks/depth_from_w.py', '--plant']))   # shimmer7 25.12: the game's vertex shaders make z from w with one rounding (z = a*w + b); 3 plants
        jobs.append(('shadow_plane', [REPO + '/tools/checks/shadow_plane.py']))   # shimmer8 25.12: a hull side the sun grazes does not shadow itself; the patched lookup runs on WARP, 3 plants
        jobs.append(('shader_static', [REPO + '/tools/shader_cache/static_check.py', '--selftest']))   # Linux has no HLSL compiler: every compiler call and text option of the renderer is in the sweep that makes the Linux shader cache; 3 plants
        jobs.append(('shader_cache', [REPO + '/tools/shader_cache/shcache.py', 'selftest']))   # the checks of that cache: missing, damaged, stale entry, a flight with a miss; 7 plants
        jobs.append(('package_blobs', [REPO + '/tools/shader_cache/package_blobs.py', 'selftest']))   # a package's compiled shaders belong to its texts by content, no blob of the renderer is chosen by a file date (24.12: palms stood still); 7 plants
        jobs.append(('linux_pkg', [REPO + '/tools/linux_pkg/test_pkg.py']))   # lxverify 24.12: the Linux package's own check (every file = the build host's manifest, reads that differ, a bit flipped while packing or copying); 41 plants
        jobs.append(('mesh_streams', [REPO + '/tools/build/mesh_streams_check.py']))   # B20.9 (usn05fix): no .mmod mesh past kMaxVertexStreams (USN05 crash, d3a_val_enemy 7 streams) in assets/models + the model overlays here
        jobs.append(('damage_parts_plant', [REPO + '/tools/checks/damage_parts.py', '--plant']))   # ship wreck parts (roncs_fizika): exist per damage state, not larger than the section they replace, full mips; 4 plants
        jobs.append(('damage_parts', [REPO + '/tools/checks/damage_parts.py']))   # same over assets/models ships; stock faults in damage_parts_baseline.tsv
        jobs.append(('ini_sections', [REPO + '/tools/checks/ini_sections.py', '--selftest']))   # bsp_ultra.ini: whole headers, no section twice, every key C++ reads in its section; plants: the broken comment of 22.12, a section twice, a key moved
        jobs.append(('sea_motion', [REPO + '/src/x64/clean/tests/ships/sea_motion.py']))   # [heel] sea=1: hull, heading and sea bands of the war; plants: every hull the bare slope, spray without heading, every plunge as the sine
        jobs.append(('sea_table', [REPO + '/src/x64/clean/tests/ocean/sea_table.py']))   # [ocean] sea_match=1: the ships feel the Hs the picture shows (within 25 %, WMO 2-6) in every scene; plants: amplitude x3 after the match, ships by F1
        jobs.append(('effect_null_kind', [REPO + '/src/x64/clean/tests/limits/run.py', 'effect_null_kind']))
        jobs.append(('guard_proofs', [REPO + '/tools/checks/guard_proofs.py', '--selftest']))
        jobs.append(('unchecked_lookups', [REPO + '/tools/checks/unchecked_lookups.py', '--selftest']))   # memreview 24.12: the answer of a lookup used before a test, a script's number as a place, text into a short block; 8 plants
        jobs.append(('guards', [REPO + '/src/x64/clean/tests/limits/run.py', 'effect_list_guards', 'curve_guards', 'gunnery_candidates', 'network_limits']))
        jobs.append(('local_queue', [REPO + '/src/x64/clean/tests/local_queue/run.py']))   # N1 step 5: the one queue of the local session (nested sends, outcomes, early drop, purge, lock across job threads); 13 plants
        jobs.append(('observers', [REPO + '/src/x64/clean/tests/observers/run.py']))   # H1 B2 observer registry offline (B20.3 crash: find() read a null list for a one-sided pair); 3 plants
        jobs.append(('no_client_role', [REPO + '/tools/checks/no_client_role.py', '--selftest']))   # N1 5c: nothing asks for a client session (role 2); 3 plants
        jobs.append(('host_no_sockets', [REPO + '/tools/checks/host_no_sockets.py', '--selftest']))   # N1 5d: the host of a game alone has no network I/O; 4 plants
        jobs.append(('no_network_console', [REPO + '/tools/checks/no_network_console.py', '--selftest']))   # N1 5d part 3: no network console, statistics, XLive network startup or online members alone; 6 plants
        jobs.append(('adapter_check', [REPO + '/tools/checks/adapter_check.py']))
        jobs.append(('direct_targets', [REPO + '/tools/checks/direct_targets.py', '--selftest']))
        jobs.append(('exe_receivers', [REPO + '/tools/checks/exe_receivers.py', '--selftest']))   # a model-holder exe function (71AD50) never gets a scene node (B20.0 Gun_Fire C000000D)
        jobs.append(('call_words', [REPO + '/tools/checks/call_words.py', '--selftest']))   # guestrep2: our calls into the game hand over as many stack words as the exe's function takes; 2 plants
        jobs.append(('guest_off', [REPO + '/tools/checks/guest_off.py', '--selftest']))   # G1: the translated bodies cut from game_core.lib belong to rows that always run
        jobs.append(('ours_runs', [REPO + '/tools/checks/ours_runs.py', '--selftest']))   # our additions lie in rows that run (23.12: [aa] ciws and [realism] open_fire did nothing)
        jobs.append(('owner_high', [REPO + '/tools/checks/owner_high.py', '--selftest']))
        jobs.append(('retired_ranges', [REPO + '/tools/checks/retired_ranges.py', '--selftest']))
        jobs.append(('native64_unit', [REPO + '/tools/checks/native64_unit.py', '--selftest']))
        jobs.append(('lua_handles', [REPO + '/tools/checks/lua_handles.py', '--selftest']))
        jobs.append(('lua_unprotected', [REPO + '/tools/checks/lua_unprotected.py', '--selftest']))   # B20.9: a Lua error outside every pcall names itself; not in the pool it did not link from 249e2b977 on, unseen
        jobs.append(('gone_units', [REPO + '/tools/checks/gone_units.py', '--selftest']))   # sweep 24.12: 260 script functions given a unit that is gone do nothing (USN04 read through 0); 13 plants
        jobs.append(('sweep', [REPO + '/src/x64/clean/tests/sweep/run.py', '--pool']))   # sweep 24.12: a scene word outside its enum (CHG06), a fort without a place for its fire (BSM02), objectives with a unit that is gone (USN04), order targets of 8 threads (JM07)
        jobs.append(('objective_targets', [REPO + '/tools/checks/objective_targets.py', '--selftest']))   # an ended unit or a value that is no table never reaches the read of a vector (USN04, 0000001C, 00000174, 24.12); 12 plants
        jobs.append(('lua_value_init', [REPO + '/tools/checks/lua_value_init.py', '--selftest']))   # a type ended by LuaObject_Destruct starts empty (B20.5: unfilled racks LuaValue, every mission C0000005 in releaseTracked); 4 plants
        jobs.append(('hud_group_start', [REPO + '/tools/checks/hud_group_start.py', '--selftest']))   # sweep 24.12: the HUD's weapon group is set before Lua asks for it (BSM05, BSM09, JM11, JM14 read old text as a group); 5 plants
        jobs.append(('kuser_page', [REPO + '/src/x64/clean/linux/boot/kuser_page_check.py', '--selftest']))   # sweep 24.12: the Linux program carries the clock page 7FFE0000 itself (the heap took it in 1 start of 900); 6 plants; boot.mk runs it on every linked program
        jobs.append(('lua_arg_slot', [REPO + '/src/x64/clean/lua_arg_slot_check.py', '--plant']))   # B20.9 (usn06fix): a LuaObject handed over by value is built in its argument slot (USN06 B66DE0 fault; Windows had the same stale slot entry); plant
        jobs.append(('lua_arg_slot_tree', [REPO + '/src/x64/clean/lua_arg_slot_check.py']))
        jobs.append(('lp64', [REPO + '/src/x64/clean/lp64_check.py']))   # B20.9 (usn06fix): no bare long / guest wchar_t in the code Windows and Linux share
        jobs.append(('lp64_plant', [REPO + '/src/x64/clean/lp64_check.py', '--plant']))
        jobs.append(('shot_class_finish', [REPO + '/tools/checks/shot_class_finish.py', '--selftest']))   # our C++ keeps shot classes finished via 6EAFE0 (B20.8: long torpedo setting via classOfId, no look at +A8h, USNAS C0000005 in BombProjectile_Activate); 4 plants
        jobs.append(('pkg_key', [REPO + '/tools/win4060/test_pkg_key.py']))   # the name of a flight package covers the content of its scripts, one rule in runner and release kit; no command behind a # in a .sh
        jobs.append(('attack_dive_gate', [REPO + '/tools/attack/dive_gate.py', '--selftest']))   # dive release gate replayed on the recorded attack flights; plant: ship moved
        jobs.append(('attack_ctl_table', [REPO + '/tools/attack_ctl/table_check.py', '--selftest']))   # attack_ctl table: in its historical box, flies better than the exe in sim, sim still reproduces ATK_REF2; plants: box, hand edit, empty window
        jobs.append(('arrest', [REPO + '/tools/checks/arrest_check.py', '--selftest']))   # carrier wires: catch only low and on the deck, planned run-out per class and in the game's flight law with the throttle open, N landings all stop (not fewer than the old wire), pendant pays back; 6 plants
        if missions:
            jobs.append(('mission_scripts', [REPO + '/tools/checks/mission_counts.py', '--selftest']))
        jobs.append(('mission_state', [REPO + '/tools/checks/mission_state.py', '--selftest']))
        jobs.append(('menu_maps', [REPO + '/tools/checks/menu_maps.py', '--plant']))   # B20.11b dlcmap: listener 5966F0 looks up map icons on the map its page shows, every mission of the page's group has an icon (B20.11 side campaign pages read address 0 at icon 31); 4 plants
        jobs.append(('data_limits', [REPO + '/tools/checks/data_limits.py', '--plant']))   # memguard 23.12: data counts vs fixed code tables (menu icons, formation slots 24, profile names 250, class ids 4096, attack lists, squadron roster 7); 11 plants
        jobs.append(('frame_threads', [REPO + '/tools/checks/frame_threads.py', '--selftest']))
        jobs.append(('step_lifetime', [REPO + '/tools/checks/step_lifetime.py', '--selftest']))
        jobs.append(('thread_order', [REPO + '/tools/checks/thread_order.py', '--selftest']))
        jobs.append(('row_import_blocks', [REPO + '/tools/checks/row_import_blocks.py', '--selftest']))   # memguard 24.12: a frame block handed to an import / exe function that fills a known structure must hold it (LuaObject 20, SceneTokenizer 0x838: 91 places were short, ASan found them); 3 plants
        jobs.append(('check_runner', [REPO + '/tools/scale_release_stage/check_runner.py', '--selftest']))   # build_release.py --check runs every check: a failure / crash of one hides no other (8 plants)
        jobs.append(('model_textures', [REPO + '/tools/checks/model_textures.py', '--with-layer', '--plant']))   # errskin 24.12: every texture name in every model is found by the game's lookup (ZeroHD without extension = ERROR on every Zero and SBD, B20.8c .. B20.11c); 4 plants. A finished overlay: --layer OVERLAY without --with-layer
        jobs.append(('scn_enum', [REPO + '/tools/checks/scn_enum_check.py', '--with-layer', '--plant']))   # sweep 24.12: every enum word of every scene is in its table (CHG06 / JM08 PlaneCount 45 / 27: the loader reads address 8); the game folder as the scn_enum data layer leaves it; 10 plants
        jobs.append(('lua_static', [REPO + '/tools/checks/lua_static.py', '--selftest']))   # undefined names, nil fields, missing actions in the mission scripts (the data itself: --overlay)
        jobs.append(('lua_fix_layer', [REPO + '/tools/scale_release_stage/lua_fix_layer.py', '--selftest']))   # a fault of a mission script that its edit no longer cures stops the layer; 29 plants
        jobs.append(('random_use', [REPO + '/tools/checks/random_use.py', '--selftest']))   # 25.12: random() of the game's Lua is 0..32766, not 0..1 (SmokeV2: a ship in smoke was never seen); scripts, layer edits, stand-ins of the tests, a run in the game's Lua; 26 plants; a stage: random_use.py OVERLAY
        jobs.append(('word_watch', [REPO + '/tools/checks/word_watch_check.py']))
        jobs.append(('mem_check', [REPO + '/tools/checks/mem_check_check.py']))   # memguard 23.12: player.py --checked names a null / freed / wild access by function + caller and the access still faults; 6 plants
        jobs.append(('owned_fields', [REPO + '/tools/checks/owned_fields.py', '--selftest']))
        jobs.append(('owned_trace', [REPO + '/tools/checks/owned_trace.py', '--selftest']))
        jobs.append(('hit_types', [REPO + '/tools/native64/hit_types.py', '--check']))
        jobs.append(('rt_backends', [REPO + '/tools/checks/rt_backend_check.py', '--selftest']))   # ray tracing: Linux and Windows backend take the same Frame fields, bias, noise; 4 plants
        jobs.append(('rt_gather', [REPO + '/src/x64/renderer/rt_vk/rt_gather_check.py']))   # ray tracing 24.12: the containers and the duplicate key of the caster collection against the standard ones, every bit of the key counts; 9 plants
        jobs.append(('rt_cost_judge', [REPO + '/src/x64/renderer/rt_vk/rt_cost_judge.py', '--selftest']))   # ray tracing 24.12: the judge of an off / on flight pair (agreement, wrong place, freeze, CPU, flags); 9 plants
        jobs.append(('port_copies', [REPO + '/tools/checks/port_copies.py', '--selftest']))
        jobs.append(('flags', [REPO + '/tools/flags/check_flags.py', '--plant']))   # GPU flags (flag_wave.h, flag_packet.h): the cloth, its anchor, the batches, the coverage count; 7 plants
        jobs.append(('flags_judge', [REPO + '/tools/flags/flags_judge.py', '--selftest']))   # the judge of a flight: flags drawn / flags in view < 0.8, more than 2 draws, a texture not found; 5 plants
        jobs.append(('ocean_ps_check', [REPO + '/tools/checks/ocean_ps_check.py']))
        jobs.append(('dlss_linux', [REPO + '/tools/checks/dlss_linux_check.py', '--selftest']))   # look_dlss 24.12: NGX in DXVK's device (driver heap, interface, vector flushes)
        jobs.append(('menu_render_keys', [REPO + '/tools/checks/menu_render_keys.py', '--selftest']))
        jobs.append(('fire_fx', [REPO + '/src/x64/clean/tests/fx/fire_fx.py']))   # [fire_fx]: patch cap, smoke only with fire, bend with the wind, fill budget 0.4 ms (GTX 1650, 5 ships), LOD, burn out, handles; 6 plants
        jobs.append(('fire_layer', [REPO + '/tools/fx/fire/fire_layer.py', 'plants']))   # [fire_fx] data: Effects 1120-1130 = fire_fx.h kLooks, soft, LOD, textures, kept; 9 plants
        jobs.append(('splash_foam_check', [REPO + '/tools/checks/splash_foam_check.py']))   # V6: splash foam packet = CS buffer, CS bound 32 seeds, early-out on 0 seeds; plants: --plant (7)
        jobs.append(('flak_splash', [REPO + '/src/x64/clean/tests/fx/flak_splash.py']))   # V6 [flak_splash]: caps 96 puffs / 24 columns, oldest-first recycle, LOD cull, stale slots, dye; 5 plants
        jobs.append(('night_light', [REPO + '/src/x64/clean/tests/fx/night_light.py']))   # [night] star shells only at night, flares burn out, flare / light caps, searchlight user penalty; 5 plants
        jobs.append(('star_shell_look', [REPO + '/tools/checks/star_shell_look.py']))   # 1 .. 8 star shells drawn off screen: no grey sheet, no white hulls, one shell as before; 4 plants
        jobs.append(('searchlight_look', [REPO + '/tools/checks/searchlight_look.py', '--no-cost']))   # the beam drawn off screen: see-through, no squares, the ship lit; header = shader; plants. The time judge only in a run by hand (busy PC)
        jobs.append(('inputs', [REPO + '/tools/build/inputs_check.py']))
        jobs.append(('scale_fire', [REPO + '/src/x64/clean/tests/scale_fire/run.py', '--plant']))   # flat fire, shell kinds, big-map limits on the staged gun and mount tables, 11 plants
        jobs.append(('spatial_grid', [REPO + '/src/x64/clean/tests/spatial_grid/run.py']))   # the grid's cell follows the scene's border (B20.51 IJN12 STOP: a unit at 47 km wrote outside the 150 x 150 x 400 m grid); 7 plants
        jobs.append(('scene_grid', [REPO + '/tools/checks/scene_grid.py', '--selftest']))   # scene_grid.py's rule = gw_world.h's; plants: unit beyond, border left out, border too small
        jobs.append(('mode_boxes', [REPO + '/tools/checks/mode_boxes.py', '--selftest']))   # which units a skirmish mode makes (its box in MultiPlayMapSizes) = xscene46bd10e_01.cpp's rule; siege11 24.12: moved carriers outside the box; 5 plants
        jobs.append(('m3_judge', [REPO + '/src/x64/clean/tests/m3_judge/run.py']))   # the judge of the Linux input flight (linux/boot/m3_check.py): 4 real good flights pass, 4 real flights without keys and 8 planted logs fail (a leftover swing is no rudder)
        jobs.append(('scene_validate', [REPO + '/tools/checks/scene_validate.py', '--selftest']))   # what counts as a fault of a mission scene (24.12: 118 scenes failed, 8 had one): a plant and a right case for each rule; the scenes: scale_release_stage/scenefix_layer.py --check and scene_validate.py OVERLAY
        jobs.append(('mission_run', [REPO + '/tools/checks/mission_run/mission_run.py', '--selftest']))   # a mission script played to its end in the game's Lua VM and a stand-in world (24.12): a win, a loss, no error, one end, nothing open, nothing lost by a save; slips of the pen; 26 plants
        jobs.append(('mislogic_layer', [REPO + '/tools/scale_release_stage/mislogic_layer.py', '--selftest']))   # the edits of the mission scripts go in once or are refused; the missions: mislogic_layer.py check OVERLAY .. GAME --plant
        jobs.append(('mission_waits', [REPO + '/tools/checks/mission_run/mission_waits.py', '--selftest']))   # a step that waits for what the player can no longer do (25.12, USN01: bombs gone, floor of 0.1, no main attack): must go on or end; 9 plants
        jobs.append(('waitfor_layer', [REPO + '/tools/scale_release_stage/waitfor_layer.py', '--selftest']))   # every edited mission has a case; the missions: waitfor_layer.py check OVERLAY .. GAME --plant
        jobs.append(('waitfor_flights', [REPO + '/tools/balance/waitfor_flights.py', '--selftest']))   # the judge of the four USN01 flights; 10 plants
        jobs.append(('escort_leg', [REPO + '/tools/checks/escort_leg.py', '--selftest']))   # an Escort battle: 10 to 20 minutes at the slowest escorted ship's speed, way free of land and mines, goal in reach, escorts near, attackers in time (map 1: two hours of sailing); 19 plants; the 17 maps: escort_leg.py OVERLAY .. GAME
        jobs.append(('escort_layer', [REPO + '/tools/scale_release_stage/escort_layer.py', '--selftest']))   # the new places of the Escort maps go in once or are refused; the stage: escort_layer.py --check --plant
        jobs.append(('siege_judge', [REPO + '/tools/win4060/flights/siege_judge.py', '--selftest']))   # any Lua error fails a siege flight; 7 plants
        jobs.append(('mouse_steps', [REPO + '/tools/win4060/mouse_steps.py']))   # menu clicks hold in the 4:3 and the wide layout (B20.11c siege11 missed START on the main PC); 3 + 5 plants
        jobs.append(('menu_mouse_png', [REPO + '/tools/win4060/flights/menu_mouse.py', '--selftest']))   # a menu shot is judged only when whole (B20.51: 'image file is truncated'); 4 plants
        jobs.append(('realism', [REPO + '/src/x64/clean/tests/realism/run.py', '--plant']))   # open fire, torpedo lead and settings, submerged speed, sensors, night hold (realism.h), 6 plants
        jobs.append(('feature_tables', [REPO + '/src/x64/clean/tests/feature_tables/run.py', '--plant']))   # a feature that is on has its Lua table in the mission's state and says so (script/feature_tables.h; 24.12: ShipGlobals was in no mission); 10 plants
        jobs.append(('torpedo_sight', [REPO + '/src/x64/clean/tests/torpedo_sight/run.py', '--plant']))   # [realism] torpedo_wake / torpedo_detect (weapons/torpedo_sight.h): drives, ranges, tracking; 4 plants
        jobs.append(('plane_flaps', [REPO + '/src/x64/clean/tests/plane_flaps/run.py', '--plant']))   # [realism] plane_flaps / flap_flight (planes/flap_rules.h): flaps with the gear, dive brakes in the dive, travel, angles, flight; 6 plants
        jobs.append(('loadout_symbol', [REPO + '/src/x64/clean/tests/loadout_symbol/run.py', '--plant']))   # the symbol of a weapon set = its main strike weapon (planes/loadout_symbol.h), all sets of all plane classes, the 30 places that ask; 2 plants; the pictures: tools/loadout_icons/icons_stage.py --check
        jobs.append(('detection', [REPO + '/src/x64/clean/tests/detection/run.py', '--plant']))   # who sees whom (ships/detection.cpp in the row sensor): keys off = 200 answers of the original machine code, each rule at its edge, 40,000 random pairs; 20 plants
        jobs.append(('ship_step', [REPO + '/src/x64/clean/tests/ship_step/run.py', '--quick']))   # 24.12: the ship's step 825F20, throttle ceiling, cruise, look-ahead, sees, GetBorderCross against the frozen translation, keys off = the exe, on = our number; 6 of 69 plants (all by hand: run.py --plant)
        jobs.append(('day_clock', [REPO + '/src/x64/clean/tests/day_clock/run.py', '--plant']))   # is it night (own/mission/day_clock.h): every scene of the game through the rule and every user of the clock, one reader; 19 plants
        jobs.append(('radar_date', [REPO + '/src/x64/clean/tests/radar_date/run.py', '--plant']))   # the surface radar of the day of the battle (ships/radar_date.h): every mission and class has its row, equal to the data where it stands; 32 plants
        jobs.append(('radar_contact', [REPO + '/src/x64/clean/tests/radar_contact/run.py', '--plant']))   # an echo on the radar: who goes for it, who may fire at it, what the radar of that day sees through smoke; 28 plants
        jobs.append(('night_fire', [REPO + '/src/x64/clean/tests/night_fire/run.py', '--plant']))   # from how far a computer ship opens fire at night (weapons/night_fire.h) and its table against history; 54 plants
        jobs.append(('detection_table', [REPO + '/src/x64/clean/tests/detection_table/run.py', '--plant']))   # all rules of who sees whom at once against metres worked out by hand: sensor pass, map rings, captain's hold, torpedo lookouts, fire by radar
        jobs.append(('night_balance', [REPO + '/src/x64/clean/tests/night_balance/run.py', '--test', '--plant']))   # the plotting table of the night missions (who sees, lights up and fires first) keeps the ranges of ships/detection.cpp: 12 ranges
        jobs.append(('night_gates', [REPO + '/tools/checks/night_gates.py', '--selftest']))   # no main objective of a night mission waits for eyes alone (24.12 ALT01, JM10); 6 plants; on the data: the layer nightbal
        jobs.append(('sub_realism', [REPO + '/src/x64/clean/tests/sub_realism/run.py', '--plant']))   # submarine battery by speed (ships/sub_realism.h), 3 plants
        jobs.append(('accel_power', [REPO + '/src/x64/clean/tests/accel_power/run.py', '--plant']))   # [realism] accel_power (ships/accel_power.h, J3): speed curves of 222 classes vs history, AI stop plan, astern, coasting; 6 plants
        jobs.append(('helm_turn', [REPO + '/src/x64/clean/tests/helm_turn/run.py', '--plant']))   # helm2: the rudder of an ordered turn is hard over outside its band (own/ai/helm_math.h), DD / CA / BB 90 and 180 degrees simulated; 4 plants
        jobs.append(('helm_judge', [REPO + '/tools/helm/test_judge.py']))   # the judge of the helm flights: planted logs
        jobs.append(('tactics', [REPO + '/src/x64/clean/tests/tactics/run.py', '--plant']))   # aitactics: threat-aware targets, stand-off then close, fleet merge / split (own/ai/tactics.h); 10 plants + game sites
        jobs.append(('time_compression', [REPO + '/src/x64/clean/tests/time_compression/run.py', '--plant']))   # SetTimeCompression of the scripts (script/time_compression.h): limits, x4 = 4 fixed steps a frame, pause, resets, refusals; header plants + site plants
        jobs.append(('formation_corner', [REPO + '/src/x64/clean/tests/formation_corner/run.py', '--plant']))   # a formation passes every corner of its path (own/ai/path_corner.h): the game's real point-reached step and helm, 13000 voyages in time; 8 rule plants + 14 site plants
        jobs.append(('island_life', [REPO + '/src/x64/clean/tests/island_life/run.py', '--plant']))   # J8 island life (fx/birds.h, shaders/island_life): birds within 1.2 km of land, birds_max, scatter on bursts, sway 0 when calm; 4 plants
        jobs.append(('sinking', [REPO + '/src/x64/clean/tests/sinking/run.py', '--plant']))   # [sinking] physics: list to the flooded side, monotone, no capsize from a small flood, counter-flooding, fates; 9 plants
        jobs.append(('fire_team', [REPO + '/src/x64/clean/tests/fire_team/run.py', '--plant']))   # [crew] fire_teams (ships/fire_team.h): hydrants, nearest-hydrant hoses, the streams; 21 plants + 5 site plants
        if os.path.isdir('D:/BSP_work/b2011/data_B2011/overlay'): jobs.append(('fire_team_hydrants', [REPO + '/tools/mod/fire_team/stations.py', 'verify']))   # every warship class has hydrants on its real deck, no stream goes through the ship (needs the ship models: main PC only)
        if os.path.isdir('D:/BSP_work/b2011/data_B2011/overlay'): jobs.append(('arrest_decks', [REPO + '/tools/mod/arrest/deck_heights.py', 'check', '--plant']))   # the arresting wires of every carrier class are drawn on her drawn deck (needs the ship models: main PC only); 3 plants
        jobs.append(('hoses_judge', [REPO + '/tools/fx/fireteam/hoses_judge.py', '--plant']))   # the judge of a hose flight's log; 7 plants
        jobs.append(('fireteam_layer', [REPO + '/tools/fx/fireteam/fireteam_layer.py', 'plants']))   # fire hose Effects 1170, 1172, 1173 = fire_team.h, kept, textures, the frame row and length the particle code draws; 11 plants
        jobs.append(('damage_model', [REPO + '/src/x64/clean/tests/damage_model/run.py', '--plant']))   # shell vs armour by place, angle, fuse: the simulator's 3000 cases, 12 plants
        jobs.append(('hull_decals', [REPO + '/src/x64/clean/tests/hull_decals/run.py']))   # [damage_fx] hull_decals: marks stay in the ship frame, cap, only where hit, soot, PS builds + layout; 5 plants
        jobs.append(('under_keel', [REPO + '/src/x64/clean/tests/under_keel/run.py', '--plant']))   # smart torpedoes fuzed under the keel: factors, run depth, launchers, 5 plants
        jobs.append(('rail_arm', [REPO + '/src/x64/clean/tests/rail_arm/run.py']))   # the arm launcher of the Perry (missiles/rail_arm.h): turn, lift, fire along the rail, load; forgotten at the mission end; plants
        jobs.append(('msl_terrain', [REPO + '/src/x64/clean/tests/msl_terrain/run.py', '--plant']))   # missiles over the Palawan island (bsm_03): terrain following + launch gate, 6 plants
        jobs.append(('hud_readouts', [REPO + '/src/x64/clean/tests/hud_readouts/run.py', '--plant']))   # per-vehicle HUD readouts + submarine O2 (hud_readouts.h, sub_oxygen.h), 13 plants
        jobs.append(('hud_layout', [REPO + '/tools/hud/hud_layout_check.py', '--plant']))   # HUD readout plates (hud_stage layouts) inside their frame, off the game's HUD, on screen at 4:3..21:9; 9 plants
        for feature in ('aitactics', 'helm', 'carrierproof', 'unitsel', 'dmgparts', 'deployzoom',   # boundaries of the features of train 3 and of B20.10 / B20.11
                        'searchlight', 'flare', 'gpu_flags', 'missile_groups', 'hoses', 'flaps', 'arrest_wire', 'turret_turn'):
            jobs.append((feature, [REPO + '/src/x64/clean/tests/' + feature + '/run.py', '--plant']))
        jobs.append(('gun_arcs', [REPO + '/tools/mod/validate/test_gun_arcs.py', '--plant']))   # the measuring of tools/mod/validate/gun_arcs.py against a ray out of the muzzle; the bore beside the trunnion as plant
        jobs.append(('airgroup', [REPO + '/src/x64/clean/tests/airgroup/run.py', '--plant']))   # carrier air group presets (planes/airgroup.h): squadrons within the hangar, rearm time, launch-all order, profile per class, defaults for every carrier (airgroup_data.py); 5 + 2 plants
        jobs.append(('hardcoded_text', [REPO + '/tools/checks/hardcoded_text.py', '--selftest']))   # no text of the player outside data/loc: C++ and the repo's Lua, 4 languages, places for values, glyphs; 8 plants
        jobs.append(('loc_words', [REPO + '/tools/checks/loc_words.py', '--selftest']))   # the four translations: one wording per glossary term, no English left over, no other language; 10 plants
        jobs.append(('player_text', [REPO + '/src/x64/clean/tests/player_text/run.py', '--plant']))   # texts put together at run time (src/shared/player_text.h): format + values looked up apart; 2 plants
        jobs.append(('capital_letters', [REPO + '/src/x64/clean/tests/capital_letters/run.py', '--plant']))   # own/text/capital_letters.h: every Vietnamese letter has its capital, one rule for "^" keys, capital fonts and layout.py; 6 plants
        jobs.append(('objective_rows', [REPO + '/src/x64/clean/tests/objective_rows/run.py', '--plant']))   # own/menu/objective_rows.h: objectives of two or three lines on the pause menu and the result page, C++ = tools/loc/objective_layout.py; 8 plants + site plants
        jobs.append(('objective_stage', [REPO + '/tools/loc/objective_stage.py', '--selftest']))   # data layer objrows (interface files): goes in once or is refused; the texts of every mission: text_checks.py K14 on the stage; 6 plants
        jobs.append(('formation_view', [REPO + '/src/x64/clean/tests/formation_view/run.py', '--plant']))   # formation screen zoom / pan (menu/formation_view.h): circle at 90 % of the height at 4:3..21:9, zoom limits, drag exact at 2x with a pan, zoom on the pointer, grab, markers; 7 plants + site plants
        jobs.append(('aa_rules', [REPO + '/src/x64/clean/tests/weapons/aa_rules.py']))   # [aa]: tracers, puffs, danger, spread, CIWS, merge; 4 plants
        jobs.append(('assault', [REPO + '/src/x64/clean/tests/assault/run.py', '--plant']))   # [assault] landing craft guns aim at the shore, run-in losses 11/22/38 %, 7 plants
        jobs.append(('dd_shore', [REPO + '/src/x64/clean/tests/dd_shore/run.py', '--plant']))   # [ddshore] destroyer guns (dual-purpose, category 6) and the shore: rank table, range, arc, ridge, friend in between, planes first; 15 plants
        jobs.append(('high_arc', [REPO + '/src/x64/clean/tests/high_arc/run.py', '--plant']))   # [scale_fire] high_arc: guns throw over the slope in front of a target on land; who lays guns in the exe, the rule, the wiring; 58 plants
        jobs.append(('keys', [REPO + '/tools/keys/keys_patch.py', 'check', '--selftest']))   # mod keys are Controls menu rows; defaults: no key twice in one context (plants: T on X, row gone)
        jobs.append(('sub_keys', [REPO + '/tools/msl_groups/sub_keys_patch.py', 'check', '--selftest']))   # key 5 = one missile of a missile submarine, key 1 no more (msl groups 23.12); 2 plants
        jobs.append(('weather_level', [REPO + '/tools/weather_level/weather_level_patch.py', 'check', '--selftest']))   # SmartWeatherLevel (rain / storm) ends with its mission; 4 plants
        jobs.append(('dispersion', [REPO + '/src/x64/clean/tests/dispersion/run.py']))   # [realism] range dispersion: shells (V0 error) and unguided torpedoes (gyro); plants: no error, flat error
        jobs.append(('msaa', [REPO + '/src/x64/clean/tests/msaa/run.py']))   # lxmsaa: the menu's Anti-aliasing reaches the renderer (msaa_use.h), bsp.sh really run over 10 kinds of player files; 4 plants (msaa=1 / Antialias 0 back in bsp.sh, old file not moved, moved at every start)
        for _l in ('sea_look', 'smoke_look', 'terrain_look'): jobs.append((_l, [REPO + '/tools/checks/' + _l + '.py']))   # lookrender: Off = the stock shaders byte for byte
        jobs.append(('own_includes', [REPO + '/tools/checks/own_includes.py', '--plant']))
        jobs.append(('port_sites', [REPO + '/tools/checks/port_sites.py', '--selftest']))
        jobs.append(('port_defines', [REPO + '/tools/checks/port_defines.py', '--plant']))
        jobs.append(('film_zoom', [REPO + '/tools/visuals/film_zoom.py', '--plant']))   # the picture follows the zoom of a film camera (lost on Linux before X64_PORT); flight: film_zoom_tail.lua
        jobs.append(('lx_parity', [REPO + '/tools/checks/lx_parity.py', '--plant']))   # lxparity: every key, setting, import, unit and OS block that only the Windows or only the Linux build has stands in lx_parity.tsv with its reason; 16 plants
        jobs.append(('lx_start', [REPO + '/src/x64/clean/tests/lx_start/run.py', '--plant']))   # bsp.sh does what boot/launcher.cpp does (boot.ini, sound, films, VSync, full screen, lock, logs, error box), really run; Linux only; 21 plants
        jobs.append(('lx_boot', [REPO + '/src/x64/clean/tests/lx_boot/run.py', '--plant']))   # main_linux.cpp: owner faults end with STOP, sound closed, engine.log; Linux only; 5 plants
        jobs.append(('lx_stage', [REPO + '/src/x64/clean/tests/lx_stage/run.py', '--plant']))   # m1_run.sh sends every file the Linux boot program #includes to the build machine; Linux only; 5 plants
        jobs.append(('owners', [REPO + '/src/x64/clean/tests/owners/run.py']))   # perf40: who owns a guest address, found without a lock (own/shared/handles.h): new against old, a race test under ThreadSanitizer (Linux); 11 plants
        jobs.append(('quiet_memory', [REPO + '/src/x64/clean/tests/quiet_memory/run.py']))   # perf40: quiet textures leave the low 4 GB 2 MB a frame (d3d9/objects.cpp), end state as before; 11 plants
        jobs.append(('read_ahead', [REPO + '/src/x64/clean/tests/read_ahead/run.py']))   # perf40: small reads of a game file from a piece read ahead (imports/linux/file_posix.cpp); Linux only; 5 plants
        jobs.append(('render_thread', [REPO + '/src/x64/clean/tests/render_thread/run.py']))   # perf40: the renderer's thread (d3d9/ring.cpp) under ThreadSanitizer, same stream as without it; Linux only; 5 plants
        jobs.append(('lx_country', [REPO + '/src/x64/clean/tests/lx_country/run.py', '--plant']))   # the player's country from LANG (films, Region()); Linux only; plant
        jobs.append(('lx_picture', [REPO + '/src/x64/tests/lx_picture/run.py', '--plant']))   # frame cap and VSync kept, overlay panel, window size, PNG, no '\\' in file names; Windows: the file names; 13 plants
        jobs.append(('host_paths', [REPO + '/src/x64/clean/tests/host_paths/run.py', '--plant']))   # game and save folders with accents, files opened with '\\'; Linux only; 4 plants
        jobs.append(('profile_screen', [REPO + '/src/x64/clean/tests/profile_screen/run.py', '--plant']))   # the profile screen on Linux; 3 plants
        jobs.append(('async_log', [REPO + '/src/x64/tests/async_log/run.py']))   # no game thread waits for a log write (runtime/async_log.h): order, full ring, crash, STOP, hang, stopped thread, dead console; both systems; 12 plants
        jobs.append(('frame_owner', [REPO + '/src/x64/tests/frame_owner/run.py']))   # whose time a long frame was (the "hitch:" line): parts, sum, threads, which frame, file names, lines a session, cost; both systems; 13 plants
        jobs.append(('jobs', [REPO + '/src/x64/clean/tests/jobs/run.py', '--plant']))   # helper threads, a late helper's fault; both systems; 2 plants
        jobs.append(('video_menu', [REPO + '/src/x64/clean/tests/video_menu/run.py']))   # Options > Graphics and effects / Realism: rows write real keys, defaults = shipped, presets never pick a missing feature, round trip, Low = laptop config; 5 plants
        jobs.append(('unit_key', [REPO + '/tools/build/test_unit_key.py']))
        jobs.append(('big_write', [REPO + '/tools/checks/big_write_check.py', '--selftest']))   # flight scripts store and start nothing on big (the owner's play machine); 15 plants
        jobs.append(('pch_key', [REPO + '/tools/build/test_pch_key.py']))
        jobs.append(('k3_names', [REPO + '/tools/build/k3_names_check.py']))
        jobs.append(('table_cache', [REPO + '/tools/checks/table_cache/run.py']))
        jobs.append(('lua64_natives', [REPO + '/tools/build/lua64_natives_check.py']))
        jobs.append(('look_judge', [REPO + '/tools/lookrender/look_lib.py', 'selftest']))   # the judge of the look flights (fly_look.sh win4060 | pctest); 10 plants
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

FINISHED = []; NAMES_SAID = []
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
    global KIND, WAITDIR, LOCKFILE, log
    d = tempfile.mkdtemp(prefix='bsp_yield_'); KIND, WAITDIR, LOCKFILE = 'experiment', d + '/wait', d + '/lock'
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
    if CHECKED: os.environ['BSP_MEM_CHECK'] = '1'                           # core_c.py: the translated code (m8 .. md of x32lift.h) is checked too, in out/core_m_...
    wait_owner_stops(STEPS, float(args[args.index('--max-wait') + 1]) if '--max-wait' in args else None, OVERRIDE_FLAG in args)
    low = io_slots.free_space_guard([OUT, os.environ.get('TEMP', REPO)]) or io_slots.free_space_guard([REPO], io_slots.SET.get('min_free_gb_repo', 5))   # 23.12: C: at 5 GB jammed the main PC; 24.12: the big writes go to out/ and TEMP (a worktree may put out/ on D: by a junction), the checkout itself gets only gen commits: 5 GB there
    if low: sys.exit('player.py: not started: ' + low)
    os.makedirs(OUT, exist_ok=True); log('steps', STEPS, 'jobs', J, 'only', ONLY.pattern if ONLY else '-', *('%s=%s (local.json.release)' % x for x in BUILD_ENV.items()))
    from check_pool import Batch, default_width
    width = int(args[args.index('--check-jobs') + 1]) if '--check-jobs' in args else default_width(J if any(x in STEPS for x in COMPILE_STEPS) else 0)
    if not 1 <= width <= 4: sys.exit('--check-jobs must be 1 to 4')
    heavy_queue.resume_orphans(LOCKFILE, lambda p: _pause(_tree(p), False))   # lockfix 24.12: builds a killed release build had suspended go on
    # lockfix 24.12 (one build per cycle): a full build takes the lock BEFORE gen, so gen / guest / the checks of two builds never run side by side.
    # An --experiment build waits in the queue behind every release and train build (heavy_queue ranks); BSP_HEAVY_NO_WAIT=1 refuses it instead (exit 3).
    held = heavy_lock() if heavy_first(STEPS, ONLY) else None
    if 'gen' in STEPS: gen()
    if 'names' in STEPS:
        import toolchain
        toolchain.env()  # Create the shared compiler environment before any readers start.
    jobs = checks(STEPS, os.path.isdir('C:/BSP/BSP_Source/out/game/scripts/missions'), os.environ.get('FS_ABI_STRICT', '1') != '0')
    if NO_CHECKS:
        import check_pool; check_pool.WARN_ONLY.update(BUILD_WARNS)
        jobs, skipped = without_checks(jobs)
        log('--no-checks (owner 22.12 "Bo bai kiem"): %d source checks SKIPPED, kept: %s (%s only warns)' % (len(skipped), ' '.join(n for n, _ in jobs) or '-', ' '.join(BUILD_WARNS)))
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
            targets = call_targets() if 'link' in STEPS else None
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
    said = names_notice(STEPS, jobs, batch.pending['names'].result() if 'names' in batch.pending else None, ' (--changed: nothing it reads changed)' if CHANGED and 'names' in STEPS else '')
    NAMES_SAID[:] = [said] if said else []
    if 'link' in STEPS: unit_boundary(); call_targets_said(targets); link()
    if 'compare' in STEPS: compare()
    if said: log(said)
    FINISHED.append(True)
