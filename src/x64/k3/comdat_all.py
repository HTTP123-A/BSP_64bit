# comdat_all.py : function sizes summed over all touched modules, K3 (clean/obj) vs no-K3 (../k3base_wt/clean/obj), grouped by kind. Read only.
import os, re, sys, collections, importlib.util
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
spec = importlib.util.spec_from_file_location('cd', W + '/k3/comdat.py'); src = open(W + '/k3/comdat.py').read().split('a,b=sizes(')[0]; g = {'__file__': W + '/k3/comdat.py'}; exec(src, g)
mods = [l.strip() for l in open(W + '/k3/modules_touched.txt') if l.strip() and l.strip() != 'k3_direct']
kind = collections.Counter(); seenA = {}; seenB = {}
for n in mods:
    a = g['sizes'](W + '/../k3base_wt/clean/obj/%s.obj' % n); b = g['sizes'](W + '/clean/obj/%s.obj' % n)
    for k, v in a.items():
        if k.startswith('??$') : seenA[k] = v          # template instances: one copy after the link
        else: kind['own fn (A)'] -= 0; kind['own'] += -v
    for k, v in b.items():
        if k.startswith('??$'): seenB[k] = v
        else: kind['own'] += v
kind['templates'] = sum(seenB.values()) - sum(seenA.values())
print(dict(kind))
d = collections.Counter()
for k in set(seenA) | set(seenB): d[re.sub(r'@.*', '', k)] += seenB.get(k, 0) - seenA.get(k, 0)
for k, v in d.most_common(8): print(v, k)
