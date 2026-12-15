# train.py EXE SWITCHES [MISSION ...] [play=60,300] [show=IJN11] [OUT=obj/train_off.ini] : the gate of a build.
# Rounds: every mission 60 s game time, then every mission 300 s (play=), x2, picture on, real exit, up to 3 at once. show = the mission with a window in front on this PC (picture and sound real, no input); show=0 none.
# A STOP whose stack names one of our functions (log line "clean: ADDRESS=module/name ...", innermost first): that function is switched off for all later starts and the mission starts again, at most 6 times. Notes: off_found.tsv. Switch file with all of them off: OUT
# PASS = RESULT line there, no STOP, exit code 0 through WinMain, no new file in the game folders (run_lock.check, in auto.py). While it runs the lanes share 3 compiler slots (lock "few").
import sys,os,subprocess,re,concurrent.futures as F,threading,time,hashlib,ctypes as C,ctypes.wintypes as W
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock
kv=dict(x.split('=',1) for x in sys.argv[3:] if '=' in x); ALL=[x for x in sys.argv[3:] if '=' not in x] or ['IJN01','IJN15','IJN30','USN15','USN20']; EXE,SW=sys.argv[1],sys.argv[2]; OUT=kv.get('OUT','obj/train_off.ini'); SHOW=kv.get('show',ALL[0])
WHOLE={'shared_memory','lua64','crt_memory','physics','convex_file'}   # parts that only work as a whole: the part is switched off, not the function
off={}; mx=threading.Lock(); sha=hashlib.sha256(open(EXE,'rb').read()).hexdigest()[:12]
def switches(path):   # SW is read again at every start: a line added there counts from the next start on
    base=open(SW,encoding='latin1').read().rstrip('\n')
    with mx: L=['%s=0 ; %s'%x for x in off.items()]
    k={l.split('=')[0] for l in L}; B=[l for l in base.split('\n') if l.split('=')[0].strip() not in k]
    open(path,'w',encoding='latin1').write('\n'.join(B+(['; switched off by tests/boot/train.py'] if L else [])+L)+'\n'); return path
def top(exe):   # the game window in front of everything else (tools/autotest/helpers/game_top.py knows only boot.exe)
    u=C.WinDLL('user32'); k=C.WinDLL('kernel32'); k.OpenProcess.restype=W.HANDLE; u.SetWindowPos.argtypes=[W.HWND,W.HWND]+[C.c_int]*4+[W.UINT]; hit=[]
    def f(h,l):
        if u.IsWindowVisible(h):
            p=W.DWORD(); u.GetWindowThreadProcessId(h,C.byref(p)); b=C.create_unicode_buffer(500); n=W.DWORD(500); q=k.OpenProcess(0x1000,0,p.value)
            if q:
                k.QueryFullProcessImageNameW(W.HANDLE(q),0,b,C.byref(n)); k.CloseHandle(W.HANDLE(q))
                if b.value.lower().endswith(exe): u.SetWindowPos(h,-1,0,0,0,0,0x0013|0x0040); hit.append(h)
        return True
    u.EnumWindows(C.WINFUNCTYPE(C.c_bool,W.HWND,W.LPARAM)(f),0); return bool(hit)
def once(m,play):
    n='train_'+m; o='obj/%s.out'%n; live='obj/run/%s/live.txt'%n
    if os.path.exists(live): os.remove(live)
    p=subprocess.Popen([sys.executable,'-B','auto.py',n,'build=0','exe='+EXE,'mission='+m,'play=%s'%play,'speed=2','clean=1','picture=1','end=2','limit=1800','show=%d'%(m==SHOW),'switches='+switches('obj/train_sw_%s.ini'%m)],stdout=open(o,'w'),stderr=subprocess.STDOUT,creationflags=0x08000000); seen=0
    while p.poll() is None:
        time.sleep(1)
        if m==SHOW and seen<40 and top('boot_%s.exe'%n.lower()): seen+=1
    try: t=open(live,errors='replace').read()
    except OSError: t=''
    u=open(o,errors='replace').read(); res=re.search(r'MISSION RESULT.*',t); st=re.search(r'STOP:.*',t); ok=bool(res) and not st and 'MISSION real exit' in t and re.search(r'^end: 0\s*$',u,re.M) is not None and 'GAME FOLDER' not in u
    c=re.search(r'\]   clean:(.*)',t); return ok,res[0] if res else '',st[0] if st else '',re.findall(r'([0-9A-F]{8})=([^/\s]+)/(\S+)',c[1]) if c else [],u.strip()[-200:]
def one(m,play):
    for k in range(7):
        had=set(off); ok,res,st,cl,end=once(m,play)
        if ok or k==6: break
        with mx:
            new=set(off)-had; pick=next((x for x in cl if x[0] not in had and x[1] not in had),None)
            if not st or not pick: break
            va,mod,name=pick; key=mod if mod in WHOLE else va
            if key not in off:
                off[key]='%s %s'%(mod,name); open('off_found.tsv','a').write('\t'.join([time.strftime('%d.%m %H:%M'),sha,m,'%ss'%play,key,mod,name,st,' '.join('='.join(x[:2]) for x in cl[:6])])+'\n'); print('OFF  %s %s %s/%s | %s'%(m,key,mod,name,st),flush=True)
    return '%s %s %ss%s | %s%s'%('PASS' if ok else 'FAIL',m,play,' (start %d)'%(k+1) if k else '',res or 'no result; '+end,' | '+st if st else '')
with run_lock.Lock(['few'],5), F.ThreadPoolExecutor(3) as p:
    for play in kv.get('play','60,300').split(','):
        R=[]
        for l in p.map(lambda m:one(m,play),ALL): print(l,flush=True); R.append(l)
        if any(l.startswith('FAIL') for l in R): print('round of %s s not clean: stopped here'%play,flush=True); break
    else: print('GATE PASS')
print('switch file:',switches(OUT),'| switched off:',', '.join('%s (%s)'%x for x in off.items()) or 'nothing')
