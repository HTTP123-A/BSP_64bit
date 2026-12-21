# run_lock.py : who may run and compile on this PC. Windows file locks in %LOCALAPPDATA%/bsp_locks: they vanish with the process that holds them.
#   python -B boot/run_lock.py run ./boot.exe ...       a functional run (no picture or hidden): up to 3 at once. Every run needs its OWN folder: exe copy, boot/ files, overlay (= saves), logs: see new_run()
#   python -B boot/run_lock.py alone ./boot.exe ...     a run with a visible window, real sound or input: one at a time, beside the others
#   python -B boot/run_lock.py cl cl.exe ...            one of the 10 compiler slots for all lanes together (3 while missions are judged), idle priority
#   in a script: sys.path.insert(0,'boot'); import run_lock;   with run_lock.run(): ...   with run_lock.alone(): ...   with run_lock.cl(): ...
#   new_run('name', mission='IJN11', play=60, ...) makes obj/run/name with a copy of boot.exe and its settings; start boot.exe there (returns its path)
import msvcrt,os,sys,time,subprocess,shutil
G=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); D=os.path.join(os.environ.get('LOCALAPPDATA') or G,'bsp_locks'); os.makedirs(D,exist_ok=True)   # one place for every lane and worktree of this PC (it was obj/locks of each tree: a lock dir in the source tree, and not shared)
RUNS=3; CLS=10
HOLD=os.path.join(G,'obj','HOLD.txt')
def hold():
    """tools/autotest/helpers/hangwatch.py writes this file when a program of ours hangs in the kernel: then no new run starts, in any lane. Compiling goes on. Only the coordinator takes it away"""
    if os.path.exists(HOLD): sys.exit('HOLD: no new run, a program hangs (obj/HOLD.txt):\n'+open(HOLD,errors='replace').read()[:1500])
class Lock:
    """one of the named locks; wait = seconds, then go on without it"""
    def __init__(s,names,wait=None): s.n=names; s.f=None; s.w=wait
    def tryit(s):
        if any(n in('gate','screen') or n.startswith('run') for n in s.n): hold()
        for n in s.n:
            f=open(os.path.join(D,n),'a+b'); f.seek(0)
            try: msvcrt.locking(f.fileno(),msvcrt.LK_NBLCK,1); s.f=f; return True
            except OSError: f.close()
        return False
    def __enter__(s):
        t=time.time(); said=False
        while not s.tryit():
            if s.w is not None and time.time()-t>s.w: break
            if not said and time.time()-t>20: said=True; print('waiting for lock',s.n,file=sys.stderr,flush=True)
            time.sleep(.2)
        return s
    def __exit__(s,*a):
        if s.f: s.f.seek(0); msvcrt.locking(s.f.fileno(),msvcrt.LK_UNLCK,1); s.f.close(); s.f=None
GUARD=(r'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific',r'C:\BSP\BSP_Source\out\game')
OWN=('user','logs','bin','boot.ini','_ultra_tools')   # in out\game: what the installed 64-bit game writes while the owner plays; not judged
def changed(t0):
    """files and folders in the two game folders that were made or written after t0: there must be none"""
    out=[]; todo=list(GUARD)
    while todo:
        d=todo.pop()
        try: E=list(os.scandir(d))
        except OSError: continue
        for e in E:
            if d==GUARD[1] and e.name.lower() in OWN: continue
            try:
                x=e.stat()
                if e.is_dir(follow_symlinks=False): todo.append(e.path); new=x.st_ctime>t0
                else: new=max(x.st_mtime,x.st_ctime)>t0
                if new: out.append(e.path)
            except OSError: pass
    return out
def check(t0):
    c=changed(t0); o=[x for x in c if x.startswith(GUARD[1])]
    if any(x.lower().endswith(('\\bsp_ultra.log','\\bsp_debug.log','\\bsp_entry.log')) for x in o): print('out\\game: the 32-bit game ran there meanwhile, %d files of it not judged'%len(o)); c=[x for x in c if x not in o]
    if c: sys.exit('GAME FOLDER CHANGED during the run (read only for us; out\\game: perhaps by another program):\n   '+'\n   '.join(c[:40]))
class Shared:
    def __enter__(s):
        with Lock(['gate']): s.l=Lock(['run%d'%k for k in range(RUNS)]); s.l.__enter__()   # an exclusive run holds the gate
        s.t0=time.time(); return s
    def __exit__(s,*a): s.l.__exit__(); check(s.t0)
class Alone:
    """a visible window, real sound or input: one at a time (lock "screen") and one of the run slots. Other runs and compilers go on (clean frame times are taken on the laptop)"""
    def __enter__(s): s.k=Lock(['screen']); s.k.__enter__(); s.r=Shared(); s.r.__enter__(); return s
    def __exit__(s,*a):
        s.k.__exit__(); s.r.__exit__()
