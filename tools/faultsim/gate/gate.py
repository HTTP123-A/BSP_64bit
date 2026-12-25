"""gate.py [--tree DIR] [--rev REV] [--switches FILE] [--hosts local:16] [--rows all|N] [--n CASES] : the PRE-FLIGHT GATE of fault sim.
Run after tools/build/player.py, before every Lenovo flight (lane B): nothing flies until it says PASS. Steps (each one line in the report):
  L1 abi_check --strict over the tree (struct layout / pointer-size fields / by-value structs; new CERTAIN rows fail)
  L2 conv_check --selftest, then conv_check of every call into exe code against the callee's real convention (rows not in abi/conv_baseline.tsv fail)
  L3 iter_check: a generated row whose exe has checked-iterator tests (call 00BF6713) keeps one in the C++ (rows not in iter_baseline.tsv fail)
  U1 the tree's src/x64/clean (+ src/game through vendor_map.tsv, src/x64/d3d9) to the judge machine (judge_host.py: 'local' in --hosts); judge/build_judge.sh builds ONE judge of this build
  U2 regress_A (the lane C quit crash, BCCB20 zalloc without edx) with the bodies the game runs (--switches = the replace.ini that flies)
  U3 the guarded-heap sweep of every row the game runs (judge list under the switches), on the judge machine (shard/shard.sh)
  U3c a nocase row after an earlier equal is re-run alone (as the gate, and with the giant filter off); equal again = not failing (gate_verdicts.confirm_nocase)
  U5 every flight capture in faultsim_data ingested (faultsim.py) and its rows run from the REAL captured states, sharded (ORA_CAPTURE, cut per chunk)
  U4 the Linux host gate (src/x64/clean/linux/linux_sim.sh gate: ships, captain, gunnery, r4null); exit 2 = NOT RUN, reported, not a FAIL
PASS = L1, L2, U2 clean and in U3 no heap finding only in our C++ and no crash / diff / abi row that is not in gate/known.tsv (rows triaged before; one address a line + why).
Writes MOD/agents/sub/faultsim_data/gate/<build>.txt and prints it; exit 0 = PASS, 1 = FAIL, 2 = nothing failed, but parts of the gate did NOT RUN.
25.12: PASS needs every part of PARTS to have run. A part without a result is a line 'Ux  NOT RUN <what it proves>: <why>', the first line of the report names all of them, and the report file is
written in every case, also when no judge could be built (B20.11b .. B20.13 went out behind a one-word 'INFRA' that hid that U2, U3, U4 and U5 had not looked at anything)."""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import os, sys, subprocess, time, tarfile, io, re, threading
import sys as _s, os as _o; _s.path.insert(0, _o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '../../build')); import nowin   # no console windows (tools/build/nowin.py)
for _s in (sys.stdout, sys.stderr):   # 16.12 agent 6: a redirected Windows console is cp1252: a non-ASCII char from big must not kill the gate
    try: _s.reconfigure(encoding='utf-8', errors='replace')
    except Exception: pass
HERE = os.path.dirname(os.path.abspath(__file__)); FS = os.path.dirname(HERE); sys.path.insert(0, HERE)
import judge_host; from judge_host import put; R = judge_host.R; JM = judge_host.where()   # 25.12: the judge machine and the hops to it (faultsim_data/judge_host.env)
OUTD = _OPS + r'\agents\sub\faultsim_data\gate'
a = sys.argv[1:]
if any(x in ('-h', '--help', '/?', 'help') for x in a): print(__doc__); sys.exit(0)   # 17/12 lane B: --help ran a real gate before
def opt(n, d=None):
    if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    return d
TREE = opt('--tree', r'C:\BSP\BSP_Source'); REV = opt('--rev', 'HEAD'); NT = judge_host.threads(); HOSTS = opt('--hosts', 'local:%d' % NT); HOSTS5 = opt('--hosts5', HOSTS); ROWS = opt('--rows', 'all'); BUILD_ONLY = '--build-only' in a; a = [x for x in a if x != '--build-only']; NC = opt('--n', '40')
FASTMAX = opt('--fast-max', '2200'); SW = opt('--switches'); FLIGHTS = opt('--flights', 'auto'); PREV = opt('--prev'); FULL = '--full' in a; SEL = 'full' if FULL else opt('--select', 'changed')   # 21.12 owner: default = changed (rows changed vs the INSTALLED package + callers + suspicious + smoke, select_changed.py); 'fast' = the old FAST list; 16.12 agent 4: FAST by default (fastlist.py: changed rows + open + sample vs the previous gated build); --full = every row
_left = [x for x in a if x != '--full']
if SEL not in ('changed', 'diff', 'fast', 'full'): sys.exit('gate.py: --select changed|diff|fast (or --full); nothing was run')
DIFF = SEL == 'diff'   # 25.12: only what differs from the judged build PREV: rows whose OWN machine code changed (all cases) + their direct callers (12 cases); every other row keeps the verdict of PREV. U6 is not part of it
if DIFF: SEL = 'changed'
if DIFF and not PREV: sys.exit('gate.py: --select diff needs --prev g_<judged build>; nothing was run')
if _left: sys.exit('gate.py: unknown argument(s) %s (try --help); nothing was run' % ' '.join(_left))
BUILD = 'g_unknown'; T0 = time.time(); lines = []; bad = []; SMALLTXT = ''; badrows = []
CUR = ['start']   # 16.12 agent 6: any exception in the gate TOOLS (not a game verdict) writes the report with the step name + traceback and exits 2, never a bare exit 1
# 25.12: every part of the gate and what is NOT known when it did not run. A part in neither DONE nor NOTRUN when the gate ends is NOT RUN, for the reason that ended the gate.
PARTS = {'U0': 'the tree holds what is installed', 'L1': 'struct layouts between C++ and the exe', 'L2': 'calling conventions of calls into the exe', 'L3': 'iterator tests of the exe kept in the C++',
         'U1': 'a judge built from this tree', 'U1c': 'the sources of own/ compile for the judge', 'U1p': 'the judge compiled the sources of the game build', 'U1h': "the tree's scripts on the judge machine", 'U1L': 'locals read before they are set',
         'U2': 'the quit crash of lane C (zalloc writes past its block)', 'U3': 'guarded-heap sweep: every row the game runs against the exe', 'U3w': 'the waived static-flag rows are equal with the flag set',
         'U3k': 'accepted rows differ only in the accepted way', 'U5': 'replay of the states captured in flights', 'U6': 'the most-called rows are covered', 'U7': 'tables that several threads reach (ThreadSanitizer)',
         'U4': 'Linux simulation: ships, captain, gunnery, draw list'}
DONE = set(); NOTRUN = {}; BLIND = []; EXTRA = ['']   # EXTRA: text for the end of the report (rows to triage, traceback)
def say(l): lines.append(l); print(l, flush=True)
def not_run(name, why):
    if name in DONE or name in NOTRUN: return
    NOTRUN[name] = ' '.join(str(why).split())[:300]; say('%-3s NOT RUN  %s: %s' % (name, PARTS[name], NOTRUN[name]))
def verdict_text():
    v = ['FAIL (%s)' % ', '.join(bad)] if bad else []
    if NOTRUN:
        why = {}
        for n, w in NOTRUN.items(): why.setdefault(w, []).append(n)
        v.append('NOT RUN %d of %d parts%s: %s' % (len(NOTRUN), len(PARTS), '' if bad else ' (this is no pass)', '; '.join('%s: %s' % (' '.join(ns), w[:160]) for w, ns in why.items())))
    if BLIND: v.append('%d rows of the game have NO JUDGE (U3b)' % BLIND[0])
    return ' + '.join(v) if bad or NOTRUN else 'PASS' + ''.join(' (but %s)' % x for x in v)
def finish(why='the gate ended before it'):
    """writes the report (always) and ends the program: 1 = something failed, 2 = nothing failed but a part has no result, 0 = every part ran and passed"""
    for n in PARTS: not_run(n, why)
    rc_ = 1 if bad else 2 if NOTRUN else 0; w = getattr(sys.modules.get('playing_wait'), 'WAITED', [0.0])[0]; wall = time.time() - T0
    rep = 'fault sim gate %s (%s %s, switches %s): %s%s, wall %.0f s (of it %.0f s waiting for the game: work %.0f s)\n' % (BUILD, TREE, REV, SW or 'all=1', verdict_text(), SMALLTXT, wall, w, wall - w) + '\n'.join(lines) + '\n'
    if badrows: rep += 'rows to triage (add to gate/known.tsv only when understood):\n' + ''.join('  %s\n' % '\t'.join(b[:6])[:300] for b in badrows)
    rep += EXTRA[0]; p_ = os.path.join(OUTD, BUILD + '.txt')
    try: os.makedirs(OUTD, exist_ok=True); open(p_, 'w', encoding='utf-8').write(rep)
    except OSError as e: rep += 'THE REPORT FILE COULD NOT BE WRITTEN: %r\n' % (e,)
    print(rep, flush=True); sys.stdout.flush(); sys.stderr.flush(); os._exit(rc_)
