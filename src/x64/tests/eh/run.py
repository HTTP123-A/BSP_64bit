# run.py [variant ...] [rounds=N]: builds tests/eh/t32.cpp as a native 32-bit program and as translated x64 code, runs both, compares the text. Variants = compiler flags (see VAR).
import sys,os,subprocess,struct,re,glob,difflib,shutil
H=os.path.dirname(os.path.abspath(__file__)).replace('\\','/'); R=os.path.abspath(H+'/../..').replace('\\','/'); os.chdir(R); W='obj/eh'; sys.stdout.reconfigure(line_buffering=True); os.makedirs(W,exist_ok=True); sys.dont_write_bytecode=True
def env(a): return dict(l.rstrip('\n').split('=',1) for l in open('proto/env%s.txt'%a,errors='replace') if '=' in l)
E={a:env(a) for a in('32','64')}
def tool(a,n): return next(p+'\\'+n for p in E[a][next(x for x in E[a] if x.upper()=='PATH')].split(';') if os.path.exists(p+'\\'+n))
def sh(a,*c,ok=(0,)):
    r=subprocess.run([tool(a,c[0])]+list(c[1:]),env=E[a],capture_output=True,creationflags=0x08000040); o=(r.stdout+r.stderr).decode('mbcs','replace')
    if r.returncode not in ok: print(' '.join(c)[:300]); print(o[-3500:]); sys.exit(1)
    return o
REAL=lambda v:v.startswith('real')
VAR={'real':['/O2','/GS-','/arch:IA32'],'realgs':['/O2','/GS','/arch:IA32'],'o2':['/O2','/GS-'],'od':['/Od','/GS-'],'gs':['/O2','/GS'],'o1':['/O1','/GS'],'ebx':['/O2','/GS-','/Oy','/arch:IA32']}
BASE=0x10B0000; IMG='C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe'
def build32(v):
    d='%s/%s'%(W,v); os.makedirs(d,exist_ok=True); F=VAR[v]+['/nologo','/c','/W3','/EHsc','/Zi','/std:c++17','/GR','/permissive-','/Zc:threadSafeInit-','/Fd'+d+'/t.pdb']; T='tests/eh/r32.cpp' if REAL(v) else 'tests/eh/t32.cpp'; F+=['/Itests/eh']
    if REAL(v):
        sh('32','cl.exe',*F,'/MT','tests/eh/host32.cpp','/Fo'+d+'/n.obj'); sh('32','ml.exe','/nologo','/c','/coff','/Fo'+d+'/space.obj','tests/eh/space32.asm')
        sh('32','link.exe','/nologo',d+'/n.obj',d+'/space.obj','/OUT:'+d+'/native.exe','kernel32.lib','/SAFESEH:NO','/BASE:0x3F0000','/FIXED','/NXCOMPAT:NO','/STACK:0x400000')
    if not REAL(v): sh('32','cl.exe',*F,'/DNATIVE','/MT',T,'/Fo'+d+'/n.obj'); sh('32','link.exe','/nologo',d+'/n.obj','/OUT:'+d+'/native.exe','kernel32.lib','/SAFESEH:NO')
    sh('32','ml.exe','/nologo','/c','/coff','/Fo'+d+'/crt.obj','tests/eh/crt.asm'); sh('32','cl.exe',*F,'/Zl',T,'/Fo'+d+'/g.obj')
    sh('32','link.exe','/nologo',d+'/g.obj',d+'/crt.obj','/OUT:'+d+'/g.exe','/BASE:0x%X'%BASE,'/FIXED','/ENTRY:entry','/NODEFAULTLIB','/SAFESEH:NO','/MAP:'+d+'/g.map','/SUBSYSTEM:CONSOLE','/INCLUDE:__tls_used','/OPT:REF','/OPT:NOICF','/ALIGN:4096')
    # LINK adds the image base to a call of an absolute symbol: take it off again
    g=bytearray(open(d+'/g.exe','rb').read()); pt=struct.unpack_from('<I',g,60)[0]; o=pt+24+struct.unpack_from('<H',g,pt+20)[0]; vs,va,rs,ra=struct.unpack_from('<IIII',g,o+8); n=0
    S={int(x,16) for x in re.findall(r', 0([0-9A-F]{6,7})h',open('tests/eh/crt.asm').read())}
    for q in range(ra,ra+min(vs,rs)-4):
        if g[q] in(0xE8,0xE9):
            x=struct.unpack_from('<i',g,q+1)[0]
            if BASE+va+q-ra+5+x-BASE in S: struct.pack_into('<i',g,q+1,x-BASE); n+=1
    open(d+'/g.exe','wb').write(g); print('calls into the CRT of the exe:',n); return d
