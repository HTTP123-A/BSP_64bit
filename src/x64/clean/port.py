# port.py : overlay of BSP_Source for x64. Copies src\{modules,shared,dll} to clean\gen_src, replaces ONLY the inline asm blocks (table below),
# writes clean\wrap\<module>.cpp (adapter rows + registration) and compiles them to clean\obj.   port.py overlay | build [module ...] | list
# gen_src and wrap are generated: never edit, never commit.
import sys,os,re,json,subprocess,hashlib,concurrent.futures as F
C=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,C); import exe_rows   # row keys: 0x... or EXE_ROW(fn::name) (exe_rows.py)
H=os.path.dirname(C); SRC=os.environ.get('BSP_SRC') or (lambda r:(sys.path.insert(0,os.path.join(r,'tools','build')),__import__('stage_bsp_src').stage(os.path.join(r,'out','bsp_src_stage')),os.path.join(r,'out','bsp_src_stage'))[2])(os.path.dirname(os.path.dirname(H))); G=os.path.join(C,'gen_src'); B=C   # B: where build() and extra() put wrap\ and obj\ (lay() moves both). BSP_SRC default: the copy in this repository (vendor/bsp_src = world_readers_x64 25d6bca)
ENV64=H+'/proto/env64.txt'   # the MSVC environment: only the compile steps need it (overlay does not: the Linux host runs overlay on Ubuntu-bound trees without it)
env=dict(l.rstrip('\n').split('=',1) for l in open(ENV64,errors='replace') if '=' in l) if os.path.exists(ENV64) else {}; P=env[next(x for x in env if x.upper()=='PATH')].split(';') if env else []
CL=next((p+'\\cl.exe' for p in P if os.path.exists(p+'\\cl.exe')),None)
def blocks(s):                                                           # (start, end, text) of __asm { } and one-line __asm
    for m in re.finditer(r'\b_?_asm\b',s):
        j=m.end()
        while s[j] in ' \t\r\n': j+=1
        if s[j]=='{':
            d=0;k=j
            while True:
                d+=(s[k]=='{')-(s[k]=='}'); k+=1
                if not d: break
        else: k=j+min(x for x in(s[j:].find('\n'),s[j:].find('}')) if x>=0)
        yield m.start(),k,s[j:k]
def norm(b): return re.sub(r'\s+',' ',re.sub(r'//[^\n]*','',b)).strip('{} ')
X=[re.sub(r'\s+',' ',x) for x in ()]
SAVE=r'sub esp, 128 movups.*?xmm7 '
RULES=[                                                                  # regex on the normalized block -> C++
 (r'(?:__asm )?fnstcw (?:word ptr )?(?:\[)?(\w+)(?:\])?;?',r'\1 = x32::asm_cw();'),
 (r'(?:__asm )?fldcw (?:word ptr )?(?:\[)?(\w+)(?:\])?;?',r'x32::asm_setcw(\1);'),
 (r'mov eax, counter inc dword ptr \[eax\]',r'++*counter;'),
 (r'fld v call target fstp r',r'r = x32::asm_crt(target, v);'),
 (r'fld (\w+) fsin fstp (\w+)',r'\2 = x32::asm_sin(\1);'),(r'fld (\w+) fcos fstp (\w+)',r'\2 = x32::asm_cos(\1);'),
 (r'fld (\w+) fld (\w+) fpatan fstp (\w+)',r'\3 = x32::asm_patan(\1, \2);'),(r'fld (\w+) fld (\w+) fyl2x fstp (\w+)',r'\3 = x32::asm_yl2x(\1, \2);'),
 (r'fld (\w+) f2xm1 fstp (\w+)',r'\2 = x32::asm_2xm1(\1);'),(r'fld (\w+) frndint fstp (\w+)',r'\2 = x32::asm_rndint(\1);'),
 (r'fld (\w+) fld (\w+) fscale fstp st\(1\) fstp (\w+)',r'\3 = x32::asm_scale(\2, \1);'),
]
def call_block(n):                                                       # the Env call() blocks: recognised by their parts
    if not re.search(r'push dword ptr \[edx \+ ecx \* 4\]',n) or 'fldcw' in n: return None
    out='eax_, edxr_, st0v, %s'
    left='argleft_' if 'argleft_' in n else None; pd='popd_' if 'popd_' in n else None
    if 'mov ecx, nc mov edx, ca' in n: return 'x32::asm_call_inplace(ctor, ca, nc, nbytes, target, tecx, kind, eax_, edxr_, st0v, argleft_);'
    r=['target','0','0','0']
    for i,(reg,v) in enumerate((('eax','eax'),('ebx','ebx'),('esi','esi'),('edi','edi'))):
        m=re.search(r'mov %s, (%s_(?:in)?)\b'%(reg,v),n)
        if m: r[i]=m[1]
    if 'lea eax, R mov ebx, [eax + 4]' in n.replace('\\',''): r=['R.eax','R.ebx','R.esi','R.edi']; ecx,edx,t='R.ecx','R.edx','R.tgt'
    else:
        m=re.search(r'mov ecx, (ecx_)\b',n); ecx=m[1] if m else None; m=re.search(r'mov edx, (edx_)\b',n); edx=m[1] if m else ('0' if 'xor edx, edx call' in n else None); t='target'
        if not ecx or not edx: return None
    st=', &v_in' if 'fld qword ptr [v_in]' in n else ''
    a='x32::asm_call(%s, %s, %s, x32::Regs{%s}, args, n, kind, eax_, edxr_, st0v, %%s%s);'%(t,ecx,edx,', '.join(r),st)
    if left: return a%'argleft_'
    if pd: return '{ x32::s32 left_ = 0; '+a%'left_'+(' popd_ = -left_; }' )
    return '{ x32::s32 left_ = 0; '+a%'left_'+' }'
