"""gate.py [--tree DIR] [--rev REV] [--switches FILE] [--hosts big:14,pctest:4,a40:24] [--rows all|N] [--n CASES] : the PRE-FLIGHT GATE of fault sim.
Run after tools/build/player.py, before every Lenovo flight (lane B): nothing flies until it says PASS. Steps (each one line in the report):
  L1 abi_check --strict over the tree (struct layout / pointer-size fields / by-value structs; new CERTAIN rows fail)
  L2 conv_check --selftest, then conv_check of every call into exe code against the callee's real convention (rows not in abi/conv_baseline.tsv fail)
  U1 the tree's src/x64/clean (+ src/game through vendor_map.tsv, src/x64/d3d9) to big; judge/build_judge.sh builds ONE judge of this build (static: runs on all 3 hosts)
  U2 regress_A (the lane C quit crash, BCCB20 zalloc without edx) with the bodies the game runs (--switches = the replace.ini that flies)
  U3 the guarded-heap sweep of every row the game runs (judge list under the switches), sharded on big + pctest + a40 (shard/shard.sh)
  U5 every flight capture in faultsim_data ingested (faultsim.py) and its rows run from the REAL captured states, sharded (ORA_CAPTURE, cut per chunk)
  U4 the Linux host gate (src/x64/clean/linux/linux_sim.sh gate: ships, captain, gunnery, r4null); exit 2 = INFRA, reported, not a FAIL
PASS = L1, L2, U2 clean and in U3 no heap finding only in our C++ and no crash / diff / abi row that is not in gate/known.tsv (rows triaged before; one address a line + why).
Writes MOD/agents/sub/faultsim_data/gate/<build>.txt and prints it; exit 0 = PASS, 1 = FAIL, 2 = the gate itself could not run (INFRA)."""
import os, sys, subprocess, time, tarfile, io, re, threading
for _s in (sys.stdout, sys.stderr):   # 16.12 agent 6: a redirected Windows console is cp1252: a non-ASCII char from big must not kill the gate
    try: _s.reconfigure(encoding='utf-8', errors='replace')
    except Exception: pass
def _big():   # Ubuntu host: BSP_BIG env, else faultsim_data/bsp_big.env (outside git), else the ssh alias "big"
    import os as _o; e = _o.environ.get('BSP_BIG'); f = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\faultsim_data\bsp_big.env'
    if e: return e
    if _o.path.exists(f):
        for l in open(f):
            if l.startswith('BSP_BIG='): return l.split('=', 1)[1].strip()
    return 'big'
HERE = os.path.dirname(os.path.abspath(__file__)); FS = os.path.dirname(HERE); BIG = _big(); R = '~/bsp_ci/agents/faultsim'
OUTD = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\faultsim_data\gate'
a = sys.argv[1:]
if any(x in ('-h', '--help', '/?', 'help') for x in a): print(__doc__); sys.exit(0)   # 17/12 lane B: --help ran a real gate before
def opt(n, d=None):
    if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    return d
TREE = opt('--tree', r'C:\BSP\BSP_Source'); REV = opt('--rev', 'HEAD'); HOSTS = opt('--hosts', 'a40:84,big:14,pctest:4'); HOSTS5 = opt('--hosts5', 'a40:16,big:4,pctest:4'); ROWS = opt('--rows', 'all'); NC = opt('--n', '40')
FASTMAX = opt('--fast-max', '2200'); SW = opt('--switches'); FLIGHTS = opt('--flights', 'auto'); PREV = opt('--prev'); FULL = '--full' in a   # 16.12 agent 4: FAST by default (fastlist.py: changed rows + open + sample vs the previous gated build); --full = every row
_left = [x for x in a if x != '--full']
if _left: sys.exit('gate.py: unknown argument(s) %s (try --help); nothing was run' % ' '.join(_left))
BUILD = 'g_?'; T0 = time.time(); lines = []; bad = []
CUR = ['start']   # 16.12 agent 6: any exception in the gate TOOLS (not a game verdict) writes the report with the step name + traceback and exits 2 (INFRA), never a bare exit 1
def _infra(et, ev, tb):
    import traceback
    txt = ''.join(traceback.format_exception(et, ev, tb))
    try:
        rep = 'fault sim gate %s (%s %s): INFRA (exception in step %s: %s: %s), wall %.0f s\n' % (BUILD, TREE, REV, CUR[0], et.__name__, str(ev)[:200], time.time() - T0) + '\n'.join(lines) + '\ntraceback:\n' + txt
        os.makedirs(OUTD, exist_ok=True); open(os.path.join(OUTD, BUILD + '.txt'), 'w', encoding='utf-8').write(rep); print(rep, flush=True)
    except Exception: sys.stderr.write(txt)
    os._exit(2)