def merge(d):
    """test image -> into the resource range of a copy of the game exe, its TLS directory into the header"""
    g=bytearray(open(IMG,'rb').read()); t=open(d+'/g.exe','rb').read(); u=lambda b,o:struct.unpack_from('<I',b,o)[0]; pe=u(g,60); pt=u(t,60)
    def secs(b,p): o=p+24+struct.unpack_from('<H',b,p+20)[0]; return [struct.unpack_from('<IIII',b,o+40*i+8) for i in range(struct.unpack_from('<H',b,p+6)[0])]
    rs=next(s for s in secs(g,pe) if s[1]==0xCA0000); base=BASE-0x400000; end=0
    g[rs[3]+base-rs[1]:rs[3]+rs[2]]=bytes(rs[2]-(base-rs[1])); code=None
    for vs,va,n,ra in secs(t,pt):
        q=rs[3]+base-rs[1]+va; assert base+va+max(vs,n)<=rs[1]+rs[2],'test image too large'; g[q:q+min(n,vs)]=t[ra:ra+min(n,vs)]; code=code or (BASE+va,BASE+va+vs)
    tls=u(t,pt+24+96+72); struct.pack_into('<II',g,pe+24+96+72,tls+base if tls else 0,24 if tls else 0)
    i=next(i for i,s in enumerate(secs(g,pe)) if s[1]==0xCA0000); struct.pack_into('<I',g,pe+24+struct.unpack_from('<H',g,pe+20)[0]+40*i+36,0x60000020)      # code: __except_handler3 checks the section of every handler
    open(d+'/image.bin','wb').write(g)
    M=open(d+'/g.map',errors='replace').read(); st={int(m[1],16) for m in re.finditer(r'^ 0001:\w{8}\s+\S+\s+(\w{8}) f',M,re.M)}; entry=int(re.search(r'\s_entry\s+(\w{8})',M)[1],16)
    for m in re.finditer(r'^ 0001:(\w{8})\s+\S+\s+(\w{8})\s',M,re.M): st.add(int(m[2],16)) if code[0]<=int(m[2],16)<code[1] else None
    for q in range(code[0],code[1]-5):                                                       # local functions the map does not name
        o=rs[3]+q-0x400000-rs[1]
        if g[o]==0xE8: x=(q+5+struct.unpack_from('<i',g,o+1)[0]); st.add(x) if code[0]<=x<code[1] else None
    open(d+'/starts.txt','w').write(''.join('%08X\n'%s for s in sorted(st))); return code,entry
GAME={0x4089E0,0x56B0F0,0x991000,0x991A90,0x43D110}     # game functions of r32.cpp: they and all they call directly are translated too
def tables(U,ENTRY,start):
    u=lambda v:struct.unpack_from('<I',U.b,U.off(v))[0] if U.off(v) else 0; ro=lambda v:0xCE2000<=v<0xE18000
    def more(v,txt):
        """code a function of the exe reaches through tables: funclets behind its handler stub, vtables and ThrowInfo it names"""
        out=[]; m=re.match(rb'\xb8(....)\xe9',U.b[U.off(v):U.off(v)+6],re.S)
        if m:
            f=struct.unpack('<I',m[1])[0]
            if u(f)&~7==0x19930520:
                out+=[u(u(f+8)+8*k+4) for k in range(u(f+4))]; tr=u(f+16)
                for k in range(u(f+12)): out+=[u(u(tr+20*k+16)+16*j+12) for j in range(u(tr+20*k+12))]
        for x in {int(x,16) for x in re.findall(r'\b0x0{0,2}(\w{6})u\b',txt)}:
            if x in ENTRY and re.match(rb'.{0,40}?\xb8....\xe9',U.b[U.off(x):U.off(x)+48],re.S): out.append(x)
            if ro(x):
                k=0 if x in(0xD6923C,0xD1D46C,0xD1D474,0xD69390) else 99            # vtables of bad_alloc, runtime_error, ios_base::failure, exception
                while k<8: start.add(u(x+k)); out.append(u(x+k)); k+=4
                a=u(x+12)
                if ro(a) and 0<u(a)<9: out+=[u(x+4)]+[u(c+24) for c in [u(a+4+4*k) for k in range(u(a))] if ro(c)]
        return [x for x in out if 0x401000<=x<0xCE2137 and (x in start or x in ENTRY)]
    return more