MAN={}
for q in re.split(r'^@@ ',open(C+'/asm_manual.txt').read(),flags=re.M)[1:]: MAN[q[:10]]=q.split('\n',1)[1].strip().replace('u32 e_, d_','x32::u32 e_, d_')
left={}                                                                  # blocks nobody translated: file -> count
SUBST=[                                                                  # the few other 32-bit-only lines: (file, regex, text)
 ('game_world\\src\\gw_game32.cpp',r'extern "C" __declspec\(naked\) void __fastcall gw32_node_unlink_release_b6dfa0\(u32, u32\) \{.*?\n\}','extern "C" u32 __fastcall gw32_node_unlink_release_b6dfa0(u32 s, u32) { gw32_unlink_before_release(s); return x32::asm_calli(x32::m32(x32::m32(s) + 0x18), s, x32::m32(s), nullptr, 0); }'),
 ('x32common\\include\\dcall.h',r'static_assert\(sizeof\(Ent\) == 28, "Ent"\);','// x64: no size rule'),
]
for f in sorted(os.listdir(C)):                                          # subst_<owner>.py: SUBST += [...] of the module owners
    if f.startswith('subst_') and f.endswith('.py'): exec(open(C+'/'+f,encoding='utf-8').read())
POST=globals().get('POST',[])
def port(rel,s):
    s=port_asm(rel,s)
    for f in POST: s=f(rel,s)
    if 'CHUA THU' in s: s=re.sub(r'"(?:[^"\\\n]|\\.)*"',lambda m:m.group(0).replace('CHUA THU','untested'),s)   # english_todo.md part 5: log lines say "untested"
    return s if rel.endswith('gui_abi.h') else s.replace('_M_IX86','BSP_X86')     # gui_abi.h has its own x64 branch
BAD=[]                                                                    # rules of subst_*.py that no longer find their text
def port_asm(rel,s):
    if rel.endswith('bsp_argchk.h'): return '#pragma once\n#define BSP_ARGCHK(t, e, n, l) ((void)0)   // port.py: 32-bit diagnostics only\n'
    for f,x,y in SUBST:
        if rel.endswith(f): s,k=re.subn(x,lambda m:y,s,flags=re.S); k or BAD.append((f,x)+(('CRLF in this file: the checkout converted line ends',) if '\r\n' in s and '\\n' in x else ()))
    if 'asm' not in s: return s
    o=[];p=0
    for a,b,t in list(blocks(s)):
        if a<p or '//' in s[s.rfind('\n',0,a)+1:a]: continue
        n=norm(t); r=MAN.get(hashlib.sha1(n.encode()).hexdigest()[:10]) or call_block(n)
        if not r:
            for x,y in RULES:
                m=re.fullmatch(x,n)
                if m: r=m.expand(y); break
        if not r:
            left.setdefault(rel,[]).append(n[:100]); r='X64_ASM_OPEN("%s:%d")'%(rel.replace('\\','/'),s.count('\n',0,a)+1)
            r+=';'
        o+=[s[p:a],r+'\n'*s.count('\n',a,b)]; p=b
    return ''.join(o)+s[p:]
