# summ.py: facts about every translated function that the fast translation needs (obj/fast/summ.pkl). python -B lifter_fast/summ.py
#   net    x87 values a function leaves on the stack (its float result) relative to its entry; None = not found out
#   read   registers it reads before it writes them; keep = registers it may leave as they were (so a caller can count on them)
#   flip   indirect calls (site addresses) that return a float
# Everything starts with the worst assumption and gets better with each round, so a stop after any round is correct.
import sys,os,re,glob,pickle,collections,multiprocessing as mp
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H)
import gen_all as G,cfg as C,uidis as U,x32lift as L,x32insn as I
REG=['eax','ecx','edx','ebx','esp','ebp','esi','edi']; BIT={n:1<<k for k,n in enumerate(REG)}
for k in range(8): BIT['xmm%d'%k]=1<<(8+k)
for a,b in I.R16.items(): BIT[a]=BIT[b]
PART={'al','cl','dl','bl','ah','ch','dh','bh','ax','cx','dx','bx'}
for a,b in {**I.R8L,**I.R8H}.items(): BIT[a]=BIT[b]
ALLR=0xFFFF
def usedef(i):
    m=i.mnemonic; o=i.operands
    if m in('xor','sub','pxor','xorps','xorpd') and len(o)==2 and o[0].type==o[1].type==1 and o[0].reg==o[1].reg: return 0,BIT.get(i.reg_name(o[0].reg),0)
    if i.bytes[-2:]==b'\xdf\xe0': return 0,1                       # fnstsw ax: what is left of eax above it means nothing
    if m in('pushal','pushaw'): return 0xFF,BIT['esp']
    if m in('popal','popaw'): return BIT['esp'],0xFF
    u=d=0
    try: r,w=i.regs_access()
    except Exception: return ALLR,0
    for x in r: u|=BIT.get(i.reg_name(x),0)
    for x in w:
        n=i.reg_name(x); b=BIT.get(n,0); d|=b
        if n in PART or n.startswith('xmm') and not whole(i): u|=b
    for q in o:
        if q.type==3:
            for x in(q.mem.base,q.mem.index):
                if x: u|=BIT.get(i.reg_name(x),0)
    if m.startswith('cmov'): u|=d
    if m.startswith('rep'): u|=BIT['ecx']|BIT['edi']|(BIT['esi'] if 'mov' in m or 'cmps' in m else 0)|(1 if 'sto' in m or 'sca' in m else 0)
    return u,d
def whole(i):   # the whole xmm register is written
    m=i.mnemonic; o=i.operands
    if m in('movss','movsd','cvtsi2ss','sqrtss','cvtss2sd','cvtsd2ss','cvtsi2sd','sqrtsd'): return True      # the upper lanes mean nothing after a scalar instruction
    return m in('movaps','movups','movapd','movdqa','movdqu','movd','movq','pshufd','cvtdq2pd','cvtps2pd')
FIXED={0xBF7420:(-1,1),0xBF701A:(-1,2),0xBF857A:(-1,2),0xBF7456:(-1,1),0xBF7030:(0,1),0xBFEB10:(-1,2),0xBFE740:(0,1)}    # helpers of the C library with their arguments on the x87 stack: ftol2, atan2, fmod, ftol2 (SSE), sqrt, pow, the one behind 00A616D0 (one argument, jumps to 00C18A20). The last two cannot be solved here (they end in another frame)
def facts(v):
    """per function: list of nodes (address, use, def, x87 need, x87 change, kind, target, successors). kind: 0 plain, 'c' call, 't' tail jump, 'r' return, 'x' end without return"""
    try:
        f=C.func(v); 
        if f.bad and len(f.ins)<2: return v,None
        for x in f.bad: f.ins.pop(x,None)
        L.successors(f); out=[]; dead=0
        for a in sorted(f.ins):
            i=f.ins[a]; m=i.mnemonic; nx=a+i.size; u,d=usedef(i); kind=0; t=0; s=list(f.succ[a]); n,dl=0,0
            if m=='call':
                kind='c'; op=i.operands[0]; t=op.imm&0xffffffff if op.type==2 else 0
                if nx not in f.ins: kind='c'; out.append((a,u,d,0,0,kind,t,(-1,))); out.append((-1,0,0,0,0,'t' if U.code(nx) else 'x',nx,())); continue
            elif m.startswith('ret'):
                if a in f.pushret: 
                    if not s: kind='t'; t=f.pushret[a]
                else: kind='r'
            elif m=='jmp':
                if a in f.pushret:
                    if not s: kind='t'; t=f.pushret[a]
                elif a in f.jt and not f.jt[a]: kind='t'; t=0
                elif a not in f.jt:
                    t=i.operands[0].imm&0xffffffff
                    if not s: kind='t'
            elif m in C.JCC:
                t=i.operands[0].imm&0xffffffff
                if not(t in f.ins and t not in f.tails): kind='j'      # conditional jump out of the function: tail call or go on
            elif nx not in f.ins and m not in('int3','hlt'): kind='t'; t=nx
            elif m in('int3','hlt'): kind='x'
            if not kind or kind=='j': n,dl=I.x87depth(i)
            out.append((a,u,d,n,dl,kind,t,tuple(s)))
        return v,out
    except Exception as e: return v,None