sys.excepthook = _infra
threading.excepthook = lambda a: _infra(a.exc_type, a.exc_value, a.exc_traceback)
def sh(cmd, **k): return subprocess.run(cmd, capture_output=True, text=True, errors='replace', **k)
def ssh(cmd, timeout=None): return sh(['ssh', '-o', 'BatchMode=yes', BIG, cmd], timeout=timeout)
rev = sh(['git', '-C', TREE, 'rev-parse', '--short', REV]).stdout.strip(); BUILD = 'g_' + rev
import playing_wait; playing_wait.idle_priority(); playing_wait.wait_not_playing('L1')   # owner's gaming PC: never run while the game runs
def step(name, ok, text):
    # 18.12 faultsim2 (criterion 2): the wait now sits only before LOCAL work (L1 abi_check, U1 git archive + upload, U5 ingest, U4); the steps in between only wait for ssh
    # on the Ubuntu hosts and cost the gaming PC nothing, but waiting after every step stalled a gate for as long as the game ran
    lines.append('%-3s %-5s %s' % (name, 'ok' if ok else 'FAIL', text)); print(lines[-1], flush=True)
    if not ok: bad.append(name)
if not rev: print('INFRA: no revision %s in %s' % (REV, TREE)); sys.exit(2)
if not SW:
    for c in (TREE + r'\out\game\bin\clean\replace.ini', TREE + r'\out\game\clean\replace.ini', TREE + r'\src\x64\clean\replace.ini'):
        if os.path.exists(c): SW = c; break
