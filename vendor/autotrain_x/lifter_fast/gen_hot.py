# gen_hot.py LIST [set=game_fast2] [out=game_hot] : the hot functions (LIST: first column = address) once more, in few files of their own, for /O2, whole-program and profile guided compiling (build_hot.py).
#   Names: h_XXXXXXXX = the hot copy, f_ = the one in the set. The slots s_ and the address table point to h_ (g_table.cpp is copied with the names changed).
#   A call of a function no host source names (nobody can have replaced it) goes directly to h_ / f_, so that the compiler can put it in line; all others go through the slot as before.
import sys,os,re,glob
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H); os.chdir(H+'/..')
import gen_all as G,uidis as U
A=dict(x.split('=',1) for x in sys.argv[2:]); SET=A.get('set','game_fast2'); OUT=A.get('out','game_hot')+'/gen'; PER=int(A.get('per','400'))
def named():
    s=set()
    for d in('boot','imports','eh','patches','runtime','d3d9','clean'):
        for r,ds,fs in os.walk(d):
            ds[:]=[x for x in ds if x not in('obj','t') and not x.startswith('.')]
            for f in fs:
                if r=='eh' and f=='entries.tsv': continue      # exception entries of nearly every function, nobody replaces by that list
                if f.endswith(('.cpp','.h','.inc','.c','.hpp','.tsv','.asm','.hxx')): s|={int(x,16) for x in re.findall(r'(?<![0-9A-Za-z])(?:0x|f_|s_|h_)?0{0,2}([4-9A-Ca-c][0-9A-Fa-f]{5})(?![0-9A-Fa-f])',open(r+'/'+f,errors='replace').read())}
    return s
def bodies(want):
    R={}
    for f in sorted(glob.glob(SET+'/gen/g_*.cpp')):
        if 'g_table' in f: continue
        t=open(f).read()
        for m in re.finditer(r'(?:^#pragma optimize\("", off\)\n)?^void f_(\w{8})\(Cpu& c\) \{\n.*?^\}\n',t,re.M|re.S):
            v=int(m[1],16)
            if v in want and not m[0].startswith('#pragma') and 'run_resume' not in m[0]: R[v]=m[0]
    return R
if __name__=='__main__':
    os.makedirs(OUT,exist_ok=True); T=open(SET+'/gen/g_table.cpp').read(); al={int(a,16):int(b,16) for a,b in re.findall(r'^#define f_(\w{8}) f_(\w{8})$',T,re.M)}; have={int(x,16) for x in re.findall(r'^Fn s_(\w{8}) =',T,re.M)}
    W=list(dict.fromkeys(int(l.split()[0],16) for l in open(sys.argv[1]) if l.strip() and l[0]!='#')); W=list(dict.fromkeys(al.get(v,v) for v in W)); R=bodies(set(W)); W=[v for v in W if v in R]; hot=set(W); N=named(); print('asked',len(W),'found',len(R),'functions named by host code',len(N&have))
    d=[0,0,0]
    def call(m):
        v=int(m[1],16); k=al.get(v,v)
        if v in N or v not in have: d[0]+=1; return m[0]
        if k in hot: d[1]+=1; return 'h_%08X(c)'%k
        d[2]+=1; return 'f_%08X(c)'%k
    F=[W[k:k+PER] for k in range(0,len(W),PER)]
    for old in glob.glob(OUT+'/h_*.cpp'):
        if int(re.search(r'h_(\d+)',os.path.basename(old))[1])>=len(F): os.remove(old)
    for n,q in enumerate(F):
        b=''.join(re.sub(r'FGO\(0x(\w{8})u, s_\w{8}\)',call,R[v]).replace('void f_%08X('%v,'void h_%08X('%v,1) for v in q)
        G.put('%s/h_%03d.cpp'%(OUT,n),'#include "x32fast.h"\nnamespace x32 {\n'+''.join('extern Fn s_%s;\n'%x for x in sorted(set(re.findall(r'\bs_(\w{8})\b',b))))+''.join('void %s(Cpu&);\n'%x for x in sorted(set(re.findall(r'\b[fh]_\w{8}\b',b))))+b+'}\n')
    t=T
    for v in W: t=t.replace('void f_%08X(Cpu&);\n'%v,'void f_%08X(Cpu&); void h_%08X(Cpu&);\n#define f_%08X h_%08X\n'%(v,v,v,v),1)
    G.put(OUT+'/g_table.cpp',t); print('files',len(F),'calls through the slot %d, straight to a hot one %d, straight to another %d'%tuple(d))
