# who.py [seconds] : which programs use the processor now, % of the whole PC. Only looks.
import ctypes as C,ctypes.wintypes as W,time,sys,os
K=C.WinDLL('kernel32'); K.CreateToolhelp32Snapshot.restype=W.HANDLE; K.OpenProcess.restype=W.HANDLE
class P(C.Structure): _fields_=[('size',W.DWORD),('u',W.DWORD),('pid',W.DWORD),('heap',C.c_void_p),('mod',W.DWORD),('thr',W.DWORD),('parent',W.DWORD),('pri',C.c_long),('fl',W.DWORD),('exe',C.c_wchar*260)]
def snap():
    h=K.CreateToolhelp32Snapshot(2,0); e=P(size=C.sizeof(P)); r={}; ok=K.Process32FirstW(W.HANDLE(h),C.byref(e))
    while ok:
        q=K.OpenProcess(0x1000,0,e.pid)
        if q:
            a=[C.c_ulonglong() for _ in range(4)]; K.GetProcessTimes(W.HANDLE(q),*map(C.byref,a)); b=C.create_unicode_buffer(500); n=W.DWORD(500); K.QueryFullProcessImageNameW(W.HANDLE(q),0,b,C.byref(n)); K.CloseHandle(W.HANDLE(q)); r[e.pid]=(a[2].value+a[3].value,b.value or e.exe,e.parent)
        ok=K.Process32NextW(W.HANDLE(h),C.byref(e))
    K.CloseHandle(W.HANDLE(h)); return r
s=float(sys.argv[1]) if len(sys.argv)>1 else 3; a=snap(); t=time.time(); time.sleep(s); b=snap(); d=(time.time()-t)*1e7*os.cpu_count(); print(os.cpu_count(),'processors')
for v,p in sorted(((b[p][0]-a[p][0])/d*100,p) for p in b if p in a)[::-1][:12]: print('%5.1f %% %6d %s (parent %d)'%(v,p,b[p][1][-90:],b[p][2]))