def lift(d,code,real):
    o=subprocess.run([sys.executable,'-B','eh/gen_resume.py',d+'/g.exe',d,d+'/starts.txt'],capture_output=True,text=True); print(o.stdout[-900:],o.stderr[-800:])
    if 'PROBLEMS 0' not in o.stdout: print('!! see above')
    sys.path.insert(0,R+'/lifter'); import gen_all as G, cfg as C, uidis as U
    U.b=open(d+'/image.bin','rb').read(); U.CODE=U.CODE+(code,); inCRT=lambda v:0xBF6000<=v<0xC4B000
    st={int(x,16) for x in open(d+'/starts.txt')}; ent={int(x,16) for x in open(d+'/entries.tsv')}; G.BYEBP.clear()
    for l in [*open('eh/resume.tsv'),*open(d+'/resume.tsv')]:
        a,b,k=l.split(); b=[int(x,16) for x in b.split(';')]; C.ROOTS[int(a,16)]=sorted(b); G.BYEBP.update({x:1 for x,y in zip(b,k) if y=='E'})      # catch landings by esp: also right for a try inside a catch block
    seed=set(G.ENTRY); LAND={x for r in C.ROOTS.values() for x in r}
    for l in open(U.MOD+'/migrate/bsp_names.tsv',encoding='utf-8',errors='replace'): seed.add(int(l.split('\t')[0],16))
    seed={v for v in seed if U.code(v)}|st|ent|{0xC119BF,0xC053DC}; G.init(seed)
    if real: seed|=GAME; G.init(seed)
    todo=sorted((GAME if real else set())|st|ent|{v for v in G.ENTRY if inCRT(v)}|{0xC119BF,0xC053DC,0xBFB8F0,0xC07C90,0xBF6BAF,0xBFB9EE,0xC0DC9A,0xC16784,0xC0DC54,0xC07A75,0xBF6F8A}); res={}; land=[]; stubs=set()
    gok=set(GAME) if real else set(); more=tables(U,G.ENTRY,seed)
    while todo:
        v=todo.pop()
        if v in res or v in stubs or v in G.HOST: continue
        if not(inCRT(v) or code[0]<=v<code[1] or v in gok): stubs.add(v); continue                        # the test needs only the CRT of the exe
        U.NAMES.setdefault(v,'x'); r=G.lift1(v)
        if not r[1] or r[1].startswith('ERR'): print('no body',hex(v),r[1]); stubs.add(v); continue
        res[v]=r[1]; land+=r[3]; n=[int(x,16) for x in re.findall(r'\bs_(\w{8})\b',r[1])]+[int(x,16) for x in re.findall(r'(?:CALLD|TAILD)\(0x\w+, 0x(\w{8})u',r[1])]; todo+=n
        if real:
            m=more(v,r[1]); todo+=m; gok|=set(m)
            if v in gok: gok|=set(n)
        new=[x for x in n if x not in G.ALL]; G.ALL.update(new)
        for x in re.findall(r'\b0x0{0,2}(\w{6})u\b',r[1]):                                       # addresses taken: callbacks, vtables of the CRT
            x=int(x,16)
            if inCRT(x) and x not in LAND and (x in seed or U.b[U.off(x)-1] in(0xCC,0xC3) or U.b[U.off(x)-3]==0xC2): U.NAMES.setdefault(x,'x'); todo.append(x)
    # pointers in the data of the test image
    missing={int(x,16) for t in res.values() for x in re.findall(r'CALLD\(0x\w+, 0x(\w{8})u',t)}; more=sorted(x for x in missing if x not in res and x not in stubs and x not in G.HOST)
    if more: print('direct calls without a slot',['%X'%x for x in more][:20])
    assert len(res)<2500,'too many functions: %d'%len(res)
    T=sorted(set(res)|stubs|G.HOST); P=d+'/gen'; os.makedirs(P,exist_ok=True); K=sorted(res); N=150; done=set()
    def put(f,s):
        done.add(f.replace('\\','/'))
        if not os.path.exists(f) or open(f).read()!=s: open(f,'w').write(s)
    for k in range(0,len(K),N):
        t=''.join(res[v] for v in K[k:k+N]); use=sorted(set(re.findall(r'\bs_(\w{8})\b',t))); put('%s/g_%02d.cpp'%(P,k//N),'#include "x32lift.h"\nnamespace x32 {\n'+''.join('extern Fn s_%s;\n'%u for u in use)+t+'}\n')
    put(P+'/g_table.cpp','#include "x32lift.h"\nnamespace x32 {\n'+''.join('void f_%08X(Cpu&);\n'%v for v in T)+''.join('void f_%08X(Cpu& c) { trap(c, 0x%08Xu); }\n'%(v,v) for v in sorted(stubs))+''.join('Fn s_%08X = f_%08X;\n'%(v,v) for v in T)
        +'extern const Entry exe_table[] = {\n'+''.join('{0x%08Xu, f_%08X, &s_%08X},\n'%(v,v,v) for v in T)+'};\nextern const u32 exe_table_n = %d;\nextern const Landing landing_table[] = {\n'%len(T)+''.join('{0x%08Xu, 0x%08Xu, %d},\n'%x for x in sorted(land))+'{0xFFFFFFFFu, 0, 0}};\nextern const u32 landing_table_n = %d;\n}\n'%len(land))
    for f in glob.glob(P+'/*.cpp'): os.remove(f) if f.replace('\\','/') not in done else None
    print('translated',len(res),'landings',len(land),'outside the CRT',len(stubs))
def build64(d):
    I=['/nologo','/EHsc','/std:c++20','/GS-','/Iruntime','/c']; objs=[]
    for f in sorted(glob.glob(d+'/gen/*.cpp')): o=f[:-4]+'.obj'; objs.append(o); new=os.path.exists(o) and os.path.getmtime(o)>max(os.path.getmtime(f),os.path.getmtime('runtime/x32lift.h')); new or sh('64','cl.exe',*I,'/w','/Od' if 'table' in f else '/O1',f,'/Fo'+o)
    os.makedirs(W+'/rt',exist_ok=True); hh=max(os.path.getmtime(x) for x in glob.glob('runtime/*.h')+glob.glob('eh/*.h')+glob.glob('imports/*.h'))
    for f in sorted(glob.glob('runtime/*.cpp')+glob.glob('runtime/*.asm')+glob.glob('eh/*.cpp')+glob.glob('imports/imp_kernel32*.cpp')+['clean/lowstack.asm','tests/eh/main64.cpp','tests/eh/test_shims.cpp']):
        o=W+'/rt/'+os.path.basename(f).rsplit('.',1)[0]+'.obj'; objs.append(o)
        if os.path.exists(o) and os.path.getmtime(o)>max(hh,os.path.getmtime(f)): continue
        sh('64','ml64.exe','/nologo','/c','/Fo'+o,f) if f.endswith('.asm') else sh('64','cl.exe',*I,'/O2','/W3',f,'/Fo'+o)
    sh('64','link.exe','/nologo',*objs,'/OUT:'+d+'/guest.exe','/DEBUG','/PDB:'+d+'/guest.pdb','/STACK:67108864','/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/INCREMENTAL:NO','user32.lib','advapi32.lib','ole32.lib','winmm.lib','shell32.lib','dbghelp.lib','gdi32.lib','shlwapi.lib')
if __name__=='__main__':
    a=sys.argv[1:]; rounds=next((x[7:] for x in a if x.startswith('rounds=')),'20'); v=next((x for x in a if x in VAR),None)
    if not v: sys.exit(max(subprocess.run([sys.executable,'-B',H+'/run.py',x,'rounds='+rounds]+[y for y in a if y=='run']).returncode for x in VAR))
    d='%s/%s'%(W,v)
    if 'run' not in a: d=build32(v); code,entry=merge(d); lift(d,code,REAL(v)); build64(d); open(d+'/entry.txt','w').write('%08X'%entry)
    entry=open(d+'/entry.txt').read(); D=os.path.abspath(d)
    n=subprocess.run([D+'/native.exe',*(['image.bin',entry] if REAL(v) else []),rounds],cwd=D,capture_output=True,timeout=300,creationflags=0x08000040).stdout.replace(b'\r\n',b'\n').decode('latin1'); open(d+'/native.txt','w',newline='\n').write(n)
    r=subprocess.run([D+'/guest.exe','image.bin',entry,'guest.txt',rounds],cwd=D,capture_output=True,timeout=900,creationflags=0x08000040); g=open(d+'/guest.txt','rb').read().decode('latin1')
    L=r.stdout.decode('mbcs','replace').splitlines(); same=g==n and len(g)>100; print(v,'exit',r.returncode,'native',len(n),'guest',len(g),'SAME' if same else 'DIFFERENT'); print('\n'.join(L[-2:] if same else L[-14:]))
    if not same: print('\n'.join(list(difflib.unified_diff(n.split('\n'),g.split('\n'),'native','guest',lineterm='',n=0))[:40]))
    sys.exit(0 if same and not r.returncode else 1)
