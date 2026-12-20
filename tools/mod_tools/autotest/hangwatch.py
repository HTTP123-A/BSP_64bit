r"""python hangwatch.py COPY [HOURS] : watches hybrid\out\COPY's game (default 10 h). Frame number in bsp_r4host.log standing still for 15 s while the game runs = 3 stack samples
(hybrid\tools\hang_stacks.ps1, cdb -pv: nothing is changed or killed) into D:\BSP_dumps\hangs, again after 60 s, at most 4 sets per session. In good sessions the number never stood longer than 10.3 s (13/12, loads included)."""
import sys,os,re,time,subprocess,ctypes
from ctypes import wintypes as W
M=r'C:\BSP\Battlestation Pacifics\MOD'; G=sys.argv[1] if ':' in sys.argv[1] else M+r'\hybrid\out'+'\\'+sys.argv[1]; TAG='BSP_Source' if ':' in sys.argv[1] else sys.argv[1]; H=float(sys.argv[2]) if len(sys.argv)>2 else 10; LOG=G+r'\bsp_r4host.log'; OUT=r'D:\BSP_dumps\hangs'; os.makedirs(OUT,exist_ok=True)
k=ctypes.windll.kernel32; ps=ctypes.windll.psapi; EX=[(G+'\\'+n).lower() for n in ('bsp_hybrid.exe','bsp_hybrid_t.exe')]
def pid_():
    a=(W.DWORD*8192)(); n=W.DWORD(); ps.EnumProcesses(a,ctypes.sizeof(a),ctypes.byref(n))
    for p in a[:n.value//4]:
        h=k.OpenProcess(0x1000,False,p)
        if h:
            b=ctypes.create_unicode_buffer(600); s=W.DWORD(600); ok=k.QueryFullProcessImageNameW(W.HANDLE(h),0,b,ctypes.byref(s)); k.CloseHandle(W.HANDLE(h))
            if ok and b.value.lower() in EX: return p
    return 0
def p(*a): l=time.strftime('%d/%m %H:%M:%S ')+' '.join(map(str,a)); print(l,flush=True); open(OUT+r'\hangwatch.log','a',encoding='utf-8').write(l+'\n')
t0=time.time(); p('watching',G,H,'h')
while time.time()-t0<H*3600:
    g=pid_()
    if not g: time.sleep(5); continue
    p('session pid',g); pos=max(0,os.path.getsize(LOG)-1) if os.path.exists(LOG) else 0; last=None; t=time.time(); sets=0; due=15
    while pid_()==g:
        try:
            z=os.path.getsize(LOG)
            if z<pos: pos=0
            with open(LOG,'rb') as f: f.seek(pos); b=f.read(8<<20); pos+=len(b)
            n=re.findall(rb'(?:\] frame (\d+),|hitch: frame (\d+))',b)
            if n:
                v=int(n[-1][0] or n[-1][1])
                if v!=last:
                    if sets and due>15: p('frames go on after',round(time.time()-t),'s')
                    last=v; t=time.time(); due=15
        except OSError: pass
        if last is not None and sets<4 and time.time()-t>due:
            sets+=1; f=OUT+time.strftime(r'\hang_'+TAG+'_%Y%m%d_%H%M%S.txt'); p('NO NEW FRAME for',round(time.time()-t),'s, last',last,'->',f)
            try: r=subprocess.run(['powershell','-NoProfile','-ExecutionPolicy','Bypass','-File',M+r'\hybrid\tools\hang_stacks.ps1','-GamePid',str(g),'-Out',f],capture_output=True,text=True,timeout=180,creationflags=0x08000000); p((r.stdout+r.stderr).strip()[:300])
            except Exception as e: p('tool:',e)
            due=time.time()-t+60
        time.sleep(1)
    p('session ended, stack sets',sets)
p('time over')
