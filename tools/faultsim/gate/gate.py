"""gate.py [--tree DIR] [--rev REV] [--switches FILE] [--hosts big:14,pctest:4,a40:24] [--rows all|N] [--n CASES] : the PRE-FLIGHT GATE of fault sim.
Run after tools/build/player.py, before every Lenovo flight (lane B): nothing flies until it says PASS. Steps (each one line in the report):
  L1 abi_check --strict over the tree (struct layout / pointer-size fields / by-value structs; new CERTAIN rows fail)
  L2 conv_check --selftest, then conv_check of every call into exe code against the callee's real convention (rows not in abi/conv_baseline.tsv fail)
  L3 iter_check: a generated row whose exe has checked-iterator tests (call 00BF6713) keeps one in the C++ (rows not in iter_baseline.tsv fail)
  U1 the tree's src/x64/clean (+ src/game through vendor_map.tsv, src/x64/d3d9) to big; judge/build_judge.sh builds ONE judge of this build (static: runs on all 3 hosts)
  U2 regress_A (the lane C quit crash, BCCB20 zalloc without edx) with the bodies the game runs (--switches = the replace.ini that flies)
  U3 the guarded-heap sweep of every row the game runs (judge list under the switches), sharded on big + pctest + a40 (shard/shard.sh)
  U3c a nocase row after an earlier equal is re-run alone on big (as the gate, and with the giant filter off); equal again = not failing (gate_verdicts.confirm_nocase)
  U5 every flight capture in faultsim_data ingested (faultsim.py) and its rows run from the REAL captured states, sharded (ORA_CAPTURE, cut per chunk)
  U4 the Linux host gate (src/x64/clean/linux/linux_sim.sh gate: ships, captain, gunnery, r4null); exit 2 = INFRA, reported, not a FAIL
PASS = L1, L2, U2 clean and in U3 no heap finding only in our C++ and no crash / diff / abi row that is not in gate/known.tsv (rows triaged before; one address a line + why).
Writes MOD/agents/sub/faultsim_data/gate/<build>.txt and prints it; exit 0 = PASS, 1 = FAIL, 2 = the gate itself could not run (INFRA)."""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import os, sys, subprocess, time, tarfile, io, re, threading
import sys as _s, os as _o; _s.path.insert(0, _o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '../../build')); import nowin   # no console windows (tools/build/nowin.py)
for _s in (sys.stdout, sys.stderr):   # 16.12 agent 6: a redirected Windows console is cp1252: a non-ASCII char from big must not kill the gate
    try: _s.reconfigure(encoding='utf-8', errors='replace')
    except Exception: pass
def _big():   # Ubuntu host: BSP_BIG env, else faultsim_data/bsp_big.env (outside git), else the ssh alias "big"
    import os as _o; e = _o.environ.get('BSP_BIG'); f = _OPS + r'\agents\sub\faultsim_data\bsp_big.env'
    if e: return e
    if _o.path.exists(f):
        for l in open(f):
            if l.startswith('BSP_BIG='): return l.split('=', 1)[1].strip()
    return 'big'
HERE = os.path.dirname(os.path.abspath(__file__)); FS = os.path.dirname(HERE); BIG = _big(); R = '~/bsp_ci/agents/faultsim'
OUTD = _OPS + r'\agents\sub\faultsim_data\gate'
a = sys.argv[1:]
if any(x in ('-h', '--help', '/?', 'help') for x in a): print(__doc__); sys.exit(0)   # 17/12 lane B: --help ran a real gate before
def opt(n, d=None):
    if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    return d
