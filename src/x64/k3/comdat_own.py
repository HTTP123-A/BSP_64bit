# comdat_own.py : non-template function size differences (K3 vs no-K3) over the touched modules; k3_ thunks separately. Read only.
import os, re, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(W + '/k3/comdat.py').read().split('a,b=sizes(')[0]; g = {'__file__': W + '/k3/comdat.py'}; exec(src, g)
mods = [l.strip() for l in open(W + '/k3/modules_touched.txt') if l.strip() and l.strip() != 'k3_direct']
thunk = 0; d = []; grow = shrink = 0
for n in mods:
    a = g['sizes'](W + '/../k3base_wt/clean/obj/%s.obj' % n); b = g['sizes'](W + '/clean/obj/%s.obj' % n)
    for k in set(a) | set(b):
        if k.startswith('??$'): continue
        if k.startswith('k3_X'): thunk += b[k]; continue
        x = b.get(k, 0) - a.get(k, 0)
        if x: d.append((x, n, k[:100])); grow += max(x, 0); shrink += min(x, 0)
d.sort()
print('thunks', thunk, 'other functions grow', grow, 'shrink', shrink, 'changed', len(d))
for r in d[-10:]: print(r)