def solve(v,N,net,MF,want,phase,force=(),chain=None):
    """x87 depth at every instruction: (depths, net, flips = call sites that return a float although net does not say so, callees that must, depth of entry values used, maybe) or None = not found out.
    net: known results (None: unknown). MF: functions whose result may come from an indirect call just before they return (net 0 is a guess). phase 0: no guesses; 1: guesses; 2: underflow = a value of the caller"""
    P={n[0]:n for n in N}; flip=set(force); more=set(); start=v if v in P else N[0][0]
    def eff(a,t):
        if t==0: return 1 if a in flip else 0
        if t in FIXED: return FIXED[t][0]
        return (net.get(t) or 0)+(1 if a in flip else 0)
    def pick(l):      # the latest call that may have returned the missing value
        while l:
            if l[0] not in flip and (l[1]==0 or l[1] not in FIXED and not net.get(l[1]) and (l[1] in MF or net.get(l[1]) is None)): return l
            l=l[2]
    for _ in range(200):
        D={start:(0,None)}; w=[start]; fix=None; ends=[]; low=0; calls=False
        while w and fix is None:
            a=w.pop(); d,last=D[a]; _,_,_,n,dl,k,t,s=P[a]
            if k=='c':
                if t in FIXED and d<FIXED[t][1]:
                    fix=pick(last)
                    if fix: break
                    if last and phase<2: return None
                    low=max(low,FIXED[t][1]-d)
                d+=eff(a,t); last=(a,t,last)
            elif n>d:
                fix=pick(last)
                if fix: break
                if last and phase<2: return None
                low=max(low,n-d)
            if k!='c':
                d+=dl
                if k in('j','t') and t and t not in FIXED and net.get(t) is None: return None      # goes on in a function nothing is known about (009C3EA0 runs into 009C3F16): then nothing is known about this one
                if k in('j','t'): ends.append((d+((net.get(t) or 0) if t else 0),last,t,a))
                elif k=='r': ends.append((d,last,1,a))
            for x in s:
                if x not in P: continue
                if x not in D: D[x]=(d,last); w.append(x)
                elif D[x][0]!=d:
                    fix=pick(last if d<D[x][0] else D[x][1])
                    if not fix: return None
                    break
        if fix is None:
            e=[x for x in ends if x[2]!=0] or ends
            if not e: return D,0,flip,more,low,False
            hi=max(x[0] for x in e)
            if want and hi==0: hi=1
            for x in e:
                if x[0]<hi:
                    if x[2] not in(0,1) and x[0]+1==hi and not net.get(x[2]): more.add(x[2]); continue      # the function it jumps to must give it
                    fix=pick(x[1])
                    if not fix or x[0]+1!=hi: return None
                    break
            if fix is None:
                if hi>1 and not 0xBF6000<=v<0xC4B000: return None
                mb=hi==0 and all(pick(x[1]) is not None or (x[2] not in(0,1) and (x[2] in MF or net.get(x[2]) is None)) or x[2]==0 for x in e)
                return D,hi,flip,more,low,mb
        if phase==0:
            if chain is not None:
                l=fix
                while l: chain.append((l[0],l[1])); l=pick(l[2])
            return None
        flip.add(fix[0])
        if fix[1]: more.add(fix[1])
    return None
