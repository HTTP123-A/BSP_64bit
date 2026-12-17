# countcheck.py OLD_TOUR NEW_TOUR : calls.txt of two tours (obj/tour/NAME) for the K3 targets (own/shared/k3_direct.cpp): how many counted > 0 and the sums.
#   OLD = a build whose direct calls were not counted (G26), NEW = with k3_count (G30). Read only.
import os, re, sys
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); T = os.path.dirname(W) + '/autotrain/obj/tour/'
K = {int(x, 16) for x in re.findall(r'&k3a_([0-9A-F]{8})\}', open(W + '/clean/own/shared/k3_direct.cpp').read())}
B1 = {int(l.split('\t')[2], 16) for l in open(W + '/k3/batch1_applied.tsv')}
def calls(n): return {int(a, 16): int(b) for a, b in (l.split() for l in open(T + n + '/calls.txt') if l.strip())}
a, b = calls(sys.argv[1]), calls(sys.argv[2])
for name, S in (('batch 1 targets', B1), ('all K3 targets', K)):
    print('%s (%d): %s counted>0 %d sum %d | %s counted>0 %d sum %d' % (name, len(S), sys.argv[1], sum(1 for v in S if a.get(v, 0)), sum(a.get(v, 0) for v in S), sys.argv[2], sum(1 for v in S if b.get(v, 0)), sum(b.get(v, 0) for v in S)))
print('K3 targets missing from NEW calls.txt (row off or not counted):', len([v for v in K if v not in b]))
