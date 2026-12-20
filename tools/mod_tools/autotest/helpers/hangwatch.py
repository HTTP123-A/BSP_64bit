# hangwatch.py HOLDFILE : looks every 15 s for a test program of ours that has ended (exit code set) but still has threads, or a thread that
# only burns kernel time (no user time) for 45 s. Prints one line and writes HOLDFILE (run_lock refuses new runs). Asks Windows read only, touches no process.
import os,ctypes as C, ctypes.wintypes as W, struct, sys, time
n=C.WinDLL('ntdll'); k=C.WinDLL('kernel32'); k.OpenProcess.restype=W.HANDLE; NAMES=('boot','storm','battlestations','bsp64','prof.exe','test.exe'); seen={}; told=set()
def snap():
    N=8<<20; b=C.create_string_buffer(N); n.NtQuerySystemInformation(5,b,N,C.byref(C.c_ulong(0))); d=b.raw; o=0
    while 1:
        nx,nt=struct.unpack_from('<II',d,o); ul,bp=struct.unpack_from('<HxxxxxxQ',d,o+56); pid=struct.unpack_from('<Q',d,o+80)[0]; nm=C.wstring_at(bp,ul//2).lower() if bp else ''
        if nm.startswith(NAMES): yield pid,nm,[(struct.unpack_from('<Q',d,o+256+i*80+48)[0],)+struct.unpack_from('<QQ',d,o+256+i*80) for i in range(nt)]
        if not nx: return
        o+=nx
def ended(pid):
    h=k.OpenProcess(0x1000,False,pid); c=W.DWORD(259)
    if h: k.GetExitCodeProcess(W.HANDLE(h),C.byref(c)); k.CloseHandle(W.HANDLE(h))
    return c.value!=259
while 1:
    t=time.time(); now={}
    for pid,nm,th in snap():
        if th and ended(pid): now[('end',pid,nm)]=0
        for tid,kt,ut in th:
            key=('spin',pid,nm,tid); old=seen.get(key)
            if ut==0 and kt>2*10**8 and (old is None or kt>old[1]): now[key]=kt
    for key,v in now.items():
        first=seen.get(key,(t,0))[0]
        if t-first>=(60 if key[0]=='spin' else 90) and key[:2] not in told:
            told.add(key[:2]); m=time.strftime('%H:%M:%S')+' HANG '+str(key); print(m,flush=True); open(sys.argv[1],'a').write(m+'\n')
        seen[key]=(first,v)
    for key in list(seen):
        if key not in now:
            if key[:2] in told and not any(x[:2]==key[:2] for x in now): 
                told.discard(key[:2]); print(time.strftime('%H:%M:%S')+' gone by itself after %d s: '%(t-seen[key][0])+str(key),flush=True)
                if not told and os.path.exists(sys.argv[1]): os.replace(sys.argv[1],sys.argv[1]+'.over')      # nothing hangs any more: runs may start again
            del seen[key]
    time.sleep(15)
