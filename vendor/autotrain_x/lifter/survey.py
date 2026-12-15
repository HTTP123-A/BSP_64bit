# try to translate EVERY function of the exe; why does it fail?
import sys,collections,multiprocessing as mp,pickle,os,re
import cfg as C,uidis as U,x32lift as L
from x32insn import Unsupported
class ND(dict):pass
def one(v):
    try:
        f=C.func(v)
        if f.bad: return v,'cfg',len(f.ins),0,[]
        f.npop={};f.retf=set();L.successors(f)
        sv=L.C.func; L.C.func=lambda x:f; L.analyse=lambda g:None
        try: r=L.lift(v,ALL,True)
        finally: L.C.func=sv
        und=[hex(a) for a,t in f.jt.items() if t is None and f.ins[a].operands[0].type==3 and f.ins[a].operands[0].mem.index]
        return v,'ok',len(f.ins),len(r.txt),und
    except Unsupported as e: return v,str(e),len(f.ins),0,[]
    except Exception as e: return v,'EXC '+repr(e)[:80],0,0,[]
T=[v for v in U.STARTS if 0x401000<=v<0xCE2137]; ALL=set(T)
def init(): sys.setrecursionlimit(5000)
if __name__=='__main__':
    with mp.Pool(10,init) as p: R=p.map(one,T,64)
    pickle.dump(R,open('../out/survey.pkl','wb'))
    ok=[r for r in R if r[1]=='ok']; print('functions',len(R),'ok',len(ok),'insns ok',sum(r[2] for r in ok),'of',sum(r[2] for r in R),'MB text',sum(r[3] for r in ok)/1e6,'odd jump tables',sum(bool(r[4]) for r in ok))
    h=collections.Counter(); 
    for r in R:
        if r[1]!='ok': h[re.sub(r'0x[0-9a-f]+','N',' '.join(r[1].split()[:2]) if not r[1].startswith('x87') else r[1])]+=1
    for k,v in h.most_common(70): print(v,k)