def crt(v): return 0xBF6000<=v<0xC4B000
def eff(t,v,R,K):      # (read, keep) of a callee t as function v sees it. xmm registers do not cross the border of the C library
    if not t: return IR,IK
    r,q=R.get(t,IR),K.get(t,ALLR); return (r&0xFF,q&0xFF) if crt(t) and not crt(v) else (r,q)
def regs(N,R,K,v):
    """read (before written), keep (may be left alone). R, K: the same of the callees"""
    P={n[0]:k for k,n in enumerate(N)}; n=len(N); LV=[0]*n; KP=[0]*n; ch=True    # LV: live at node entry because it is read; KP: registers some path to the end does not write
    while ch:
        ch=False
        for k in range(n-1,-1,-1):
            a,u,d,_,_,kd,t,s=N[k]; l=kp=0
            for x in s:
                if x in P: l|=LV[P[x]]; kp|=KP[P[x]]
            if kd in('r',): kp|=ALLR
            if kd in('t','j'): r,q=eff(t,v,R,K); l|=r; kp|=q
            if kd=='c': r,q=eff(t,v,R,K); l=r|(l&q); kp&=q; l|=u; 
            else: l=u|(l&~d); kp&=~d
            if l!=LV[k] or kp!=KP[k]: LV[k]=l; KP[k]=kp; ch=True
    return LV[0] if n else 0,KP[0] if n else ALLR
IR=0xFE; IK=0xFF      # an indirect call: every register but eax may be read and kept; xmm registers are never handed to it
def job(a):
    vs,net,want,R,K,MF,phase=a[:7]; FL=a[7] if len(a)>7 else {}; out=[]
    for v in vs:
        N=MEM.get(v)
        if N is None and v not in MEM: N=MEM[v]=facts(v)[1]
        if N is None: out.append((v,None,ALLR,ALLR)); continue
        st=min(range(len(N)),key=lambda k:N[k][0]!=v); q=solve(v,N,net,MF,v in want,phase,FL.get(v,())); N2=[N[st]]+N[:st]+N[st+1:]
        r,k=regs(N2,R,K,v); out.append((v,q and (q[1],sorted(q[2]),sorted(q[3]),q[4],q[5]),r,k))
    return out
MEM={}
def table(): 
    s=set()
    for p in('g_table.cpp','g_900.cpp'): s|={int(x,16) for x in re.findall(r'\bFn s_(\w{8}) =',open(H+'/../game_core/gen/'+p).read())}
    return s
def worker(q,o):
    while 1:
        a=q.get()
        if a is None: return
        if a[1]=='callers':
            c=collections.defaultdict(set)
            for v,N in MEM.items():
                for n in N or (): 
                    if n[6] and n[5] in('c','t','j'): c[n[6]].add(v)
            o.put((a[0],dict(c))); continue
        try: o.put((a[0],job(a[1])))
        except Exception as e: import traceback; o.put((a[0],traceback.format_exc()))
