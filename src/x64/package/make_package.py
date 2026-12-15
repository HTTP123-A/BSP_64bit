# make_package.py : the package for the player in obj/pkg/BSP64 and the test program obj/pkg/probe.exe. Links an own boot.exe from the objects of the last full build (obj/link.rsp), files named in --own are compiled fresh first.
#   python -B package/make_package.py [--freeze obj/b2_freeze | --exe boot.exe] [--to C:\BSP\BSP_Source\out\game] [--own imports/imp_system.cpp ...]    --exe: this program (its .pdb beside it) instead of linking one. --freeze: boot.exe, boot.pdb, bsp_guest.exe, bsp_r4.dll and b2_replace.ini of this folder, checked against its SHA256.txt after the copy. --to: then bring it there; saves and boot.ini that are already there stay.
#        The saves are a copy of the newest backup of the owner's saves (read only).
import sys,os,subprocess,shutil,glob,re
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/..'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock
O='obj/pkg'; P=O+'/BSP64'; os.makedirs(O,exist_ok=True); env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); tool=lambda n:next(p+'\\'+n for p in env[next(x for x in env if x.upper()=='PATH')].split(';') if os.path.exists(p+'\\'+n))
def go(*c):
    with run_lock.cl(): r=subprocess.run(c,env=env,capture_output=True,creationflags=0x40)
    t=(r.stdout+r.stderr).decode('mbcs','replace')
    if r.returncode: sys.exit(t[-3000:])
    return t
opt=lambda n:sys.argv[sys.argv.index(n)+1] if n in sys.argv else None; EXE=opt('--exe'); TO=opt('--to'); FZ=opt('--freeze'); EXE=FZ+'/boot.exe' if FZ else EXE
own=sys.argv[sys.argv.index('--own')+1:] if '--own' in sys.argv else []
if '--probe' in sys.argv: own=[]
if own and subprocess.run([sys.executable,'-B','build.py','--only',*own]).returncode: sys.exit('compile')
go(tool('cl.exe'),'/nologo','/O1','/EHsc','/std:c++20','/utf-8','/MT','package/start.cpp','/Fo'+O+'/start.obj','/Fe'+O+'/start.exe','/link','/SUBSYSTEM:WINDOWS','user32.lib')
go(tool('cl.exe'),'/nologo','/O1','/EHsc','/std:c++20','/utf-8','/MT','package/probe.cpp','/Fo'+O+'/probe.obj','/Fe'+O+'/probe.exe','/link','user32.lib','gdi32.lib','gdiplus.lib','ole32.lib','shell32.lib')
if '--probe' in sys.argv: sys.exit()
if EXE: shutil.copy2(EXE,O+'/boot.exe'); shutil.copy2(EXE[:-4]+'.pdb',O+'/boot.pdb')
else:
    r=open('obj/link.rsp').read().split('\n'); fresh={os.path.basename(f).rsplit('.',1)[0] for f in own}
    r=['"/OUT:%s/boot.exe"'%O if x.startswith('"/OUT:') else '"/PDB:%s/boot.pdb"'%O if x.startswith('"/PDB:') else '"/MAP:%s/boot.map"'%O if x.startswith('"/MAP:') else x.replace('obj/rt/','obj/only/') if any(x=='"obj/rt/%s.obj"'%n for n in fresh) else x for x in r]
    open(O+'/link.rsp','w').write('\n'.join(r)); go(tool('link.exe'),'/nologo','@'+O+'/link.rsp')