def _infra(et, ev, tb):
    import traceback
    EXTRA[0] += 'traceback:\n' + ''.join(traceback.format_exception(et, ev, tb))
    if CUR[0] in PARTS: DONE.discard(CUR[0])
    finish('the gate tools broke in step %s: %s: %s' % (CUR[0], et.__name__, ev))
sys.excepthook = _infra
threading.excepthook = lambda a: _infra(a.exc_type, a.exc_value, a.exc_traceback)
def sh(cmd, **k): return subprocess.run(cmd, capture_output=True, text=True, errors='replace', **k)
def ssh(cmd, timeout=None):
    try: return judge_host.ssh(cmd, timeout=timeout)
    except judge_host.NoHost as e: return subprocess.CompletedProcess([], 255, '', str(e))
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess([], 124, '', 'no answer from %s in %d s' % (JM, timeout))
ONE = threading.Lock()   # 25.12: every step on the judge machine that uses its threads holds this, so all of them together stay under BSP_JUDGE_THREADS
rev = sh(['git', '-C', TREE, 'rev-parse', '--short', REV]).stdout.strip(); BUILD = 'g_' + (rev or 'unknown')
import playing_wait; playing_wait.idle_priority(); playing_wait.wait_not_playing('L1')   # owner's gaming PC: never run while the game runs
def step(name, ok, text):
    if ok is None: return not_run(name, text)   # 25.12: a check that could not look at anything
    # 18.12 faultsim2 (criterion 2): the wait now sits only before LOCAL work (L1 abi_check, U1 git archive + upload, U5 ingest, U4); the steps in between only wait for ssh
    # on the Ubuntu hosts and cost the gaming PC nothing, but waiting after every step stalled a gate for as long as the game ran
    lines.append('%-3s %-5s %s' % (name, 'ok' if ok else 'FAIL', text)); print(lines[-1], flush=True)
    DONE.add(name)
    if not ok: bad.append(name)
if not rev: finish('no revision %s in %s' % (REV, TREE))
if not SW:   # 25.12: the game's own switch file of the judged commit. Before, a tree without a package fell back to src/x64/clean/replace.ini (all=0): nearly every row was off and the gate of B20.13 would have judged next to nothing
    _swb = subprocess.run(['git', '-C', TREE, 'show', REV + ':config/game/replace.ini'], capture_output=True).stdout
    if _swb: SW = os.path.join(os.environ.get('TEMP', '.'), 'gate_sw_%s.ini' % rev); open(SW, 'wb').write(_swb)
py = sys.executable
sys.path.insert(0, HERE); import gate_verdicts as gv   # 18.12 faultsim2: nocase / equal-with-0-cases rules
# 20.12 U0: B10.105's tree was made from a branch beside the one the installed package came from. Such a tree is refused before any work
def _text(p): return open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''
_ok0, _txt0 = gv.contains_installed(_text('C:/BSP/Battlestation Pacifics/MOD/install_log.txt') or _text(_OPS + '/install_log.txt'), _text(OUTD + '/auto_done.txt'), lambda c: sh(['git', '-C', TREE, 'merge-base', '--is-ancestor', c, rev]).returncode == 0)
step('U0', _ok0, _txt0)
if not _ok0: finish('GATE REFUSED: the tree %s %s' % (rev, _txt0))
# 18.12 faultsim3 (criterion 2): L1/L2 are local and independent of the Ubuntu hosts: they run in a thread while U1 builds the judge on big
LRES = []
def step_l(n, ok, text): LRES.append((n, ok, text))
def run_U4():
    # U4 the Linux host gate (lane linuxhost): ships / captain / gunnery groups against the exe + r4null on the recorded trace. It needs no judge, so it runs also when there is none
    CUR[0] = 'U4'; playing_wait.wait_not_playing('U4')
    import gate_linux
    t = time.time()
    with ONE: rc, last = gate_linux.run(TREE, sh)
    if rc == 2: not_run('U4', last)
    else: step('U4', rc == 0, last + ' (%.0f s)' % (time.time() - t))
def run_U7():
    # U7 (25.12) tables of our C++ that several workers reach at once: list, thread tests and their plants (threads_gate.py). It needs no judge
    CUR[0] = 'U7'; import threads_gate; t = time.time()
    with ONE: ok, text = threads_gate.run(TREE, rev, put, ssh, os.environ.get('TEMP', '.'))
    step('U7', ok, text + ' (%.0f s)' % (time.time() - t))
def rows_without_judge():
    """U3b (25.12): the C++ rows the player runs (written by the snap run of U4, bsp_linux_sim.cpp ROWS_LIST) that the judge does not know. Such a row is in no sweep and in no list of
    findings: 007AFE80 stopped B20.13 while the gate had never looked at it. Not failing, but it stands in the first line of the report. All of them in <build>_nojudge.txt."""
    CUR[0] = 'U3b'
    if 'U4' in NOTRUN: lines.append('U3b  WARN  not compared: U4 gave no list of the rows the player runs'); print(lines[-1]); return
    r = ssh('cd %s && L=$HOME/bsp_ci/agents/linuxhost/rows_player.txt; [ -s $L ] || exit 3; export LC_ALL=C; ORA_SWITCHES=$HOME/%s/sw.ini %s/judge list 2>/dev/null | cut -f1 | grep -E "^[0-9A-F]{8}$" | sort -u > out/gate_judged.lst; wc -l < $L; sort -u $L | join -v1 - out/gate_judged.lst'
            % (R, J.replace('~/', ''), J), timeout=600)
    L = r.stdout.split('\n'); rows = [x.split() for x in L[1:] if len(x.split()) >= 2]
    if r.returncode or not L[0].strip().isdigit(): lines.append('U3b  WARN  the rows the player runs could not be compared with the judge (no list from U4, exit %s)' % r.returncode); print(lines[-1]); return
    by = {}
    for x in rows: by[x[1]] = by.get(x[1], 0) + 1
    os.makedirs(OUTD, exist_ok=True); open(os.path.join(OUTD, BUILD + '_nojudge.txt'), 'w', encoding='utf-8').write('# C++ rows the player runs and no judge knows (va, module)\n' + ''.join('%s\t%s\n' % (x[0], x[1]) for x in rows))
    if rows: BLIND.append(len(rows))
    lines.append('U3b  %s  %d of %s C++ rows of the player have no judge, nothing is known about them: %s' % ('WARN' if rows else 'ok  ', len(rows), L[0].strip(), ', '.join('%s %d' % k for k in sorted(by.items(), key=lambda k: -k[1])[:14]))); print(lines[-1])
def no_judge(why):
    """the judge cannot be built: L1-L3 and U4 still give their result, every other part is NOT RUN with this reason"""
    if BUILD_ONLY: print('NOT BUILT %s: %s' % (BUILD, why), flush=True); os._exit(2)
    not_run('U1', why); TL.join()
    for x_ in LRES:
        if x_[0] not in DONE: step(*x_)
    run_U7(); run_U4(); finish(why)
