import sys; sys.path.insert(0,'lifter_fast')
import summ as S, gen_all as G, fast as FA, random, collections
V=sorted(S.table()); G.init(set(V)); FA.load(); bad=[]
for v in random.Random(5).sample(V,1500)+sorted(FA.SUM['bad']):
    r=G.lift1(v)
    if r[1] and r[1].startswith('ERR'): bad.append((hex(v),r[1]))
print('exact because',collections.Counter(w.split(' at ')[0][:40] for w in G.WHY.values()).most_common(12)); print('without x87 locals',len(FA.NOX),[hex(x) for x in FA.NOX[:20]]); print(bad[:5])
