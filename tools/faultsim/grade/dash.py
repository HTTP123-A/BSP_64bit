"""dash.py [--build g_xxx] : MOD/analysis/dash/faultsim.json for the progress page (fault sim: grades per module, z3 PROVEN per module, mutation table).
Inputs (all fetched/read, nothing written except the JSON):
  faultsim_data/grades/<build>.tsv   (grade.py; the newest unless --build)        -> per module: PROVEN / PROVEN-B / TESTED / WEAK / FAIL / UNTESTED
  faultsim_data/grades/certified.tsv (grade.py)                                    -> certified count
  big ~/bsp_ci/agents/faultsim/formal/all_*/all.tsv (run_all.sh; newest)          -> z3 PROVEN / PROVEN-BOUNDED / DIFF / UNKNOWN, per module via the grades file
  big ~/bsp_ci/agents/faultsim/out/mut_*/table.json (mutate.py; newest)            -> catch rate per bug class
"""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import os, sys, json, glob, subprocess, collections, time
def _big():   # Ubuntu host: BSP_BIG env, else faultsim_data/bsp_big.env (outside git), else the ssh alias "big"
    import os as _o; e = _o.environ.get('BSP_BIG'); f = _OPS + r'\agents\sub\faultsim_data\bsp_big.env'
    if e: return e
    if _o.path.exists(f):
        for l in open(f):
            if l.startswith('BSP_BIG='): return l.split('=', 1)[1].strip()
    return 'big'
FD = _OPS + r'\agents\sub\faultsim_data'; OUT = r'C:\BSP\Battlestation Pacifics\MOD\analysis\dash\faultsim.json'; BIG = _big()
a = sys.argv[1:]; build = a[a.index('--build') + 1] if '--build' in a else None
def ssh(cmd): return subprocess.run(['ssh', '-o', 'BatchMode=yes', BIG, cmd], capture_output=True, text=True, errors='replace').stdout
G = [g for g in glob.glob(os.path.join(FD, 'grades', '*.tsv')) if not g.endswith('certified.tsv')]
gfile = os.path.join(FD, 'grades', build + '.tsv') if build else (max(G, key=os.path.getmtime) if G else None)
mods = collections.defaultdict(collections.Counter); modof = {}; tot = collections.Counter()
if gfile and os.path.exists(gfile):
    for l in open(gfile, encoding='utf-8'):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 3: mods[p[1]][p[2]] += 1; tot[p[2]] += 1; modof[p[0]] = p[1]
cert = os.path.join(FD, 'grades', 'certified.tsv'); ncert = sum(1 for l in open(cert, encoding='utf-8') if l.strip() and l[0] != '#') if os.path.exists(cert) else 0
# z3: newest full run on big (module of a row: the grades file, else the rows list of the run)
for l in ssh('cut -d" " -f1,2 ~/bsp_ci/agents/faultsim/formal/lc_rows.txt').splitlines():
    p = l.split()
    if len(p) == 2: modof.setdefault('%08X' % int(p[0], 16), p[1])
z = ssh('cd ~/bsp_ci/agents/faultsim/formal && d=$(ls -td all_*/ 2>/dev/null | head -1) && echo "#$d" && cat $d/s*.txt $d/sum.txt 2>/dev/null')
zdir = ''; zt = collections.Counter(); zmod = collections.defaultdict(collections.Counter); zwall = ''
for l in z.splitlines():
    if l.startswith('#'): zdir = l[1:].strip('/'); continue
    if l.startswith('wall'): zwall = l; continue
    p = l.split('\t')
    if len(p) >= 3 and len(p[0]) == 8 and '~' not in p[1]: zt[p[2]] += 1; zmod[modof.get(p[0], '?')][p[2]] += 1
# mutation: newest table.json
m = ssh('f=$(ls -t ~/bsp_ci/agents/faultsim/out/mut_*/table.json ~/QNAP/bsp_faultsim_spill/mut_*/table.json 2>/dev/null | head -1) && cat $f')
try: mut = json.loads(m)
except Exception: mut = None
J = dict(updated=time.strftime('%Y-%m-%d %H:%M'), build=os.path.basename(gfile)[:-4] if gfile else None,
         grades=dict(tot), certified=ncert,
         modules=[dict(module=k, total=sum(v.values()), **{g: v.get(g, 0) for g in ('PROVEN', 'PROVEN-B', 'TESTED', 'WEAK', 'FAIL', 'UNTESTED')}, z3_proven=zmod[k].get('PROVEN', 0))
                  for k, v in sorted(mods.items(), key=lambda kv: -sum(kv[1].values()))],
         z3=dict(run=zdir, wall=zwall, verdicts=dict(zt), proven_by_module={k: v.get('PROVEN', 0) for k, v in sorted(zmod.items()) if v.get('PROVEN')}), mutation=mut, mutation_note=(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mutation_note.txt'), encoding='utf-8').read().strip() if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mutation_note.txt')) else None),
         notes='TESTED = equal on >= 20 cases with >= 90 % of the exe branch sides; WEAK = equal without that coverage; PROVEN = z3 (all inputs); mutation rate_reached = caught of the mutants whose changed line ran')
os.makedirs(os.path.dirname(OUT), exist_ok=True); json.dump(J, open(OUT, 'w', encoding='utf-8'), indent=1)
print('faultsim.json: build %s, %d modules, grades %s, z3 %s, mutation %s' % (J['build'], len(J['modules']), dict(tot), dict(zt), 'yes' if mut else 'no'))