def lay(root):                                                           # a check lays gen_src, wrap and obj under root (in out/), not in the source tree (21.12: header_compile and subst_compile left an ignored clean/gen_src in worktrees, fixed_limits then failed)
    global G,B; B=os.path.abspath(root); G=os.path.join(B,'gen_src')
def gen(rel):                                                            # a path of modules.json ("src", "extra", "inc"): in gen_src, or beside it in clean\ ("../x64/ballistic.cpp")
    return os.path.normpath(os.path.join(C if rel.startswith('..') else G,'gen_src' if rel.startswith('..') else '',rel.replace('/',os.sep)))
def overlay():
    n=w=0; left.clear(); seen=set()
    for top in('modules','shared','dll','entry_x64/common','logic64/adapter32'):   # 24.12: / and os.path.join, so that a check lays it on Linux too; the rules (SUBST) name files with \\
        for dp,dn,fs in os.walk(os.path.join(SRC,*top.split('/'))):
            for f in fs:
                if not f.endswith(('.h','.hpp','.cpp','.inc','.inl','.def')): continue
                p=os.path.join(dp,f); rel=os.path.relpath(p,SRC); q=os.path.join(G,rel); seen.add(os.path.normcase(q)); s=port(rel.replace('/','\\'),open(p,encoding='latin1',newline='').read()).encode('latin1'); n+=1
                if os.path.exists(q) and open(q,'rb').read()==s: continue
                os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(s); w+=1
    for dp,dn,fs in os.walk(G):                                          # files the source no longer has
        for f in fs:
            if os.path.normcase(os.path.join(dp,f)) not in seen: os.remove(os.path.join(dp,f))
    os.makedirs(B,exist_ok=True); json.dump(left,open(B+'/out_asm_open.json','w'),indent=0); print('overlay: %d files, %d written, %d asm blocks open in %d files'%(n,w,sum(map(len,left.values())),len(left)))
    for b in BAD: print('RULE WITHOUT ITS TEXT',b)
    if any(len(b)>2 for b in BAD): print('CRLF CHECKOUT: git converted LF files to CRLF (core.autocrlf=true). Run tools/build/eolcheck.py; fix: git config core.autocrlf false, git rm -r --cached -q ., git reset --hard HEAD')
    if BAD: sys.exit(1)
