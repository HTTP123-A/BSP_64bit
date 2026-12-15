# menu_shot.py [seconds] [key=value ...]: boot.exe to the main menu with the renderer in the same process (renderer=2), window hidden as in every test run; pictures of some frames -> renderer/shots/*.png.
# window=1 shows the window (only when the PC is free). Own exe copy obj/shot/boot_d3d9.exe and settings files, so the runs of the others are not touched. Takes the run lock; does not start while the owner plays.
# mission=IJN11 play=60 end=1 [fixed=1]: starts this mission (boot/autostart.cpp); fps=0: without the 60 limit; shot_every=300: see d3d9/ring.cpp.
import os,sys,subprocess,glob
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(H); sys.path.insert(0,'boot'); import run_lock
sec=sys.argv[1] if len(sys.argv)>1 else '60'; O='obj/shot'; os.makedirs(O,exist_ok=True); S=H+'\\renderer\\shots'; os.makedirs(S,exist_ok=True)
for f in glob.glob('renderer/shots/*.png'): os.remove(f)
k=dict(renderer='2',lib=H+'\\renderer\\bsp_r4.dll',analysis=H+'\\renderer\\analysis',sync='0',msaa='4',shots='1,60,300,600,900,1500,2400',shot_dir=S,time_frames='300'); k.update(a.split('=',1) for a in sys.argv[2:])
p=[l for l in open('boot/paths.txt').read().splitlines() if l.split('=')[0] in('exe','base','overlay','args')]; p=['exe='+H+'\\'+l[4:] if l.startswith('exe=') and ':' not in l else 'overlay='+H+'\\obj\\shot\\game' if l.startswith('overlay=') else l for l in p]; open(O+'/paths.txt','w').write('\n'.join(p+['limit='+sec])+'\n')
w=k.pop('window','0'); sw=k.pop('switches',''); os.makedirs(O+'/clean',exist_ok=True); open(O+'/clean/replace.ini','w').write(open('clean/replace.ini').read()+'\n'+sw.replace(',','\n')+'\n'); prio=0x20 if k.pop('normal','0')=='1' else 0x40; os.makedirs(O+'/boot',exist_ok=True); fps=k.pop('fps','60'); os.makedirs(O+'/game',exist_ok=True); open(O+'/game/xlive_stub.ini','w').write('[limiter]\nfps=%s\n'%fps); more=['%s=%s'%(x,k.pop(x)) for x in('mission','play','end','fixed','speed') if x in k]; open(O+'/paths.txt','a').write(''.join(m+'\n' for m in more)); L=[l for l in open('boot/live.ini').read().splitlines() if l.split('=')[0] not in('window','input','sound','pad')]; open(O+'/boot/live.ini','w').write('\n'.join(L+['window='+w,'sound=2'])+'\n')
if run_lock.playing(): sys.exit('the owner plays: no run')
open(O+'/d3d9.ini','w').write('[d3d9]\n'+''.join('%s=%s\n'%x for x in k.items()))
env=dict(os.environ,G64_D3D9_INI=H+'\\obj\\shot\\d3d9.ini')
ST=r'C:\BSP\BSP_Source\out\game'; seen=lambda:{e.name:e.stat().st_mtime for e in os.scandir(ST)}   # read only for us: checked after every run
with (run_lock.alone() if w!='0' else run_lock.run()):
    before=seen(); r=subprocess.run([H+'\\obj\\shot\\boot_d3d9.exe',H+'/'+O+'/paths.txt'],cwd=O,env=env,capture_output=True,timeout=int(sec)+60,creationflags=prio)
    o=r.stdout.decode('mbcs','replace'); open(O+'/run.txt','w',encoding='utf-8').write(o)
    new=[n for n,t in seen().items() if before.get(n)!=t]; print('WROTE INTO THE GAME FOLDER:',new) if new else print('game folder unchanged')
print('exit',r.returncode); L=o.splitlines(); print('\n'.join(l[:200] for l in L if 'ring:' in l or 'd3dx' in l or 'STOP' in l or 'NOT WRITTEN' in l or 'd3d9: ' in l or 'MISSION' in l)); print('--'); print('\n'.join(l[:200] for l in L[-6:]))
