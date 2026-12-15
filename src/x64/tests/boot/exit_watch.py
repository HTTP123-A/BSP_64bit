# exit_watch.py [minutes] : watches every boot.exe (package) without opening it: threads per 0.25 s from the moment it has fewer than 6, time until it is gone, state of the last threads; and which program owns the window in front
import ctypes as C, ctypes.wintypes as W, struct, sys, time
n=C.WinDLL('ntdll'); u=C.WinDLL('user32'); k=C.WinDLL('kernel32'); k.OpenProcess.restype=W.HANDLE; N=16<<20; b=C.create_string_buffer(N); last={}; low={}; fg=None; end=time.time()+60*float(sys.argv[1] if len(sys.argv)>1 else 15); say=lambda *a:print(time.strftime('%H:%M:%S')+'.%d'%(time.time()%1*10),*a,flush=True)
sys.stdout.reconfigure(encoding='utf-8',errors='replace')
while time.time()<end:
    n.NtQuerySystemInformation(5,b,N,C.byref(C.c_ulong(0))); o=0; now={}; names={}
    while 1:
        nx,nt=struct.unpack_from('<II',b,o); ul,bp=struct.unpack_from('<HxxxxxxQ',b,o+56); pid=struct.unpack_from('<Q',b,o+80)[0]; nm=C.wstring_at(bp,ul//2) if bp else ''; names[pid]=nm
        if nm.lower()=='boot.exe': now[pid]=[struct.unpack_from('<QQ',b,o+256+i*80)+struct.unpack_from('<Q',b,o+256+i*80+48)+struct.unpack_from('<III',b,o+256+i*80+64)+struct.unpack_from('<ii',b,o+256+i*80+56) for i in range(nt)]
        if not nx: break
        o+=nx
    for p,t in now.items():
        if len(t)<6 and last.get(p,0)>=6 or p in low:
            low.setdefault(p,time.time()); s=[(x[2],'kernel %.2f user %.2f'%(x[0]/1e7,x[1]/1e7),'prio %d/%d'%(x[6],x[7]),'state',x[4],'wait',x[5],'switches',x[3]) for x in t]
            if last.get(p)!=len(t) or int((time.time()-low[p])*4)%8==0: say('process',p,'threads',len(t),s[:3])
        last[p]=len(t)
    for p in list(last):
        if p not in now: say('process',p,'GONE, %.1f s after it had fewer than 6 threads'%(time.time()-low.get(p,time.time()))); last.pop(p); low.pop(p,0)
    h=u.GetForegroundWindow(); q=W.DWORD(); u.GetWindowThreadProcessId(h,C.byref(q)); t=C.create_unicode_buffer(80); u.GetWindowTextW(h,t,80)
    if (q.value,t.value)!=fg: fg=(q.value,t.value); say('in front:',names.get(q.value),q.value,repr(t.value))
    time.sleep(.25)
