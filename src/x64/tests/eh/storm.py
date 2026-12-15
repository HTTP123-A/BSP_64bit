# storm.py [build] [rounds=2000] : thread storm test of eh/threads.cpp (storm.cpp). Needs one translated set of tests/eh/run.py (obj/eh/o2/gen; python -B tests/eh/run.py o2 makes it). "build" = only build
import sys,os,subprocess,glob
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/../..'); sys.path.insert(0,'boot'); import run_lock
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';'); tool=lambda t:next(p+'\\'+t for p in P if os.path.exists(p+'\\'+t))
D='obj/eh/storm'; os.makedirs(D,exist_ok=True); O=glob.glob('obj/eh/o2/gen/*.obj'); hh=max(os.path.getmtime(x) for x in glob.glob('runtime/*.h')+glob.glob('eh/*.h')+glob.glob('imports/*.h')+['clean/lowstack.h'])
def sh(*c):
    r=subprocess.run([tool(c[0])]+list(c[1:]),env=env,capture_output=True,text=True,errors='replace',creationflags=0x08000040)
    if r.returncode: print((r.stdout+r.stderr)[-2500:]); sys.exit(1)
if not O: sys.exit('no obj/eh/o2/gen: run python -B tests/eh/run.py o2 first')
for f in sorted(glob.glob('runtime/*.cpp')+glob.glob('runtime/*.asm')+glob.glob('eh/*.cpp')+glob.glob('imports/imp_kernel32*.cpp')+['clean/lowstack.asm','tests/eh/storm.cpp','tests/eh/test_shims.cpp']):
    o=D+'/'+os.path.basename(f).rsplit('.',1)[0]+'.obj'; O.append(o)
    if os.path.exists(o) and os.path.getmtime(o)>max(hh,os.path.getmtime(f)): continue
    with run_lock.cl(): sh('ml64.exe','/nologo','/c','/Fo'+o,f) if f.endswith('.asm') else sh('cl.exe','/nologo','/EHsc','/std:c++20','/GS-','/Iruntime','/c','/O2','/W3',f,'/Fo'+o)
sh('link.exe','/nologo',*O,'/OUT:'+D+'/storm.exe','/DEBUG','/PDB:'+D+'/storm.pdb','/STACK:67108864','/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/INCREMENTAL:NO',*'user32.lib advapi32.lib ole32.lib winmm.lib shell32.lib dbghelp.lib gdi32.lib shlwapi.lib'.split())
print('built'); n=next((x[7:] for x in sys.argv if x.startswith('rounds=')),'2000')
def left(): return [l for l in subprocess.run(['tasklist','/FO','CSV','/NH'],capture_output=True,text=True).stdout.splitlines() if l.lower().startswith('"storm')]
if 'build' not in sys.argv:      # nothing is ended by force from here: every wait in storm.cpp has a limit. Blocks of 200 rounds, after each one look for a process that stayed
    import time; todo=int(n); b=0
    while todo>0:
        with run_lock.run():
            if left(): sys.exit('a storm process is still there: '+str(left()))
            k=min(200,todo); b+=1; t=time.time(); p=subprocess.Popen([os.path.abspath(D+'/storm.exe'),os.path.abspath('obj/eh/o2/image.bin'),str(k)],cwd=D,creationflags=0x08000000,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
            try: out,_=p.communicate(timeout=180)
            except subprocess.TimeoutExpired: sys.exit('block %d: no end after 180 s, process %d left alone'%(b,p.pid))
            time.sleep(1); x=left(); print('block %d: %d rounds, exit %s, %.1f s, left over %s | %s'%(b,k,p.returncode,time.time()-t,x or 'none',([l for l in out.splitlines() if 'rounds of' in l] or out.splitlines()[-1:] or [''])[0][:220]),flush=True)
            if x or p.returncode: sys.exit('STOPPED')
            late=[l for l in out.splitlines() if 'has not started' in l and '4294967295' not in l]   # 4294967295 ms = -1: a false alarm of eh/threads.cpp expect()
            if late: sys.exit('a thread did not start: '+late[0])
        todo-=k
    print('ALL GOOD')
