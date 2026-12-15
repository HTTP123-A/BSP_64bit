# void_eax.py : our C++ bodies that return nothing where a caller in the exe reads eax after the call, or may (virtual call, pointer in eax at the return). Found 00B6DC20 that way (TRAIN2, 14 Dec 2026)
import sys,re,glob,os,collections; H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H); os.chdir(H+'/..')
import summ as S,pickle,gen_all as G,cfg as C,uidis as U
D=pickle.load(open('obj/fast/summ.pkl','rb')); T=set(S.table()); G.init(T)
FL=[f for f in glob.glob('clean/own/**/*.*',recursive=True)+glob.glob('clean/gen_src/**/*.cpp',recursive=True) if f.endswith(('.cpp','.inc','.h'))]; V={}; kinds=collections.Counter(); byname=collections.defaultdict(set); R=[]
for f in FL:
    t=open(f,errors='replace').read()
    for m in re.finditer(r'(?:^|[\n;{}>])\s*(?:template *<[^>]*> *)?((?:(?:static|inline|extern "C"|__fastcall|__stdcall|__cdecl|const) +)*)([\w:<>]+[ *&]+)(?:__\w+ +)?(\w+)\(',t): 
        if m[2].split()[0] not in('return','else','new','case','ROW','goto'): byname[(f,m[3])].add(m[2].strip()); byname[('',m[3])].add(m[2].strip())
    for m in re.finditer(r'0x(0?0?[4-9A-Ca-c][0-9A-Fa-f]{5})u?\s*,\s*(?:\(const void\*\))?&?(?:::)?(\w+)',t): R.append((int(m[1],16),m[2],f))
for v,n,f in R:
    k=byname.get((f,n)) or byname.get(('',n)) or set()
    if k=={'void'} and not re.match(r'f_|x$|str$|message$|ship$|block$',n):      # lifted code answers with c.eax; the short names are no functions
        V[v]=(n,f)
print('rows',len(set(v for v,_,_ in R)),'of them void',len(V))
# callers that read eax behind a direct call
def eaxlive(f,a):
    seen=set(); w=list(f.succ[a])
    while w:
        x=w.pop()
        if x in seen: continue
        seen.add(x); i=f.ins[x]; u,d=S.usedef(i)
        if i.mnemonic=='call':
            t=i.operands[0].imm&0xffffffff if i.operands[0].type==2 else 0
            if u&1 or t and D['R'].get(t,0xFF)&1: return True
            continue
        if i.mnemonic=='push' and i.op_str=='eax': continue      # mostly only a place on the stack
        if i.mnemonic=='xor' and i.op_str=='eax, eax': continue
        if u&1 and not i.mnemonic.startswith('ret'): return True
        if d&1: continue
        w+=f.succ[x]
    return False
hit=collections.defaultdict(list)
for v in sorted(T):
    f=C.func(v); L=[(a,i.operands[0].imm&0xffffffff) for a,i in f.ins.items() if i.mnemonic=='call' and i.operands[0].type==2 and (i.operands[0].imm&0xffffffff) in V]
    if not L: continue
    if not getattr(f,'succ',None): 
        f.bad=[]; f.npop={}; f.retf=set(); G.L.successors(f)
    for a,t in L:
        if a in f.succ and eaxlive(f,a): hit[t].append(a)
for t,a in sorted(hit.items()): print('%08X %-40s %s: eax read after the call at %s'%(t,V[t][0],V[t][1].replace('\\','/'),' '.join('%X'%x for x in a[:6])))
print('--- in a vtable or taken by address, and eax holds a pointer (argument, this) at the return')
for v,(n,f) in sorted(V.items()):
    if v in hit or v not in D['taken'] or v not in T: continue
    g=C.func(v); o=sorted(g.ins); bad=0; rets=0
    for k,a in enumerate(o):
        if not g.ins[a].mnemonic.startswith('ret'): continue
        rets+=1; j=k-1
        while j>=0 and not(S.usedef(g.ins[o[j]])[1]&1): j-=1
        if j>=0:
            i=g.ins[o[j]]
            if i.mnemonic=='mov' and (i.op_str in('eax, ecx','eax, esi','eax, edi','eax, ebx') or 'esp' in i.op_str or 'ebp' in i.op_str): bad+=1
    if bad and bad==rets: print('%08X %-40s %s'%(v,n,f.replace('\\','/')))