TREE = opt('--tree', r'C:\BSP\BSP_Source'); REV = opt('--rev', 'HEAD'); HOSTS = opt('--hosts', 'a40:84,big:14,pctest:4'); HOSTS5 = opt('--hosts5', 'a40:16,big:4,pctest:4'); ROWS = opt('--rows', 'all'); NC = opt('--n', '40')
FASTMAX = opt('--fast-max', '2200'); SW = opt('--switches'); FLIGHTS = opt('--flights', 'auto'); PREV = opt('--prev'); FULL = '--full' in a; SEL = 'full' if FULL else opt('--select', 'changed')   # 21.12 owner: default = changed (rows changed vs the INSTALLED package + callers + suspicious + smoke, select_changed.py); 'fast' = the old FAST list; 16.12 agent 4: FAST by default (fastlist.py: changed rows + open + sample vs the previous gated build); --full = every row
_left = [x for x in a if x != '--full']
if SEL not in ('changed', 'fast', 'full'): sys.exit('gate.py: --select changed|fast (or --full); nothing was run')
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
# 20.12 U0: B10.105's tree was made from a branch beside the one the installed package came from. Such a tree is refused before any work
def _text(p): return open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''
_ok0, _txt0 = gv.contains_installed(_text('C:/BSP/Battlestation Pacifics/MOD/install_log.txt') or _text(_OPS + '/install_log.txt'), _text(OUTD + '/auto_done.txt'), lambda c: sh(['git', '-C', TREE, 'merge-base', '--is-ancestor', c, rev]).returncode == 0)
step('U0', _ok0, _txt0)
if not _ok0: print('GATE REFUSED: the tree %s %s' % (rev, _txt0)); sys.exit(1)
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
    # L3 (gate1095 19.12, iter_check.py): generated / lane C rows whose exe calls 00BF6713 (checked iterator) must keep a test in the C++; rows not in iter_baseline.tsv fail. exit 2 = INFRA (no capstone / exe): reported, not failing
    t = time.time(); r = sh([py, '-B', HERE + '/iter_check.py', '--tree', TREE])
    step_l('L3', r.returncode != 1, ((r.stdout + r.stderr).strip().splitlines() or ['?'])[-1][:220] + ' (%.0f s)' % (time.time() - t))
TL = threading.Thread(target=run_L, daemon=True); TL.start()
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
    if port.BAD or not changed: print('INFRA: the SUBST rules of src/x64/clean (port.py) %s' % ('lost their text: %s' % port.BAD[:3] if port.BAD else 'changed no file of src/game')); sys.exit(2)
def ported(tree, rev):
    """port.py of the judged commit with its subst_*.py (21.12: the judge compiled src/game without them, so no SUBST rule was ever judged; found by ad7c on 6D1FF0)"""
    import importlib.util, tempfile
    d = tempfile.mkdtemp(prefix='port_')
    for l in subprocess.run(['git', '-C', tree, 'ls-tree', rev, 'src/x64/clean/'], capture_output=True, text=True).stdout.splitlines():   # the files beside port.py (rules, asm_manual.txt ..), not the folders
        meta, n = l.split('\t', 1)
        if meta.split()[1] == 'blob': open(os.path.join(d, os.path.basename(n)), 'wb').write(subprocess.run(['git', '-C', tree, 'show', rev + ':' + n], capture_output=True).stdout)
    os.environ.setdefault('BSP_SRC', d); spec = importlib.util.spec_from_file_location('port_judged', os.path.join(d, 'port.py')); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m
for k, (pre, tree) in enumerate([('clean', REV + ':src/x64/clean'), ('gs/src', None), ('sg', REV + ':src/game'), ('d3d9', REV + ':src/x64/d3d9'), ('starts', REV + ':tools/faultsim/judge/starts'), ('gatedata', REV + ':tools/faultsim/gate')]):   # misc1219b: gate/ goes to <build>/gatedata/ (moved_fields.tsv + init_fields.tsv -> moved_all.tsv, the judge's ORA_MOVED)   # crit5_1219: the tree's hand start states (judge/starts) go to <build>/starts/
    p = os.path.join(os.environ.get('TEMP', '.'), 'gate_%s_%d.tar' % (rev, k)); tmps.append(p)
    if tree is None: vendor_layout_tar(p); continue
    if subprocess.run(['git', '-C', TREE, 'archive', '--format=tar', '--prefix=' + pre + '/', '-o', p, tree]).returncode: print('INFRA: git archive %s' % tree); sys.exit(2)
