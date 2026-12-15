# record.py NAME MISSION SECONDS AT : hidden run of obj/shadow/boot.exe with the switches of the train; memory and calls -> D:/BSP_dumps/shadow/NAME
import sys,os,subprocess,time
H=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); sys.path.insert(0,'boot'); import run_lock as L; n,mi,sec,at=sys.argv[1:5]; O=r'D:\BSP_dumps\shadow'+'\\'+n; os.makedirs(O,exist_ok=True)
out=L.new_run('shadow_'+n,exe='obj/shadow/boot.exe',switches=os.environ.get('INI','obj/train3_freeze/replace.ini'),mission=mi,play=int(sec),end=1,limit=int(sec)*6+300); R=os.path.dirname(out)
while L.held('quiet') or L.held('few'): time.sleep(5)      # frame times are measured, or a train is judged: no recording now
with L.run():
    if L.playing(): sys.exit('the owner plays')
    t=time.time(); r=subprocess.run([out],cwd=R,env=dict(os.environ,SHADOW_OUT=O,SHADOW_AT=at),creationflags=0x08004000,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL).returncode
print(n,'exit',r,'%.0f s'%(time.time()-t)); [print('  ',l[:260]) for l in open(R+'/guest64.log',errors='replace').read().split('\n') if any(k in l for k in('SHADOW','RESULT','STOP','fault','refused','clean:'))][:30]; [print('  ',f,os.path.getsize(O+'/'+f)>>20,'MB') for f in sorted(os.listdir(O))]
