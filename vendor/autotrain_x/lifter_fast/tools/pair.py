# pair.py MISSION SECONDS [rounds] [builds be,bf] : builds side by side at the same moment (same load on the PC), same settings; real time of the mission and cycles of the process
import sys,os,subprocess,re,ctypes,time
if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)),'hold')): sys.exit('hold: the lead needs the PC, no new run')
G=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); sys.path.insert(0,G+'/boot'); import run_lock
m,s=sys.argv[1:3]; R=int(sys.argv[3]) if len(sys.argv)>3 else 2; B=(sys.argv[4] if len(sys.argv)>4 else 'be,bf').split(',')
def cyc(p): v=ctypes.c_ulonglong(); ctypes.windll.kernel32.QueryProcessCycleTime(ctypes.c_void_p(int(p._handle)),ctypes.byref(v)); return v.value/1e9
with run_lock.run():
    with run_lock.run():
        for k in range(R):
            if run_lock.playing(): sys.exit('the owner plays')
            P=[]
            for b in B[::-1] if k%2 else B:
                o=run_lock.new_run('t'+b,exe='obj/fast/%s/boot.exe'%b,mission=m,play=s,end=1,fixed=1,dump=int(os.environ.get('DUMP','0')),limit=400,speed=os.environ.get('SPEED','1')); D=os.path.dirname(o); P.append((b,D,subprocess.Popen([o],cwd=D,creationflags=0x08000000,env=dict(os.environ,G64_HIGH='1'))))
            for b,D,p in P:
                try: r=p.wait(430)
                except subprocess.TimeoutExpired: p.kill(); r='stopped'
                t=open(D+'/guest64.log',errors='replace').read(); print(b,k,'exit',r,'%.0f Gcycles'%cyc(p),(re.findall(r'MISSION RESULT.*',t) or ['no result: '+t[-600:]])[-1],flush=True)