MINROWS = 10000   # the game runs about 15500 rows of the judge; far fewer = a wrong switch file (25.12: all=0 of src/x64/clean/replace.ini left 0-200)
def run_L():
    # L1
    t = time.time(); r = sh([py, '-B', FS + '/abi/abi_check.py', '--strict', '--out', os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv')] + [os.path.join(TREE, x) for x in ('src/game', 'src/shared', 'src/x64/clean/own', 'out/wrap') if os.path.isdir(os.path.join(TREE, x))], cwd=TREE)
    rows1 = [l for l in open(os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv'), encoding='utf-8', errors='replace') if '\tCERTAIN\t' in l] if os.path.exists(os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv')) else []
    step_l('L1', r.returncode == 0, ((r.stdout + r.stderr).strip().splitlines() or ['?'])[-1][:160] + ''.join(' | ' + '\t'.join(x.split('\t')[2:4]) for x in rows1[:3]) + ' (%.0f s)' % (time.time() - t))
    # L2 (25.12: a tree without assets/ref, as every train tree, gave '0 convention rows, ok': conv_check had not read anything)
    t = time.time(); s = sh([py, '-B', FS + '/abi/conv_check.py', '--selftest'])
    exe = next((x for x in (TREE + r'\assets\ref\bsp_hybrid.exe', r'C:\BSP\BSP_Source\assets\ref\bsp_hybrid.exe') if os.path.isfile(x)), ''); r = sh([py, '-B', FS + '/abi/conv_check.py', exe, TREE + r'\src\x64\clean\own', TREE + r'\src\game'])
    def key(l):                                                      # file (inside the tree, / and lower case) and callee: lines move
        w = re.sub(r':\d+', '', l.split('\t')[2]).replace('\\', '/').lower(); root = TREE.replace('\\', '/').lower().rstrip('/') + '/'
        return (w[len(root):] if w.startswith(root) else w) + '\t' + l.split('\t')[3]
    known = {key(l) for l in open(FS + '/abi/conv_baseline.tsv', encoding='utf-8') if l.count('\t') >= 3} if os.path.exists(FS + '/abi/conv_baseline.tsv') else set()
    rows = [l for l in r.stdout.splitlines() if l.startswith('CERTAIN')]; new = [l for l in rows if key(l) not in known]
    if not exe or r.returncode != (1 if r.stdout.strip() else 0): step_l('L2', None, 'conv_check could not read the exe %s: %s' % (exe or '(none)', (r.stderr.strip().splitlines() or ['exit %d' % r.returncode])[-1][:160]))
    else: step_l('L2', s.returncode == 0 and not new, '%s; %d convention rows, %d new%s (%.0f s)' % (s.stdout.strip(), len(rows), len(new), (': ' + ' | '.join(x.split('\t')[2] + ' ' + x.split('\t')[1] for x in new[:4])) if new else '', time.time() - t))
    # L3 (gate1095 19.12, iter_check.py): generated / lane C rows whose exe calls 00BF6713 (checked iterator) must keep a test in the C++; rows not in iter_baseline.tsv fail. exit 2 = INFRA (no capstone / exe): reported, not failing
    t = time.time(); r = sh([py, '-B', HERE + '/iter_check.py', '--tree', TREE])
    step_l('L3', None if r.returncode not in (0, 1) else r.returncode == 0, ((r.stdout + r.stderr).strip().splitlines() or ['?'])[-1][:220] + ' (%.0f s)' % (time.time() - t))
TL = threading.Thread(target=(lambda: None) if BUILD_ONLY else run_L, daemon=True); TL.start()
CUR[0] = 'U1'
playing_wait.wait_not_playing('U1 (git archive, upload)')
# U1: the tree to big, one judge
t = time.time(); tmps = []
import port_same; PORTED = {}; PORT_SAME = []   # 21.12: md5 per unit of src/game as the judge compiles it, and its comparison with the game build
def vendor_layout_tar(p):   # 18.12 one tree: the old vendor/bsp_src/src layout (gs/src) = src/game files renamed by src/game/vendor_map.tsv
    import io, tarfile
    mp = dict(l.rstrip('\n').split('\t') for l in subprocess.run(['git', '-C', TREE, 'show', REV + ':src/game/vendor_map.tsv'], capture_output=True, text=True, encoding='utf-8').stdout.splitlines() if l and not l.startswith('#'))
    back = {g: v for v, g in mp.items()}
    raw = subprocess.run(['git', '-C', TREE, 'archive', '--format=tar', REV, 'src/game', 'src/shared', 'src/entry_x64'], capture_output=True).stdout
    port = ported(TREE, REV); changed = 0
    with tarfile.open(fileobj=io.BytesIO(raw)) as a, tarfile.open(p, 'w') as o:
        for m in a:
            if m.isfile() and m.name in back:
                data = a.extractfile(m).read(); rel = back[m.name]
                if rel.split('/')[0] in ('modules', 'shared', 'dll', 'entry_x64', 'logic64') and rel.endswith(('.h', '.hpp', '.cpp', '.inc', '.inl', '.def')):
                    new = port.port(rel.replace('/', '\\'), data.decode('latin1')).encode('latin1'); changed += new != data; data = new
                m.name = 'gs/src/' + rel; m.size = len(data); o.addfile(m, io.BytesIO(data)); PORTED[rel] = port_same.md5(data)
    gen = port_same.game_gen_src(TREE); PORT_SAME.extend(['no game build of this tree to compare with'] if not gen else port_same.differences(PORTED, gen) or ['%d units equal to %s' % (len(PORTED), gen)])
    if port.BAD or not changed: no_judge('the SUBST rules of src/x64/clean (port.py) %s' % ('lost their text: %s' % port.BAD[:3] if port.BAD else 'changed no file of src/game'))
def ported(tree, rev):
    """port.py of the judged commit with its subst_*.py (21.12: the judge compiled src/game without them, so no SUBST rule was ever judged; found by ad7c on 6D1FF0)"""
    import importlib.util, tempfile
    d = tempfile.mkdtemp(prefix='port_')
    for l in subprocess.run(['git', '-C', tree, 'ls-tree', rev, 'src/x64/clean/'], capture_output=True, text=True).stdout.splitlines():   # the files beside port.py (rules, asm_manual.txt ..), not the folders
        meta, n = l.split('\t', 1)
        if meta.split()[1] == 'blob': open(os.path.join(d, os.path.basename(n)), 'wb').write(subprocess.run(['git', '-C', tree, 'show', rev + ':' + n], capture_output=True).stdout)
    os.environ.setdefault('BSP_SRC', d); spec = importlib.util.spec_from_file_location('port_judged', os.path.join(d, 'port.py')); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m
for k, (pre, tree) in enumerate([('clean', REV + ':src/x64/clean'), ('gs/src', None), ('sg', REV + ':src/game'), ('d3d9', REV + ':src/x64/d3d9'), ('renderer/src/host_dx11', REV + ':src/x64/renderer/src/host_dx11'), ('patches', REV + ':src/x64/patches'), ('starts', REV + ':tools/faultsim/judge/starts'), ('gatedata', REV + ':tools/faultsim/gate')]):   # 25.12: + the two folders whose headers own/ includes (../../../renderer/..): 12 files did not compile   # misc1219b: gate/ goes to <build>/gatedata/ (moved_fields.tsv + init_fields.tsv -> moved_all.tsv, the judge's ORA_MOVED)   # crit5_1219: the tree's hand start states (judge/starts) go to <build>/starts/
    p = os.path.join(os.environ.get('TEMP', '.'), 'gate_%s_%d.tar' % (rev, k)); tmps.append(p)
    if tree is None: vendor_layout_tar(p); continue
    if subprocess.run(['git', '-C', TREE, 'archive', '--format=tar', '--prefix=' + pre + '/', '-o', p, tree]).returncode: no_judge('git archive %s failed' % tree)
# poison1219 19.12 (judge_pin.py): the judge is built by the TREE's judge/build_judge.sh (uploaded as builds/bj_<rev>.sh), not by big's deployed copy: that copy stayed at o4fs27
# while the tree said o4fs30, so every gate from 18.12 judged with older rules than the tree (gate1095's 23 POISON-RDTSC rows). After the link, judge_pin checks the objects dir.
import helpers
BJ = os.path.join(os.environ.get('TEMP', '.'), 'bj_%s.sh' % rev); open(BJ, 'wb').write(subprocess.run(['git', '-C', TREE, 'show', REV + ':tools/faultsim/judge/build_judge.sh'], capture_output=True).stdout); tmps.append(BJ)
sw_up = None
if SW: sw_up = 'sw_%s.ini' % rev
import disk_space                                                         # 21.12: a full disk on big is reported (below 15 GB) or stops here (below 3 GB), never hit by the upload
_said = []
if not disk_space.check(ssh, _said.append):
    _p = ssh('echo here'); no_judge(' '.join(_said) if 'here' in _p.stdout else 'the judge machine does not answer (%s): %s' % (JM, _p.stderr.strip()[-160:]))
for _l in _said: say('U1   info  ' + _l)
up = put(helpers.shared(), R)   # 25.12: the judge machine works for the gate alone: every script it runs is sent with the gate (before: compared only, U1h red until somebody copied it)
# 25.12: a judge of the same commit, switch file and judge tools is used again (STAMP, written after the link): a second gate of a build costs no 20 minutes of compiling
if not os.path.isfile(os.path.join(TREE, 'out', 'bsp_guest.exe')): no_judge('%s/out/bsp_guest.exe is missing (tools/lifter reads it: without it no red row can be weighed, step U3s); copy it from a built tree' % TREE)   # 25.12: before, 50 minutes of U3 ended in 'could not weigh the rows'
_km = helpers.kit_missing(ssh(helpers.kit_command(R)).stdout)
if _km: no_judge('parts of the judge are not on %s (%s): %s' % (JM, R, ' '.join(_km)))
import hashlib
_hs = hashlib.sha1(); FULLREV = sh(['git', '-C', TREE, 'rev-parse', REV]).stdout.strip(); _hs.update(FULLREV.encode())
for _p in [x for x, f in helpers.shared() if not f.endswith(('shard.sh', 'orabatch.py', 'capsplit.py', 'plan.py', 'regress_A.sh'))] + ([SW] if SW else []): _hs.update(open(_p, 'rb').read().replace(b'\r', b''))
STAMP = _hs.hexdigest(); REUSE = ssh('cd %s/builds/%s && [ -x judge ] && cat STAMP COMMIT.txt' % (R, BUILD)).stdout.split() == [STAMP, FULLREV]
if not up.returncode and not REUSE: up = put(tmps + ([(SW, sw_up)] if SW else []), R + '/builds')
if up.returncode: no_judge('upload to %s: %s' % (JM, up.stderr.strip()[-200:]))
cmd = ('cd %s/builds && rm -rf %s && mkdir %s && for x in gate_%s_*.tar; do tar xf $x -C %s && rm $x; done && echo %s > %s/COMMIT.txt && %s bash bj_%s.sh %s {n} > /dev/null 2>&1; bash cov_build.sh %s {n} > %s/cov.log 2>&1; bash bj_%s.sh %s {n} > %s/build.log 2>&1; tail -3 %s/build.log; rm -f bj_%s.sh'.format(n=NT) %
       (R, BUILD, BUILD, rev, BUILD, FULLREV, BUILD, ('mv %s %s/sw.ini &&' % (sw_up, BUILD)) if SW else ('echo all=1 > %s/sw.ini &&' % BUILD), rev, BUILD, BUILD, BUILD, rev, BUILD, BUILD, BUILD, rev))
# 16.12 agent 4: the judge of U1 = o4fs7 rules (build_judge.sh default) WITH the build's own coverage copies (cov_build.sh: cmp edges, |sides); first link -> row list -> copies -> relink
if REUSE: say('U1   info  the judge of this commit is already there (same switches and judge tools), used again'); cmd = 'tail -3 %s/builds/%s/build.log' % (R, BUILD)
r = ssh(cmd, timeout=2 * 3600); okj = 'link exit 0' in r.stdout; _why1 = '' if okj else 'compile / link failed on %s (builds/%s/build.log): %s' % (JM, BUILD, ' / '.join((r.stdout + r.stderr).strip().splitlines()[-2:])[-200:])
nrows = 0; PIN = []
if okj:   # 17.12 faultsim: a judge that aborts at start (a static initializer calling a function of a file that does not build) lists 0 rows and every row 'died'
    lr = ssh('cd %s && ORA_SWITCHES=$HOME/%s/builds/%s/sw.ini builds/%s/judge list 2>/dev/null | grep -cE "^[0-9A-F]{8}\\b"' % (R, R.replace('~/', ''), BUILD, BUILD)); nrows = int(lr.stdout.strip() or 0) if lr.stdout.strip().isdigit() else 0
    if nrows < MINROWS: okj = False; _why1 = 'it runs only %d rows, the game runs about 15500 (at least %d expected): the switch file %s turns them off, or the judge stops at start' % (nrows, MINROWS, SW)
    import judge_pin   # poison1219: the judge must carry the tree's judge rules (objects dir = build_judge.sh default, SOURCE.txt = the tree's eps patches)
    _bj = subprocess.run(['git', '-C', TREE, 'show', REV + ':tools/faultsim/judge/build_judge.sh'], capture_output=True, text=True, encoding='utf-8').stdout; _d = judge_pin.tree_default(_bj) or 'o4fs?'
    _jc = ssh('cat %s/builds/%s/judge.cmd' % (R, BUILD)).stdout; _src = ssh('cat ~/bsp_ci/agents/autocpp_judge/%s/SOURCE.txt' % _d).stdout
    def _gread(rel):
        g_ = subprocess.run(['git', '-C', TREE, 'show', REV + ':tools/faultsim/judge/' + rel], capture_output=True)
        if g_.returncode: raise OSError(rel)
        return g_.stdout
    try: _exp = judge_pin.expected_source(None, _d, _gread)
    except OSError: _exp = None
    _sf = {}
    for _n in subprocess.run(['git', '-C', TREE, 'ls-tree', '--name-only', REV, 'tools/faultsim/judge/starts/'], capture_output=True, text=True).stdout.split():
        _sf[os.path.basename(_n)] = subprocess.run(['git', '-C', TREE, 'show', REV + ':' + _n], capture_output=True).stdout
    PIN = judge_pin.problems(_bj, _jc, _src, _exp, judge_pin.starts_sum(_sf))
    if PIN: okj = False; _why1 = 'JUDGE PIN: ' + '; '.join(PIN)
TL.join(); [step(*x_) for x_ in LRES]   # L1 / L2 report before U1
if not okj: no_judge(_why1)
step('U1', okj, 'judge of %s (%d rows): %s (%.0f s)' % (BUILD, nrows, ' / '.join(l.strip() for l in r.stdout.strip().splitlines()[-3:-1])[:200] + ((' | JUDGE PIN: ' + '; '.join(PIN)) if PIN else ''), time.time() - t))
if not REUSE: ssh('echo %s > %s/builds/%s/STAMP' % (STAMP, R, BUILD))
if BUILD_ONLY: print('built %s, nothing was judged (--build-only)' % BUILD); os._exit(0)
J = '%s/builds/%s' % (R, BUILD)
MAXBAD = 25   # U1c 25.12: a source that does not compile for the judge = its rows are judged by nobody, in silence. From 23.12 (LP64) to 25.12 it was 613-632 of 3216; what stays needs windows.h or a hook of the game
_nc = [l for l in ssh('cat %s/bad.txt; echo end' % J).stdout.split() if l]; _nok = _nc[-1:] == ['end']; _nc = _nc[:-1]
step('U1c', len(_nc) <= MAXBAD if _nok else None, '%d sources do not compile for the judge, their rows are not judged (allowed %d): %s' % (len(_nc), MAXBAD, ' '.join(x.replace('clean/own/', '') for x in _nc[:12])) if _nok else 'the list of sources that do not compile was not read')
step('U1p', not any(x.endswith(('differs from the game build', 'is not in the game build')) for x in PORT_SAME), 'src/game of the judge through port.py (%d units): %s' % (len(PORTED), '; '.join(PORT_SAME[:4])))
_tr = ssh(disk_space.trim_command(R, [BUILD, 'g_%s' % ((gv.last_installed(_text('C:/BSP/Battlestation Pacifics/MOD/install_log.txt') or _text(_OPS + '/install_log.txt'), _text(OUTD + '/auto_done.txt'))[1] or 'none')[:9]), PREV or '']), timeout=1800).stdout.split()
if _tr: say('U1   info  old judge builds taken off the judge machine: ' + ' '.join(_tr))
CUR[0] = 'U1h'   # the scripts that run on the judge machine are those of the tree (helpers.py)
ssh('mkdir -p %s/%s' % (R, helpers.folder(rev))); _hu = put(helpers.own(), R + '/' + helpers.folder(rev))
_hd = ([] if _hu.returncode == 0 else ['not sent: ' + _hu.stderr.strip()[-120:]]) + helpers.differences(ssh(helpers.command(R)).stdout, helpers.wanted())
step('U1h', not _hd, 'scripts on the judge machine: %d sent, %d compared with the tree%s' % (len(helpers.OWN), len(helpers.SHARED), ''.join('; ' + x for x in _hd)))
CUR[0] = 'U1L'
# U1L uninit lint (16.12): g++ -O1 -Wmaybe-uninitialized over every row text of the build (build_judge.sh uninit.txt); a local read before it is set that is
# not in gate/uninit_baseline.txt (file + variable, lines move) fails. No baseline yet = report only. The runtime side is -ftrivial-auto-var-init=pattern.
def ukey(l):
    m = re.match(r'([^:]+):\d+:\d+: warning: .([\w.\[\]>-]+). (?:is|may be) used uninitialized', l); return (m[1] + '\t' + m[2]) if m else None
ul = [l for l in ssh('cat %s/uninit.txt 2>/dev/null' % J).stdout.splitlines() if ukey(l)]
ubase_p = HERE + '/uninit_baseline.txt'; ubase = {ukey(l) for l in open(ubase_p, encoding='utf-8')} if os.path.exists(ubase_p) else None
unew = sorted({ukey(l) for l in ul} - (ubase or set())) if ubase is not None else []
step('U1L', not unew, '%d uninit warnings, %s%s' % (len(ul), ('%d new' % len(unew)) if ubase is not None else 'no baseline (report only)', (': ' + ' | '.join(unew[:4])) if unew else ''))
# 18.12 faultsim3: U5 (captures) = ingest on this PC + shard on big/a40/pctest, in a thread that starts after U1L; its shard waits for the U3 list and runs beside U3
U5 = {}; LST_READY = threading.Event()
def missing(o):
    """(rows without a result, rows) of a sweep's own words; a sweep that said nothing has no result at all"""
    a_ = re.search(r'== shard \S+: (\d+) rows', o); m_ = re.search(r'missing (-?\d+)', o); return (int(m_[1]), int(a_[1])) if a_ and m_ else (1, 1)
def run_U5():
    playing_wait.wait_not_playing('U5 (ingest)')
    t = time.time(); FDATA = os.path.join(os.path.dirname(OUTD))
    cand = [x for x in FLIGHTS.split(',') if x] if FLIGHTS != 'auto' else [os.path.join(FDATA, d) for d in sorted(os.listdir(FDATA)) if d != 'gate' and os.path.isdir(os.path.join(FDATA, d))]
    caps = []; newcap = False
    for d in cand:
        import glob as _g
        have = _g.glob(os.path.join(d, '**', 'cap_*.bin'), recursive=True); src = os.path.join(d, 'source.txt')
        if not have and os.path.exists(src): have = _g.glob(os.path.join(open(src).read().strip(), '**', 'cap_*.bin'), recursive=True)
        if not have: continue
        b = re.sub(r'\W', '_', os.path.basename(d.rstrip('\\/'))); cs = os.path.join(d, 'fs_cases.tsv')
        if not os.path.exists(cs) or os.path.getmtime(cs) < max(os.path.getmtime(x) for x in have):
            sh([py, '-B', os.path.join(FS, 'faultsim.py'), 'ingest', d, b]); newcap = True
        caps.append(b)
    U5['t'] = t; U5['caps'] = caps
    if not caps: return
    # 17.12 (gate time): a capture row runs again only when it is in this gate's U3 selection (changed / impact / critical), its last capture verdict
    # was not 'equal' or it has none; a newly ingested flight (or U5ALL=1) runs every row. Last gate: 5290 rows, 800 s on 3 hosts.
    u5all = newcap or os.environ.get('U5ALL') == '1'
    keepf = ('' if u5all else " | python3 -c \"import sys; s=set(l.split(chr(9))[0].split('@')[0] for l in open('out/gate_%s.lst')); st={}\n"
             "for l in open('out/gate_state.tsv'):\n p=l.rstrip(chr(10)).split(chr(9))\n if p[0].startswith('cap:') and len(p)>1: st[p[0][4:]]=p[1]\n"
             "[print(v) for v in (x.strip() for x in sys.stdin) if v and (v in s%s)]\"" % (rev, '' if DIFF else " or st.get(v)!='equal'"))
    LST_READY.wait()   # needs out/gate_REV.lst of U3 (keepf)
    with ONE: r = ssh('cd %s && for b in %s; do awk -F"\\t" \'$2=="cap"{print $4}\' ingest/$b/cases.tsv; done | sort -u%s > out/gatecap_%s.lst; wc -l < out/gatecap_%s.lst; '
            'CAPFILE=%s SWITCHES=$HOME/%s/sw.ini N=12 T=90 CH=60 bash shard.sh gatecap_%s %s/judge out/gatecap_%s.lst %s 2>&1 | tail -8' %
            (R, ' '.join(caps), keepf, rev, rev, ','.join('ingest/%s/cap_0.bin' % b for b in caps), J.replace('~/', ''), rev, J, rev, HOSTS5), timeout=6 * 3600)
    o5 = r.stdout; m = re.search(r'heap findings only in our C\+\+: (\d+)', o5); h5 = int(m[1]) if m else -1
    res5 = gv.normalize(ssh('cat %s/out/gatecap_%s/res.tsv' % (R, rev), timeout=600).stdout.splitlines())
    U5.update(o5=o5 + (r.stderr[-200:] if r.returncode else ''), h5=h5, res5=res5)
T5 = threading.Thread(target=run_U5, daemon=True); T5.start()
# 19.12 faultsim5 (U6 stable): the hot rows get their own deterministic run (hot_run.sh: all hot rows, host big, seeds 1 2 3) in a thread beside U2/U3/U5; U6 judges the union of its branch bits.
U6R = {}
def run_U6():
    t = time.time(); import hot_cov as _hc
    if DIFF: LST_READY.wait(); return
    hot_ = _hc.load_hot()
    if SEL == 'changed':   # 21.12: only the hot rows the selection holds (an unchanged row's branches cannot have moved; U6 judges only rows that ran)
        LST_READY.wait(); sel_ = {l.split('@')[0].strip() for l in ssh('cat %s/out/gate_%s.lst' % (R, rev)).stdout.splitlines()}; hot_ = [h for h in hot_ if h in sel_]
    lst = os.path.join(os.environ.get('TEMP', '.'), 'gate_hot_list.txt'); open(lst, 'w', newline='\n').write('\n'.join(hot_) + '\n')
    for f_, n_ in ((os.path.join(HERE, 'hot_run.sh'), 'hot_run.sh'), (lst, 'hot_list.txt')): put([(f_, n_)], R + '/out')
    with ONE: r_ = ssh('cd %s && bash out/hot_run.sh %s %s out/hot_list.txt "1 2 3" %d 2>&1 | tail -2' % (R, J, rev, NT), timeout=2 * 3600)
    U6R['res'] = gv.normalize(ssh('cat %s/out/hotcov_%s.tsv 2>/dev/null' % (R, rev), timeout=600).stdout.splitlines()); U6R['t'] = time.time() - t; U6R['out'] = r_.stdout.strip()[-200:]
T6 = threading.Thread(target=run_U6, daemon=True); T6.start()
CUR[0] = 'U2'
# U2
t = time.time()
with ONE: r = ssh('cd %s && JUDGE_DIR=%s SWITCHES=%s/sw.ini bash regress_A.sh 2>&1 | tail -2' % (R, J.replace('~', '$HOME'), J.replace('~', '$HOME')), timeout=1800)
step('U2', None if 'NOT RUN' in r.stdout or 'findings:' not in r.stdout else 'findings: 0' in r.stdout and 'nobody' not in r.stdout, r.stdout.strip().replace('\n', ' | ')[:220] + ' (%.0f s)' % (time.time() - t))
CUR[0] = 'U3'
# U3
t = time.time()
pick = 'cat' if ROWS == 'all' else 'shuf -n %s --random-source=<(yes)' % ROWS
if SEL == 'changed' and not PREV:   # the installed package's judge build (g_<rev>), as U3s finds it
    _in = gv.last_installed(_text('C:/BSP/Battlestation Pacifics/MOD/install_log.txt') or _text(_OPS + '/install_log.txt'), _text(OUTD + '/auto_done.txt'))
    PREV = ssh('cd %s/builds && ls -d g_%s*/judge 2>/dev/null | head -1' % (R, (_in[1] or 'none')[:9])).stdout.strip().split('/')[0] or None
mk = ('ORA_SWITCHES=$HOME/%s/sw.ini %s/judge list 2>/dev/null | cut -f1 | grep -E "^[0-9A-F]{8}$" | %s > out/gate_%s.lst; wc -l < out/gate_%s.lst; ' % (J.replace('~/', ''), J, pick, rev, rev)) if FULL or ROWS != 'all' else ('%sFAST_MAX=%s python3 %s/fastlist.py %s %s | tee out/gate_%s.why; ' % (('GATE_ONLY=1 FNDEPTH=0 IMPACT_DEPTH=1 ' if DIFF else '') + ('GATE_SEL=changed ' if SEL == 'changed' else ''), FASTMAX, helpers.folder(rev), BUILD, PREV or '', rev))
r0 = ssh(('cd %s && ' % R) + mk, timeout=1800); LST_READY.set()   # 18.12 faultsim3: the U3 list is ready: the U5 thread (captures) may start its shard beside U3
# 25.12: the rows that gave no answer in the sweep of PREV (573 of 17,972: 100 s of processor time each, half of the sweep) run apart with few cases and a short clock. Some answer
# then; the others stay 'timeout' = not judged, as before, after 20 s instead of 100. Their lines go into the same res.tsv
_sl = int((ssh('cd %s/out && rm -f gate_%s.slow gate_%s.quick; awk -F"\\t" \'$4 == "timeout" { print $1 }\' gate_%s/res.tsv 2>/dev/null > gate_%s.slow0; awk \'NR == FNR { t[$1] = 1; next } { split($1, a, "@"); if (a[1] in t) print a[1] > "gate_%s.slow"; else print > "gate_%s.quick" }\' '
               'gate_%s.slow0 gate_%s.lst; touch gate_%s.slow gate_%s.quick; [ -s gate_%s.quick ] && [ -s gate_%s.slow0 ] && mv gate_%s.quick gate_%s.lst || : > gate_%s.slow; wc -l < gate_%s.slow' % ((R, rev, rev, (PREV or 'none')[2:]) + (rev,) * 13)).stdout.split() or ['0'])[-1]) if PREV else 0
with ONE: r = ssh(('cd %s && ' % R) + ('SWITCHES=$HOME/%s/sw.ini N=%s T=300 bash shard.sh gate_%s %s/judge out/gate_%s.lst %s 2>&1 | tail -8' %
        (J.replace('~/', ''), NC, rev, J, rev, HOSTS)), timeout=10 * 3600)
if _sl:
    with ONE: rs = ssh('cd %s && ORA_ALARM_MS=300 SWITCHES=$HOME/%s/sw.ini N=3 T=20 bash shard.sh gateslow_%s %s/judge out/gate_%s.slow %s 2>&1 | tail -8 && cat out/gateslow_%s/res.tsv >> out/gate_%s/res.tsv && cat out/gateslow_%s/res.fs >> out/gate_%s/res.fs; cat out/gate_%s.slow >> out/gate_%s.lst; cut -f4 out/gateslow_%s/res.tsv | grep -vc timeout'
                       % (R, J.replace('~/', ''), rev, J, rev, HOSTS, rev, rev, rev, rev, rev, rev, rev), timeout=3 * 3600)
    say('U3   info  %d rows without an answer in %s ran apart (3 cases, 20 s): %s of them answered now' % (_sl, PREV, (rs.stdout.split() or ['?'])[-1]))
out = r0.stdout + r.stdout + (r.stderr[-300:] if r.returncode else ''); m = re.search(r'heap findings only in our C\+\+: (\d+)', out); heap = int(m[1]) if m else -1
WHY = ssh('cat %s/out/gate_%s.why 2>/dev/null' % (R, rev)).stdout.strip().split(' ', 1)[-1] if not (FULL or ROWS != 'all') else 'FULL (--full / --rows)'; lines.append('U3sel %s' % WHY[:400]); print(lines[-1])   # rows selected and why (fastlist.py)
res = gv.normalize(ssh('cat %s/out/gate_%s/res.tsv' % (R, rev), timeout=600).stdout.splitlines())
knownrows = {l.split()[0] for l in open(HERE + '/known.tsv', encoding='utf-8') if l.strip() and l[0] != '#'} if os.path.exists(HERE + '/known.tsv') else set()
import accepted as _acc; ACC = _acc.marked(); knownrows -= ACC   # 20.12 rows with ONE accepted difference (KINDS): not waived here, step U3k judges them again and fails on any other kind
knownmods = {k[4:] for k in knownrows if k.startswith('mod:')}            # 'mod:NAME' lines: every row of a module that replaces exe behaviour on purpose
# open_baseline.tsv (16.12 agent 4): the TRUE list of the newest triaged build (real bugs sent to their owners, va<TAB>verdict<TAB>kind<TAB>owner<TAB>since):
# a row there with the SAME verdict is 'open, tracked' and does not fail the gate; a new row, or a row whose verdict got worse (diff -> crash), still does.
SEV = {'nocase': 1, 'diff': 2, 'abi': 3, 'crash': 3}; OPEN = {}; PROOFS = {}   # PROOFS: a crash stays open only with a written proof (gate_verdicts.crash_proof)
if os.path.exists(HERE + '/open_baseline.tsv'):
    for l in open(HERE + '/open_baseline.tsv', encoding='utf-8'):
        if l.strip() and l[0] != '#': q = l.rstrip('\n').split('\t'); OPEN[q[0]] = max(OPEN.get(q[0], 0), SEV.get(q[1], 0)); PROOFS[q[0]] = gv.crash_proof(l) or PROOFS.get(q[0], '')
def is_open(b): return b[0] in OPEN and SEV.get(b[3], 99) <= OPEN[b[0]]   # 18.12 faultsim3: tracked at that severity or milder (crash > diff > nocase); a worse verdict (diff -> crash) still FAILS
badall = [l.split('\t') for l in res if l.count('\t') >= 3 and l.split('\t')[3] in gv.BAD and l.split('\t')[0] not in knownrows and l.split('\t')[0] not in ACC and l.split('\t')[1] not in knownmods]
# DIFF GATE (16.12 agent 4, owner: the sim is the main gate): big out/gate_state.tsv = the last verdict of every row (va, verdict, build, time). A crash / diff / abi
# row with the SAME verdict in the state (the previous build had it too) is not new; a row that got worse or is new fails. The state is updated after U3 / U5.
STATE = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in ssh('cat %s/out/gate_state.tsv 2>/dev/null' % R).stdout.splitlines() if l.count('\t') >= 2}
# 22.12 (B20.0 0072E6D0, carry.py): the same verdict in the state counts as 'not new' only when the row's code did not change since the build that left it (the body the judge runs and its
# machine code). The U5 state kept cap:0072E6D0 'diff' (the exe code of a World twin row on the shell); the row got a body of ours, and its new diff must be judged fresh, not passed as old.
CARRY = {}   # pre + VA -> True: the old verdict may stand
def carry_check(rows, pre=''):
    by = {}
    for b in rows:
        st = STATE.get(pre + b[0])
        if st and len(st) > 2 and st[1] == b[3] and (pre + b[0]) not in CARRY: by.setdefault(st[2], set()).add(b[0])
    for old, vas in sorted(by.items()):
        if old == BUILD: CARRY.update({pre + v: True for v in vas}); continue   # the same build gated again: the same code
        r_ = ssh('cd %s && python3 -B %s/gatedata/carry.py %s %s %s' % (R, J, BUILD, old, ' '.join(sorted(vas))), timeout=1800)
        got = {q[0]: q[1:] for q in (l.split('\t') for l in r_.stdout.splitlines()) if len(q) >= 3}
        for v in vas: CARRY[pre + v] = got.get(v, ['changed'])[0] == 'same'
        ch = sorted(v for v in vas if not CARRY[pre + v])
        if ch: lines.append('%s   info  %d row(s) with the verdict of %s judged fresh, their code changed: %s' % ('U5' if pre else 'U3', len(ch), old, ' '.join('%s%s (%s)' % (pre, v, got.get(v, ['', 'carry.py said nothing'])[1][:80]) for v in ch[:8]))); print(lines[-1])
def was(b, pre=''): return STATE.get(pre + b[0], [b[0], ''])[1] == b[3] and CARRY.get(pre + b[0], False)   # U5 rows are kept as cap:VA
# 18.12 faultsim3: a nocase row that has NO earlier 'equal' (never judged) and whose code did not change in this build is not a regression: 'nocase' flips with 'timeout' between runs on made-up
# starts, and every first-sight row used to fail the gate once. It is counted and listed as untested. nocase AFTER an equal (coverage lost) and nocase of a CHANGED row still fail.
CHANGED = {l.split('\t')[0] for l in ssh('cat %s/out/gate_%s.sel 2>/dev/null' % (R, rev)).stdout.splitlines() if l.endswith('\tchanged')}
def untested(b): return b[3] == 'nocase' and STATE.get(b[0], [b[0], ''])[1] != 'equal' and b[0] not in CHANGED
carry_check(badall); badrows = [b for b in badall if not (gv.crash_stays(b, PROOFS) and (is_open(b) or was(b))) and not untested(b)]; nopen = len(badall) - len(badrows); nuntested = sum(1 for b in badall if untested(b) and not is_open(b) and not was(b))
NOC = sorted({b[0] for b in badrows if b[3] == 'nocase'})
if NOC:   # gate1095 19.12 (gate_verdicts.confirm_nocase): a nocase row after an earlier equal is re-run alone on big, as the gate and with the giant filter off; equal again = not lost, not failing
    tc = time.time(); p_ = os.path.join(os.environ.get('TEMP', '.'), 'gate_noc.lst'); open(p_, 'w', newline='\n').write('\n'.join(NOC) + '\n')
    put([(p_, 'gate_noc_%s.lst' % rev)], R + '/out'); rr = []
    for k_, g_ in enumerate(('0x8000000', '0xFFFFFFFF')):
        with ONE: ssh('cd %s && GIANT=%s SWITCHES=$HOME/%s/sw.ini N=%s T=300 bash shard.sh gate_%sn%d %s/judge out/gate_noc_%s.lst local:%d 2>&1 | tail -1' % (R, g_, J.replace('~/', ''), NC, rev, k_, J, rev, NT), timeout=3600)
        rr += gv.normalize(ssh('cat %s/out/gate_%sn%d/res.tsv 2>/dev/null' % (R, rev, k_), timeout=600).stdout.splitlines())
    badrows, okn = gv.confirm_nocase(badrows, rr)
    lines.append('U3c  info  %d nocase row(s) after an earlier equal re-run alone (as the gate / giant filter off): %d equal again, not failing (%s); %d still nocase (%.0f s)' % (len(NOC), len(okn), ' '.join(okn[:12]), len(NOC) - len(okn), time.time() - tc)); print(lines[-1])
# 21.12 (rule of the owner, weigh.py): which of these rows stop a release. The others go to the list "open, small" (big out/open_small.tsv, OUTD/BUILD_open_small.tsv), with their counts; the verdict line has the number,
# the new names and a rise. If the step cannot run, every row stays red. A row that stops a release does NOT enter gate_state.tsv: it would be 'the same as the previous build' in the next gate.
import weigh; SMALLTXT = ''; HELD = set()
if badrows or res:
    try:
        tw = time.time(); INST = gv.last_installed(_text('C:/BSP/Battlestation Pacifics/MOD/install_log.txt') or _text(_OPS + '/install_log.txt'), _text(OUTD + '/auto_done.txt'))
        instj = ssh('cd %s/builds && ls -d g_%s*/judge 2>/dev/null | head -1' % (R, (INST[1] or 'none')[:9])).stdout.strip().split('/')[0] or None
        code_ = {}
        if badrows and instj:
            rc_ = ssh('cd %s && python3 -B %s/gatedata/unchanged.py %s %s %s' % (R, J, BUILD, instj, ' '.join(sorted({b[0] for b in badrows}))), timeout=1200)
            code_ = {q[0]: (q[1], q[2]) for q in (l.split('\t') for l in rc_.stdout.splitlines()) if len(q) == 3}
            if not code_: lines.append('U3s  info  the code could not be compared with %s, nothing is excused by it: %s' % (instj, (rc_.stdout + (getattr(rc_, 'stderr', '') or '')).strip()[-200:])); print(lines[-1])
        stop_, small_ = weigh.new_rows(badrows, lambda b, rows: _acc.run(b, rows) if rows else '', instj if badrows else None, TREE, rev, code=code_)
        new_ = {b[0] for b, k, x in stop_}; oldl = ssh('cat %s/out/open_small.tsv 2>/dev/null' % R).stdout.splitlines()
        led, _n, _new, words = weigh.ledger(oldl, BUILD, [(b[0], b[2], k, x) for b, k, x in small_], {l.split('\t')[0] for l in res if l.count('\t') >= 3 and l.split('\t')[3] == 'equal'} | {b[0] for b in badrows})
        p_ = os.path.join(OUTD, BUILD + '_open_small.tsv'); os.makedirs(OUTD, exist_ok=True)
        open(p_, 'w', encoding='utf-8', newline='\n').write('# open, small: red rows that do not stop a release (weigh.py). Look at it once a week, or when a player reports a fault near one. address, name, reason, counts, since\n' + ''.join(l + '\n' for l in led))
        if put([(p_, 'open_small.tsv')], R + '/out').returncode: raise RuntimeError('the list "open, small" was not written')
        for b, k, x in stop_: lines.append('U3s   STOP  %s %s %s: %s' % (b[0], b[2], k, x[:200])); print(lines[-1])
        badrows = [b for b in badrows if b[0] in new_]; HELD = new_; SMALLTXT = '; ' + words
        lines.append('U3s  info  %s; compared with the installed %s (%s); %d row(s) stop the release (%.0f s)' % (words, INST[0], instj or 'its judge is gone: nothing excused by it', len(badrows), time.time() - tw)); print(lines[-1])
    except Exception as _es: lines.append('U3s  info  could not weigh the rows, all stay red: %r' % (_es,)); print(lines[-1]); HELD = {b[0] for b in badrows}
fixed = [v for v, p in STATE.items() if not v.startswith('cap:') and p[1] in ('crash', 'diff', 'abi') and any(l.startswith(v + '\t') and l.split('\t')[3] == 'equal' for l in res)]
def state_put(rr, pre=''):
    upd = ''.join('%s\t%s\t%s\t%s\n' % (pre + l.split('\t')[0], l.split('\t')[3], BUILD, time.strftime('%Y-%m-%d_%H:%M')) for l in rr if l.count('\t') >= 3 and re.match(r'[0-9A-F]{8}\t', l))
    p_ = os.path.join(os.environ.get('TEMP', '.'), 'gate_state_upd.tsv'); open(p_, 'w', newline='\n').write(upd); put([p_], R + '/out')
    ssh('cd %s/out && touch gate_state.tsv && cp gate_state.tsv gate_state.prev && python3 -c "import sys; d={l.split(chr(9))[0]: l for l in open(\'gate_state.tsv\')}; d.update({l.split(chr(9))[0]: l for l in open(\'gate_state_upd.tsv\')}); open(\'gate_state.tsv\',\'w\').write(\'\'.join(d[k] for k in sorted(d)))"' % R)
died3 = sum(1 for l in res if l.count('\t') >= 3 and l.split('\t')[3] == 'died')   # 17.12 faultsim: most rows died = a broken judge, never a pass
if res and died3 * 2 > len(res): badrows.append(['DIED', '-', '-', 'died %d of %d rows' % (died3, len(res))])
state_put([l for l in res if l.split('\t')[0] not in HELD])
def heap_new(tag):   # 18.12 faultsim3: heap findings only in our C++ count per ROW: free-kind findings of a row in known.tsv / open_baseline.tsv (tracked) do not fail the gate, a new row does; a WRITE past a block end fails unless known.tsv has the row
    fs = ssh('cat %s/out/%s/res.fs 2>/dev/null' % (R, tag), timeout=600).stdout.splitlines()
    import heap_rules; return heap_rules.heap_fail(fs, knownrows, set(OPEN))   # 18.12 heapfix: a CPP write past a block end fails unless known.tsv has the row; a tracked row does not excuse it (heap_rules.py, test_rules.py)
_links = weigh.known_links(open(HERE + '/known.tsv', encoding='utf-8').read() if os.path.exists(HERE + '/known.tsv') else '', weigh.mod_lines(weigh.GitTree(TREE, rev).read(weigh.MODF)))   # 21.12: an ON PURPOSE line must point at a MOD_CHANGES line that is there
for _l in _links: badrows.append(['LINK', '-', '-', _l]); lines.append('U3   LINK  ' + _l); print(lines[-1])
hn3 = heap_new('gate_' + rev) if heap > 0 else []
_miss3, _all3 = missing(out); U3OK = bool(res) and heap >= 0 and _miss3 * 100 <= _all3   # 25.12: a sweep without results is NOT RUN, not 'no finding'
if not U3OK and not badrows: not_run('U3', 'the sweep gave %d of %d results: %s' % (_all3 - _miss3, _all3, ' '.join(out.split())[-200:]))
else: step('U3', (heap == 0 or (heap > 0 and not hn3)) and not badrows, '%s; %d open (open_baseline / previous build, same verdict), %d fixed since the state; %d NEW rows crash/diff/abi not in known.tsv / open_baseline.tsv (or crash without a PROOF there)%s%s; %d first-sight nocase rows untested, not failing%s (%.0f s)' % (' '.join(out.strip().splitlines()[:1] + out.strip().splitlines()[-3:-1])[:260], nopen, len(fixed), len(badrows),
     (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in badrows[:8])) if badrows else '', ('; heap findings only in C++: %d, NEW rows %s' % (heap, ' '.join(hn3[:10]))) if hn3 else '', nuntested, SMALLTXT, time.time() - t))