def go(have,q,o): G.init(have); worker(q,o)
if __name__=='__main__':
    import time
    t0=time.time(); V=sorted(table()); G.init(set(V)); NP=int(os.environ.get('NP','8')); Q=[mp.Queue() for _ in range(NP)]; O=mp.Queue()
    W=[mp.Process(target=go,args=(set(V),q,O)) for q in Q]
    def run(*st):
        for k,q in enumerate(Q): q.put((k,(V[k::NP],)+st))
        r=[]
        for _ in Q:
            k,x=O.get()
            if isinstance(x,str): print(x); sys.exit(1)
            r+=x
        return r
    [w.start() for w in W]; net={}; want=set(); R={}; K={}; MF=set(); last=None; phase=0
    for rnd in range(20):
        res=run(net,want,R,K,MF,phase); n2={}; w2=set(want); R={}; K={}; flip={}; fail=[]; m2=set()
        for v,q,r,k in res:
            R[v]=r; K[v]=k
            if q is None: fail.append(v); n2[v]=1 if v in want else None; continue
            n2[v]=q[0]; flip[v]=q[1]; w2|=set(q[2]); m2|={v} if q[4] else set()
        key=(sum(1 for v in V if n2[v]),len(fail),len(m2),sum(bin(x).count('1') for x in R.values()),sum(bin(x).count('1') for x in K.values())); print('round',rnd,'float results %d, not solved %d, maybe %d, read bits %d, keep bits %d'%key,'%.0f s'%(time.time()-t0),flush=True)
        net,want,MF=n2,w2,m2
        if key==last: break
        last=key
    # the rest one by one: which call returned the missing float? A direct callee is only believed when every caller of it uses such a value
    import pickle as pk
    callers=collections.defaultdict(set)
    for k,q in enumerate(Q): q.put((k,'callers'))
    for _ in Q:
        for t,c in O.get()[1].items(): callers[t]|=c
    fact={}
    def N_(v):
        if v not in fact: fact[v]=facts(v)[1]
        return fact[v]
    def depth_use(u,t):   # does caller u need a value of t? 1 yes, 0 no, 2 the call is the last thing it does
        N=N_(u); P={n[0]:n for n in N}; st=set()
        for n in N:
            if n[6]==t and n[5] in('t','j'): st.add(2)
            if n[5]!='c' or n[6]!=t: continue
            w=[(x,1) for x in n[7]]; seen=set(); r=2
            while w:
                a,d=w.pop()
                if (a,d) in seen or a not in P: continue
                seen.add((a,d)); _,_,_,nd,dl,k,tt,s=P[a]
                if k=='c':
                    if net.get(tt): d+=net[tt]
                    if tt in FIXED: r=1 if d<=FIXED[tt][1] else r; d+=FIXED[tt][0]
                elif nd>=d and nd: r=1; continue        # reaches down to the value
                else: d+=dl
                if d<=0 or d>8: continue
                if k=='r' : continue
                w+=[(x,d) for x in s]
            st.add(r)
        return 1 if 1 in st else 2 if 2 in st else 0
    ok={}
    def believe(t,v):
        if t in want: return True
        if t not in ok:
            c=[depth_use(u,t) for u in sorted(callers[t])[:60]]; ok[t]=c.count(1)>=1 and c.count(1)>=0.6*len(c)
        return ok[t]
    def search(v,force,left,budget):
        ch=[]; budget[0]-=1
        if budget[0]<0: return None
        q=solve(v,N_(v),net,MF|want,v in want,0,force,ch)
        if q: return q,force
        if not left: return None
        for site,t in dict.fromkeys(ch):
            if t and not believe(t,v): continue
            r=search(v,force|{site},left-1,budget)
            if r: return r
        return None
    print('to search',len(fail),'callers',sum(map(len,callers.values())),flush=True); todo=set(fail); cnt=0; tries=collections.Counter(); forced={}
    while todo:
        v=todo.pop(); tries[v]+=1; cnt+=1
        if cnt%100==0: print('search',cnt,'todo',len(todo),'%.0f s'%(time.time()-t0),'wanted',len(want),flush=True)
        if tries[v]>4 or N_(v) is None: continue
        r=search(v,frozenset(),14,[max(4,min(300,150000//len(N_(v))))])
        if r is None:
            if net.get(v) is not None: net[v]=None
            continue
        q,fo=r; old=net.get(v); net[v]=q[1]; forced[v]=fo; by={n[0]:n[6] for n in N_(v)}
        for t in {by[x] for x in fo if by[x]}|q[3]:
            if t not in want: want.add(t); net[t]=net.get(t) or 1; todo.add(t); todo|={u for u in callers[t]}
        if net[v]!=old: todo|=callers[v]
    fail=[v for v in V if net.get(v) is None and N_2(v)] if 0 else [v for v in V if net.get(v) is None]
    print('after the search: float results',sum(1 for v in V if net.get(v)),'not solved',len(fail),'%.0f s'%(time.time()-t0))
    flip={v:sorted(x) for v,x in forced.items() if x}
    for k,q in enumerate(Q): q.put((k,(V[k::NP],net,want,R,K,MF,0,flip)))
    res=[x for _ in Q for x in O.get()[1]]; fail=[r[0] for r in res if r[1] is None]
    [q.put(None) for q in Q]
    os.makedirs(H+'/../obj/fast',exist_ok=True); pickle.dump(dict(net=net,flip=flip,R=R,K=K,fail=fail,want=want,MF=MF,low={r[0]:r[1][3] for r in res if r[1]}),open(H+'/../obj/fast/summ.pkl','wb'))
    print('net',collections.Counter(net.values()),'failed',['%08X'%v for v in fail[:80]],'\nflipped call sites',sum(len(x) for x in flip.values()))
