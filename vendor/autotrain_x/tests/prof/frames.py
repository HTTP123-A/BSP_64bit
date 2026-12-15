# frames.py RUN ... : real frame times with picture, one run after the other, under the lock "quiet" + all compiler and run slots (12 minutes at most in all). RUN = NAME:MISSION:SECONDS:MSAA[:prof]
# Copy of the package in obj/run/ft. No limiter, sync=0, speed 1, sound mixed without a sound card. Stops when the owner plays or touches the PC. Results obj/ft/NAME.log, .tsv (prof.exe), .gpu
import sys,os,threading,time,subprocess,ctypes as C,shutil,re
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock as L
want=[]
B=G+'\\obj\\run\\ft\\bin'; O=G+'\\obj\\ft'; os.makedirs(O,exist_ok=True); os.makedirs(B+'\\boot',exist_ok=True); K=C.windll.kernel32; NOW=0x08000000; HELP=os.path.normpath(G+'/../../../tools/autotest/helpers')
class I(C.Structure): _fields_=[('s',C.c_uint),('t',C.c_uint)]
def idle(): i=I(8,0); C.windll.user32.GetLastInputInfo(C.byref(i)); return (K.GetTickCount()-i.t&0xffffffff)/1000
class P(C.Structure): _fields_=[('size',C.c_uint32),('u',C.c_uint32),('pid',C.c_uint32),('heap',C.c_void_p),('mod',C.c_uint32),('thr',C.c_uint32),('parent',C.c_uint32),('pri',C.c_long),('fl',C.c_uint32),('exe',C.c_char*260)]
K.CreateToolhelp32Snapshot.restype=C.c_void_p
def child(p):
    h=C.c_void_p(K.CreateToolhelp32Snapshot(2,0)); e=P(size=C.sizeof(P)); r=None; ok=K.Process32First(h,C.byref(e))
    while ok:
        if e.parent==p and e.exe.lower()==b'boot.exe': r=e.pid
        ok=K.Process32Next(h,C.byref(e))
    K.CloseHandle(h); return r
def one(nm,mission,play,msaa,prof,left):
    r=G+'\\obj\\run\\ft\\'; w=lambda f,t: open(B+'\\boot\\'+f,'w').write(t)
    w('live.ini','own_folders=1\nwindow=1\ninput=1\npad=0\nsound=2\nfilms=1\n'); w('d3d9.ini','[d3d9]\nrenderer=2\nsync=0\nmsaa=%s\ntime_frames=200\n'%msaa)
    w('paths.txt','exe=%sbin\\bsp_guest.exe\nbase=C:\\BSP\\BSP_Source\\out\\game\noverlay=%suser\nargs=skipLogos skipTitle\nmission=%s\nplay=%s\nend=1\nlimit=%d\n'%(r,r,mission,play,left))
    x=r+'user\\xlive_stub.ini'; s=open(x,encoding='latin1').read(); open(x,'w',encoding='latin1').write(re.sub(r'(?m)^fps=\d+','fps=0',s))
    for n in('guest64.log','ft.tsv'):
        if os.path.exists(B+'\\'+n): os.remove(B+'\\'+n)
    env=dict(os.environ,G64_HIGH='1'); exe=B+'\\boot.exe'; t0=time.time(); gpu=open(O+'\\%s.gpu'%nm,'w')
    p=subprocess.Popen([G+'\\obj\\prof\\prof.exe','ft.tsv',play,'2',exe] if prof else [exe],cwd=B,env=env,creationflags=NOW,stdout=open(O+'\\%s.out'%nm,'w'),stderr=subprocess.STDOUT)
    smi=subprocess.Popen([r'C:\Windows\System32\nvidia-smi.exe','--query-gpu=timestamp,utilization.gpu,clocks.sm','--format=csv,noheader,nounits','-l','2'],stdout=gpu,creationflags=NOW); top=False; seen=late=False; asked=False; why=''
    ld=open(O+'\\%s.load'%nm,'w'); s0=times()
    while p.poll() is None:
        time.sleep(3); s1=times(); d=[y-x for x,y in zip(s0,s1)]; s0=s1; ld.write('%.0f s: PC load %.0f %%, compilers hold %d slots\n'%(time.time()-t0,100*(1-d[0]/max(1,d[1]+d[2])),sum(x[:2]=='cl' for x in want))); ld.flush()
        if not top and time.time()-t0>6: top='on top' in subprocess.run([sys.executable,'-B',HELP+'\\game_top.py'],capture_output=True,text=True,creationflags=NOW).stdout
        if not seen: lg=open(B+'\\guest64.log',errors='replace').read() if os.path.exists(B+'\\guest64.log') else ''; seen='first simulated frame' in lg; late=not seen and (time.time()-t0>75 or 'MessageBox' in lg)
        bad='the mission did not start' if late else 'stopped by hand' if os.path.exists(O+'\\STOP_NOW') else 'the owner plays' if L.playing() else 'somebody uses the PC' if idle()<8 else 'time is over' if time.time()-t0>left else ''
        if bad and not asked: asked=True; why=bad; b=child(p.pid) if prof else p.pid; print('STOP',bad,L.ask_end(b) if b else 'no boot.exe',flush=True)
    smi.terminate(); gpu.close()          # our own nvidia-smi
    for n,e in(('guest64.log','log'),('ft.tsv','tsv')):
        if os.path.exists(B+'\\'+n): shutil.copy(B+'\\'+n,O+'\\%s.%s'%(nm,e))
    print(nm,'exit',p.returncode,'%.0f s'%(time.time()-t0),'on top',top,why,flush=True); return not why
def times(): a=(C.c_ulonglong*3)(); K.GetSystemTimes(C.byref(a,0),C.byref(a,8),C.byref(a,16)); return list(a)
def main():
    runs=[x.split(':') for x in sys.argv[1:]]; held=[]
    if L.playing() or idle()<300: sys.exit('REFUSED: the owner plays or used the PC %.0f s ago'%idle())
    T=time.time()
    try:
        want[:]=['quiet','screen','gate']+['run%d'%k for k in range(L.RUNS)]+['lead%d'%k for k in range(5)]+['cl%d'%k for k in range(L.CLS)]
        over=[]
        def grab():      # whatever becomes free is ours at once, also while the runs go on
            while not over:
                for n in list(want):
                    l=L.Lock([n])
                    if l.tryit(): held.append(l); want.remove(n); n[:2]=='cl' and print('%4.0f s: %s, %d compiler slots left'%(time.time()-T,n,sum(x[:2]=='cl' for x in want)),flush=True)
                time.sleep(.02)
        g=threading.Thread(target=grab); g.start()
        while want and time.time()-T<float(os.environ.get('WAIT','90')): time.sleep(.5)
        t1=time.time(); print('begin after %.0f s, not got: %s'%(t1-T,want or 'none'),flush=True)
        for r in runs:
            left=float(os.environ.get('BUDGET','720'))-(time.time()-T)
            if left<float(r[2])+60: print('no time for',r[0]); continue
            if not one(r[0],r[1],r[2],r[3],len(r)>4,int(left)-12): break
    finally:
        if 'g' in dir(): over.append(1); g.join()
        for l in held: l.__exit__()
        print('given back after %.0f s'%(time.time()-T),flush=True)
    L.check(T)
if __name__=='__main__': main()