# poison1219 19.12 (judge_pin.py): the judge is built by the TREE's judge/build_judge.sh (uploaded as builds/bj_<rev>.sh), not by big's deployed copy: that copy stayed at o4fs27
# while the tree said o4fs30, so every gate from 18.12 judged with older rules than the tree (gate1095's 23 POISON-RDTSC rows). After the link, judge_pin checks the objects dir.
BJ = os.path.join(os.environ.get('TEMP', '.'), 'bj_%s.sh' % rev); open(BJ, 'wb').write(subprocess.run(['git', '-C', TREE, 'show', REV + ':tools/faultsim/judge/build_judge.sh'], capture_output=True).stdout); tmps.append(BJ)
sw_up = None
if SW: sw_up = 'sw_%s.ini' % rev
import disk_space                                                         # 21.12: a full disk on big is reported (below 15 GB) or stops here (below 3 GB), never hit by the upload
if not disk_space.check(ssh): print('INFRA: disk of big full'); sys.exit(2)
up = sh(['scp', '-q'] + tmps + ([SW] if SW else []) + [BIG + ':' + R.replace('~/', '') + '/builds/'])
if up.returncode: print('INFRA: upload: ' + up.stderr[-300:]); sys.exit(2)
cmd = ('cd %s/builds && rm -rf %s && mkdir %s && for x in gate_%s_*.tar; do tar xf $x -C %s && rm $x; done && echo %s > %s/COMMIT.txt && %s bash bj_%s.sh %s 14 > /dev/null 2>&1; bash cov_build.sh %s 14 > %s/cov.log 2>&1; bash bj_%s.sh %s 14 2>&1 | tail -3; rm -f bj_%s.sh' %
       (R, BUILD, BUILD, rev, BUILD, sh(['git', '-C', TREE, 'rev-parse', REV]).stdout.strip(), BUILD, ('mv %s %s/sw.ini &&' % (os.path.basename(SW), BUILD)) if SW else ('echo all=1 > %s/sw.ini &&' % BUILD), rev, BUILD, BUILD, BUILD, rev, BUILD, rev))
# 16.12 agent 4: the judge of U1 = o4fs7 rules (build_judge.sh default) WITH the build's own coverage copies (cov_build.sh: cmp edges, |sides); first link -> row list -> copies -> relink
r = ssh(cmd, timeout=3600); okj = 'link exit 0' in r.stdout
nrows = 0; PIN = []
if okj:   # 17.12 faultsim: a judge that aborts at start (a static initializer calling a function of a file that does not build) lists 0 rows and every row 'died'
    lr = ssh('cd %s && ORA_SWITCHES=$HOME/%s/builds/%s/sw.ini builds/%s/judge list 2>/dev/null | grep -cE "^[0-9A-F]{8}\\b"' % (R, R.replace('~/', ''), BUILD, BUILD)); nrows = int(lr.stdout.strip() or 0) if lr.stdout.strip().isdigit() else 0
    if nrows < 1000: okj = False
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
    if PIN: okj = False
TL.join(); [step(*x_) for x_ in LRES]   # L1 / L2 report before U1
step('U1', okj, 'judge of %s (%d rows): %s (%.0f s)' % (BUILD, nrows, ' / '.join(l.strip() for l in r.stdout.strip().splitlines()[-3:-1])[:200] + ((' | JUDGE PIN: ' + '; '.join(PIN)) if PIN else ''), time.time() - t))
if not okj: print('INFRA: no judge'); sys.exit(2)
J = '%s/builds/%s' % (R, BUILD)
step('U1p', not any(x.endswith(('differs from the game build', 'is not in the game build')) for x in PORT_SAME), 'src/game of the judge through port.py (%d units): %s' % (len(PORTED), '; '.join(PORT_SAME[:4])))
CUR[0] = 'U1h'   # the scripts that run on the judge machine are those of the tree (helpers.py)
import helpers; ssh('mkdir -p %s/%s' % (R, helpers.folder(rev))); _hu = sh(['scp', '-q'] + helpers.own() + [BIG + ':' + R.replace('~/', '') + '/' + helpers.folder(rev) + '/'])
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
    hot_ = _hc.load_hot()
    if SEL == 'changed':   # 21.12: only the hot rows the selection holds (an unchanged row's branches cannot have moved; U6 judges only rows that ran)
        LST_READY.wait(); sel_ = {l.split('@')[0].strip() for l in ssh('cat %s/out/gate_%s.lst' % (R, rev)).stdout.splitlines()}; hot_ = [h for h in hot_ if h in sel_]
    lst = os.path.join(os.environ.get('TEMP', '.'), 'gate_hot_list.txt'); open(lst, 'w', newline='\n').write('\n'.join(hot_) + '\n')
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
if SEL == 'changed' and not PREV:   # the installed package's judge build (g_<rev>), as U3s finds it
    _in = gv.last_installed(_text('C:/BSP/Battlestation Pacifics/MOD/install_log.txt') or _text(_OPS + '/install_log.txt'), _text(OUTD + '/auto_done.txt'))
    PREV = ssh('cd %s/builds && ls -d g_%s*/judge 2>/dev/null | head -1' % (R, (_in[1] or 'none')[:9])).stdout.strip().split('/')[0] or None
