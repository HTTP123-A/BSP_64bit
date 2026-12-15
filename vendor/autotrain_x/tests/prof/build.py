import sys,os,subprocess
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/../..'); sys.path.insert(0,'boot'); import run_lock
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
os.makedirs('obj/prof',exist_ok=True)
with run_lock.cl(): r=subprocess.run([next(p+'\\cl.exe' for p in P if os.path.exists(p+'\\cl.exe')),'/nologo','-O2','-EHsc','-std:c++20','tests/prof/prof.cpp','/Foobj/prof/prof.obj','/Feobj/prof/prof.exe','dbghelp.lib'],env=env,capture_output=True,text=True,creationflags=0x40)
print(r.stdout,r.returncode)
