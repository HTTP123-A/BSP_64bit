# void_eax2.py : lifter_fast/void_eax.py's list (obj/fast/void_eax.txt) made short: only functions of the exe that write eax themselves, with that last write and the caller's first read. Our adapters of void functions leave eax as it was, so a function that never writes eax is no fault.
import threading,os as _o; _t=threading.Timer(900,lambda:(print('TIME LIMIT: 15 minutes, stopped',flush=True),_o._exit(3))); _t.daemon=True; _t.start()
import sys,os,re; H=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0,H+'/lifter_fast'); os.chdir(H)
import summ as S,gen_all as G,cfg as C
T=set(S.table()); G.init(T); n=0
def succ(f):
    if not getattr(f,'succ',None): f.bad=[]; f.npop={}; f.retf=set(); G.L.successors(f)
    return f
def txt(i): return '%X %s %s'%(i.address,i.mnemonic,i.op_str)
def writes(v):                          # last writes of eax before each ret
    f=C.func(v); o=sorted(f.ins); R=set(); none=False
    for k,a in enumerate(o):
        if not f.ins[a].mnemonic.startswith('ret'): continue
        j=k-1
        while j>=0 and not(f.ins[o[j]].mnemonic=='call' or S.usedef(f.ins[o[j]])[1]&1): j-=1
        if j>=0: R.add(txt(f.ins[o[j]]))
        else: none=True
    return R
def read(g,a):
    seen=set(); w=list(g.succ[a])
    while w:
        x=w.pop(0)
        if x in seen: continue
        seen.add(x); i=g.ins[x]; u,d=S.usedef(i)
        if i.mnemonic=='call' or i.mnemonic=='push' and i.op_str=='eax' : 
            if i.mnemonic=='push': return txt(i)
            continue
        if u&1 and not i.mnemonic.startswith('ret') and not(i.mnemonic in('xor','sub','sbb') and i.op_str=='eax, eax'): return txt(i)
        if d&1: continue
        w+=g.succ[x]
where={}
for v in T:
    for a in C.func(v).ins: where.setdefault(a,v)
for l in open('obj/fast/void_eax.txt'):
    m=re.match(r'([0-9A-F]{8}) (\S+) +(\S+?):?(?: eax read after the call at (.*))?$',l.strip())
    if not m or m[2].startswith('f_0'): continue
    v=int(m[1],16); W=writes(v)
    if not W: continue
    R={read(succ(C.func(where[int(x,16)])),int(x,16)) for x in (m[4] or '').split() if int(x,16) in where}-{None}
    if m[4] and not R: continue
    n+=1; print(m[1],m[2],'|',m[3].split('/')[-1],'| exe:',' ; '.join(sorted(W)[:4]),'| reads:',' ; '.join(sorted(R)[:3]) or '(virtual)')
print(n)
