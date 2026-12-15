# long_run.py EXE SWITCHES MISSION [play=1200] [speed=1] : one hidden mission for a long time; every 15 s private memory, working set, handles, threads of the game process (asked from Windows, the process is not touched) -> obj/long_MISSION.tsv; at the end growth per 5 minutes and the slow stretches
import sys,os,subprocess,re,time,ctypes as C,struct
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock
EXE,SW,M=sys.argv[1:4]; kv=dict(x.split('=',1) for x in sys.argv[4:]); play=kv.get('play','1200'); speed=kv.get('speed','1'); n='long_'+M; live='obj/run/%s/live.txt'%n
if os.path.exists(live): os.remove(live)
while run_lock.held('quiet'): time.sleep(3)
p=subprocess.Popen([sys.executable,'-B','auto.py',n,'build=0','exe='+EXE,'mission='+M,'play='+play,'speed='+speed,'clean=1','picture=1','end=2','limit=%d'%(int(float(play)/float(speed)*4)+300),'switches='+SW],stdout=open('obj/%s.out'%n,'w'),stderr=subprocess.STDOUT,creationflags=0x08000000)
nt=C.WinDLL('ntdll'); N=16<<20; b=C.create_string_buffer(N); R=[]; t0=time.time()
def snap():
    nt.NtQuerySystemInformation(5,b,N,C.byref(C.c_ulong(0))); o=0; best=None
    while 1:
        nx,th=struct.unpack_from('<II',b,o); ul,bp=struct.unpack_from('<HxxxxxxQ',b,o+56); nm=C.wstring_at(bp,ul//2).lower() if bp else ''
        if nm=='boot_%s.exe'%n.lower():
            h=struct.unpack_from('<I',b,o+96)[0]; ws=struct.unpack_from('<Q',b,o+144)[0]; pv=struct.unpack_from('<Q',b,o+200)[0]   # HandleCount, WorkingSetSize, PrivatePageCount
            if not best or ws>best[1]: best=(pv,ws,h,th)
        if not nx: return best
        o+=nx
while p.poll() is None:
    s=snap()
    if s:
        try: g=re.findall(r'MISSION played ([\d.]+) s',open(live,errors='replace').read())
        except OSError: g=[]
        R.append((time.time()-t0,float(g[-1]) if g else 0)+s); open('obj/%s.tsv'%n,'w').write('real\tgame\tprivate_MB\tworking_MB\thandles\tthreads\n'+''.join('%.0f\t%.0f\t%.0f\t%.0f\t%d\t%d\n'%(a,g,x/1048576,y/1048576,h,t) for a,g,x,y,h,t in R))
    time.sleep(15)
t=open(live,errors='replace').read(); print('\n'.join(l[:330] for l in re.findall(r'MISSION RESULT.*|STOP:.*|\]   clean:.*|guest memory.*|MISSION real exit.*',t))); print(open('obj/%s.out'%n,errors='replace').read().strip()[-60:])
k=-1
for r in R:
    if r[1]>0 and int(r[1]//120)!=k: k=int(r[1]//120); print('game %5.0f s: private %5.0f MB, working %5.0f MB, handles %d, threads %d'%(r[1],r[2]/1048576,r[3]/1048576,r[4],r[5]))
print('stretches of 10 s with less than 15 frames/s:'); [print('  ',x) for x in re.findall(r'MISSION played .*',t) if float(re.search(r'([\d.]+) frames/s',x)[1])<15]
