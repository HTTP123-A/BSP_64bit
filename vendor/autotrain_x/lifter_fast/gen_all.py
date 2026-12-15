# gen_all.py <out>: translate the WHOLE exe (obj/bsp_guest.exe: .text + our patch sections) into C++ for x64. Input: name lists, eh/resume.tsv, eh/entries.tsv.
# Files are fixed address ranges (lifter/buckets.txt) and are written only when they changed, so a small change compiles little.
import sys,os,re,struct,collections,multiprocessing as mp,bisect
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H)
import cfg as C,uidis as U,x32lift as L,x32insn as I,insn2 as N2
FAST=os.environ.get('EXACT')!='1'     # EXACT=1: the exact translation of everything, as lifter/ makes it
WHY={}
T0,T1=0x401000,0xCE2137; PER=150; NP=int(os.environ.get('NP','6')); SETJMP=0xC034F4
HOST=set(int(l.split()[0],16) for l in open(H+'/host_vas.txt') if l.strip())
def tsv(n): p=H+'/../eh/'+n; return [l.split('#')[0].rstrip() for l in open(p) if l.split('#')[0].strip()] if os.path.exists(p) else []
for l in tsv('resume.tsv'):
    a,b=l.split('\t')[:2]; C.ROOTS[int(a,16)]=sorted(int(x,16) for x in b.split(';'))
BYEBP={x:v for v,r in C.ROOTS.items() for x in r}
ENTRY={int(l.split()[0],16) for l in tsv('entries.tsv')+tsv('../patches/entries.tsv')}
_insn=L.insn
def insn(i,live):
    if 'movs' in i.mnemonic or i.mnemonic.split()[-1][:4]=='stos':   # direction flag
        try: return N2.more(i,live)
        except I.Unsupported: pass
    try: return _insn(i,live)
    except I.Unsupported: pass
    try: return N2.more(i,live)
    except I.Unsupported: return 'SV_ x32::trap(c, 0x%08Xu); LD_'%i.address
L.insn=insn
def scan(v):
    f=C.func(v); c=set(); p=set()
    for i in f.ins.values():
        if i.mnemonic=='call' and i.operands[0].type==2: c.add(i.operands[0].imm&0xffffffff)
        elif i.mnemonic in('push','mov') and i.operands[-1].type==2:
            t=i.operands[-1].imm&0xffffffff
            if U.code(t): p.add(t)
    return set(f.ins),c,p|set(x for x in f.tails if U.code(x)),len(f.bad)
def extra(pool):
    """code the name lists do not know: direct call targets, and pointers (data / pushed) to code no known function contains"""
    b=U.b; data=set(); crt=set()
    for v in range(0xCE3000,0xE18000,4):
        if U.off(v) is None: continue
        t=struct.unpack_from('<I',b,U.off(v))[0]
        if T0<=t<T1: data.add(t)
    for q in range(U.off(T0),U.off(T1)-4):   # CRT assembler is not 16-byte aligned
        if b[q+3]==0 and 0xBF<=b[q+2]<0xC5:
            t=struct.unpack_from('<I',b,q)[0]
            if 0xBF6000<=t<0xC4B000: crt.add(t)
    crt|={t for t in data if 0xBF6000<=t<0xC4B000}
    def start(t): p=U.off(t); return b[p] not in(0xcc,0x90,0) and (b[p-1] in(0xcc,0x90,0xc3) or b[p-3]==0xc2 or b[p-5]==0xe9)
    todo=sorted(v for v in U.STARTS if U.code(v)); reach=set(); X=set(); why=collections.Counter(); known=set(todo); calls=set()
    for rnd in range(7):
        push=set()
        for v,(ins,c,p,bad) in zip(todo,pool.map(scan,todo,64)):
            if bad and v in X and v not in calls: known.discard(v); X.discard(v); continue   # data that looked like code
            reach|=ins; calls|=c; push|=p
        new={t for t in calls if t not in known and U.code(t)}; why['call target']+=len(new)
        n2={t for t in (data|push|crt) if t not in reach and t not in known and t not in new and (t%16==0 or t in crt or t>T1) and start(t)}; why['pointer to code no function contains']+=len(n2)
        new|=n2
        if not new: break
        X|=new; known|=new; todo=sorted(new)
    print('not in the name lists:',dict(why),'kept',len(X),flush=True); return X