mk = ('ORA_SWITCHES=$HOME/%s/sw.ini %s/judge list 2>/dev/null | cut -f1 | grep -E "^[0-9A-F]{8}$" | %s > out/gate_%s.lst; wc -l < out/gate_%s.lst; ' % (J.replace('~/', ''), J, pick, rev, rev)) if FULL or ROWS != 'all' else ('%sFAST_MAX=%s python3 %s/fastlist.py %s %s | tee out/gate_%s.why; ' % ('GATE_SEL=changed ' if SEL == 'changed' else '', FASTMAX, helpers.folder(rev), BUILD, PREV or '', rev))
r0 = ssh(('cd %s && ' % R) + mk, timeout=1800); LST_READY.set()   # 18.12 faultsim3: the U3 list is ready: the U5 thread (captures) may start its shard beside U3
r = ssh(('cd %s && ' % R) + ('SWITCHES=$HOME/%s/sw.ini N=%s T=300 bash shard.sh gate_%s %s/judge out/gate_%s.lst %s 2>&1 | tail -6' %
        (J.replace('~/', ''), NC, rev, J, rev, HOSTS)), timeout=6 * 3600)
out = r0.stdout + r.stdout; m = re.search(r'heap findings only in our C\+\+: (\d+)', out); heap = int(m[1]) if m else -1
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
    sh(['scp', '-q', p_, BIG + ':' + R.replace('~/', '') + '/out/gate_noc_%s.lst' % rev]); rr = []
    for k_, g_ in enumerate(('0x8000000', '0xFFFFFFFF')):
        ssh('cd %s && GIANT=%s SWITCHES=$HOME/%s/sw.ini N=%s T=300 bash shard.sh gate_%sn%d %s/judge out/gate_noc_%s.lst big:14 2>&1 | tail -1' % (R, g_, J.replace('~/', ''), NC, rev, k_, J, rev), timeout=3600)
        rr += gv.normalize(ssh('cat %s/out/gate_%sn%d/res.tsv 2>/dev/null' % (R, rev, k_), timeout=600).stdout.splitlines())
    badrows, okn = gv.confirm_nocase(badrows, rr)
    lines.append('U3c  info  %d nocase row(s) after an earlier equal re-run alone on big (as the gate / giant filter off): %d equal again, not failing (%s); %d still nocase (%.0f s)' % (len(NOC), len(okn), ' '.join(okn[:12]), len(NOC) - len(okn), time.time() - tc)); print(lines[-1])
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
        if sh(['scp', '-q', p_, BIG + ':' + R.replace('~/', '') + '/out/open_small.tsv']).returncode: raise RuntimeError('the list "open, small" was not written')
        for b, k, x in stop_: lines.append('U3s   STOP  %s %s %s: %s' % (b[0], b[2], k, x[:200])); print(lines[-1])
        badrows = [b for b in badrows if b[0] in new_]; HELD = new_; SMALLTXT = '; ' + words
        lines.append('U3s  info  %s; compared with the installed %s (%s); %d row(s) stop the release (%.0f s)' % (words, INST[0], instj or 'its judge is gone: nothing excused by it', len(badrows), time.time() - tw)); print(lines[-1])
    except Exception as _es: lines.append('U3s  info  could not weigh the rows, all stay red: %r' % (_es,)); print(lines[-1]); HELD = {b[0] for b in badrows}
fixed = [v for v, p in STATE.items() if not v.startswith('cap:') and p[1] in ('crash', 'diff', 'abi') and any(l.startswith(v + '\t') and l.split('\t')[3] == 'equal' for l in res)]
def state_put(rr, pre=''):
    upd = ''.join('%s\t%s\t%s\t%s\n' % (pre + l.split('\t')[0], l.split('\t')[3], BUILD, time.strftime('%Y-%m-%d_%H:%M')) for l in rr if l.count('\t') >= 3 and re.match(r'[0-9A-F]{8}\t', l))
    p_ = os.path.join(os.environ.get('TEMP', '.'), 'gate_state_upd.tsv'); open(p_, 'w', newline='\n').write(upd); sh(['scp', '-q', p_, BIG + ':' + R.replace('~/', '') + '/out/gate_state_upd.tsv'])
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
step('U3', (heap == 0 or (heap > 0 and not hn3)) and not badrows, '%s; %d open (open_baseline / previous build, same verdict), %d fixed since the state; %d NEW rows crash/diff/abi not in known.tsv / open_baseline.tsv (or crash without a PROOF there)%s%s; %d first-sight nocase rows untested, not failing%s (%.0f s)' % (' '.join(out.strip().splitlines()[:1] + out.strip().splitlines()[-3:-1])[:260], nopen, len(fixed), len(badrows),
     (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in badrows[:8])) if badrows else '', ('; heap findings only in C++: %d, NEW rows %s' % (heap, ' '.join(hn3[:10]))) if hn3 else '', nuntested, SMALLTXT, time.time() - t))
