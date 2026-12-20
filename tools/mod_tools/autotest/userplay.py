# read only, light: waits for the user's out\game session to start and end, then reports onexit's summary, new dumps, frame times. Ends after 8 h
import time,glob,os,re,ctypes,subprocess,sys
from ctypes import wintypes as W
k=ctypes.windll.kernel32; ps=ctypes.windll.psapi; G=r'c:\bsp\bsp_source\out\game'+'\\'; OLD=r'c:\bsp\battlestation pacifics\mod\hybrid\out\game'+'\\'; M=r'C:\BSP\Battlestation Pacifics\MOD'
def up():
    a=(W.DWORD*8192)(); n=W.DWORD(); ps.EnumProcesses(a,ctypes.sizeof(a),ctypes.byref(n))
    for pid in a[:n.value//4]:
        h=k.OpenProcess(0x1000,False,pid)
        if h:
            b=ctypes.create_unicode_buffer(600); s=W.DWORD(600); ok=k.QueryFullProcessImageNameW(W.HANDLE(h),0,b,ctypes.byref(s)); k.CloseHandle(W.HANDLE(h))
            if ok and b.value.lower() in (G+'bsp_hybrid.exe',OLD+'bsp_hybrid.exe'): return pid
    return 0
p=lambda *a:print(time.strftime('%H:%M:%S'),*a,flush=True); t0=time.time()
while not up():
    if time.time()-t0>28800: p('no session in 8 h'); sys.exit()
    time.sleep(10)
t1=time.time(); p('session started')
while up():
    if time.time()-t0>28800: p('still playing after 8 h'); sys.exit()
    time.sleep(10)
t2=time.time(); p('session ended after',round((t2-t1)/60,1),'min'); time.sleep(45)
D=[f for d in (r'D:\BSP_dumps\out_game',r'D:\BSP_dumps\hangs',r'D:\BSP_dumps\bsp_source',r'D:\BSP_wer_dumps',G+r'_ultra_tools\dumps') for f in glob.glob(d+r'\**\*',recursive=True) if os.path.isfile(f) and os.path.getmtime(f)>t1]
p('new dumps:',[(f,os.path.getsize(f)>>20) for f in D]); S=[d for d in glob.glob(M+r'\analysis\user_sessions\2026*') if os.path.getmtime(d)>t1]; p('onexit folder:',S)
for d in S:
    f=d+r'\SUMMARY.md'; h=d+r'\bsp_r4host.log'
    if os.path.exists(f) and os.path.exists(h) and 'hitches' not in open(f,encoding='utf-8',errors='replace').read():
        sys.path.insert(0,M+r'\tools\onexit'); import hitches; open(f,'a',encoding='utf-8').write('\n'+'\n'.join(hitches.lines(open(h,errors='replace').read()))+'\n')
    print(open(f,encoding='utf-8',errors='replace').read()[:7000] if os.path.exists(f) else 'NO SUMMARY')
