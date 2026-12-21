"""mkj.py TREE REV NAME [O4FS] : upload a judge build like gate.py U1 (clean, gs/src ported, sg, d3d9, starts, gatedata, tree build_judge.sh, sw.ini without CR)
and build it on big with core_gc644657e9_1221 (+ O4FS dir name, default o4fs55), nice 10, 12 jobs. Runs the build in the background (nohup) and returns."""
import io, os, subprocess, sys, tarfile, tempfile, importlib.util
TREE, REV, NAME = sys.argv[1:4]; O4 = sys.argv[4] if len(sys.argv) > 4 else 'o4fs55'
BIG = os.environ['BSP_BIG']; R = 'bsp_ci/agents/faultsim'   # BSP_BIG = user@host of the judge machine (not in the tree)
def git(*a, **k): return subprocess.run(['git', '-C', TREE] + list(a), capture_output=True, **k)
full = git('rev-parse', REV, text=True).stdout.strip(); assert len(full) == 40, full
J = git('rev-parse', os.environ.get('JREV', REV), text=True).stdout.strip(); SWFROM = os.environ.get('SWFROM')   # JREV: commit of the judge parts (starts, build_judge.sh); SWFROM: sw.ini path on big
T = tempfile.mkdtemp(prefix='mkj_'); tars = []
def ported():
    d = tempfile.mkdtemp(prefix='port_')
    for l in git('ls-tree', full, 'src/x64/clean/', text=True).stdout.splitlines():
        meta, n = l.split('\t', 1)
        if meta.split()[1] == 'blob': open(os.path.join(d, os.path.basename(n)), 'wb').write(git('show', full + ':' + n).stdout)
    os.environ['BSP_SRC'] = d; spec = importlib.util.spec_from_file_location('port_judged', os.path.join(d, 'port.py')); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m); return m
def vendor(p):
    mp = dict(l.rstrip('\n').split('\t') for l in git('show', full + ':src/game/vendor_map.tsv', text=True, encoding='utf-8').stdout.splitlines() if l and not l.startswith('#'))
    back = {g: v for v, g in mp.items()}; raw = git('archive', '--format=tar', full, 'src/game', 'src/shared', 'src/entry_x64').stdout
    port = ported(); changed = 0
    with tarfile.open(fileobj=io.BytesIO(raw)) as a, tarfile.open(p, 'w') as o:
        for m in a:
            if m.isfile() and m.name in back:
                data = a.extractfile(m).read(); rel = back[m.name]
                if rel.split('/')[0] in ('modules', 'shared', 'dll', 'entry_x64', 'logic64') and rel.endswith(('.h', '.hpp', '.cpp', '.inc', '.inl', '.def')):
                    new = port.port(rel.replace('/', '\\'), data.decode('latin1')).encode('latin1'); changed += new != data; data = new
                m.name = 'gs/src/' + rel; m.size = len(data); o.addfile(m, io.BytesIO(data))
    if getattr(port, 'BAD', None) or not changed: sys.exit('port.py rules lost / changed nothing')
for k, (pre, tree) in enumerate([('clean', full + ':src/x64/clean'), ('gs/src', None), ('sg', full + ':src/game'), ('d3d9', full + ':src/x64/d3d9'), ('starts', J + ':tools/faultsim/judge/starts'), ('gatedata', full + ':tools/faultsim/gate')]):
    p = os.path.join(T, 'gate_%s_%d.tar' % (NAME, k)); tars.append(p)
    if tree is None: vendor(p); continue
    if git('archive', '--format=tar', '--prefix=' + pre + '/', '-o', p, tree).returncode: sys.exit('git archive ' + tree)
bj = os.path.join(T, 'bj_%s.sh' % NAME); open(bj, 'wb').write(git('show', J + ':tools/faultsim/judge/build_judge.sh').stdout)
sw = os.path.join(T, 'sw_%s.ini' % NAME); swb = git('show', full + ':config/game/replace.ini').stdout
if not swb: sys.exit('no replace.ini')
open(sw, 'wb').write(swb.replace(b'\r', b''))
mk = os.path.join(T, 'mk_%s.sh' % NAME)
open(mk, 'w', newline='\n').write(
    'cd ~/%s/builds && rm -rf %s && mkdir %s && for x in gate_%s_*.tar; do tar xf $x -C %s && rm $x; done\n' % (R, NAME, NAME, NAME, NAME) +
    'echo %s > %s/COMMIT.txt\n' % (full, NAME) + (('cp %s %s/sw.ini; rm -f sw_%s.ini\n' % (SWFROM, NAME, NAME)) if SWFROM else 'mv sw_%s.ini %s/sw.ini\n' % (NAME, NAME)) +
    'export CORE=$HOME/%s/core_gc644657e9_1221; export O4FS=$HOME/bsp_ci/agents/autocpp_judge/%s; nice -n 10 bash bj_%s.sh %s 12 >/dev/null 2>&1; nice -n 10 bash cov_build.sh %s 12 > %s/cov.log 2>&1; nice -n 10 bash bj_%s.sh %s 12 > %s/last.log 2>&1; rm -f bj_%s.sh; date > %s/built.done\n'
    % (R, O4, NAME, NAME, NAME, NAME, NAME, NAME, NAME, NAME, NAME))
open(os.path.join(T, '%s.info' % NAME), 'w', newline='\n').write('rev %s judge-parts %s\nmaker judge2 (mkj)\n' % (full[:9], J[:9]))
up = subprocess.run(['scp', '-q'] + tars + [bj, sw, mk, os.path.join(T, '%s.info' % NAME), BIG + ':' + R + '/builds/'])
if up.returncode: sys.exit('scp failed')
r = subprocess.run(['ssh', '-o', 'BatchMode=yes', BIG, 'cd ~/%s/builds && mv %s.info g_info_tmp && mv g_info_tmp %s.info; nohup bash mk_%s.sh > mk_%s.log 2>&1 < /dev/null & echo started' % (R, NAME, NAME, NAME, NAME)], capture_output=True, text=True)
print(r.stdout.strip(), r.stderr.strip(), 'rev', full[:9], 'name', NAME, O4)
