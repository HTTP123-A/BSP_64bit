# auto.py name [key=value ...]: build, then run a copy of boot.exe in obj/run/name (log obj/run/name/live.txt). When it stops at a function nobody translated: translate it, build, run again.
#   keys of boot/paths.txt: mission=IJN11,IJN31 play=60 end=1 dump=20 fixed=1 limit=560 ...; build=0 = run what is there; picture=1; clean=1 = empty overlay; show=1 = real window and sound, no input; switches=boot/b2_replace.ini = file used as clean/replace.ini
import subprocess,sys,re,os; os.environ.setdefault('J','6')
os.chdir(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0,'boot'); import run_lock
name=sys.argv[1] if len(sys.argv)>1 else 'lead'; kv=dict(dict(limit=560),**dict(a.split('=',1) for a in sys.argv[2:])); B=kv.pop('build','1')=='1'; P=kv.pop('picture','0')=='1'; CL=kv.pop('clean','0')=='1'; SW=kv.pop('switches','clean/replace.ini'); SHOW=kv.pop('show','0')=='1'; seen=set(); T=int(kv['limit'])+60
def sh(*a): return subprocess.run([sys.executable,'-B',*a],capture_output=True,text=True,errors='replace').stdout
def build():
    g=sh('lifter/gen_more.py'); b=sh('build.py')
    if 'FAIL' in b or 'LNK' in b: print(b[-1500:]); sys.exit(1)
    return g.strip()
if run_lock.playing(): sys.exit('the owner plays: no run')
if B: build()
for k in range(25):
    with (run_lock.alone() if SHOW else run_lock.run()):
        x=run_lock.new_run(name,picture=P,clean=CL,switches=SW,**(dict(live=dict(sound=1,films=1,window=1)) if SHOW else {}),**kv); R=os.path.dirname(x); L=R+'/live.txt'; print('running in',R,flush=True)
        with open(L,'wb') as f:
            p=subprocess.Popen([x],stdout=f,stderr=f,cwd=R,creationflags=0x08000000)   # no console window
            try: rc=p.wait(T)
            except BaseException as e:   # boot.exe starts itself a second time: end both
                run_lock.ask_end(p.pid)
                try: rc=p.wait(25)
                except subprocess.TimeoutExpired: print('STUCK: process %d did not leave 25 s after the stop event; not ended by force, please report it'%p.pid,flush=True)
                rc='still running after %d s'%T
                if not isinstance(e,subprocess.TimeoutExpired): raise
    o=open(L,'rb').read().decode('mbcs','replace'); m=re.search(r'STOP: call of (\w{8}): no C\+\+ there',o)
    if not B or not m or m[1] in seen or not(0x401000<=int(m[1],16)<0x1261000): break
    seen.add(m[1]); open('lifter/extra_vas.txt','a').write(m[1]+' run\n'); print('added',m[1],build(),flush=True)
L=[l for l in o.splitlines() if 'MISSION' in l or 'STOP' in l]; print('\n'.join(l[:300] for l in L[-40:]))
i=o.find('STOP'); print(o[i:i+3000] if i>=0 else ''); print('end:',rc)