CONV={'__fastcall':'CC_FASTCALL','__thiscall':'CC_THISCALL','__stdcall':'CC_STDCALL','__cdecl':'CC_CDECL'}
def entries(txt):                                                        # preprocessed text -> [(convention, qualified name)] of functions WITH a body from gen_src
    out=[];seen=set(); ns=[]; i=0; own=False
    # G2 16/12: keep the file name of a #line marker on ANY drive (it was: literals starting with "C, so a tree outside C: got 0 rows),
    # extern "C", and the old exceptions; blank every other literal so braces and keywords inside strings are not parsed
    LINE=re.compile(r'[ \t]*#(?:line)? ?\d+ ')
    keep=lambda m:m[0]=='"C"' or '\n' in m[0] or 'naked' in m[0] or bool(LINE.fullmatch(m.string,m.string.rfind('\n',0,m.start())+1,m.start()))
    txt=re.sub(r'"(?:\\.|[^"\\\n])*"',lambda m:m[0] if keep(m) else '""',txt)
    tok=re.compile(r'^[ \t]*#(?:line)? ?\d+ "([^"]*)"|\bnamespace\b\s*([\w:]*)\s*\{|\bextern "C"\s*\{|(__fastcall|__thiscall|__stdcall|__cdecl)\s+([A-Za-z_]\w*)\s*\(|[{}]',re.M)
    stack=[]
    raw=txt
    while True:
        m=tok.search(raw,i)
        if not m: break
        i=m.end(); t=m[0]
        if m[1] is not None: own='gen_src' in m[1]; continue
        if t=='{': stack.append('{'); continue
        if t=='}':
            if stack: stack.pop()
            continue
        if t.startswith('namespace'): stack.append('n:'+(m[2] or '')); continue
        if t.startswith('extern'): stack.append('x'); continue
        if '{' in stack or not own: continue
        d=1;k=i                                                          # parameter list, then '{' = a body
        while d and k<len(raw): d+=(raw[k]=='(')-(raw[k]==')'); k+=1
        z=re.compile(r'\s*(?:noexcept\s*)?(?:\n#[^\n]*\n\s*)*\{').match(raw,k)
        if not z: continue
        b=max(raw.rfind(c,0,m.start()) for c in ';}{'); head=raw[b+1:m.start()]
        if 'template' in head or 'naked' in head or 'noreturn' in head: continue
        q='::'.join(x[2:] for x in stack if x[:2]=='n:' and len(x)>2); q=(q+'::' if q else '')+m[4]
        if q not in seen: seen.add(q); out.append((CONV[m[3]],q))
    return out
def flags(m): return ['/nologo','/c','/O2','/GS-','/EHs','/std:c++20','/bigobj','/fp:precise','/w','/we4311','/we4302','/Brepro','/source-charset:.1252','/execution-charset:.1252','/FI'+C+r'\pre_x64.h','/DBSP_LIFT_PLAIN_COUNTER=1','/DDCALL_ENABLE=0','/DX64_PORT=1','/D_CRT_SECURE_NO_WARNINGS']+['/D'+d for d in m.get('def',[])]+['/I'+gen(x) for x in m['inc']]+['/I'+C]+(['/I'+os.path.dirname(G)] if os.path.dirname(G)!=C else [])   # "gen_src/..." of our own files: the overlay wherever lay() put it
def cl(a):
    sys.path.insert(0,os.path.dirname(C)+'/boot'); import run_lock     # 2 compilers in all lanes (imported here: the Linux host imports port.py without Windows locks)
    with run_lock.cl(): return subprocess.run([CL]+a,env=env,capture_output=True,creationflags=0x40)
def extra(f):                                                            # plain source files the modules need
    os.makedirs(B+'/obj',exist_ok=True); o=B+'\\obj\\x_'+os.path.basename(f)[:-4]+'.obj'; m={'inc':sorted({i for q in MOD.values() for i in q['inc']})}
    r=cl(flags(m)+['/Fo'+o,gen(f)]); return 'extra '+f,0,'' if not r.returncode else '\n'.join([l for l in r.stdout.decode('mbcs','replace').splitlines() if 'error' in l][:12])
def moved(name,m):                                                       # "moved": {"own module": [addresses]}: rows of BSP_Source that our own C++ took over
    out=[]                                                               # (vendor stays frozen: the wrap leaves them out). Each one must have its own row there.
    for own,vas in m.get('moved',{}).items():
        t=open(os.path.join(C,'own',*MOD[own]['own'].split('/')),encoding='utf-8').read()
        for v in vas:
            a=int(v,16); assert re.search(r'\{\s*%s\s*,\s*"%s"'%(exe_rows.key_of(a,exe_rows.names(C)),own),t,re.I),'%s: moved row %s has no row in %s'%(name,v,own); out.append(a)
    return out
