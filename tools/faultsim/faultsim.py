"""faultsim.py - flight data -> fault sim cases (16.12.2026). Every failure seen in flight is reproduced here before it is fixed, and the fix is proven here.
  python tools/faultsim/faultsim.py ingest DIR [BUILD]   DIR = MOD\\agents\\sub\\faultsim_data\\<build> (or any tour folder): reads guest64.log (STOP, guest fault,
        the clean: chain of our rows, guest return addresses, registers), probe.txt, boot\\captures\\cap_*.bin; writes DIR\\fs_cases.tsv and sends captures +
        cases to the judge machine (~/bsp_ci/agents/faultsim/ingest/<build>/)
  python tools/faultsim/faultsim.py list DIR             the cases of an ingested flight
  python tools/faultsim/faultsim.py repro DIR CASE [N]   runs one case there: the rows of the failure chain (and every captured row for "cap" cases) in the
        guarded-heap judge, starting from the flight's captured states when there are any (ORA_CAPTURE), else from made-up states; prints verdicts and heap findings
Case kinds: stop (STOP line: heap free failure, missing import ...), fault (guest fault C0000005), cap (a captured row: replay of its real calls).
Capture switch for the gates: put boot\\capture_calls.txt beside the program (see src/x64/clean/capture_calls.cpp), e.g. the lines  *  per=3  mb=512"""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import sys, os, re, glob, subprocess, shutil
H = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(H, 'gate')); import judge_host
def ub(cmd, *folders):   # 25.12: FOLDERS go to the judge machine (gate/judge_host.py), then CMD runs there
    for d in folders:
        r = judge_host.put([(os.path.join(d, x), os.path.basename(d) + '/' + x) for x in sorted(os.listdir(d))], judge_host.R)
        if r.returncode: raise SystemExit('faultsim: upload failed: ' + r.stderr[-200:])
    return judge_host.ssh('cd %s\n%s' % (judge_host.R, cmd)).stdout
def parse_log(p):
    L = open(p, encoding='latin1', errors='replace').read().split('\n'); cases = []
    for i, l in enumerate(L):
        m = re.search(r'\] (STOP: .*|guest fault \w+ at address \w+.*)$', l)
        if not m: continue
        what = m[1].strip(); regs = ''; rets = []; chain = []
        for k in L[i + 1:i + 8]:
            if ' eax ' in k: regs = k.split('] ', 1)[-1].strip()
            if 'guest return addresses:' in k: rets = re.findall(r'\b[0-9A-F]{6,8}\b', k.split('addresses:', 1)[1])
            if '  clean: ' in k: chain = re.findall(r'([0-9A-F]{8})=([\w./-]+)', k)
        t = re.search(r'\[\s*([\d.]+)', l)
        cases.append({'kind': 'stop' if what.startswith('STOP') else 'fault', 'time': t[1] if t else '', 'what': what, 'regs': regs, 'rets': rets, 'chain': chain})
    return cases
FD = _OPS + r'\agents\sub\faultsim_data'
def home(d, build=None):
    """where the case table of a flight lives: the flight folder itself when it lies in faultsim_data, else faultsim_data/<build> (other agents' folders stay as they are)"""
    d = os.path.abspath(d); b = re.sub(r'\W', '_', build or os.path.basename(d.rstrip('\\/')))
    if os.path.normcase(d).startswith(os.path.normcase(os.path.abspath(FD)) + os.sep) or os.path.exists(os.path.join(d, 'fs_cases.tsv')): return d
    h = os.path.join(FD, b); os.makedirs(h, exist_ok=True); open(os.path.join(h, 'source.txt'), 'w').write(d + '\n'); return h
