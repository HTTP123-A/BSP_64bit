import sys,os; sys.path.insert(0,'lifter_fast')
import summ as S, gen_all as G, fast as FA
V=S.table(); G.init(V); FA.load()
for a in sys.argv[1:]:
    v=int(a,16)
    f=G.C.func(v)
    r=G.lift1(v); print(G.WHY.get(v),r[1])
