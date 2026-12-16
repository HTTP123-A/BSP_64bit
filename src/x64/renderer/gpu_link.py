# gpu_link.py: the last delivered build (obj/train3_rt of the main tree, read only) with this tree's d3d9/ring.cpp, device.cpp and renderer -> obj/gpu/boot.exe + bsp_r4.dll + analysis, as run_lock.new_run wants a frozen build
import os,re,subprocess,sys,shutil
OWN=['d3d9/ring.cpp','d3d9/device.cpp','d3d9/facade.cpp','d3d9/less_draws.cpp','clean/own/scene/scene_walk.cpp']; H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); G=os.path.join(os.path.dirname(H),'guest64'); os.chdir(H); sys.path.insert(0,G+'/boot'); import run_lock
if subprocess.run([sys.executable,'-B','build.py','--only',*OWN]).returncode: sys.exit(1)
D=H+'/obj/gpu'; FR='obj/train3_rt'; os.makedirs(D,exist_ok=True); env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
t=open(G+'/'+FR+'/link.rsp').read()
for k,f in(('OUT','boot.exe'),('PDB','boot.pdb'),('MAP','boot.map')): t=re.sub(r'"/%s:[^"]*"'%k,lambda m:'"/%s:%s/%s"'%(k,D,f),t)
for n in('ring','device','facade'): t=t.replace('"obj/rt/%s.obj"'%n,'"%s/obj/only/%s.obj"'%(H,n))
t=t+'\n"%s/obj/only/less_draws.obj"\n'%H; t=t.replace('"obj/rt/','"'+FR+'/').replace('clean/clean.lib',FR+'/clean.lib'); open(D+'/link.rsp','w').write(t); assert '/only/ring.obj' in t
tl=lambda n:next(p+'\\'+n for p in P if os.path.exists(p+'\\'+n)); full=G+'/'+FR+'/clean.lib'; names=subprocess.run([tl('lib.exe'),'/nologo','/LIST',full],env=env,capture_output=True,text=True).stdout.split('\n')   # clean.lib with our hot_scene.obj
old=[x.strip() for x in names if x.strip().replace('\\','/').endswith('/hot_scene.obj') or x.strip()=='hot_scene.obj']; print('instead of',old); r=subprocess.run([tl('lib.exe'),'/nologo','/OUT:'+D+'/clean.lib',full,H+'/obj/only/hot_scene.obj']+['/REMOVE:'+x for x in old],env=env,capture_output=True,text=True); print(r.stdout[-500:])
t=t.replace(FR+'/clean.lib',D+'/clean.lib'); open(D+'/link.rsp','w').write(t); assert D+'/clean.lib' in t
with run_lock.cl(): r=subprocess.run([next(p+'\\link.exe' for p in P if os.path.exists(p+'\\link.exe')),'/nologo','@'+D+'/link.rsp'],env=env,cwd=G,capture_output=True,text=True,creationflags=0x20)
print('\n'.join(l for l in r.stdout.splitlines() if 'LNK4281' not in l and 'LNK4254' not in l)[-1500:],'link',r.returncode)
shutil.copy2('renderer/bsp_r4.dll',D); shutil.copy2(G+'/obj/train3_freeze/replace.ini',D)
open(D+'/replace.ini','a').write('\nless_draws=1\n')
if not os.path.exists(D+'/analysis'): shutil.copytree(G+'/renderer/analysis',D+'/analysis')
sys.exit(r.returncode)