py = sys.executable
sys.path.insert(0, HERE); import gate_verdicts as gv   # 18.12 faultsim2: nocase / equal-with-0-cases rules
# 18.12 faultsim3 (criterion 2): L1/L2 are local and independent of the Ubuntu hosts: they run in a thread while U1 builds the judge on big
LRES = []
def step_l(n, ok, text): LRES.append((n, ok, text))
def run_L():
    # L1
    t = time.time(); r = sh([py, '-B', FS + '/abi/abi_check.py', '--strict', '--out', os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv')] + [os.path.join(TREE, x) for x in ('src/game', 'src/shared', 'src/x64/clean/own', 'out/wrap') if os.path.isdir(os.path.join(TREE, x))], cwd=TREE)
    rows1 = [l for l in open(os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv'), encoding='utf-8', errors='replace') if '\tCERTAIN\t' in l] if os.path.exists(os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv')) else []
    step_l('L1', r.returncode == 0, ((r.stdout + r.stderr).strip().splitlines() or ['?'])[-1][:160] + ''.join(' | ' + '\t'.join(x.split('\t')[2:4]) for x in rows1[:3]) + ' (%.0f s)' % (time.time() - t))
    # L2
    t = time.time(); s = sh([py, '-B', FS + '/abi/conv_check.py', '--selftest'])
    exe = TREE + r'\assets\ref\bsp_hybrid.exe'; r = sh([py, '-B', FS + '/abi/conv_check.py', exe, TREE + r'\src\x64\clean\own', TREE + r'\src\game'])
    def key(l):                                                      # file (inside the tree, / and lower case) and callee: lines move
        w = re.sub(r':\d+', '', l.split('\t')[2]).replace('\\', '/').lower(); root = TREE.replace('\\', '/').lower().rstrip('/') + '/'
        return (w[len(root):] if w.startswith(root) else w) + '\t' + l.split('\t')[3]
    known = {key(l) for l in open(FS + '/abi/conv_baseline.tsv', encoding='utf-8') if l.count('\t') >= 3} if os.path.exists(FS + '/abi/conv_baseline.tsv') else set()
    rows = [l for l in r.stdout.splitlines() if l.startswith('CERTAIN')]; new = [l for l in rows if key(l) not in known]
    step_l('L2', s.returncode == 0 and not new, '%s; %d convention rows, %d new%s (%.0f s)' % (s.stdout.strip(), len(rows), len(new), (': ' + ' | '.join(x.split('\t')[2] + ' ' + x.split('\t')[1] for x in new[:4])) if new else '', time.time() - t))
TL = threading.Thread(target=run_L, daemon=True); TL.start()
CUR[0] = 'U1'
playing_wait.wait_not_playing('U1 (git archive, upload)')
# U1: the tree to big, one judge
t = time.time(); tmps = []
def vendor_layout_tar(p):   # 18.12 one tree: the old vendor/bsp_src/src layout (gs/src) = src/game files renamed by src/game/vendor_map.tsv
    import io, tarfile
    mp = dict(l.rstrip('\n').split('\t') for l in subprocess.run(['git', '-C', TREE, 'show', REV + ':src/game/vendor_map.tsv'], capture_output=True, text=True, encoding='utf-8').stdout.splitlines() if l and not l.startswith('#'))
    back = {g: v for v, g in mp.items()}
    raw = subprocess.run(['git', '-C', TREE, 'archive', '--format=tar', REV, 'src/game', 'src/shared', 'src/entry_x64'], capture_output=True).stdout
    with tarfile.open(fileobj=io.BytesIO(raw)) as a, tarfile.open(p, 'w') as o:
        for m in a:
            if m.isfile() and m.name in back:
                m.name = 'gs/src/' + back[m.name]; o.addfile(m, a.extractfile(m))
for k, (pre, tree) in enumerate([('clean', REV + ':src/x64/clean'), ('gs/src', None), ('sg', REV + ':src/game'), ('d3d9', REV + ':src/x64/d3d9')]):
    p = os.path.join(os.environ.get('TEMP', '.'), 'gate_%s_%d.tar' % (rev, k)); tmps.append(p)
    if tree is None: vendor_layout_tar(p); continue
    if subprocess.run(['git', '-C', TREE, 'archive', '--format=tar', '--prefix=' + pre + '/', '-o', p, tree]).returncode: print('INFRA: git archive %s' % tree); sys.exit(2)
sw_up = None
if SW: sw_up = 'sw_%s.ini' % rev
up = sh(['scp', '-q'] + tmps + ([SW] if SW else []) + [BIG + ':' + R.replace('~/', '') + '/builds/'])
if up.returncode: print('INFRA: upload: ' + up.stderr[-300:]); sys.exit(2)
cmd = ('cd %s/builds && rm -rf %s && mkdir %s && for x in gate_%s_*.tar; do tar xf $x -C %s && rm $x; done && %s bash build_judge.sh %s 14 > /dev/null 2>&1; bash cov_build.sh %s 14 > %s/cov.log 2>&1; bash build_judge.sh %s 14 2>&1 | tail -3' %
       (R, BUILD, BUILD, rev, BUILD, ('mv %s %s/sw.ini &&' % (os.path.basename(SW), BUILD)) if SW else ('echo all=1 > %s/sw.ini &&' % BUILD), BUILD, BUILD, BUILD, BUILD))
# 16.12 agent 4: the judge of U1 = o4fs7 rules (build_judge.sh default) WITH the build's own coverage copies (cov_build.sh: cmp edges, |sides); first link -> row list -> copies -> relink
r = ssh(cmd, timeout=3600); okj = 'link exit 0' in r.stdout
nrows = 0
if okj:   # 17.12 faultsim: a judge that aborts at start (a static initializer calling a function of a file that does not build) lists 0 rows and every row 'died'
    lr = ssh('cd %s && ORA_SWITCHES=$HOME/%s/builds/%s/sw.ini builds/%s/judge list 2>/dev/null | grep -cE "^[0-9A-F]{8}\\b"' % (R, R.replace('~/', ''), BUILD, BUILD)); nrows = int(lr.stdout.strip() or 0) if lr.stdout.strip().isdigit() else 0
    if nrows < 1000: okj = False
TL.join(); [step(*x_) for x_ in LRES]   # L1 / L2 report before U1
step('U1', okj, 'judge of %s (%d rows): %s (%.0f s)' % (BUILD, nrows, ' / '.join(l.strip() for l in r.stdout.strip().splitlines()[-3:-1])[:200], time.time() - t))
if not okj: print('INFRA: no judge'); sys.exit(2)
J = '%s/builds/%s' % (R, BUILD)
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
             "[print(v) for v in (x.strip() for x in sys.stdin) if v and (v in s or st.get(v)!='equal')]\"" % rev)
    LST_READY.wait()   # needs out/gate_REV.lst of U3 (keepf)
    r = ssh('cd %s && for b in %s; do awk -F"\\t" \'$2=="cap"{print $4}\' ingest/$b/cases.tsv; done | sort -u%s > out/gatecap_%s.lst; wc -l < out/gatecap_%s.lst; '
            'CAPFILE=%s SWITCHES=$HOME/%s/sw.ini N=12 T=90 CH=60 bash shard.sh gatecap_%s %s/judge out/gatecap_%s.lst %s 2>&1 | tail -4' %
            (R, ' '.join(caps), keepf, rev, rev, ','.join('ingest/%s/cap_0.bin' % b for b in caps), J.replace('~/', ''), rev, J, rev, HOSTS5), timeout=6 * 3600)
    o5 = r.stdout; m = re.search(r'heap findings only in our C\+\+: (\d+)', o5); h5 = int(m[1]) if m else -1
    res5 = gv.normalize(ssh('cat %s/out/gatecap_%s/res.tsv' % (R, rev), timeout=600).stdout.splitlines())
    U5.update(o5=o5, h5=h5, res5=res5)
T5 = threading.Thread(target=run_U5, daemon=True); T5.start()
# 19.12 faultsim5 (U6 stable): the hot rows get their own deterministic run (hot_run.sh: all hot rows, host big, seeds 1 2 3) in a thread beside U2/U3/U5; U6 judges the union of its branch bits.
U6R = {}
def run_U6():
    t = time.time(); import hot_cov as _hc
    lst = os.path.join(os.environ.get('TEMP', '.'), 'gate_hot_list.txt'); open(lst, 'w', newline='\n').write('\n'.join(_hc.load_hot()) + '\n')
    for f_, n_ in ((os.path.join(HERE, 'hot_run.sh'), 'hot_run.sh'), (lst, 'hot_list.txt')): sh(['scp', '-q', f_, BIG + ':' + R.replace('~/', '') + '/out/' + n_])
    r_ = ssh('cd %s && bash out/hot_run.sh %s %s out/hot_list.txt "1 2 3" 10 2>&1 | tail -2' % (R, J, rev), timeout=3600)
    U6R['res'] = gv.normalize(ssh('cat %s/out/hotcov_%s.tsv 2>/dev/null' % (R, rev), timeout=600).stdout.splitlines()); U6R['t'] = time.time() - t; U6R['out'] = r_.stdout.strip()[-200:]
T6 = threading.Thread(target=run_U6, daemon=True); T6.start()
CUR[0] = 'U2'
# U2
t = time.time(); r = ssh('cd %s && JUDGE_DIR=%s SWITCHES=%s/sw.ini bash regress_A.sh 2>&1 | tail -2' % (R, J.replace('~', '$HOME'), J.replace('~', '$HOME')), timeout=1800)
step('U2', 'findings: 0' in r.stdout and 'nobody' not in r.stdout, r.stdout.strip().replace('\n', ' | ')[:220] + ' (%.0f s)' % (time.time() - t))
CUR[0] = 'U3'
# U3
t = time.time()
pick = 'cat' if ROWS == 'all' else 'shuf -n %s --random-source=<(yes)' % ROWS
mk = ('ORA_SWITCHES=$HOME/%s/sw.ini %s/judge list 2>/dev/null | cut -f1 | grep -E "^[0-9A-F]{8}$" | %s > out/gate_%s.lst; wc -l < out/gate_%s.lst; ' % (J.replace('~/', ''), J, pick, rev, rev)) if FULL or ROWS != 'all' else ('FAST_MAX=%s python3 fastlist.py %s %s | tee out/gate_%s.why; ' % (FASTMAX, BUILD, PREV or '', rev))
r0 = ssh(('cd %s && ' % R) + mk, timeout=1800); LST_READY.set()   # 18.12 faultsim3: the U3 list is ready: the U5 thread (captures) may start its shard beside U3
r = ssh(('cd %s && ' % R) + ('SWITCHES=$HOME/%s/sw.ini N=%s T=300 bash shard.sh gate_%s %s/judge out/gate_%s.lst %s 2>&1 | tail -6' %
        (J.replace('~/', ''), NC, rev, J, rev, HOSTS)), timeout=6 * 3600)
out = r0.stdout + r.stdout; m = re.search(r'heap findings only in our C\+\+: (\d+)', out); heap = int(m[1]) if m else -1
WHY = ssh('cat %s/out/gate_%s.why 2>/dev/null' % (R, rev)).stdout.strip().split(' ', 1)[-1] if not (FULL or ROWS != 'all') else 'FULL (--full / --rows)'; lines.append('U3sel %s' % WHY[:400]); print(lines[-1])   # rows selected and why (fastlist.py)
res = gv.normalize(ssh('cat %s/out/gate_%s/res.tsv' % (R, rev), timeout=600).stdout.splitlines())
knownrows = {l.split()[0] for l in open(HERE + '/known.tsv', encoding='utf-8') if l.strip() and l[0] != '#'} if os.path.exists(HERE + '/known.tsv') else set()
knownmods = {k[4:] for k in knownrows if k.startswith('mod:')}            # 'mod:NAME' lines: every row of a module that replaces exe behaviour on purpose
# open_baseline.tsv (16.12 agent 4): the TRUE list of the newest triaged build (real bugs sent to their owners, va<TAB>verdict<TAB>kind<TAB>owner<TAB>since):
# a row there with the SAME verdict is 'open, tracked' and does not fail the gate; a new row, or a row whose verdict got worse (diff -> crash), still does.
SEV = {'nocase': 1, 'diff': 2, 'abi': 3, 'crash': 3}; OPEN = {}
if os.path.exists(HERE + '/open_baseline.tsv'):
    for l in open(HERE + '/open_baseline.tsv', encoding='utf-8'):
        if l.strip() and l[0] != '#': q = l.rstrip('\n').split('\t'); OPEN[q[0]] = max(OPEN.get(q[0], 0), SEV.get(q[1], 0))
def is_open(b): return b[0] in OPEN and SEV.get(b[3], 99) <= OPEN[b[0]]   # 18.12 faultsim3: tracked at that severity or milder (crash > diff > nocase); a worse verdict (diff -> crash) still FAILS
badall = [l.split('\t') for l in res if l.count('\t') >= 3 and l.split('\t')[3] in gv.BAD and l.split('\t')[0] not in knownrows and l.split('\t')[1] not in knownmods]
# DIFF GATE (16.12 agent 4, owner: the sim is the main gate): big out/gate_state.tsv = the last verdict of every row (va, verdict, build, time). A crash / diff / abi
# row with the SAME verdict in the state (the previous build had it too) is not new; a row that got worse or is new fails. The state is updated after U3 / U5.
STATE = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in ssh('cat %s/out/gate_state.tsv 2>/dev/null' % R).stdout.splitlines() if l.count('\t') >= 2}
def was(b, pre=''): return STATE.get(pre + b[0], [b[0], ''])[1] == b[3]   # U5 rows are kept as cap:VA
# 18.12 faultsim3: a nocase row that has NO earlier 'equal' (never judged) and whose code did not change in this build is not a regression: 'nocase' flips with 'timeout' between runs on made-up
# starts, and every first-sight row used to fail the gate once. It is counted and listed as untested. nocase AFTER an equal (coverage lost) and nocase of a CHANGED row still fail.
CHANGED = {l.split('\t')[0] for l in ssh('cat %s/out/gate_%s.sel 2>/dev/null' % (R, rev)).stdout.splitlines() if l.endswith('\tchanged')}
def untested(b): return b[3] == 'nocase' and STATE.get(b[0], [b[0], ''])[1] != 'equal' and b[0] not in CHANGED
badrows = [b for b in badall if not is_open(b) and not was(b) and not untested(b)]; nopen = len(badall) - len(badrows); nuntested = sum(1 for b in badall if untested(b) and not is_open(b) and not was(b))
fixed = [v for v, p in STATE.items() if not v.startswith('cap:') and p[1] in ('crash', 'diff', 'abi') and any(l.startswith(v + '\t') and l.split('\t')[3] == 'equal' for l in res)]
def state_put(rr, pre=''):
    upd = ''.join('%s\t%s\t%s\t%s\n' % (pre + l.split('\t')[0], l.split('\t')[3], BUILD, time.strftime('%Y-%m-%d_%H:%M')) for l in rr if l.count('\t') >= 3 and re.match(r'[0-9A-F]{8}\t', l))
    p_ = os.path.join(os.environ.get('TEMP', '.'), 'gate_state_upd.tsv'); open(p_, 'w', newline='\n').write(upd); sh(['scp', '-q', p_, BIG + ':' + R.replace('~/', '') + '/out/gate_state_upd.tsv'])
    ssh('cd %s/out && touch gate_state.tsv && cp gate_state.tsv gate_state.prev && python3 -c "import sys; d={l.split(chr(9))[0]: l for l in open(\'gate_state.tsv\')}; d.update({l.split(chr(9))[0]: l for l in open(\'gate_state_upd.tsv\')}); open(\'gate_state.tsv\',\'w\').write(\'\'.join(d[k] for k in sorted(d)))"' % R)
