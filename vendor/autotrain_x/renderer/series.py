# series.py MISSION:SECONDS ... [back=1] : frame times of several frozen builds one after the other, hidden, 1080p, while we hold the lock "quiet", all compiler slots and all run slots (BUDGET seconds in all, 720).
# The builds: series.txt beside the first line "G64_SERIES" or obj/series.txt: NAME|exe|dll folder|replace.ini|key=value;key=value of d3d9.ini|key=value;... of replace.ini
import ctypes as C,os,sys,subprocess,threading,time,re,shutil
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); G=os.path.join(os.path.dirname(H),'guest64'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock as L
T=time.time(); BUDGET=float(os.environ.get('BUDGET','720')); B=[l.rstrip('\n').split('|') for l in open(H+'/obj/'+os.environ.get('SERIES','series.txt')) if l.strip() and l[0]!='#']; M=[a.split(':') for a in sys.argv[1:] if ':' in a]; back='back=1' in sys.argv
if L.playing(): sys.exit('REFUSED: the owner plays')
def load(): a=(C.c_ulonglong*3)(); C.windll.kernel32.GetSystemTimes(C.byref(a,0),C.byref(a,8),C.byref(a,16)); return list(a)   # idle, kernel with idle, user
def one(b,m,sec):
    name,exe,dlls,sw,ini,rep=b; pairs=lambda s:dict(x.split('=',1) for x in s.split(';') if x); kv=pairs(ini); kv.update(time_frames='200',overlay='0',shot_clock='20')
    x=L.new_run('ser_%s_%s'%(name,m),exe=os.path.relpath(exe,G),picture=True,clean=True,switches=os.path.relpath(sw,G),mission=m,play=sec,speed='1',end='2',limit='200'); R=os.path.dirname(x)
    p=R+'/boot/d3d9.ini'; t=[l for l in open(p).read().splitlines() if l.split('=')[0] not in(*kv,'shots','lib','analysis')]+['lib='+dlls+'\\bsp_r4.dll','analysis='+H.replace('/','\\')+'\\obj\\gpu\\analysis']+['%s=%s'%i for i in kv.items()]; open(p,'w').write('\n'.join(t)+'\n')
    r=pairs(rep); p=R+'/clean/replace.ini'; t=[l for l in open(p).read().splitlines() if l.split('=')[0] not in r]+['%s=%s'%i for i in r.items()]; open(p,'w').write('\n'.join(t)+'\n')
    with open(R+'/live.txt','wb') as f:
        l0=load()
        q=subprocess.Popen([x],stdout=f,stderr=f,cwd=R,creationflags=0x08000020); C.windll.kernel32.SetProcessAffinityMask(C.c_void_p(int(q._handle)),C.c_size_t(0xFFF));  t0=time.time()
        while q.poll() is None:
            time.sleep(1)
            if time.time()-t0>200 or time.time()-T>BUDGET or L.playing(): L.ask_end(q.pid); print('asked to end',name,m,flush=True); q.wait(60)
    o=open(R+'/live.txt','rb').read().decode('mbcs','replace'); print('==',name,m,'rc',q.returncode,'%.0f s'%(time.time()-t0),'| PC load %.0f %% |'%(100*(1-(load()[0]-l0[0])/max(1,sum(load()[1:])-sum(l0[1:])))),'helper not ready:',o.count('a helper is not ready'))
    for l in o.splitlines():
        k=re.search(r'frames a second, .*',l); c=re.search(r'mission clock ([\d.]+)',l)
        if 'MISSION RESULT' in l: print('  ',l[l.index('MISSION'):][:170])
        elif k and c and float(c[1])>3: print('  ',re.sub(r'.*frame (\d+): ',r'\1: ',l)[:260])
    sys.stdout.flush()
want=['quiet','screen','gate']+['run%d'%k for k in range(L.RUNS)]+['lead%d'%k for k in range(5)]+['cl%d'%k for k in range(L.CLS)]; held=[]; over=[]
def grab():
    while not over:
        for n in list(want):
            l=L.Lock([n])
            if l.tryit(): held.append(l); want.remove(n)
        time.sleep(.02)
g=threading.Thread(target=grab); g.start()
try:
    while [n for n in want if n[:3] in('run','gat','qui')] and time.time()-T<400: time.sleep(.5)
    if [n for n in want if n[:3] in('run','gat','qui')]: sys.exit('other runs still go on: not started')
    T1=T; T=time.time()                                        # the 12 minutes count from here
    while want and time.time()-T<60: time.sleep(.5)
    print('begin after %.0f s, not got: %s'%(time.time()-T1,want or 'none'),flush=True); plan=[(b,m) for m in M for b in B if b[0]!='all']+[(b,m) for m in M for b in B if b[0]=='all']   # 'all' = never run before: last
    if back: plan+=plan[::-1]
    for b,(m,sec) in plan:
        if BUDGET-(time.time()-T)<float(sec)+65: print('no time for',b[0],m); continue
        one(b,m,sec)
finally:
    over.append(1); g.join(); [l.__exit__() for l in held]; print('given back after %.0f s'%(time.time()-T),flush=True)
