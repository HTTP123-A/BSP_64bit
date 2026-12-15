# link_train.py OUTDIR [check] [lib=game_fast2/game_fast.lib] [from=obj/train1b_rt] : a common build (frozen folder of the lead: objects, clean.lib, link.rsp; default obj/link.rsp and obj/rt) with game_fast instead of game_core; every host object stays the same. check = the set with the x87 depth check
import sys,os,subprocess,re,hashlib
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/..'); env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
D=sys.argv[1]; os.makedirs(D,exist_ok=True); L=next((x[4:] for x in sys.argv if x.startswith('lib=')),'game_fast/game_fast%s.lib'%('x' if 'check' in sys.argv else '')); FR=next((x[5:] for x in sys.argv if x.startswith('from=')),''); t=open((FR or 'obj')+'/link.rsp').read(); assert t.count('game_core/game_core.lib')==1
t=t.replace('game_core/game_core.lib',L); t=re.sub(r'"/OUT:[^"]*"','"/OUT:%s/boot.exe"'%D,t); t=re.sub(r'"/PDB:[^"]*"','"/PDB:%s/boot.pdb"'%D,t); t=re.sub(r'"/MAP:[^"]*"','"/MAP:%s/boot.map"'%D,t); 
if FR: t=re.sub(r'"obj/rt/',lambda m:'"'+FR+'/',t).replace('clean/clean.lib',FR+'/clean.lib')
open(D+'/link.rsp','w').write(t)
new=[] if FR else [o for o in re.findall(r'"(obj/rt/[^"]+)"',t) if os.path.getmtime(o)>os.path.getmtime('boot.exe')]; print('host objects newer than boot.exe (then this is NOT the common build):',new)
r=subprocess.run([next(p+'\\link.exe' for p in P if os.path.exists(p+'\\link.exe')),'/nologo','@%s/link.rsp'%D],env=env,capture_output=True,text=True,creationflags=0x08000040); print('\n'.join(l for l in r.stdout.splitlines() if 'LNK4281' not in l and 'LNK4254' not in l)[-1500:],r.returncode)
if not r.returncode: print(D+'/boot.exe',hashlib.md5(open(D+'/boot.exe','rb').read()).hexdigest())
sys.exit(r.returncode)
