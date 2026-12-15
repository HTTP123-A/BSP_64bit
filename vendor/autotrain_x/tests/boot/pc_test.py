# pc_test.py NAME "ini;lines" step step ... : the package copy obj/run/pc_b2 on this PC with a real window, input and sound (steps: package/probe.cpp). Refuses while the owner plays or used the PC in the last 5 minutes.
# Lists every file outside the package folder that is newer than the start in Documents, AppData\...\Battlestations* and the game folders. Pictures and logs -> obj/pc/NAME
import sys,os,subprocess,ctypes,time,shutil,glob
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock
name,ini,steps=sys.argv[1],sys.argv[2],sys.argv[3:]; P=os.path.join(G,'obj','run','pc_b2'); O=os.path.join(G,'obj','pc',name); shutil.rmtree(O,ignore_errors=True); os.makedirs(O)
class I(ctypes.Structure): _fields_=[('s',ctypes.c_uint),('t',ctypes.c_uint)]
def idle(): i=I(8,0); ctypes.windll.user32.GetLastInputInfo(ctypes.byref(i)); return (ctypes.windll.kernel32.GetTickCount()-i.t&0xffffffff)/1000
FOREIGN=[]
def watch():   # input that does not come from probe.exe (it marks its own with 0x42535054): somebody used this PC or a remote screen during the test
    import ctypes.wintypes as W; u=ctypes.WinDLL('user32'); k=ctypes.WinDLL('kernel32'); P_=ctypes.c_void_p; H=ctypes.WINFUNCTYPE(ctypes.c_ssize_t,ctypes.c_int,W.WPARAM,W.LPARAM); u.CallNextHookEx.argtypes=[P_,ctypes.c_int,W.WPARAM,W.LPARAM]; u.CallNextHookEx.restype=ctypes.c_ssize_t; u.SetWindowsHookExW.argtypes=[ctypes.c_int,H,P_,W.DWORD]; u.SetWindowsHookExW.restype=P_; k.GetModuleHandleW.restype=P_
    class M(ctypes.Structure): _fields_=[('x',W.LONG),('y',W.LONG),('data',W.DWORD),('flags',W.DWORD),('time',W.DWORD),('extra',ctypes.c_size_t)]
    class K(ctypes.Structure): _fields_=[('vk',W.DWORD),('scan',W.DWORD),('flags',W.DWORD),('time',W.DWORD),('extra',ctypes.c_size_t)]
    def f(T,name):
        def g(n,w,l):
            if n>=0 and T.from_address(l).extra!=0x42535054: FOREIGN.append((time.time(),name if w!=0x200 else 'mouse move'))
            return u.CallNextHookEx(None,n,w,l)
        return H(g)
    a,b=f(K,'key'),f(M,'mouse button'); watch.keep=(a,b); u.SetWindowsHookExW(13,a,k.GetModuleHandleW(None),0); u.SetWindowsHookExW(14,b,k.GetModuleHandleW(None),0); m=W.MSG()
    while u.GetMessageW(ctypes.byref(m),None,0,0)>0: pass
NET=set(); SEEN=set(); stop=False; LIBS=set()
def net():   # every half second: TCP / UDP sockets of the two programs, and the network libraries loaded in them
    while not stop:
        ids={l.split('","')[1] for l in subprocess.run(['tasklist','/FO','CSV','/NH'],capture_output=True,text=True,creationflags=0x08000000).stdout.splitlines() if l.startswith(('"boot.exe','"Battlestations Pacific x64'))}; SEEN.update(ids)
        if ids:
            for l in subprocess.run(['netstat','-ano'],capture_output=True,text=True,creationflags=0x08000000).stdout.splitlines():
                if l.split() and l.split()[-1] in ids: NET.add(' '.join(l.split()))
            for i in ids:
                for l in subprocess.run(['tasklist','/M','/FI','PID eq '+i,'/FO','CSV','/NH'],capture_output=True,text=True,creationflags=0x08000000).stdout.lower().replace('"',',').split(','):
                    if l.strip() in('ws2_32.dll','mswsock.dll','winhttp.dll','wininet.dll','dnsapi.dll','urlmon.dll'): LIBS.add(l.strip())
        time.sleep(.5)