CUR[0] = 'U3w'
# LUA-S00 19.12 (U3w): a known.tsv 'wostatic' line waives its row in U3 for ANY difference. This step keeps those waivers honest: lua_static_prove.sweep judges every such row again with the guard bit of its
# write-only static set and the pool singleton present (o4fs33 ORA_PRESET); each must be equal (a wrapper that really differs fails here, planted in LUA-S00 REPORT.md).
try:
    import lua_static_prove as _lsp
    with ONE: _okw, _txtw = _lsp.sweep(BUILD, max(int(NC), 100), HOSTS)
except Exception as _ew: _okw, _txtw = None, 'U3w could not run: %r' % (_ew,)
step('U3w', _okw, _txtw[:600])
CUR[0] = 'U3k'
try:
    with ONE: _okk, _txtk = _acc.check(BUILD)
except (Exception, SystemExit) as _ek: _okk, _txtk = None, 'U3k could not run: %r' % (_ek,)
step('U3k', _okk, _txtk[:900])
if _okk is False:
    try:
        with ONE: _old = _acc.against(PREV, os.path.join(OUTD, BUILD + '_u3k.txt'))
    except (Exception, SystemExit) as _ek: _old = 'not compared: %r' % (_ek,)
    say('U3k info  ' + _old[:900])
