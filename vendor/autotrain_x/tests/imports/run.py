# run.py <cases> [...]: builds tests/imports/c_<cases>.cpp for 32 and 64 bits, runs both in an empty folder, compares the text. Idle priority, 2 compilers.
import sys,os,subprocess,glob,difflib,tempfile,shutil
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); EXE=r'C:\BSP\BSP_Source\out\ref\bsp.exe'; sys.path.insert(0,'boot'); import run_lock
os.environ.update(J='1',PRI='0x40',E='8'); T='obj/at'
def env(a): return dict(l.rstrip('\n').split('=',1) for l in open('proto/env%s.txt'%a,errors='replace') if '=' in l)
def tool(e,n): return next(p+'\\'+n for p in e[next(x for x in e if x.upper()=='PATH')].split(';') if os.path.exists(p+'\\'+n))
def cc(a,obj,fl,fs):
    hd=max(os.path.getmtime(f) for f in ['tests/imports/t.h','runtime/guest.h']+glob.glob('imports/*.h')+glob.glob('imports/films/*.h')+glob.glob('imports/xlive/*.h'))
    for f in fs:
        o=obj+'/'+os.path.basename(f)[:-4]+'.obj'
        if os.path.exists(o) and os.path.getmtime(o)<hd: os.remove(o)
    r=subprocess.run([sys.executable,'-B','proto/cc.py',a,obj,*fl,'--',*fs],capture_output=True,text=True)
    if 'failed 0' not in r.stdout: sys.exit(r.stdout)
def link(a,out,objs,libs):
    e=env(a); r=subprocess.run([tool(e,'link.exe'),'/nologo','/OUT:'+out,*(['/LARGEADDRESSAWARE','/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/OPT:NOREF,NOICF'] if a=='64' else ['/LARGEADDRESSAWARE:NO','/FIXED','/BASE:0x400000']),*objs,*libs],env=e,capture_output=True,text=True,creationflags=0x40)
    if r.returncode: sys.exit(r.stdout[-3000:])
HOST=['-O2','-GS-','-EHsc','-std:c++20','-W3','-Z7']
shims=sorted(f.replace('\\','/') for f in glob.glob('imports/*.cpp')+glob.glob('imports/xlive/*.cpp')); rt=sorted(f.replace('\\','/') for f in glob.glob('runtime/*.cpp'))
cc('64',T+'64',HOST,shims+rt+['tests/imports/t.cpp']); cc('32',T+'32',['-O1','-EHsc','-std:c++20','-W3','-arch:SSE2'],['tests/imports/t.cpp'])
eh=sorted(f.replace('\\','/') for f in glob.glob('eh/*.cpp'))
asm=[]; ml=tool(env('64'),'ml64.exe')
for f in ['clean/lowstack.asm']+glob.glob('runtime/*.asm'):
    o=T+'64/a_'+os.path.basename(f)[:-4]+'.obj'; asm.append(o)
    if subprocess.run([ml,'/nologo','/c','/Fo'+o,f],env=env('64'),capture_output=True).returncode: sys.exit('ml64 '+f)
bad=0
for n in sys.argv[1:]:
    c='tests/imports/c_%s.cpp'%n; cc('64',T+'64',HOST,[c]+eh); cc('32',T+'32',['-O1','-EHsc','-std:c++20','-W3'],[c])
    if n=='xlive':
        shutil.copy(r'C:\BSP\Battlestation Pacifics\MOD\_backup_game32\out_game_20261214\xlive.dll',T+'32/xlive_ref.dll'); ini=os.path.abspath(T+'32/x.ini'); open(ini,'w').write('[stub]\nlog=0\n[signin]\nname=Tester\n[compat]\nenabled=0\n'); os.environ.update(G64_XLIVE=os.path.abspath(T+'32/xlive_ref.dll'),XLIVE_STUB_INI=ini)
    B=lambda f:os.path.basename(f)[:-4]+'.obj'
    link('64','%s64/%s64.exe'%(T,n),[T+'64/'+B(f) for f in shims+rt+eh+['t.cpp',c]]+asm,[]); link('32','%s32/%s32.exe'%(T,n),[T+'32/t.obj',T+'32/'+B(c)],['user32.lib','gdi32.lib','advapi32.lib'])
    out={}
    for a in '32','64':
        d=tempfile.mkdtemp(prefix='g64t_'); x=os.path.abspath('%s%s/%s%s.exe'%(T,a,n,a))
        try:
            with run_lock.run(): r=subprocess.run([x]+([EXE] if a=='64' else []),cwd=d,capture_output=True,text=True,errors='replace',timeout=120,creationflags=0x08000040)   # the lock also fails the run when a file of the game folders changed
        except subprocess.TimeoutExpired as e: r=None; print(n,a,'TIMEOUT',(e.stdout or b'')[-600:])
        shutil.rmtree(d,ignore_errors=True); t=r.stdout if r else ''; open('%s%s/%s.txt'%(T,a,n),'w',encoding='utf8').write(t)
        if '=====END' not in t: print(n,a,'DID NOT END, exit',r and r.returncode,'\n',t[-1500:]); bad=1
        out[a]=[l for l in t.split('=====BEGIN')[-1].split('=====END')[0].splitlines() if not (l.startswith('[') and ' t' in l[:20])]
    df=[l for l in difflib.unified_diff(out['32'],out['64'],'real32','shim64',lineterm='',n=0) if not l.startswith('@@')]
    print('%s: %d lines, %d different'%(n,len(out['32']),sum(l[0]=='-' for l in df[2:]))); print('\n'.join(df[:int(os.environ.get('N','60'))])); bad|=bool(df)
sys.exit(bad)