def lift1(v):
    try:
        f=C.func(v)
        if f.bad and len(f.ins)<2: return v,None,0,[]
        sj=[a+i.size for a,i in f.ins.items() if i.mnemonic=='call' and i.op_str=='0x%x'%SETJMP]
        own=C.ROOTS.get(v,[]); C.ROOTS[v]=sorted(set(own+sj)); f=C.func(v)
        for x in f.bad: f.ins.pop(x,None)
        f.bad=[]; f.npop={}; f.retf=set(); L.successors(f)
        sv,an=C.func,L.analyse
        C.func=lambda x,*k:f; L.analyse=lambda g:None
        try: r=L.lift(v,ALL)
        finally: C.func=sv; L.analyse=an
        if FAST:
            import fast as FA
            try:
                if len(f.ins)>6000: raise FA.No('size')
                if FA.SUM is None: FA.load()
                t=FA.lift(v,f,f.live,f.rows,f.gotos,None); t=re.sub(r'\b(FGO\(0x\w+), f_',r'\1, s_',t)
                if re.search(r'\n\s*(?:\S.* )?(?:ds|es|fs|gs|ss|cs) = ',t): raise FA.No('segment register')
                return v,t,len(f.ins),[]
            except FA.No as e: WHY[v]=str(e)
        t=re.sub(r'\s+// .*','',r.txt); t='void f_%08X(Cpu& c) {'%v+t.split('{',1)[1]
        t=re.sub(r' X32_TICK\(0x\w+\);','',t); t=re.sub(r'(L_\w{8}:)\n    ;\n',r'\1;\n',t)
        t=re.sub(r'(L_\w{8}:)\n',r'\1;\n',t); t=re.sub(r'\n    (?:ds|es|fs|gs|ss|cs) = .*','\n    trap(c, 0x%08Xu);'%v,t)   # segment registers: only in data decoded as code
        t=re.sub(r'\b(CALLF|TAILF)\((0x\w+), f_',r'\1(\2, s_',t)   # every call goes through the function's slot: clean C++ can replace it
        land=C.ROOTS[v]
        if land:
            for n in land:
                if 'L_%08X:'%n not in t: return v,'ERR landing %08X not in the function'%n,0,[]
            t=t.replace('void f_%08X(Cpu& c) {\n    REGS_'%v,'static void b_%08X(Cpu& c, u32 resume_) {\n    REGS_\n    switch (resume_) { %s }'%(v,' '.join('case 0x%08Xu: goto L_%08X;'%(n,n) for n in land)))
            t+='void f_%08X(Cpu& c) { x32::run_resume(c, 0x%08Xu, b_%08X); }\n'%(v,v,v)
        if len(f.ins)>6000 or v in(0xA335D0,0xC44780): t='#pragma optimize("", off)\n'+t+'#pragma optimize("", on)\n'   # the optimizer needs > 10 minutes there
        return v,t,len(f.ins),[(n,v,int(n in BYEBP)) for n in land]
    except Exception as e:
        if os.environ.get("TB"): raise
        return v,"ERR "+repr(e),0,[]
def FAST_KEEP(v): return v in ENTRY or 0xBF6000<=v<0xC4B000
def init(x):
    global ALL
    for t in x: U.NAMES.setdefault(t,'extra_%08X'%t)
    U.STARTS[:]=sorted(U.NAMES); ALL=set(v for v in U.STARTS if U.code(v))
def put(p,t):
    if not os.path.exists(p) or open(p,newline='').read()!=t: open(p,'w',newline='\n').write(t); return 1
    return 0