CUR[0] = 'U5'
T5.join()
_miss5, _all5 = missing(U5.get('o5', ''))
if U5.get('caps') and (not U5['res5'] or _miss5 * 100 > _all5): not_run('U5', 'the replay gave %d of %d results: %s' % (_all5 - _miss5, _all5, ' '.join(U5['o5'].split())[-200:]))
elif U5.get('caps'):
    caps = U5['caps']; t = U5['t']; o5 = U5['o5']; h5 = U5['h5']; res5 = U5['res5']
    died5 = sum(1 for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] == 'died')
    carry_check([l.split('\t') for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] in gv.BAD], 'cap:')
    bad5 = ([['DIED', '-', '-', 'died %d of %d rows' % (died5, len(res5))]] if res5 and died5 * 2 > len(res5) else []) + [l.split('\t') for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] in gv.BAD and (_acc.captured(l) if l.split('\t')[0] in ACC and l.split('\t')[3] != 'nocase' else l.split('\t')[0] not in knownrows and l.split('\t')[1] not in knownmods and not (gv.crash_stays(l.split('\t'), PROOFS, captured=True) and (is_open(l.split('\t')) or was(l.split('\t'), 'cap:'))) and not (l.split('\t')[3] == 'nocase' and STATE.get('cap:' + l.split('\t')[0], [0, ''])[1] != 'equal') and not gv.capture_gap(l.split('\t')))]; state_put([l for l in res5 if l.split('\t')[0] not in {b[0] for b in bad5}], 'cap:')   # a row that stops the release does not enter the state (as U3; B20.0 cap:0072E6D0). capture_gap (B20.0 007F22E0): the owner refused a word the capture does not hold
    gap5 = [l.split('\t')[0] for l in res5 if gv.capture_gap(l.split('\t'))]   # first-sight nocase: untested, not failing (as U3)
    hn5 = heap_new('gatecap_' + rev) if h5 > 0 else []
    step('U5', (h5 == 0 or (h5 > 0 and not hn5)) and not bad5, 'captures of %s: %s; %d rows crash/diff/abi not in known.tsv%s%s%s (%.0f s)' % (' '.join(caps), ' '.join(o5.strip().splitlines()[:1] + o5.strip().splitlines()[-3:-1])[:240], len(bad5),
         (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in bad5[:8])) if bad5 else '', ('; %d capture gap(s), not judged: %s' % (len(gap5), ' '.join(gap5[:8]))) if gap5 else '', ('; heap findings only in C++: %d, NEW rows %s' % (h5, ' '.join(hn5[:10]))) if hn5 else '', time.time() - t)); badrows += bad5