died3 = sum(1 for l in res if l.count('\t') >= 3 and l.split('\t')[3] == 'died')   # 17.12 faultsim: most rows died = a broken judge, never a pass
if res and died3 * 2 > len(res): badrows.append(['DIED', '-', '-', 'died %d of %d rows' % (died3, len(res))])
state_put(res)
def heap_new(tag):   # 18.12 faultsim3: heap findings only in our C++ count per ROW: free-kind findings of a row in known.tsv / open_baseline.tsv (tracked) do not fail the gate, a new row does; a WRITE past a block end fails unless known.tsv has the row
    fs = ssh('cat %s/out/%s/res.fs 2>/dev/null' % (R, tag), timeout=600).stdout.splitlines()
    import heap_rules; return heap_rules.heap_fail(fs, knownrows, set(OPEN))   # 18.12 heapfix: a CPP write past a block end fails unless known.tsv has the row; a tracked row does not excuse it (heap_rules.py, test_rules.py)
hn3 = heap_new('gate_' + rev) if heap > 0 else []
step('U3', (heap == 0 or (heap > 0 and not hn3)) and not badrows, '%s; %d open (open_baseline / previous build, same verdict), %d fixed since the state; %d NEW rows crash/diff/abi not in known.tsv / open_baseline.tsv%s%s; %d first-sight nocase rows untested, not failing (%.0f s)' % (' '.join(out.strip().splitlines()[:1] + out.strip().splitlines()[-3:-1])[:260], nopen, len(fixed), len(badrows),
     (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in badrows[:8])) if badrows else '', ('; heap findings only in C++: %d, NEW rows %s' % (heap, ' '.join(hn3[:10]))) if hn3 else '', nuntested, time.time() - t))