def wrap_text(name,t,inc):                                             # the wrap of module `name` from its preprocessed source t (MSVC /E in build(), g++ -E on the Linux host: clean/linux/wraps_gen.py); inc = the #include it names
    m=MOD[name]; E=entries(t); f=m.get('row','s.addr, s.entry, s.pop, s.name')
    s='// generated by port.py from %s\n#include "%s"\n'%(m['src'],inc)
    if E: s+='static const x32::Abi x64_abi[] = {\n'+''.join('    X64_ABI(%s, ::%s),\n'%e for e in E)+'};\n'
    for va,cc,q in K3W.get(name,[]):                                   # K3 batch 5 (k3/k5scan.py): the adapter the dispatcher holds at va (a hook / site row of this module), bound for direct calls
        if cc=='EXPR': s+='extern "C" const x32::Fn k3a_%s = %s; extern "C" void k3_%s(x32::Cpu& c) { k3a_%s(c); }   // K3 direct target (batch 6: adapter of this module)\n'%(va,q,va,va); continue
        assert (cc,q) in E,'k3_wrap.tsv: %s %s %s is not an entry of %s'%(va,cc,q,name)
        s+='extern "C" const x32::Fn k3a_%s = &x32::FnT<decltype(&::%s)>::adapt<x32::%s, &::%s>; extern "C" void k3_%s(x32::Cpu& c) { k3a_%s(c); }   // K3 direct target\n'%(va,q,cc,q,va,va)
    for f in m.get('install',[]):                                         # Install() of dll\\features with the condition and the place it has in main.cpp
        ns=f.rsplit('::',1)[0]; L=[(i+1,l) for i,l in enumerate(open(G+'/dll/main.cpp',encoding='latin1')) if re.search(r'(?<![\w:])'+re.escape(f)+r'\(',l.split('//')[0]) and 'namespace' not in l]
        assert L,f; i,l=L[0]; g=re.search(r'if \((.*?)\)\s*(?:\{|'+re.escape(f)+')',l); s+='namespace ultra { int IniInt(const char*, const char*, int); } namespace x32 { bool rep_switched_off(const char*); } namespace ultra { void Log(const char*, ...); } namespace %s { void Install(); }\nstatic const bool x64_at_%d = (x32::at_install([] { if (x32::rep_switched_off("%s")) { ultra::Log("install: %s=0 in replace.ini, its Install() is not run"); return; } %s%s(); }, %d), true);\n'%(ns,i,m.get('module',name),m.get('module',name),'if (%s) '%g[1] if g else '',f,i)   # 16/12: module=0 in replace.ini -> its Install() does not run, whatever bsp_ultra.ini says
    mv=moved(name,m); skip=' if (x64_moved(%s)) x32::rep_came_from(%s, "%s"); else'%(f.split(',')[0],f.split(',')[0],m.get('module',name)) if mv else ''   # moved rows keep this module's switch
    if mv: s+='static bool x64_moved(unsigned va) { static const unsigned moved[] = {%s}; for (unsigned a : moved) if (a == va) return true; return false; }\n'%', '.join('0x%X'%a for a in mv)
    s+='static const bool x64_reg = [] { %s\n'%('x32::abi_add(x64_abi, (int)std::size(x64_abi));' if E else '')+''.join('    for (const auto& s : %s)%s x32::reg_site("%s", %s);\n'%(tb,skip,m.get('module',name),f) for tb in m['tables'])+'    return true; }();\n'
    s+='extern "C" int x64_keep_%s() { return x64_reg; }\n'%name
    return s,E
def build(name):
    m=MOD[name]
    if 'own' in m:                                                       # clean\\own\\X.cpp: registration written by hand
        os.makedirs(B+'/obj',exist_ok=True); r=cl(flags(m)+['/Fo'+B+'\\obj\\'+name+'.obj',C+'\\own\\'+m['own']]); return name,0,'' if not r.returncode else '\n'.join([l for l in r.stdout.decode('mbcs','replace').splitlines() if 'error' in l][:12])
    src=gen(m['src']); fl=flags(m); os.makedirs(B+'/wrap',exist_ok=True); os.makedirs(B+'/obj',exist_ok=True)
    r=cl([x for x in fl if x!='/c']+['/E',src]); t=r.stdout.decode('latin1')
    if not t or r.returncode: return name,0,'preprocessor: '+r.stderr.decode('mbcs','replace')[-600:]
    w=B+'\\wrap\\'+name+'.cpp'; s,E=wrap_text(name,t,src.replace('\\','/')); open(w,'w').write(s)
    r=cl(fl+['/Fo'+B+'\\obj\\'+name+'.obj',w]); o=r.stdout.decode('mbcs','replace'); return name,len(E),'' if not r.returncode else '\n'.join([l for l in o.splitlines() if 'error' in l][:12])
