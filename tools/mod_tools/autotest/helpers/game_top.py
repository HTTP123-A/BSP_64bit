# game_top.py [PID_TO_MINIMIZE] : puts the window of the running test game in front of everything else; minimizes the windows of that program (it goes on running)
import ctypes as C, ctypes.wintypes as W, sys
u=C.WinDLL('user32'); k=C.WinDLL('kernel32'); k.OpenProcess.restype=W.HANDLE; u.SetWindowPos.argtypes=[W.HWND,W.HWND]+[C.c_int]*4+[W.UINT]; out=[]
def f(h,l):
    if u.IsWindowVisible(h):
        p=W.DWORD(); u.GetWindowThreadProcessId(h,C.byref(p)); t=C.create_unicode_buffer(200); u.GetWindowTextW(h,t,200)
        b=C.create_unicode_buffer(500); n=W.DWORD(500); q=k.OpenProcess(0x1000,0,p.value)
        if q: k.QueryFullProcessImageNameW(W.HANDLE(q),0,b,C.byref(n)); k.CloseHandle(W.HANDLE(q))
        out.append((h,p.value,b.value.split('\\')[-1],t.value))
    return True
u.EnumWindows(C.WINFUNCTYPE(C.c_bool,W.HWND,W.LPARAM)(f),0)
for h,p,e,t in out:
    if len(sys.argv)>1 and p==int(sys.argv[1]): print('minimized',e,t[:60],u.ShowWindowAsync(W.HWND(h),6))
    if e.lower() in('bsp.exe','boot.exe') and t: print('on top',e,t[:60],u.SetWindowPos(h,-1,0,0,0,0,0x0013|0x0040))
