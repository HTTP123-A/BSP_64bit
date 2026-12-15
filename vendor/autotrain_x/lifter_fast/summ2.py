# summ2.py: after summ.py. rl = registers some caller reads after the function came back (bits as summ.BIT); rt = functions whose float result has 24 bits on every way out
import sys,os,pickle,struct,collections,time,multiprocessing as mp
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H)
import summ as S,gen_all as G,cfg as C,uidis as U,fast as FA,x32insn as I
def live(N,R,K,end,v):
    """live registers behind every call and at every tail jump"""
    P={n[0]:k for k,n in enumerate(N)}; n=len(N); LV=[0]*n; O=[0]*n; ch=True
    while ch:
        ch=False
        for k in range(n-1,-1,-1):
            a,u,d,_,_,kd,t,s=N[k]; o=0
            for x in s:
                if x in P: o|=LV[P[x]]
            if kd=='r': o|=end
            r,q=S.eff(t,v,R,K)
            if kd in('t','j'): o|=r|(end&q)
            if kd=='c': l=r|(o&(q if t else 0xFE))|u
            else: l=u|(o&~d)
            if l!=LV[k] or o!=O[k]: LV[k]=l; O[k]=o; ch=True
    r=collections.defaultdict(int)
    for k in range(n):
        a,u,d,_,_,kd,t,s=N[k]
        if t and kd=='c': r[t]|=O[k]
        if t and kd in('t','j'): r[t]|=end
    return dict(r)
def go(have,q,o):
    G.init(have); M={}
    while 1:
        a=q.get()
        if a is None: return
        V,R,K,RL=a; out=collections.defaultdict(int); im=set()
        for v in V:
            if v not in M: M[v]=S.facts(v)[1]; im|=imm(v)
            if M[v]:
                for t,b in live(M[v],R,K,RL[v],v).items(): out[t]|=b
        o.put((dict(out),im))
def imm(v):
    r=set()
    for i in C.func(v).ins.values():
        if i.mnemonic=='call' or i.mnemonic[0]=='j': continue
        for q in i.operands:
            if q.type==2 and 0x401000<=q.imm&0xffffffff<0x1261000: r.add(q.imm&0xffffffff)
    return r
if __name__=='__main__':
    t0=time.time(); D=pickle.load(open(H+'/../obj/fast/summ.pkl','rb')); V=sorted(S.table()); G.init(set(V)); have=set(V); NP=int(os.environ.get('NP','8'))
    taken=set()
    for lo,hi in((0xCE2000,0xE18000),(0x1250000,0x1270000)):
        for v in range(lo,hi,4):
            if U.off(v) is not None: 
                try: taken.add(struct.unpack_from('<I',U.b,U.off(v))[0])
                except struct.error: pass
    Q=[mp.Queue() for _ in range(NP)]; O=mp.Queue(); W=[mp.Process(target=go,args=(have,q,O)) for q in Q]; [w.start() for w in W]
    base=0xF9; RL={v:base for v in V}; first=True      # eax (hand-written C++ may ask for it) and the registers a function has to keep
    for rnd in range(40):
        for k,q in enumerate(Q): q.put((V[k::NP],D['R'],D['K'],{v:RL[v] for v in V[k::NP]}))
        new=dict(RL)
        for _ in Q:
            r,im=O.get(); taken|=im
            for t,b in r.items():
                if t in new: new[t]|=b
        for v in taken&have: new[v]|=0xFD
        n=sum(new[v]!=RL[v] for v in V); RL=new; print('round',rnd,'changed',n,'ecx live behind',sum(RL[v]>>1&1 for v in V),'edx',sum(RL[v]>>2&1 for v in V),'xmm',sum(RL[v]>>8!=0 for v in V),'%.0f s'%(time.time()-t0),flush=True)
        if not n: break
    [q.put(None) for q in Q]; D['rl']=RL; D['rt']=set(); D['bad']=set(D['fail']); FA.SUM=D; D['taken']=taken&have
    F1=[v for v in V if D['net'].get(v)==1 and not 0xBF6000<=v<0xC4B000 and v not in D['bad']]
    for rnd in range(6):
        new=set()
        for v in F1:
            try:
                f=C.func(v); G.L.successors(f); g=FA.F(v,f,[],set()); g.depths(); g.types(); ok=True
                for a,i in f.ins.items():
                    if a not in g.D: continue
                    ty=dict(g.IN[a]); g.step(a,i,g.D[a],ty,{}); 
                    if i.mnemonic.startswith('ret') and a not in f.pushret: ok&=ty.get(1)=='f'
                    t=i.operands[0].imm&0xffffffff if i.mnemonic=='jmp' and a not in f.jt and a not in f.pushret else None
                    if t is not None and (t in f.tails or t not in f.ins): ok&=ty.get(1)=='f' if not D['net'].get(t) else t in D['rt']
                    if a in f.jt and not f.jt[a]: ok=False
                if ok: new.add(v)
            except FA.No as e: 
                if rnd==5: print('%08X'%v,e)
        print('float results with 24 bits',len(new),'of',len(F1)); same=new==D['rt']; D['rt']=new
        if same: break
    pickle.dump(D,open(H+'/../obj/fast/summ.pkl','wb'))