CUR[0] = 'U5'
T5.join()
if U5.get('caps'):
    caps = U5['caps']; t = U5['t']; o5 = U5['o5']; h5 = U5['h5']; res5 = U5['res5']
    died5 = sum(1 for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] == 'died')
    bad5 = ([['DIED', '-', '-', 'died %d of %d rows' % (died5, len(res5))]] if res5 and died5 * 2 > len(res5) else []) + [l.split('\t') for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] in gv.BAD and l.split('\t')[0] not in knownrows and l.split('\t')[1] not in knownmods and not is_open(l.split('\t')) and not was(l.split('\t'), 'cap:') and not (l.split('\t')[3] == 'nocase' and STATE.get('cap:' + l.split('\t')[0], [0, ''])[1] != 'equal')]; state_put(res5, 'cap:')   # first-sight nocase: untested, not failing (as U3)
    hn5 = heap_new('gatecap_' + rev) if h5 > 0 else []
    step('U5', (h5 == 0 or (h5 > 0 and not hn5)) and not bad5, 'captures of %s: %s; %d rows crash/diff/abi not in known.tsv%s%s (%.0f s)' % (' '.join(caps), ' '.join(o5.strip().splitlines()[:1] + o5.strip().splitlines()[-3:-1])[:240], len(bad5),
         (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in bad5[:8])) if bad5 else '', ('; heap findings only in C++: %d, NEW rows %s' % (h5, ' '.join(hn5[:10]))) if hn5 else '', time.time() - t)); badrows += bad5
