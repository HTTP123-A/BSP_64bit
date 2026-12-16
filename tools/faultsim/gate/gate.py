"""gate.py [--tree DIR] [--rev REV] [--switches FILE] [--hosts big:14,pctest:6,a40:24] [--rows all|N] [--n CASES] : the PRE-FLIGHT GATE of fault sim.
Run after tools/build/player.py, before every Lenovo flight (lane B): nothing flies until it says PASS. Steps (each one line in the report):
  L1 abi_check --strict over the tree (struct layout / pointer-size fields / by-value structs; new CERTAIN rows fail)
  L2 conv_check --selftest, then conv_check of every call into exe code against the callee's real convention (rows not in abi/conv_baseline.tsv fail)
  U1 the tree's src/x64/clean (+ vendor/bsp_src/src, src/game, src/x64/d3d9) to big; judge/build_judge.sh builds ONE judge of this build (static: runs on all 3 hosts)
  U2 regress_A (the lane C quit crash, BCCB20 zalloc without edx) with the bodies the game runs (--switches = the replace.ini that flies)
  U3 the guarded-heap sweep of every row the game runs (judge list under the switches), sharded on big + pctest + a40 (shard/shard.sh)
  U5 every flight capture in faultsim_data ingested (faultsim.py) and its rows run from the REAL captured states, sharded (ORA_CAPTURE, cut per chunk)
  U4 the Linux host gate (src/x64/clean/linux/linux_sim.sh gate: ships, captain, gunnery, r4null); exit 2 = INFRA, reported, not a FAIL
PASS = L1, L2, U2 clean and in U3 no heap finding only in our C++ and no crash / diff / abi row that is not in gate/known.tsv (rows triaged before; one address a line + why).
Writes MOD/agents/sub/faultsim_data/gate/<build>.txt and prints it; exit 0 = PASS, 1 = FAIL, 2 = the gate itself could not run (INFRA)."""
import os, sys, subprocess, time, tarfile, io, re
HERE = os.path.dirname(os.path.abspath(__file__)); FS = os.path.dirname(HERE); BIG = os.environ.get('BSP_BIG', 'big'); R = '~/bsp_ci/agents/faultsim'
OUTD = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\faultsim_data\gate'
a = sys.argv[1:]
def opt(n, d=None):
    if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    return d
TREE = opt('--tree', r'C:\BSP\BSP_Source'); REV = opt('--rev', 'HEAD'); HOSTS = opt('--hosts', 'big:14,pctest:6,a40:24'); ROWS = opt('--rows', 'all'); NC = opt('--n', '40')
SW = opt('--switches'); FLIGHTS = opt('--flights', 'auto')
def sh(cmd, **k): return subprocess.run(cmd, capture_output=True, text=True, errors='replace', **k)
def ssh(cmd, timeout=None): return sh(['ssh', '-o', 'BatchMode=yes', BIG, cmd], timeout=timeout)
rev = sh(['git', '-C', TREE, 'rev-parse', '--short', REV]).stdout.strip(); BUILD = 'g_' + rev; T0 = time.time(); lines = []; bad = []
def step(name, ok, text):
    lines.append('%-3s %-5s %s' % (name, 'ok' if ok else 'FAIL', text)); print(lines[-1], flush=True)
    if not ok: bad.append(name)
if not rev: print('INFRA: no revision %s in %s' % (REV, TREE)); sys.exit(2)
if not SW:
    for c in (TREE + r'\out\game\bin\clean\replace.ini', TREE + r'\out\game\clean\replace.ini', TREE + r'\src\x64\clean\replace.ini'):
        if os.path.exists(c): SW = c; break