if os.path.isdir(P): shutil.rmtree(P)
def put(a,b): os.makedirs(os.path.dirname(P+'/'+b),exist_ok=True); shutil.copy2(a,P+'/'+b)
NAME=sys.argv[sys.argv.index('--name')+1] if '--name' in sys.argv else (os.path.basename(FZ.rstrip('/')).replace('_freeze','').upper() if FZ else 'own build'); BUILD=NAME+__import__('time').strftime(', %d/%m/%Y %H:%M')   # --name B5: the name in README.txt and in the line at the top right
put(O+'/start.exe','Battlestations Pacific x64.exe')
for n in('boot.ini','README.txt'): os.makedirs(P,exist_ok=True); open(P+'/'+n,'wb').write(b'\xef\xbb\xbf'+open('package/'+n,encoding='utf-8').read().replace('{BUILD}',BUILD).replace('\r','').replace('\n','\r\n').encode())
put(O+'/boot.exe','bin/boot.exe'); open(P+'/bin/build.txt','w').write(NAME+'\n'); put(O+'/boot.pdb','bin/boot.pdb'); put((FZ or 'obj')+'/bsp_guest.exe','bin/bsp_guest.exe'); put((FZ or 'renderer')+'/bsp_r4.dll','bin/renderer/bsp_r4.dll'); SW=next((n for n in('replace.ini','b2_replace.ini') if FZ and os.path.exists(FZ+'/'+n)),''); put(FZ+'/'+SW if FZ else 'clean/replace.ini','bin/clean/replace.ini')
if FZ and os.path.isdir(FZ+'/analysis'): shutil.copytree(FZ+'/analysis',P+'/bin/renderer/analysis')
else: shutil.copytree('renderer/analysis',P+'/bin/renderer/analysis')
for n in('bink64.dll','COPYING.LGPLv2.1','README.txt'): put('imports/films/bink64/'+n,'bin/imports/films/bink64/'+n)
shutil.make_archive(P+'/bin/imports/films/bink64/source','zip','imports/films/bink64',None)   # LGPL: the source goes with the library
b=max((d for d in glob.glob(r'D:\BSP_backup\saves\*') if os.path.isdir(d+r'\documents\save')),key=os.path.basename); shutil.copytree(b+r'\documents',P+'/user/user_folders/csidl_5/Battlestations-Pacific'); print('saves from',b)
x=open(next(f for f in(r'C:\BSP\BSP_Source\out\game\xlive_stub.ini',r'C:\BSP\BSP_Source\out\game\user\xlive_stub.ini') if os.path.exists(f)),'rb').read(); open(P+'/user/xlive_stub.ini','wb').write(re.sub(rb'(?m)^log=\d',b'log=1',x))
print('package %.0f MB'%(sum(os.path.getsize(os.path.join(d,f)) for d,_,x in os.walk(P) for f in x)/1e6))
if TO:
    if subprocess.run([r'C:\Program Files\Git\bin\bash.exe','/c/BSP/Battlestation Pacifics/MOD/tools/autotest/helpers/playing.sh']).returncode==0: sys.exit('the owner plays: not installed')
    if os.path.exists(TO+'/bin'): shutil.rmtree(TO+'/bin')
    for n in os.listdir(P):
        if n in('user','boot.ini') and os.path.exists(TO+'/'+n): print('kept',n); continue
        (shutil.copytree if os.path.isdir(P+'/'+n) else shutil.copy2)(P+'/'+n,TO+'/'+n) if os.makedirs(TO,exist_ok=True) is None else 0
    print('installed in',TO)
if FZ:
    import hashlib; R=TO or P; h=lambda f:hashlib.sha256(open(f,'rb').read()).hexdigest(); w=dict([(os.path.basename(b).lower(),a.lower()) for a,b in re.findall(r'(?im)^([0-9a-f]{64})\s+\*?(\S+)',open(FZ+'/SHA256.txt').read())])
    for a,b in {'boot.exe':'bin/boot.exe','boot.pdb':'bin/boot.pdb','bsp_guest.exe':'bin/bsp_guest.exe','bsp_r4.dll':'bin/renderer/bsp_r4.dll',SW:'bin/clean/replace.ini'}.items(): print(a,'same' if w.get(a)==h(R+'/'+b) else 'DIFFERENT %s'%w.get(a))
