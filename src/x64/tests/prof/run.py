# run.py NAME [seconds] [period ms] [paths line=value ...] : profile one run of a copy of boot.exe in obj/prof, under the run lock; result obj/prof/NAME.tsv
import sys,os,subprocess,shutil
H=os.path.dirname(os.path.abspath(__file__)); G=os.path.abspath(H+'/../..'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock
D='obj/prof'; nm=sys.argv[1]; sec=sys.argv[2] if len(sys.argv)>2 else '40'; per=sys.argv[3] if len(sys.argv)>3 else '2'
src=os.environ.get('BOOT','.'); os.makedirs(D+'/boot',exist_ok=True); os.makedirs(D+'/clean',exist_ok=True); os.makedirs(D+'/game',exist_ok=True)
v=dict(l.rstrip().split('=',1) for l in open('boot/paths.txt') if '=' in l); v.update(x.split('=',1) for x in sys.argv[4:]); v['exe']=G+'\\obj\\bsp_guest.exe'; v['overlay']=G+'\\obj\\prof\\game'; v['limit']=str(int(float(sec))+400)      # the program ends by itself, nothing is killed
open(D+'/boot/paths.txt','w').write('\n'.join(k+'='+x for k,x in v.items())+'\n')
for f in ('boot/live.ini','clean/replace.ini'): shutil.copy(f,D+'/'+f)
with (run_lock.alone() if hasattr(run_lock,"alone") else run_lock.run()):      # times: nothing else may run
    if run_lock.playing(): sys.exit('the owner plays')
    for f in ('boot.exe','boot.pdb'):
        s=src+'/'+f
        if not os.path.exists(D+'/'+f) or os.stat(s).st_mtime!=os.stat(D+'/'+f).st_mtime: shutil.copy2(s,D+'/'+f)
    P=[sys.executable,'-c','import ctypes,time;f=ctypes.c_ulonglong*3;a=f();ctypes.windll.kernel32.GetSystemTimes(ctypes.byref(a,0),ctypes.byref(a,8),ctypes.byref(a,16));print(*a)']
    a=[int(x) for x in subprocess.check_output(P).split()]
    subprocess.run([G+'\\obj\\prof\\prof.exe',nm+'.tsv',sec,per,G+'\\obj\\prof\\boot.exe'],cwd=D,creationflags=0x08000000,env=dict(os.environ,G64_HIGH='1'))   # boot/high.cpp: stay in this process, the sampler watches it
    b=[int(x) for x in subprocess.check_output(P).split()]; i,k,u=[y-x for x,y in zip(a,b)]; print('PC load %.0f %%'%(100*(1-i/(k+u))))
shutil.copy(D+'/guest64.log',D+'/'+nm+'.log')
