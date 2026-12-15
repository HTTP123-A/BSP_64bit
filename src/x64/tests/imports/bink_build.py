# builds bink_ref.exe (32) and bink_cmp.exe (64)
import os,sys,subprocess
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); sys.path.insert(0,'boot'); import run_lock
for a,n in(('32','bink_ref'),('64','bink_cmp'),('32','bink_rgb')):
    e=dict(l.rstrip('\n').split('=',1) for l in open('proto/env%s.txt'%a,errors='replace') if '=' in l); cl=next(x+'\\cl.exe' for x in e[next(k for k in e if k.upper()=='PATH')].split(';') if os.path.exists(x+'\\cl.exe')); os.makedirs('obj/bink64',exist_ok=True)
    with run_lock.cl(): r=subprocess.run([cl,'/nologo','/O2','/MT','/EHsc','/std:c++20','/D_CRT_SECURE_NO_WARNINGS','tests/imports/%s.cpp'%n,'/Foobj/bink64/%s.obj'%n,'/Feobj/bink64/%s.exe'%n],env=e,capture_output=True,text=True,errors='replace',creationflags=0x40)
    print(r.stdout); 
    if r.returncode: sys.exit(1)