base=open('obj/pkg/BSP64/boot.ini',encoding='utf-8-sig').read()
with run_lock.Lock(['screen']):   # one visible run at a time, also the only user of the start program; no run slot: it waits for nobody
    if run_lock.playing(): sys.exit('REFUSED: the owner plays')
    L='obj/pc/last'; ours=time.time()-os.path.getmtime(L) if os.path.exists(L) else 0   # keys of our own last test count as input too
    if not os.environ.get('PC_FREE') and idle()<300 and not (ours and idle()>ours-3): sys.exit('REFUSED: somebody used this PC %.0f s ago'%idle())
    open(P+'/boot.ini','w',encoding='utf-8-sig',newline='\r\n').write(base+'\nbox=0\n'+'\n'.join(x for x in ini.split(';') if x)+'\n'); shutil.rmtree(P+'/logs',ignore_errors=True)
    import threading; T=threading.Thread(target=net); T.start(); threading.Thread(target=watch,daemon=True).start()
    def top():   # the game window in front of everything else
        for _ in range(8):
            time.sleep(4)
            if 'on top' in subprocess.run([sys.executable,'-B',os.path.normpath(G+'/../../../tools/autotest/helpers/game_top.py')],capture_output=True,text=True,creationflags=0x08000000).stdout: return
    threading.Thread(target=top,daemon=True).start(); t0=time.time(); subprocess.run([G+'/obj/pkg/probe.exe',P+r'\Battlestations Pacific x64.exe',O,*steps],creationflags=0x08000000); open(L,'w').close(); stop=True; T.join()
    U=os.path.expanduser('~'); new=[]
    D=[U+r'\Documents',U+r'\OneDrive\Documents',r'C:\BSP\BSP_Source\out\game']+[x for r in('Local','Roaming','LocalLow') for x in glob.glob(U+'\\AppData\\'+r+'\\*') if any(k in x.lower() for k in('battlestation','bsp','eidos','xlive'))]
    for d in D:
        for a,_,F in os.walk(d):
            for f in F:
                try:
                    if os.path.getmtime(os.path.join(a,f))>t0: new.append(os.path.join(a,f))
                except OSError: pass
if os.path.isdir(P+'/logs'): shutil.copytree(P+'/logs',O+'/logs')
print(open(O+'/probe.txt',errors='replace').read()); print('written outside the package folder:',new or 'nothing')
print('sockets of',len(SEEN),'processes:',sorted(NET) or 'none','; network libraries loaded:',sorted(LIBS) or 'none')
t=open(O+'/probe.txt',errors='replace').read(); w=steps[-1]
F=[x for x in FOREIGN if x[1]!='mouse move']; n=len(FOREIGN)-len(F)
if os.path.exists(O+'/logs/start.txt'): print('start program says:',open(O+'/logs/start.txt',encoding='utf-8').read())
if F or n>20:   # spoilt, not failed: once more when nobody has touched anything for a minute, 3 times at most
    k=int(os.environ.get('PC_TRY','1')); print('EXIT SPOILT: somebody else used mouse or keyboard during the test (%d keys or buttons, %d moves, first after %.0f s), try %d'%(len(F),n,(F or FOREIGN)[0][0]-t0,k),flush=True)
    if k<3:
        while idle()<60: time.sleep(2)
        sys.exit(subprocess.run([sys.executable,'-B',*sys.argv],env=dict(os.environ,PC_TRY=str(k+1))).returncode)
elif w=='w:10': print('EXIT','FAIL: still running 10 s after the last key' if 'still running' in t else 'PASS: gone within 10 s, '+t.strip().splitlines()[-1].split(',')[-1])