else: not_run('U5', 'no flight capture in faultsim_data')
# 19.12 faultsim4 (criterion 5, hot_cov.py): every hot row (hot_rows.tsv) has >= 50 % of its exe branches covered or a recorded reason (hot_cov.tsv). Best percent over the U3 and U5 res lines.
# A row that falls under its recorded floor FAILS; a row under 50 % with no reason only WARNs (listed, not failing); a row that was not run in this gate is not judged.
import hot_cov
T6.join(); hl = list(U6R.get('res') or []) + list(res) + list(U5.get('res5') or []); hot = hot_cov.load_hot(); fl = hot_cov.load_floors()   # own run first; U3 / U5 lines only add branch bits (a union cannot lower the percent)
hc_f, hc_w, hc_r, hc_i = hot_cov.check(hl, hot, fl); hc_n, hc_ok = hot_cov.summary(hl, hot, fl)
if DIFF: hc_f, hc_w = [], []
if hc_f:   # CONFIRM before failing: the judge is not bit-for-bit repeatable (2 of 900 hot lines flipped one case between two identical runs: 1 branch of 20); a row that looks dropped runs 6 more times (seeds 1 2 3 again + fresh seeds 4 5 6, all unioned) and only a drop that stays is a FAIL. 19.12 B10.94: the made-up cases depend on the judge BINARY (link layout), so a C++ change anywhere can move a branch of a row out of seeds 1-3 (0072B2D0 bit 9: lost in seed 2, reached by seed 5); a branch no seed of 1-6 reaches is still a FAIL
    bad_va = [x.split()[0] for x in hc_f]; open(lst_c := os.path.join(os.environ.get('TEMP', '.'), 'gate_hot_conf.txt'), 'w', newline='\n').write('\n'.join(bad_va) + '\n')
    put([(lst_c, 'hot_conf.txt')], R + '/out'); tc = time.time()
    with ONE: ssh('cd %s && PAR=1 bash out/hot_run.sh %s %sc out/hot_conf.txt "1 2 3 4 5 6" 2 2>&1 | tail -1' % (R, J, rev), timeout=1800)
    hl += gv.normalize(ssh('cat %s/out/hotcov_%sc.tsv 2>/dev/null' % (R, rev), timeout=600).stdout.splitlines())
    hc_f0 = hc_f; hc_f, hc_w, hc_r, hc_i = hot_cov.check(hl, hot, fl); hc_n, hc_ok = hot_cov.summary(hl, hot, fl)
    lines.append('U6c  info  %d row(s) looked dropped (%s), confirmed by 6 more runs (seeds 1 2 3 4 5 6, union, %.0f s): %d still dropped' % (len(hc_f0), ' '.join(bad_va[:6]), time.time() - tc, len(hc_f))); print(lines[-1])
