# makes cov_fns.cpp + harness_cov.cpp in the worktree's tests/writer (not in git); cov.py read FILES: sides reached for each function
import sys,re,glob,os
sys.path.insert(0,r'C:/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad/rnd'); import cov_core as K
W=r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\render64\clean'
V={}
for f in glob.glob(W+r'\own\render\*.cpp')+glob.glob(W+r'\own\ocean\*.cpp'):
    for m in re.finditer(r'\{0x([0-9A-F]{6,8}), "(\w+)", "(\w+)"',open(f,encoding='utf8').read()): V[int(m[1],16)]=(m[2],m[3])
D=K.index()
S=K.sources(list(V))
pre='#include "../../../../fn_ora/rt/x32lift.h"\n#include <cstdio>\n#include <cstdlib>\n'
X=open(r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\fn_tools\ora\rt\x32lift.h',encoding='utf8').read().replace('\r','')
for l in X[X.index('#define R(v)'):].split('\n'):
    m=re.match(r'#define (\w+)',l)
    if m: pre+='#undef %s\n%s\n'%(m[1],l)
body=''.join(re.sub(r'#include "x32lift.h"\n','',t) for n,t in S.items() if n!='cov/table.cpp')
tab=S['cov/table.cpp'].replace('#include "x32lift.h"\n','')
def flat(b):
    out=[];seen=set()
    for l in b.split('\n'):
        if l.startswith(('static inline bool cov_','extern unsigned char cov_now')) :
            if l in seen: continue
            seen.add(l)
        out.append(l)
    return '\n'.join(out)
hook='''namespace x32 { Fn core_fn(u32 va); Fn covered_fn(u32 va) { for (const Cov* c = cov_table; c->va; ++c) if (c->va == va) return c->fn; return core_fn(va); }
static struct Tell { ~Tell() { const char* f = std::getenv("COV"); if (!f) return; FILE* o = std::fopen(f, "w"); for (const Cov* c = cov_table; c->va; ++c) { std::fprintf(o, "%08X ", c->va); for (int i = 0; i < 2 * c->n; ++i) std::fputc('0' + cov_now[2 * c->first + i], o); std::fputc('\\n', o); } std::fclose(o); } } tell_; }
'''
if sys.argv[1]=='make':
    open(W+r'\tests\writer\cov_fns.cpp','w',newline='\n').write(pre+flat(body)+tab+hook)
    h=open(W+r'\tests\writer\harness.cpp',encoding='utf8').read().replace('\r','')
    assert h.count('x32::core_fn')==2
    h=h.replace('x32::core_fn','x32::covered_fn').replace('bool set_fn(','Fn covered_fn(u32 va);\nbool set_fn(',1)
    open(W+r'\tests\writer\harness_cov.cpp','w',newline='\n').write(h); print(len(V),'rows',len([v for v in V if v in D]),'with code; missing',['%X'%v for v in V if v not in D])
else:
    hit={}
    for l in sys.stdin:
        m=re.match(r'([0-9A-F]{8}) ?([01]*)$',l.strip())
        if m:
            v=int(m[1],16); o=hit.get(v,'0'*len(m[2])); hit[v]=''.join('1' if '1' in x else '0' for x in zip(o,m[2]))
    T={}; N={}
    TAKES='00BF681B 00B73B60 00B74EB0 00B85EE0 00B3F2A0 '.split()+re.findall(r'kTake\w* = 0x([0-9A-F]+)',open(W+r'\own\render\render_calls.h').read())
    TAKES={x.zfill(8) for x in TAKES}; AUTO=0
    for v in hit:                                   # sides that need the allocator to fail, or the address of a place in a list to be 0
        f,o,z=D[v]; fh=open(K.GEN+'/'+f,'rb'); fh.seek(o); L=[]; n=0
        X=fh.read(z).decode('latin1').replace('\r','').split('\n'); B='s_00BF6713'         # the check of a vector of the C++ library: its call ends the program
        def ends(i):
            for l in X[i:i+12]:
                if B in l: return True
                if re.search(r'\bgoto\b|return',l): return False
            return False
        P={m[1]:i for i,l in enumerate(X) for m in [re.match(r'(L_\w+):',l)] if m}; k=0
        for i,l in enumerate(X):
            m=re.search(r'\bif \((.*)\) goto (\w+)',l)
            if m:
                if ends(P.get(m[2],len(X))): N.setdefault(v,set()).add('%dt'%k); AUTO+=1
                if ends(i+1): N.setdefault(v,set()).add('%df'%k); AUTO+=1
                k+=1
        for l in X:
            m=re.search(r'\bif \((.*)\) goto',l)
            if m:
                w=' '.join(L)
                if m[1]=='!lt' and re.search(r'lt = \(s32\)\w+ < 0; \}.*FPUSH\(\(double\)\(s32\)m32\([^)]*\)\);(?: [^;{}]*;){0,3} *$',w): N.setdefault(v,set()).add('%df'%n); AUTO+=1      # a number without sign from 2^31 on
                q=re.search(r'm32\(esp\) = 0x1u; (?:.{0,160}?)m32\(esp\) = (0x[1-9a-f]\w*)u;(?:.{0,260}?)CALLF\(0x\w+, s_0041DD40, 0x0041DD40u, 0, 0\);(.*)$',w)
                if q and m[1]=='zf' and 'CALL' not in q[2]: N.setdefault(v,set()).add('%dt'%n); AUTO+=1       # a string of fixed, not empty text
                r=re.search(r'\{ u32 (?:r_ = \(u32\)\((\w+)\)|a_ = \(u32\)\((\w+)\), b_ = \(u32\)\((e[a-z][a-z])\)); zf',w)
                if m[1] in('zf','!zf') and r:
                    g=r[1] or r[2]; before=w[:r.start()]
                    c=re.findall(r'CALLF\(0x\w+, s_(\w+)',before); p=re.search(r'\b%s = e\w\w \+ e\w\w\*(4|8)u; *$|\b%s = e\w\w \+ e\w\w;(?: ecx = [^;]*;)? *$'%(g,g),before.replace('esp = esp + 0x4u;',''))
                    if (g=='eax' and c and c[-1] in TAKES) or p: N.setdefault(v,set()).add('%d%s'%(n,'t' if m[1]=='zf' else 'f')); AUTO+=1
                n+=1; L=[]
            elif re.match(r'L_\w+:',l): L=[]
            else: L.append(l.strip())
    for l in open(W+r'\tests\writer\branches_never.tsv',encoding='utf8'):
        a=l.split('\t'); N.setdefault(int(a[0],16),set()).update(a[1].split())
    for v in N:
        if v in hit: N[v]-={'%d%s'%(i//2,'ft'[i%2]) for i,c in enumerate(hit[v]) if c=='1'} if v==0xB4C700 else set()
    for v,h in sorted(hit.items(),key=lambda x:(V[x[0]][0],x[0])):
        bad=[x for i,c in enumerate(h) if c=='1' for x in ['%d%s'%(i//2,'ft'[i%2])] if x in N.get(v,())]; bad and print("REACHED, not never:",hex(v),bad,file=sys.stderr); n=len(h)-len(N.get(v,()));k=h.count('1');p=100*k//n if n else 100; T.setdefault(V[v][0],[]).append(p)
        print('%-22s %08X %-28s %4d/%-4d %3d%%%s'%(*[V[v][0],v,V[v][1]],k,n,p,'' if p>=80 else '  LOW '+' '.join('%d%s'%(i//2,'ft'[i%2]) for i,c in enumerate(h) if c=='0' and '%d%s'%(i//2,'ft'[i%2]) not in N.get(v,()))[:0 if p>=80 else 160]))
    print({s:'%d of %d'%(sum(p>=80 for p in a),len(a)) for s,a in T.items()})