else: lines.append('U5  skip  no flight capture in faultsim_data'); print(lines[-1])
# 19.12 faultsim4 (criterion 5, hot_cov.py): every hot row (hot_rows.tsv) has >= 50 % of its exe branches covered or a recorded reason (hot_cov.tsv). Best percent over the U3 and U5 res lines.
# A row that falls under its recorded floor FAILS; a row under 50 % with no reason only WARNs (listed, not failing); a row that was not run in this gate is not judged.
import hot_cov
T6.join(); hl = list(U6R.get('res') or []) + list(res) + list(U5.get('res5') or []); hot = hot_cov.load_hot(); fl = hot_cov.load_floors()   # own run first; U3 / U5 lines only add branch bits (a union cannot lower the percent)
hc_f, hc_w, hc_r, hc_i = hot_cov.check(hl, hot, fl); hc_n, hc_ok = hot_cov.summary(hl, hot, fl)
if hc_f:   # CONFIRM before failing: the judge is not bit-for-bit repeatable (2 of 900 hot lines flipped one case between two identical runs: 1 branch of 20); a row that looks dropped runs 6 more times (seeds 1 2 3 twice) and only a drop that stays is a FAIL
    bad_va = [x.split()[0] for x in hc_f]; open(lst_c := os.path.join(os.environ.get('TEMP', '.'), 'gate_hot_conf.txt'), 'w', newline='\n').write('\n'.join(bad_va) + '\n')
    sh(['scp', '-q', lst_c, BIG + ':' + R.replace('~/', '') + '/out/hot_conf.txt']); tc = time.time()
    ssh('cd %s && PAR=1 bash out/hot_run.sh %s %sc out/hot_conf.txt "1 2 3 1 2 3" 3 2>&1 | tail -1' % (R, J, rev), timeout=1800)
    hl += gv.normalize(ssh('cat %s/out/hotcov_%sc.tsv 2>/dev/null' % (R, rev), timeout=600).stdout.splitlines())
    hc_f0 = hc_f; hc_f, hc_w, hc_r, hc_i = hot_cov.check(hl, hot, fl); hc_n, hc_ok = hot_cov.summary(hl, hot, fl)
    lines.append('U6c  info  %d row(s) looked dropped (%s), confirmed by 6 more runs (%.0f s): %d still dropped' % (len(hc_f0), ' '.join(bad_va[:6]), time.time() - tc, len(hc_f))); print(lines[-1])