def ingest(d, build=None):
    d = os.path.abspath(d); build = build or os.path.basename(d.rstrip('\\/')); build = re.sub(r'\W', '_', build)
    logs = glob.glob(d + '/**/guest64.log', recursive=True); caps = glob.glob(d + '/**/cap_*.bin', recursive=True); probes = glob.glob(d + '/**/probe.txt', recursive=True)
    rows = []
    for lg in logs:
        for c in parse_log(lg):
            vas = ','.join(v for v, _ in c['chain']) or ','.join(c['rets'][:12])
            rows.append([c['kind'], c['time'], vas, c['what'], os.path.relpath(lg, d), ' '.join('%s=%s' % x for x in c['chain'])[:400]])
    capvas = set()
    for cp in caps:
        b = open(cp, 'rb').read(); i = 0
        while i + 12 <= len(b) and b[i:i + 4] == b'CAP1':          # just the addresses; the judge reads the rest
            va = int.from_bytes(b[i + 4:i + 8], 'little'); capvas.add('%08X' % va); n = int.from_bytes(b[i + 46:i + 48], 'little'); j = i + 48 + 128; lens = []
            for _ in range(n): ln = int.from_bytes(b[j + 4:j + 8], 'little'); lens.append(ln); j += 8 + ln
            if b[j:j + 4] == b'POST': j += 12 + sum(lens)
            i = j
    for va in sorted(capvas): rows.append(['cap', '', va, 'captured calls', '', ''])
    hd = home(d, build); out = hd + '/fs_cases.tsv'; open(hd + '/fs_build.txt', 'w').write(build + '\n')
    with open(out, 'w', encoding='utf-8') as f:
        f.write('# case\tkind\ttime\trows\twhat\tsource\tchain\n')
        for k, r in enumerate(rows): f.write('%s%d\t%s\n' % (r[0][0], k, '\t'.join(r)))
    tmp = os.path.join(os.environ.get('TEMP', '.'), 'fs_ingest_' + build); shutil.rmtree(tmp, ignore_errors=True); os.makedirs(tmp)
    for k, cp in enumerate(caps): shutil.copy(cp, tmp + '/cap_%d.bin' % k)
    shutil.copy(out, tmp + '/cases.tsv')
    r = ub('rm -rf ingest/%s; mkdir -p ingest; mv fs_ingest_%s ingest/%s; ls ingest/%s | wc -l' % (build, build, build, build), tmp)
    print('%s: %d logs, %d probe files, %d capture files (%d rows captured), %d cases -> %s ; there: ingest/%s (%s files)' % (build, len(logs), len(probes), len(caps), len(capvas), len(rows), out, build, r.strip()))
def cases(d):
    d = home(d); p = os.path.join(d, 'fs_cases.tsv')
    return {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8') if l.strip() and l[0] != '#'}
def repro(d, case, n='80'):
    C = cases(d); c = C[case]; build = open(os.path.join(home(d), 'fs_build.txt')).read().strip(); vas = [v for v in c[3].split(',') if v]
    print('case %s (%s at %s s): %s\nrows: %s' % (case, c[1], c[2], c[4], ' '.join(vas)))
    cmd = ('cd ~/bsp_ci/agents/faultsim; I=ingest/%s; printf "%%s\\n" %s > $I/%s.lst; C=$(ls $I/cap_*.bin 2>/dev/null | tr "\\n" ","); rm -f $I/%s.fs; '
           'env ORA=$HOME/bsp_ci/agents/autocpp_judge/fsall/judge ORA_GUARD=1 ORA_FS_OUT=$PWD/$I/%s.fs ORA_ONLY=$PWD/out/allsel_fsall.only ${C:+ORA_CAPTURE=$C} '
           'ORA_CASES=$PWD/cases.txt nice -n 19 python3 orabatch.py --list $I/%s.lst -j 12 --timeout 300 --n %s --tol 1e-5 2>/dev/null | cut -c1-260; '
           'echo "-- heap findings only in our C++:"; grep -h "	CPP	" $I/%s.fs 2>/dev/null | cut -c1-300 | head -20; echo "-- replayed rows: $(grep -c REPLAY $I/%s.fs 2>/dev/null)"'
           % (build, ' '.join(vas), case, case, case, case, n, case, case))
    if os.environ.get('FS_DEBUG'): print(cmd)
    print(ub(cmd))
if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] not in ('ingest', 'list', 'repro'): print(__doc__); sys.exit(2)
    if a[0] == 'ingest': ingest(a[1], a[2] if len(a) > 2 else None)
    elif a[0] == 'list': [print('\t'.join(r[:5])[:220]) for r in cases(a[1]).values()]
    else: repro(a[1], a[2], *(a[3:4]))
