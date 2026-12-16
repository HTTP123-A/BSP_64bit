# menu_run.py [seconds] [name=value for live.ini ...] [keys=12:RETURN,20:DOWN]: the game to the main menu with the real window, keyboard, sound and films (only when the PC is free). Own folder obj/menuA with a copy
# of boot.exe, run lock, limit. keys= presses keys at these seconds after the window is in front; pictures of the window (shots=8,16,24) -> obj/menuA/shot_*.png. Log: obj/menuA/out.txt
import os,sys,subprocess,shutil,time,ctypes,threading
from ctypes import wintypes as W
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); O=H+r'\obj\menuA'; os.makedirs(O+r'\boot',exist_ok=True); sys.path.insert(0,H+r'\boot'); import run_lock
a=sys.argv[1:]; sec=int(a.pop(0)) if a and a[0].isdigit() else 60; k=dict(window='1',input='1',sound='1',films='1',args='',shots='10,25,40',keys=''); k.update(x.split('=',1) for x in a)
keys=[(float(t),n) for t,n in (x.split(':') for x in k.pop('keys').split(',') if x)]; shots=[float(x) for x in k.pop('shots').split(',') if x]; args=k.pop('args')
K=ctypes.windll.kernel32; K.CreateEventW.restype=ctypes.c_void_p; K.SetEvent.argtypes=K.ResetEvent.argtypes=[ctypes.c_void_p]
HIDE=K.CreateEventW(None,True,False,'Local\\BSP_PERF_HIDE')   # 17/12: no FPS/CPU/GPU panel in our pictures (renderer perf_overlay.h; as package/probe.cpp shot:)
def grab(box,path): K.SetEvent(HIDE); time.sleep(.25); ImageGrab.grab(box,all_screens=True).save(path); K.ResetEvent(HIDE)
u=ctypes.windll.user32; VK=dict(RETURN=13,DOWN=40,UP=38,ESCAPE=27,SPACE=32,LEFT=37,RIGHT=39); u.SetProcessDPIAware()
def press(n):
    v=VK[n]; s=u.MapVirtualKeyW(v,0); e=1 if v in(37,38,39,40) else 0; u.keybd_event(v,s,e,0); time.sleep(.12); u.keybd_event(v,s,e|2,0)
def window(pid):
    r=[]
    @ctypes.WINFUNCTYPE(W.BOOL,W.HWND,W.LPARAM)
    def f(h,_):
        p=W.DWORD(); u.GetWindowThreadProcessId(h,ctypes.byref(p))
        if p.value in pid and u.IsWindowVisible(h): r.append(h)
        return True
    u.EnumWindows(f,0); return r
def kids(p): return {p}|{int(x) for x in subprocess.run(['powershell','-NoProfile','-c','(Get-CimInstance Win32_Process -Filter "ParentProcessId=%d").ProcessId'%p],capture_output=True,text=True).stdout.split()}
def main():
    from PIL import ImageGrab
    shutil.copy2(H+r'\boot.exe',O+r'\boot.exe'); p={l.split('=',1)[0]:l.split('=',1)[1].strip() for l in open(H+r'\boot\paths.txt') if '=' in l}
    open(O+r'\paths.txt','w').write('exe=%s\nbase=%s\noverlay=%s\nargs=%s\nlimit=%d\n'%(H+'\\'+p['exe'] if ':' not in p['exe'] else p['exe'],p['base'],O+r'\game',args,sec)); os.makedirs(O+r'\game',exist_ok=True)
    open(O+r'\boot\live.ini','w').write(''.join('%s=%s\n'%x for x in k.items())); r='renderer\\'; open(O+r'\d3d9.ini','w').write('[d3d9]\nrenderer=2\nlib=%s\\renderer\\bsp_r4.dll\nanalysis=%s\\renderer\\analysis\nsync=0\nmsaa=4\n'%(H,H))
    if os.path.isdir(H+r'\clean'): os.makedirs(O+r'\clean',exist_ok=True); shutil.copy2(H+r'\clean\replace.ini',O+r'\clean\replace.ini')
    shutil.copytree(H+r'\imports\films\bink64',O+r'\imports\films\bink64',ignore=lambda d,f:[x for x in f if x!='bink64.dll'],dirs_exist_ok=True)
    with run_lock.alone():
        if run_lock.playing(): sys.exit('the owner plays: no run')
        q=subprocess.Popen([O+r'\boot.exe',O+r'\paths.txt'],cwd=O,env=dict(os.environ,G64_D3D9_INI=O+r'\d3d9.ini'),stdout=open(O+r'\out.txt','wb'),stderr=subprocess.STDOUT); t0=time.time(); h=0; ev=[]
        while q.poll() is None and time.time()-t0<sec+60:
            if not h:
                w=window(kids(q.pid)); 
                if w: h=w[0]; print('window after %.1f s'%(time.time()-t0)); t1=time.time(); ev=sorted([(t,'k',n) for t,n in keys]+[(t,'s',t) for t in shots])
                time.sleep(.5); continue
            if ev and time.time()-t1>=ev[0][0]:
                t,c,n=ev.pop(0); front=u.GetForegroundWindow()==h; b=W.RECT(); u.GetWindowRect(h,ctypes.byref(b))
                if c=='k': print('%5.1f key %s in front %s'%(t,n,front)); (press(n) if front else 0)
                else: print('%5.1f picture, window %s in front %s'%(t,(b.left,b.top,b.right,b.bottom),front)); grab((b.left,b.top,b.right,b.bottom),O+r'\shot_%g.png'%t) if front else 0   # never a picture of another program
            time.sleep(.05)
        if q.poll() is None: q.terminate()
        print('exit',q.returncode)
if __name__=='__main__': main()