step('U6', not hc_f and bool(U6R.get('res')), 'hot rows %d of %d run (own run: host big, seeds 1 2 3, %d lines, %.0f s), %d at >= 50 %% of branches; %d dropped under their floor%s; %d INCONCLUSIVE (too few cases)%s; %d WARN under 50 %% with no reason%s; %d rows could raise their floor (python hot_cov.py update RES)' % (hc_n, len(hot), len(U6R.get('res') or []), U6R.get('t', 0), hc_ok, len(hc_f), (': ' + '; '.join(hc_f[:6])) if hc_f else '', len(hc_i), (' (' + '; '.join(hc_i[:4]) + ')') if hc_i else '', len(hc_w), (' (' + '; '.join(hc_w[:6]) + ')') if hc_w else '', len(hc_r)))
if hc_w: lines.append('U6  WARN  ' + str(len(hc_w)) + ' hot rows under 50 % with no reason in hot_cov.tsv: ' + ' '.join(w.split()[0] for w in hc_w[:20]))
CUR[0] = 'U4'
playing_wait.wait_not_playing('U4')
# U4 the Linux host gate (lane linuxhost): ships / captain / gunnery groups against the exe + r4null on the recorded trace. exit 2 = INFRA (not a FAIL)
t = time.time(); lx = os.path.join(TREE, 'src', 'x64', 'clean', 'linux', 'linux_sim.sh')
if os.path.exists(lx):
    try: r = sh(['bash', lx, 'gate'], cwd=TREE, env={**os.environ, 'GAME': TREE + r'\out\game'})
    except OSError as e: r = subprocess.CompletedProcess([], 2, 'bash not runnable: %s' % e, '')   # 16.12 agent 6: no bash on PATH = INFRA of U4, not the end of the gate (g_22528279f lost its verdict)
    last = ((r.stdout.strip().splitlines() or ['?'])[-1])[:200]
    if r.returncode == 2: lines.append('U4  INFRA %s (%.0f s): not counted' % (last, time.time() - t)); print(lines[-1])
    else: step('U4', r.returncode == 0, last + ' (%.0f s)' % (time.time() - t))
else: lines.append('U4  skip  no src/x64/clean/linux/linux_sim.sh in this tree (linuxhost not merged yet)'); print(lines[-1])
verdict = 'PASS' if not bad else 'FAIL (%s)' % ', '.join(bad)
rep = 'fault sim gate %s (%s %s, switches %s): %s, wall %.0f s (of it %.0f s waiting for the game: work %.0f s)\n' % (BUILD, TREE, REV, SW or 'all=1', verdict, time.time() - T0, playing_wait.WAITED[0], time.time() - T0 - playing_wait.WAITED[0]) + '\n'.join(lines) + '\n'
if badrows: rep += 'rows to triage (add to gate/known.tsv only when understood):\n' + ''.join('  %s\n' % '\t'.join(b[:6])[:300] for b in badrows)
os.makedirs(OUTD, exist_ok=True); open(os.path.join(OUTD, BUILD + '.txt'), 'w', encoding='utf-8').write(rep); print(rep)
sys.exit(0 if not bad else 1)
