# speed.py [rounds]: the 900 recorded game frames through renderer=1 (own process) and renderer=2 (same process), in turn, on this PC, under the run lock -> table. Copy of renderer/laptop in obj/replay (recordings as hard links). Shows a window.
import os,sys,subprocess,glob,shutil
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(H); sys.path.insert(0,'boot'); import run_lock
D=H+'\\obj\\replay'; os.makedirs(D+'/results',exist_ok=True)
for f in glob.glob('renderer/laptop/*')+['renderer/bsp_r4.dll','renderer/replay/replay.exe']:
    if f.endswith('.bsptrace'):
        if not os.path.exists(D+'/'+os.path.basename(f)): os.link(f,D+'/'+os.path.basename(f))
    elif os.path.isfile(f) and not f.endswith('.tar'): shutil.copy2(f,D)
if not os.path.isdir(D+'/analysis'): shutil.copytree('renderer/analysis',D+'/analysis')
V=[l for l in open('renderer/laptop/run.cmd').read().splitlines() if l.startswith('set V=')][0][6:]
for n in range(int(sys.argv[1]) if len(sys.argv)>1 else 3):
    for m in (1,2) if n%2==0 else (2,1):
        with run_lock.run():
            if run_lock.playing(): sys.exit('the owner plays: no run')
            b=subprocess.run(['powershell','-NoProfile','-Command','Get-Process BSP*,battlestationspacific,cl,link -EA 0 | % { $_.Name }'],capture_output=True,text=True).stdout.split()
            c=subprocess.run([D+'\\replay.exe','file='+D+'\\game900.bsptrace','renderer=%d'%m,'sync=0','msaa=4','shot=600,'+D+'\\results\\game_%d.png'%m,V],cwd=D,capture_output=True,timeout=300)
        t=open(D+'/replay_%d.txt'%m,errors='replace').read().splitlines(); print('round',n+1,'beside:',','.join(b) or '-'); print('\n'.join(l for l in t if l.startswith(('SUMMARY','PICTURE'))),flush=True)