def held(n):
    """somebody holds this lock now"""
    l=Lock([n])
    if l.tryit(): l.__exit__(); return False
    return True
class Cl:
    """compiler slot. While missions are judged (tests/boot/train.py holds the lock "few") the lanes share 3 slots, else 10. LEAD=1 in the environment: one of 5 more slots, only for the common build"""
    def __enter__(s):
        if os.environ.get('LEAD'): s.l=Lock(['lead%d'%k for k in range(5)]); s.l.__enter__(); return s
        while True:
            s.l=Lock(['cl%d'%k for k in range(3 if held('few') else CLS)])
            if s.l.tryit(): return s
            time.sleep(.3)
    def __exit__(s,*a): s.l.__exit__()
def run(): return Shared()
def alone(): return Alone()
def cl(): return Cl()
def ask_end(pid):
    """sets the stop event of a boot.exe (pid of the process we started): it then leaves in order, exit code 98. Never end a boot.exe from outside: on 14 Dec 2026 two stayed in the kernel"""
    import ctypes; k=ctypes.windll.kernel32; k.OpenEventW.restype=ctypes.c_void_p; h=k.OpenEventW(2,0,'Local\\BSP_x64_stop_%d'%pid)
    if not h: return False
    k.SetEvent(ctypes.c_void_p(h)); k.CloseHandle(ctypes.c_void_p(h)); return True
def playing(): return subprocess.run([r'C:\Program Files\Git\bin\bash.exe','/c/BSP/Battlestation Pacifics/MOD/tools/autotest/helpers/playing.sh']).returncode==0
def new_run(name,exe='boot.exe',live=dict(sound=2,films=1),picture=False,clean=False,switches='clean/replace.ini',**kv):
    """obj/run/name: exe copy, boot/paths.txt, boot/live.ini, boot/d3d9.ini, overlay game/ (kept between runs unless clean=True)"""
    R=os.path.join(G,'obj','run',name); os.makedirs(os.path.join(R,'boot'),exist_ok=True)
    if clean: shutil.rmtree(os.path.join(R,'game'),ignore_errors=True)
    os.makedirs(os.path.join(R,'game'),exist_ok=True); out=os.path.join(R,'boot_%s.exe'%name); shutil.copy2(os.path.join(G,exe),out)
    rthread=kv.pop('render_thread',os.environ.get('RENDER_THREAD','1')); every=kv.pop('shot_every','')   # a picture every n frames instead of the list
    s=dict(exe=os.path.join(G,'obj','bsp_guest.exe'),base=r'C:\BSP\BSP_Source\out\game',overlay=os.path.join(R,'game'),limit=560,args='skipLogos skipTitle'); s.update(kv)
    open(os.path.join(R,'boot','paths.txt'),'w').write(''.join('%s=%s\n'%x for x in s.items()))
    open(os.path.join(R,'boot','live.ini'),'w').write(''.join('%s=%s\n'%x for x in live.items()))
    b=os.path.join(G,'imports','films','bink64','bink64.dll')
    if os.path.exists(b): shutil.copy2(b,os.path.join(R,'bink64.dll'))
    p=os.path.join(R,'boot','d3d9.ini')
    Z=os.path.dirname(os.path.join(G,exe)); Z=Z if os.path.exists(os.path.join(Z,'bsp_r4.dll')) else os.path.join(G,'renderer')   # a frozen build brings its own renderer
    open(p,'w').write('[d3d9]\nrenderer=%d\nlib=%s\nanalysis=%s\nmsaa=4\nsync=0\nshot_dir=%s\nshots=%s\n'%(2 if picture else 0,*(os.path.join(Z,x) for x in('bsp_r4.dll','analysis')),R,'' if every else ','.join(str(k) for k in range(600,40000,1500)))+('shot_every=%s\n'%every if every else '')+'render_thread=%s\n'%rthread+'overlay=%d\n'%(str(live.get('window','0'))=='1'))   # overlay: the line with the frame rate, in every visible run
    if os.path.isdir(os.path.join(G,'clean')) and os.path.exists(os.path.join(G,'clean','replace.ini')): os.makedirs(os.path.join(R,'clean'),exist_ok=True); shutil.copyfile(os.path.join(G,switches),os.path.join(R,'clean','replace.ini'))
    return out
if __name__=='__main__':
    with {'run':run,'alone':alone,'cl':cl}[sys.argv[1]]():
        if sys.argv[1]!='cl' and playing(): sys.exit('the owner plays: no run')
        sys.exit(subprocess.run(sys.argv[2:]).returncode)