CUR[0] = 'U3w'
# LUA-S00 19.12 (U3w): a known.tsv 'wostatic' line waives its row in U3 for ANY difference. This step keeps those waivers honest: lua_static_prove.sweep judges every such row again with the guard bit of its
# write-only static set and the pool singleton present (o4fs33 ORA_PRESET); each must be equal (a wrapper that really differs fails here, planted in LUA-S00 REPORT.md).
try:
    import lua_static_prove as _lsp; _okw, _txtw = _lsp.sweep(BUILD, max(int(NC), 100), HOSTS)
except Exception as _ew: _okw, _txtw = False, 'U3w could not run: %r' % (_ew,)
step('U3w', _okw, _txtw[:600])
CUR[0] = 'U3k'
try: _okk, _txtk = _acc.check(BUILD)
except Exception as _ek: _okk, _txtk = False, 'U3k could not run: %r' % (_ek,)
step('U3k', _okk, _txtk[:900])
CUR[0] = 'U5'
T5.join()
if U5.get('caps'):
    caps = U5['caps']; t = U5['t']; o5 = U5['o5']; h5 = U5['h5']; res5 = U5['res5']
    died5 = sum(1 for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] == 'died')
    carry_check([l.split('\t') for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] in gv.BAD], 'cap:')
    bad5 = ([['DIED', '-', '-', 'died %d of %d rows' % (died5, len(res5))]] if res5 and died5 * 2 > len(res5) else []) + [l.split('\t') for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] in gv.BAD and (_acc.captured(l) if l.split('\t')[0] in ACC and l.split('\t')[3] != 'nocase' else l.split('\t')[0] not in knownrows and l.split('\t')[1] not in knownmods and not (gv.crash_stays(l.split('\t'), PROOFS, captured=True) and (is_open(l.split('\t')) or was(l.split('\t'), 'cap:'))) and not (l.split('\t')[3] == 'nocase' and STATE.get('cap:' + l.split('\t')[0], [0, ''])[1] != 'equal') and not gv.capture_gap(l.split('\t')))]; state_put([l for l in res5 if l.split('\t')[0] not in {b[0] for b in bad5}], 'cap:')   # a row that stops the release does not enter the state (as U3; B20.0 cap:0072E6D0). capture_gap (B20.0 007F22E0): the owner refused a word the capture does not hold
    gap5 = [l.split('\t')[0] for l in res5 if gv.capture_gap(l.split('\t'))]   # first-sight nocase: untested, not failing (as U3)
    hn5 = heap_new('gatecap_' + rev) if h5 > 0 else []
    step('U5', (h5 == 0 or (h5 > 0 and not hn5)) and not bad5, 'captures of %s: %s; %d rows crash/diff/abi not in known.tsv%s%s%s (%.0f s)' % (' '.join(caps), ' '.join(o5.strip().splitlines()[:1] + o5.strip().splitlines()[-3:-1])[:240], len(bad5),
         (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in bad5[:8])) if bad5 else '', ('; %d capture gap(s), not judged: %s' % (len(gap5), ' '.join(gap5[:8]))) if gap5 else '', ('; heap findings only in C++: %d, NEW rows %s' % (h5, ' '.join(hn5[:10]))) if hn5 else '', time.time() - t)); badrows += bad5
