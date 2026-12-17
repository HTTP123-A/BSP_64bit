# k3verify.py BUILT_TREE INI OUTDIR : the K3 check of ONE build (lane A 17/12, after the B10.51 gate logged 5 K3_BYPASS that no earlier check saw).
#   BUILT_TREE = out/player/tree___... of the build that will be installed (its clean/obj, proto/env64.txt, patches/HOOKS.tsv, obj/bsp_guest.exe)
#   INI        = the config/game/replace.ini that goes with it
# 1. k3/regtest.py: register test linked from THAT tree's objects, run with that ini -> OUTDIR/out_rows.txt, out_fn.txt (what replace_install sets)
# 2. winners from it (va -> switch of the row whose Fn the dispatcher holds), then k3audit.py with K3_ROWS/K3_WINNERS of this test
#    (owners.py also adds what the register test cannot see: runtime REPLACE rows of the rt units, set_fn/wrap_fn incl. test/autostart.cpp)
# Exit 0 = every K3 target binds to what runs; 1 = refusals other than the Linux-only clean/linux wrap_fn (k3/audit_bad.txt lists them).
import collections, os, subprocess, sys
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')
TREE, INI, O = (a.replace('\\', '/') for a in sys.argv[1:4])
if not os.environ.get('K3_SKIP_REGTEST'):
    r = subprocess.run([sys.executable, '-B', W + '/k3/regtest.py', TREE, INI, O]); 
    if r.returncode: sys.exit('k3verify: register test failed')
R = O + '/reg' if os.path.exists(O + '/reg/out_rows.txt') else O
rows = collections.defaultdict(list)
for l in open(R + '/out_rows.txt'):
    p = l.rstrip('\n').split('\t')
    if len(p) == 4: rows[int(p[0], 16)].append((p[1], p[2], p[3] == '1'))
win = []
for l in open(R + '/out_fn.txt'):
    p = l.rstrip('\n').split('\t')
    if len(p) < 3: continue
    m = [x for x in rows.get(int(p[0], 16), []) if x[2] and x[1] == p[2]]
    if len({x[0] for x in m}) == 1: win.append('%s\t%s\t%s\n' % (p[0], m[0][0], p[2]))
open(O + '/winners.tsv', 'w').write(''.join(win))
env = dict(os.environ, K3_ROWS=R + '/out_rows.txt', K3_WINNERS=O + '/winners.tsv')
print(subprocess.run([sys.executable, '-B', W + '/k3/k3audit.py'], env=env, capture_output=True, text=True).stdout.strip())
bad = [l for l in open(W + '/k3/audit_bad.txt') if l.strip() and '/linux/' not in l]
print('k3verify: %d K3 targets bind to something that does not run%s' % (len(bad), ''.join('\n  ' + l.rstrip() for l in bad[:30])))
# 17/12 lane B: the POINTER check (k3ptr.py): every k3a_<VA> in regtest.exe must equal the Fn the dispatcher holds (B10.66: 4 k3body_ wrappers passed
# the module audit above and flew as K3_BYPASS); and a link of the build's objects that leaves a symbol undefined fails the register test link above.
ptr = subprocess.run([sys.executable, '-B', W + '/k3/k3ptr.py', O], capture_output=True, text=True); print(ptr.stdout.strip())
sys.exit(1 if bad or ptr.returncode else 0)