if __name__=='__main__':
    OUT=sys.argv[1]; os.makedirs(OUT,exist_ok=True); seed=set(ENTRY)
    for l in open(U.MOD+'/migrate/bsp_names.tsv',encoding='utf-8',errors='replace'): seed.add(int(l.split('\t')[0],16))
    seed.add(0x400000+struct.unpack_from('<I',U.b,struct.unpack_from('<I',U.b,60)[0]+40)[0])   # entry point of the program
    for v in range(0xCE2700,0xCE3800,4): seed.add(struct.unpack_from("<I",U.b,U.off(v))[0])   # start-up tables of the CRT (_initterm)
    seed={v for v in seed if U.code(v)}; init(seed)
    with mp.Pool(NP,init,(seed,)) as p: x=seed|extra(p)
    init(x); V=sorted(ALL-HOST)
    with mp.Pool(NP,init,(x,)) as p: R=p.map(lift1,V,64)
    bad=[(hex(r[0]),r[1]) for r in R if not r[1] or r[1].startswith('ERR')]; R=[r for r in R if r[1] and not r[1].startswith('ERR')]
    B=H+'/buckets.txt'
    if not os.path.exists(B): open(B,'w').write('\n'.join('%08X'%R[k][0] for k in range(0,len(R),PER)))
    bk=[int(l,16) for l in open(B)]; bk[0]=0; F=collections.defaultdict(list)
    for r in R: F[bisect.bisect_right(bk,r[0])-1].append(r)
    ALIAS={}
    if FAST:      # equal bodies (but for their own addresses) become one; functions nothing reaches (fn_tools/strip) only a trap that names them
        import pickle
        dead=pickle.load(open(H+'/../../fn_tools/strip/dead.pkl','rb'))['dead'] if os.environ.get('STRIP')=='1' and os.path.exists(H+'/../../fn_tools/strip/dead.pkl') else set()      # STRIP=1 only: a function thought dead that runs after all would stop the game
        dead={v for v in dead if not FAST_KEEP(v)}; R2=[]; cut=0
        for r in R:
            if r[0] in dead and not r[3]: cut+=1; R2.append((r[0],'void f_%08X(Cpu& c) { trap(c, 0x%08Xu); }\n'%(r[0],r[0]),0,[])); continue
            R2.append(r)
        seen={}
        for r in R2:
            if r[3] or r[0] in dead: continue
            k=re.sub(r'L_[0-9A-F]{8}',lambda m,d={}:m[0],r[1]); lab={}; k=re.sub(r'\bL_[0-9A-F]{8}\b',lambda m:'L%d'%lab.setdefault(m[0],len(lab)),r[1]); k=k.replace('f_%08X('%r[0],'f_('); k=re.sub(r'm32\(esp\) = 0x[0-9A-F]{8}u; c\.esp','m32(esp) = SITE; c.esp',k)
            if k in seen: ALIAS[r[0]]=seen[k]
            else: seen[k]=r[0]
        R=[r for r in R2 if r[0] not in ALIAS]; F=collections.defaultdict(list)
        for r in R: F[bisect.bisect_right(bk,r[0])-1].append(r)
        print('left out as never reached',cut,'equal to another function',len(ALIAS))
    n=0; have={r[0] for r in R}|HOST|set(ALIAS); miss=set()
    for k,q in F.items():
        t=''.join(r[1] for r in q); use=sorted(set(re.findall(r'\bs_(\w{8})\b',t))); miss|={int(u,16) for u in use}-have
        n+=put('%s/g_%03d.cpp'%(OUT,k),'#include "x32fast.h"\nnamespace x32 {\n'+''.join('extern Fn s_%s;\n'%u for u in use)+t+'}\n')
    T=sorted(have|miss); land=sorted(x for r in R for x in r[3])
    n+=put(OUT+'/g_table.cpp','#include "x32lift.h"\nnamespace x32 {\n'+''.join('void f_%08X(Cpu&);\n'%v for v in T if v not in ALIAS)+''.join('#define f_%08X f_%08X\n'%x for x in sorted(ALIAS.items()))+''.join('void f_%08X(Cpu& c) { trap(c, 0x%08Xu); }\n'%(v,v) for v in sorted(miss))
        +''.join('Fn s_%08X = f_%08X;\n'%(v,v) for v in T)+'extern const Entry exe_table[] = {\n'+''.join('{0x%08Xu, f_%08X, &s_%08X},\n'%(v,v,v) for v in T)+'};\nextern const u32 exe_table_n = %d;\n'%len(T)
        +'extern const Landing landing_table[] = {\n'+''.join('{0x%08Xu, 0x%08Xu, %d},\n'%x for x in land)+'{0xFFFFFFFFu, 0, 0}};\nextern const u32 landing_table_n = %d;\n}\n'%len(land))
    import hashlib; put(H+'/../game_core/image.txt' if OUT.endswith('game_core/gen') else OUT+'/image.txt',hashlib.md5(U.b).hexdigest().upper()+'\n')
    tr=[t for r in R for t in re.findall(r'SV_ x32::trap\(c, (0x\w+)',r[1])]
    print('functions',len(R),'failed',len(bad),bad[:12],'\ninsns',sum(r[2] for r in R),'landing points',len(land),'functions without a body',[hex(m) for m in sorted(miss)][:20],'\ntraps',len(tr),tr[:60],'\nfiles',len(F),'changed',n,'MB %.0f'%(sum(len(r[1]) for r in R)/1e6))