py = sys.executable
# L1
t = time.time(); r = sh([py, '-B', FS + '/abi/abi_check.py', '--strict', '--out', os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv')] + [os.path.join(TREE, x) for x in ('src/game', 'src/shared', 'src/x64/clean/own', 'out/wrap') if os.path.isdir(os.path.join(TREE, x))], cwd=TREE)
rows1 = [l for l in open(os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv'), encoding='utf-8', errors='replace') if '\tCERTAIN\t' in l] if os.path.exists(os.path.join(os.environ.get('TEMP', '.'), 'gate_abi.tsv')) else []
step('L1', r.returncode == 0, ((r.stdout + r.stderr).strip().splitlines() or ['?'])[-1][:160] + ''.join(' | ' + '\t'.join(x.split('\t')[2:4]) for x in rows1[:3]) + ' (%.0f s)' % (time.time() - t))
# L2
t = time.time(); s = sh([py, '-B', FS + '/abi/conv_check.py', '--selftest'])
exe = TREE + r'\assets\ref\bsp_hybrid.exe'; r = sh([py, '-B', FS + '/abi/conv_check.py', exe, TREE + r'\src\x64\clean\own', TREE + r'\src\game'])
def key(l):                                                      # file (inside the tree, / and lower case) and callee: lines move
    w = re.sub(r':\d+', '', l.split('\t')[2]).replace('\\', '/').lower(); root = TREE.replace('\\', '/').lower().rstrip('/') + '/'
    return (w[len(root):] if w.startswith(root) else w) + '\t' + l.split('\t')[3]
known = {key(l) for l in open(FS + '/abi/conv_baseline.tsv', encoding='utf-8') if l.count('\t') >= 3} if os.path.exists(FS + '/abi/conv_baseline.tsv') else set()
rows = [l for l in r.stdout.splitlines() if l.startswith('CERTAIN')]; new = [l for l in rows if key(l) not in known]
step('L2', s.returncode == 0 and not new, '%s; %d convention rows, %d new%s (%.0f s)' % (s.stdout.strip(), len(rows), len(new), (': ' + ' | '.join(x.split('\t')[2] + ' ' + x.split('\t')[1] for x in new[:4])) if new else '', time.time() - t))
# U1: the tree to big, one judge
t = time.time(); tmps = []
for k, (pre, tree) in enumerate([('clean', REV + ':src/x64/clean'), ('gs/src', REV + ':vendor/bsp_src/src'), ('sg', REV + ':src/game'), ('d3d9', REV + ':src/x64/d3d9')]):
    p = os.path.join(os.environ.get('TEMP', '.'), 'gate_%s_%d.tar' % (rev, k)); tmps.append(p)
    if subprocess.run(['git', '-C', TREE, 'archive', '--format=tar', '--prefix=' + pre + '/', '-o', p, tree]).returncode: print('INFRA: git archive %s' % tree); sys.exit(2)
sw_up = None
if SW: sw_up = 'sw_%s.ini' % rev
up = sh(['scp', '-q'] + tmps + ([SW] if SW else []) + [BIG + ':' + R.replace('~/', '') + '/builds/'])
if up.returncode: print('INFRA: upload: ' + up.stderr[-300:]); sys.exit(2)
cmd = ('cd %s/builds && rm -rf %s && mkdir %s && for x in gate_%s_*.tar; do tar xf $x -C %s && rm $x; done && %s bash build_judge.sh %s 14 2>&1 | tail -3' %
       (R, BUILD, BUILD, rev, BUILD, ('mv %s %s/sw.ini &&' % (os.path.basename(SW), BUILD)) if SW else ('echo all=1 > %s/sw.ini &&' % BUILD), BUILD))
r = ssh(cmd, timeout=3600); okj = 'link exit 0' in r.stdout
step('U1', okj, 'judge of %s: %s (%.0f s)' % (BUILD, ' / '.join(l.strip() for l in r.stdout.strip().splitlines()[-3:-1])[:200], time.time() - t))
if not okj: print('INFRA: no judge'); sys.exit(2)
J = '%s/builds/%s' % (R, BUILD)
# U2
t = time.time(); r = ssh('cd %s && JUDGE_DIR=%s SWITCHES=%s/sw.ini bash regress_A.sh 2>&1 | tail -2' % (R, J.replace('~', '$HOME'), J.replace('~', '$HOME')), timeout=1800)
step('U2', 'findings: 0' in r.stdout and 'nobody' not in r.stdout, r.stdout.strip().replace('\n', ' | ')[:220] + ' (%.0f s)' % (time.time() - t))
# U3
t = time.time()
pick = 'cat' if ROWS == 'all' else 'shuf -n %s --random-source=<(yes)' % ROWS
r = ssh('cd %s && ORA_SWITCHES=$HOME/%s/sw.ini %s/judge list 2>/dev/null | cut -f1 | grep -E "^[0-9A-F]{8}$" | %s > out/gate_%s.lst; wc -l < out/gate_%s.lst; '
        'SWITCHES=$HOME/%s/sw.ini N=%s T=300 bash shard.sh gate_%s %s/judge out/gate_%s.lst %s 2>&1 | tail -6' %
        (R, J.replace('~/', ''), J, pick, rev, rev, J.replace('~/', ''), NC, rev, J, rev, HOSTS), timeout=6 * 3600)
out = r.stdout; m = re.search(r'heap findings only in our C\+\+: (\d+)', out); heap = int(m[1]) if m else -1
res = ssh('cat %s/out/gate_%s/res.tsv' % (R, rev), timeout=600).stdout.splitlines()
knownrows = {l.split()[0] for l in open(HERE + '/known.tsv', encoding='utf-8') if l.strip() and l[0] != '#'} if os.path.exists(HERE + '/known.tsv') else set()
badrows = [l.split('\t') for l in res if l.count('\t') >= 3 and l.split('\t')[3] in ('crash', 'diff', 'abi') and l.split('\t')[0] not in knownrows]
step('U3', heap == 0 and not badrows, '%s; %d rows crash/diff/abi not in known.tsv%s (%.0f s)' % (' '.join(out.strip().splitlines()[:1] + out.strip().splitlines()[-3:-1])[:260], len(badrows),
     (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in badrows[:8])) if badrows else '', time.time() - t))
# U5 the flights' captures: every new flight folder in faultsim_data (or --flights DIR,DIR) with cap_*.bin is ingested (faultsim.py ingest) and every captured
# row runs from its REAL states (the cases replay the records) on the shards; FAIL like U3 (heap finding only in our C++, crash / diff / abi not in known.tsv)
t = time.time(); FDATA = os.path.join(os.path.dirname(OUTD))
cand = [x for x in FLIGHTS.split(',') if x] if FLIGHTS != 'auto' else [os.path.join(FDATA, d) for d in sorted(os.listdir(FDATA)) if d != 'gate' and os.path.isdir(os.path.join(FDATA, d))]
caps = []
for d in cand:
    import glob as _g
    have = _g.glob(os.path.join(d, '**', 'cap_*.bin'), recursive=True); src = os.path.join(d, 'source.txt')
    if not have and os.path.exists(src): have = _g.glob(os.path.join(open(src).read().strip(), '**', 'cap_*.bin'), recursive=True)
    if not have: continue
    b = re.sub(r'\W', '_', os.path.basename(d.rstrip('\\/'))); cs = os.path.join(d, 'fs_cases.tsv')
    if not os.path.exists(cs) or os.path.getmtime(cs) < max(os.path.getmtime(x) for x in have):
        sh([py, '-B', os.path.join(FS, 'faultsim.py'), 'ingest', d, b])
    caps.append(b)
if caps:
    r = ssh('cd %s && for b in %s; do awk -F"\\t" \'$2=="cap"{print $4}\' ingest/$b/cases.tsv; done | sort -u > out/gatecap_%s.lst; wc -l < out/gatecap_%s.lst; '
            'CAPFILE=%s SWITCHES=$HOME/%s/sw.ini N=12 T=300 CH=60 bash shard.sh gatecap_%s %s/judge out/gatecap_%s.lst %s 2>&1 | tail -4' %
            (R, ' '.join(caps), rev, rev, ','.join('ingest/%s/cap_0.bin' % b for b in caps), J.replace('~/', ''), rev, J, rev, HOSTS), timeout=6 * 3600)
    o5 = r.stdout; m = re.search(r'heap findings only in our C\+\+: (\d+)', o5); h5 = int(m[1]) if m else -1
    res5 = ssh('cat %s/out/gatecap_%s/res.tsv' % (R, rev), timeout=600).stdout.splitlines()
    bad5 = [l.split('\t') for l in res5 if l.count('\t') >= 3 and l.split('\t')[3] in ('crash', 'diff', 'abi') and l.split('\t')[0] not in knownrows]
    step('U5', h5 == 0 and not bad5, 'captures of %s: %s; %d rows crash/diff/abi not in known.tsv%s (%.0f s)' % (' '.join(caps), ' '.join(o5.strip().splitlines()[:1] + o5.strip().splitlines()[-3:-1])[:240], len(bad5),
         (': ' + ' '.join('%s %s' % (b[0], b[3]) for b in bad5[:8])) if bad5 else '', time.time() - t)); badrows += bad5
else: lines.append('U5  skip  no flight capture in faultsim_data'); print(lines[-1])
# U4 the Linux host gate (lane linuxhost): ships / captain / gunnery groups against the exe + r4null on the recorded trace. exit 2 = INFRA (not a FAIL)
t = time.time(); lx = os.path.join(TREE, 'src', 'x64', 'clean', 'linux', 'linux_sim.sh')
if os.path.exists(lx):
    r = sh(['bash', lx, 'gate'], cwd=TREE, env={**os.environ, 'GAME': TREE + r'\out\game'}); last = ((r.stdout.strip().splitlines() or ['?'])[-1])[:200]
    if r.returncode == 2: lines.append('U4  INFRA %s (%.0f s): not counted' % (last, time.time() - t)); print(lines[-1])
    else: step('U4', r.returncode == 0, last + ' (%.0f s)' % (time.time() - t))
else: lines.append('U4  skip  no src/x64/clean/linux/linux_sim.sh in this tree (linuxhost not merged yet)'); print(lines[-1])
verdict = 'PASS' if not bad else 'FAIL (%s)' % ', '.join(bad)
rep = 'fault sim gate %s (%s %s, switches %s): %s, wall %.0f s\n' % (BUILD, TREE, REV, SW or 'all=1', verdict, time.time() - T0) + '\n'.join(lines) + '\n'
if badrows: rep += 'rows to triage (add to gate/known.tsv only when understood):\n' + ''.join('  %s\n' % '\t'.join(b[:6])[:300] for b in badrows)
os.makedirs(OUTD, exist_ok=True); open(os.path.join(OUTD, BUILD + '.txt'), 'w', encoding='utf-8').write(rep); print(rep)
sys.exit(0 if not bad else 1)
