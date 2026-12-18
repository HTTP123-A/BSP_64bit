# tree_drift.py [--list] [--root DIR] : compare src/game with src/game/vendor_map.tsv (the one-tree list of the player's source layout).
# ok (file and map row agree) / missing (a map row whose repository file is gone) / unmapped (a file of src/game with no map row)
# Exit 1 when the tree or the map is missing or empty (nothing to scan), else 0 (drift is printed, not an error).
import collections, os, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
if '--root' in sys.argv: R = os.path.abspath(sys.argv[sys.argv.index('--root') + 1]).replace('\\', '/')
T = R + '/src/game'; M = T + '/vendor_map.tsv'
files = set()
for dp, _, fs in os.walk(T):
    for f in fs: files.add(os.path.relpath(dp + '/' + f, R).replace('\\', '/'))
files.discard('src/game/vendor_map.tsv')
if not files: sys.exit('tree_drift: no files under %s (nothing to scan)' % T)
if not os.path.isfile(M): sys.exit('tree_drift: %s is missing' % M)
mapped = {}
for line in open(M, encoding='utf-8'):
    if line.startswith('#') or not line.strip(): continue
    p = line.rstrip('\r\n').split('\t')
    if len(p) >= 2: mapped[p[1]] = p[0]
if not mapped: sys.exit('tree_drift: %s has no rows' % M)
res = collections.Counter(); rows = []
for g in sorted(mapped):
    if os.path.isfile(R + '/' + g): res['ok'] += 1
    else: res['missing'] += 1; rows.append(('missing', g))
for g in sorted(files - set(mapped)): res['unmapped'] += 1; rows.append(('unmapped', g))
print(dict(res))
if '--list' in sys.argv:
    for c, g in rows: print(c, g)
sys.exit(0)