else: lines.append('U5  skip  no flight capture in faultsim_data'); print(lines[-1])
# 19.12 faultsim4 (criterion 5, hot_cov.py): every hot row (hot_rows.tsv) has >= 50 % of its exe branches covered or a recorded reason (hot_cov.tsv). Best percent over the U3 and U5 res lines.
# A row that falls under its recorded floor FAILS; a row under 50 % with no reason only WARNs (listed, not failing); a row that was not run in this gate is not judged.
import hot_cov
T6.join(); hl = list(U6R.get('res') or []) + list(res) + list(U5.get('res5') or []); hot = hot_cov.load_hot(); fl = hot_cov.load_floors()   # own run first; U3 / U5 lines only add branch bits (a union cannot lower the percent)
hc_f, hc_w, hc_r, hc_i = hot_cov.check(hl, hot, fl); hc_n, hc_ok = hot_cov.summary(hl, hot, fl)
if hc_f:   # CONFIRM before failing: the judge is not bit-for-bit repeatable (2 of 900 hot lines flipped one case between two identical runs: 1 branch of 20); a row that looks dropped runs 6 more times (seeds 1 2 3 again + fresh seeds 4 5 6, all unioned) and only a drop that stays is a FAIL. 19.12 B10.94: the made-up cases depend on the judge BINARY (link layout), so a C++ change anywhere can move a branch of a row out of seeds 1-3 (0072B2D0 bit 9: lost in seed 2, reached by seed 5); a branch no seed of 1-6 reaches is still a FAIL
    bad_va = [x.split()[0] for x in hc_f]; open(lst_c := os.path.join(os.environ.get('TEMP', '.'), 'gate_hot_conf.txt'), 'w', newline='\n').write('\n'.join(bad_va) + '\n')
    sh(['scp', '-q', lst_c, BIG + ':' + R.replace('~/', '') + '/out/hot_conf.txt']); tc = time.time()
    ssh('cd %s && PAR=1 bash out/hot_run.sh %s %sc out/hot_conf.txt "1 2 3 4 5 6" 3 2>&1 | tail -1' % (R, J, rev), timeout=1800)
    hl += gv.normalize(ssh('cat %s/out/hotcov_%sc.tsv 2>/dev/null' % (R, rev), timeout=600).stdout.splitlines())
    hc_f0 = hc_f; hc_f, hc_w, hc_r, hc_i = hot_cov.check(hl, hot, fl); hc_n, hc_ok = hot_cov.summary(hl, hot, fl)
    lines.append('U6c  info  %d row(s) looked dropped (%s), confirmed by 6 more runs (seeds 1 2 3 4 5 6, union, %.0f s): %d still dropped' % (len(hc_f0), ' '.join(bad_va[:6]), time.time() - tc, len(hc_f))); print(lines[-1])
step('U6', not hc_f and bool(U6R.get('res')), 'hot rows %d of %d run (own run: host big, seeds 1 2 3, %d lines, %.0f s), %d at >= 50 %% of branches; %d dropped under their floor%s; %d INCONCLUSIVE (too few cases)%s; %d WARN under 50 %% with no reason%s; %d rows could raise their floor (python hot_cov.py update RES)' % (hc_n, len(hot), len(U6R.get('res') or []), U6R.get('t', 0), hc_ok, len(hc_f), (': ' + '; '.join(hc_f[:6])) if hc_f else '', len(hc_i), (' (' + '; '.join(hc_i[:4]) + ')') if hc_i else '', len(hc_w), (' (' + '; '.join(hc_w[:6]) + ')') if hc_w else '', len(hc_r)))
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
CUR[0] = 'U4'
playing_wait.wait_not_playing('U4')
# U4 the Linux host gate (lane linuxhost): ships / captain / gunnery groups against the exe + r4null on the recorded trace. exit 2 = INFRA (not a FAIL)
import gate_linux
t = time.time()
rc, last = gate_linux.run(TREE, sh)
if rc == 2:
    lines.append('U4 NOT RUN: ' + last); print(lines[-1])
else: step('U4', rc == 0, last + ' (%.0f s)' % (time.time() - t))
verdict = 'FAIL (%s)' % ', '.join(bad) if bad else 'INFRA' if rc == 2 else 'PASS'
if SMALLTXT: verdict += SMALLTXT
if rc == 2: verdict += ' ' + lines[-1]
rep = 'fault sim gate %s (%s %s, switches %s): %s, wall %.0f s (of it %.0f s waiting for the game: work %.0f s)\n' % (BUILD, TREE, REV, SW or 'all=1', verdict, time.time() - T0, playing_wait.WAITED[0], time.time() - T0 - playing_wait.WAITED[0]) + '\n'.join(lines) + '\n'
if badrows: rep += 'rows to triage (add to gate/known.tsv only when understood):\n' + ''.join('  %s\n' % '\t'.join(b[:6])[:300] for b in badrows)
os.makedirs(OUTD, exist_ok=True); open(os.path.join(OUTD, BUILD + '.txt'), 'w', encoding='utf-8').write(rep); print(rep)
sys.exit(1 if bad else rc)
