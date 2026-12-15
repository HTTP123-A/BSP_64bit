# link.py OUTDIR [source.cpp ...] : private boot.exe from the objects of the last full build, with these host sources compiled in place of the same-named ones
import sys,os,glob,subprocess
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/../..'); sys.path.insert(0,'boot'); import run_lock
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
tool=lambda n:next(p+'\\'+n for p in P if os.path.exists(p+'\\'+n)); D=sys.argv[1]; os.makedirs(D,exist_ok=True); O={}
for d in('runtime','eh','imports','d3d9','patches','boot','clean'):
    for e in('cpp','asm'):
        for f in sorted(glob.glob('%s/*.%s'%(d,e))): b=os.path.basename(f).rsplit('.',1)[0]; O[b]='obj/rt/%s.obj'%b
for f in sys.argv[2:]:
    b=os.path.basename(f).rsplit('.',1)[0]; o=D+'/'+b+'.obj'; O[b]=o
    with run_lock.cl(): r=subprocess.run([tool('cl.exe'),'/nologo','/c',f,'/Fo'+o,'-O2','-GS-','-EHsc','-std:c++20','-W3','-Iruntime','-Iimports','-Id3d9'],env=env,capture_output=True,text=True,timeout=600,creationflags=0x08000040)
    if r.returncode or 'warning' in r.stdout: print(r.stdout[-2500:])
    if r.returncode: sys.exit(1)
miss=[o for o in O.values() if not os.path.exists(o)]; print('missing',miss) if miss else None
L=['/OUT:%s/boot.exe'%D,'/DEBUG','/PDB:%s/boot.pdb'%D,'/STACK:67108864','/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/INCREMENTAL:NO','/OPT:NOREF,NOICF',*O.values(),os.environ.get('GAME','game_core/game_core.lib')]+(['/WHOLEARCHIVE:clean/clean.lib'] if os.path.exists('clean/clean.lib') else [])+'user32.lib advapi32.lib ole32.lib winmm.lib shell32.lib dbghelp.lib gdi32.lib ws2_32.lib powrprof.lib shlwapi.lib'.split()
open(D+'/link.rsp','w').write('\n'.join('"%s"'%x for x in L)); r=subprocess.run([tool('link.exe'),'/nologo','@%s/link.rsp'%D],env=env,capture_output=True,text=True,timeout=600,creationflags=0x08000020)
print('\n'.join(l for l in r.stdout.splitlines() if 'LNK4281' not in l and 'LNK4254' not in l)[-2000:],r.returncode); sys.exit(r.returncode)