MOD=json.load(open(C+'/modules.json')) if os.path.exists(C+'/modules.json') else {}
INSTRUMENTS=os.environ.get('BSP_INSTRUMENTS','').split()               # "instrument": true in modules.json = a test instrument: built only when its name stands here, never in a release
assert all(MOD.get(n,{}).get('instrument') for n in INSTRUMENTS),'BSP_INSTRUMENTS: '+' '.join(INSTRUMENTS)+': a name is no "instrument" of modules.json'
MOD={n:m for n,m in MOD.items() if not m.get('instrument') or n in INSTRUMENTS}
K3W={}                                                                   # clean/own/shared/k3_wrap.tsv: va, wrap module, cc, entry (k3/k5scan.py)
if os.path.exists(C+'/own/shared/k3_wrap.tsv'):
    for l in open(C+'/own/shared/k3_wrap.tsv'):
        if l.strip() and not l.startswith('#'): va,mo,cc,q=l.rstrip('\n').split('\t'); K3W.setdefault(mo,[]).append((va,cc,q))
if __name__=='__main__':
    a=sys.argv[1:]
    if a[0]=='overlay':                                                  # overlay --lay DIR: gen_src under DIR (in out/), never clean\gen_src of the source tree (train 2: linux_sim.sh)
        if a[1:2]==['--lay']: lay(a[2])
        overlay()
    elif a[0]=='changes':                                                # clean\\changes\\*.tsv -> MOD_CHANGES.tsv
        L=sorted({l.rstrip('\r\n') for f in sorted(os.listdir(C+'/changes')) if f.endswith('.tsv') for l in open(C+'/changes/'+f,encoding='utf-8') if l.strip()})
        bad=[l for l in L if l.count('\t') not in (7,8)]; assert not bad,bad[:3]   # 9th column (judge, 21.12): the judge's first differences the line covers, see tools/faultsim/gate/weigh.py
        open(C+'/MOD_CHANGES.tsv','w',encoding='utf-8',newline='\n').write('va\tmodule\tkind\tdifference\tsource\tswitch\tstate\tproof\tjudge\n'+'\n'.join(L)+'\n'); print('MOD_CHANGES.tsv:',len(L),'rows,',sum(l.split('\t')[6]=='open' for l in L),'open')
    elif a[0]=='lib':                                                    # clean.lib = every module object; the lead's build.py links it whole
        tr=subprocess.run(['git','ls-files',C+'/own'],cwd=C,capture_output=True,text=True).stdout.split(); NO=[n for n,m in MOD.items() if not os.path.exists(C+'\\obj\\'+n+'.obj') or 'own' in m and 'own/'+m['own'] not in tr]; print('left out (not committed or no object):',*NO)
        O=[C+'\\obj\\'+n+'.obj' for n in MOD if n not in NO]+sorted({C+'\\obj\\x_'+os.path.basename(x)[:-4]+'.obj' for n,m in MOD.items() if n not in NO for x in m.get('extra',[])}); r=next(p+'\\lib.exe' for p in P if os.path.exists(p+'\\lib.exe'))
        open(C+'/obj/lib.rsp','w').write('\n'.join('"%s"'%o for o in O)); r=subprocess.run([r,'/nologo','/OUT:'+C+'\\'+(a[1] if a[1:] else 'clean.lib'),'@'+C+'\\obj\\lib.rsp'],env=env,capture_output=True); print(r.stdout.decode('mbcs','replace')[-800:],len(O),'objects'); sys.exit(r.returncode)
    elif a[0]=='sha':
        for x,y,t in blocks(open(a[1],encoding='latin1').read()): print(hashlib.sha1(norm(t).encode()).hexdigest()[:10],norm(t)[:400])
    elif a[0]=='build':
        with F.ThreadPoolExecutor(int(os.environ.get('J','3'))) as p:
            for n,k,e in p.map(lambda x:extra(x) if x.endswith('.cpp') else build(x),a[1:] or list(MOD)+sorted({x for m in MOD.values() for x in m.get('extra',[])})): print(n,'entries',k,'FAILED\n'+e if e else 'ok',flush=True)
