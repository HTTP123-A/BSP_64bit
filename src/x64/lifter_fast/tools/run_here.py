# run_here.py NAME FOLDER switches.ini key=value ... : one hidden run on this PC of FOLDER/boot.exe (shared run lock, own folder). Never ended by force: after the limit the stop event, then it is left alone and reported
import sys,os,subprocess,time,re
G=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); sys.path.insert(0,G+'/boot'); import run_lock
nm,fo,sw=sys.argv[1:4]; kv=dict(x.split('=',1) for x in sys.argv[4:]); lim=int(kv.setdefault('limit','420'))
with run_lock.run():
    if run_lock.playing(): sys.exit('the owner plays')
    o=run_lock.new_run(nm,exe=fo+'/boot.exe',switches=sw,**kv); D=os.path.dirname(o); x=D+'/xchk.txt'
    if os.path.exists(x): os.replace(x,x+'.old')
    t=time.time(); p=subprocess.Popen([o],cwd=D,creationflags=0x08000000,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    try: r=p.wait(lim+60)
    except subprocess.TimeoutExpired:
        run_lock.ask_end(p.pid)
        try: r=p.wait(60)
        except subprocess.TimeoutExpired: sys.exit('%s STAYS, pid %d, left alone'%(nm,p.pid))
    L=open(D+'/guest64.log',errors='replace').read(); print(nm,'exit',r,'%.0f s'%(time.time()-t)); [print('  ',l[:700]) for l in re.findall(r'.*(?:MISSION RESULT|STOP|guest fault|guest return|real exit).*',L)]; print(open(x).read()[:3000] if os.path.exists(x) else '')
    e=D+'/engine.log'; E=open(e,errors='replace').read() if os.path.exists(e) else ''; print('script errors',len(re.findall('attempt to|bad argument',E)))