if DIFF: not_run('U6', 'not part of a difference gate (--select diff)')
elif not U6R.get('res'): not_run('U6', 'the run of the hot rows gave no line: ' + U6R.get('out', ''))
else: step('U6', not hc_f, 'hot rows %d of %d run (own run: seeds 1 2 3, %d lines, %.0f s), %d at >= 50 %% of branches; %d dropped under their floor%s; %d INCONCLUSIVE (too few cases)%s; %d WARN under 50 %% with no reason%s; %d rows could raise their floor (python hot_cov.py update RES)' % (hc_n, len(hot), len(U6R.get('res') or []), U6R.get('t', 0), hc_ok, len(hc_f), (': ' + '; '.join(hc_f[:6])) if hc_f else '', len(hc_i), (' (' + '; '.join(hc_i[:4]) + ')') if hc_i else '', len(hc_w), (' (' + '; '.join(hc_w[:6]) + ')') if hc_w else '', len(hc_r)))
if hc_w: lines.append('U6  WARN  ' + str(len(hc_w)) + ' hot rows under 50 % with no reason in hot_cov.tsv: ' + ' '.join(w.split()[0] for w in hc_w[:20]))
CUR[0] = 'U3z'
# zerocase1219 19.12 (U3z, REPORT ONLY, grade/zero_case.py): rows that ran in this gate (U3 sweep + U5 captures + U6 hot run) and got NO real case anywhere: their 'equal' (if any lane
# credits one) came from --calls / made-up callees, never from the exe and the C++ side by side (9A71E0 dogfightTick, lane E-b 18.12). They are never counted equal (gate_verdicts.normalize
# turns 'equal 0' into nocase) and are listed in faultsim_data/gate/<build>_zerocase.txt with the verdicts seen; gate/zero_case_waive.tsv = rows with a recorded reason (va + why).
# Not failing (most are first-sight nocase rows U3 already counts as untested); the count is the bar to bring down.
sys.path.insert(0, os.path.join(FS, 'grade')); import zero_case as _zc
_zr, _zw = _zc.zero_rows(list(res) + list(U5.get('res5') or []) + list(U6R.get('res') or []), _zc.load_waive(HERE + '/zero_case_waive.tsv'))
os.makedirs(OUTD, exist_ok=True); open(os.path.join(OUTD, BUILD + '_zerocase.txt'), 'w', encoding='utf-8').write('# rows of %s with 0 real cases in U3/U5/U6 (va, module, name, verdicts seen); waived ones last\n' % BUILD + ''.join('%s\t%s\t%s\t%s\n' % z for z in _zr) + ''.join('%s\t%s\t%s\t%s\twaived\n' % z for z in _zw))
lines.append('U3z info  %d rows ran 0 real cases (U3/U5/U6; never equal, report only) + %d waived in zero_case_waive.tsv: %s%s' % (len(_zr), len(_zw), ' '.join(z[0] for z in _zr[:12]), ' ...' if len(_zr) > 12 else '')); print(lines[-1])
run_U7(); run_U4(); rows_without_judge()
finish()
