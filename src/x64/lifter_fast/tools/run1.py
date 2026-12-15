# run1.py NAME EXE [key=value ...] : one functional run (shared lock, own folder, hidden)
import sys,os,subprocess,time
if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)),'hold')): sys.exit('hold: the lead needs the PC, no new run')
G=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); sys.path.insert(0,G+'/boot'); import run_lock
nm,exe=sys.argv[1:3]; kv=dict(x.split('=',1) for x in sys.argv[3:]); lim=int(kv.get('limit',560))
with run_lock.run():
    if run_lock.playing(): sys.exit('the owner plays')
    o=run_lock.new_run(nm,exe=exe,**kv); D=os.path.dirname(o); x=D+'/xchk.txt'
    if os.path.exists(x): os.replace(x,x+'.old')
    t=time.time(); p=subprocess.Popen([o],cwd=D,creationflags=0x08000000)
    try: r=p.wait(lim+60)
    except subprocess.TimeoutExpired: p.kill(); r='time limit: stopped'
    print(nm,'exit',r,'%.0f s'%(time.time()-t)); print(open(x).read()[:3000] if os.path.exists(x) else 'x87 depth: no fault')
