# link.py: compiles d3d9/*.cpp and my file of clean/ (draw_calls; texture_files retired 17/12, tools/_retired) into obj/only and links obj/shot/boot_d3d9.exe from them and the finished objects of the last full build. boot.exe, obj/rt and game_core stay untouched.
import os,subprocess,glob,sys
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(H); sys.path.insert(0,'boot'); import run_lock
mine=sorted(glob.glob('d3d9/*.cpp'))+['clean/draw_calls.cpp']+sys.argv[1:]
if subprocess.run([sys.executable,'-B','build.py','--only']+mine).returncode: sys.exit(1)
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';'); link=next(p+'\\link.exe' for p in P if os.path.exists(p+'\\link.exe'))
own={os.path.basename(f).rsplit('.',1)[0]+'.obj' for f in mine}; L=[]; got=set()
for a in open('obj/link.rsp').read().split('\n'):
    a=a.strip('"'); b=os.path.basename(a)
    if a.startswith('obj/rt/') and b in own: a='obj/only/'+b; got.add(b)
    if a.startswith('obj/rt/') and not os.path.exists(a): continue   # a file that was taken out
    L.append('/OUT:obj/shot/boot_d3d9.exe' if a.startswith('/OUT:') else '/PDB:obj/shot/boot_d3d9.pdb' if a.startswith('/PDB:') else '/MAP:obj/shot/boot.map' if a.startswith('/MAP:') else a)
L+=['obj/only/'+b for b in sorted(own-got)]; os.makedirs('obj/shot',exist_ok=True); open('obj/shot/link.rsp','w').write('\n'.join('"%s"'%a for a in L if a))
b='imports/films/bink64/bink64.dll'
if os.path.exists(b): import shutil; shutil.copy2(b,'obj/shot/bink64.dll')
with run_lock.cl(): r=subprocess.run([link,'/nologo','@obj/shot/link.rsp'],env=env,capture_output=True,creationflags=0x20)
print('\n'.join(l for l in r.stdout.decode('mbcs').splitlines() if 'LNK4281' not in l and 'LNK4254' not in l)[-2000:]); print('link',r.returncode); sys.exit(r.returncode)
