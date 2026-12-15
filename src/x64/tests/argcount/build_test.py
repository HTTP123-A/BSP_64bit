# build_test.py - compiles and runs argcheck_test.cpp (a console program without the game)
import os,subprocess
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../..'))
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
cl=next(p+'\\cl.exe' for p in P if os.path.exists(p+'\\cl.exe')); os.makedirs('obj/argcheck',exist_ok=True)
r=subprocess.run([cl,'/nologo','/O2','/EHsc','/std:c++20','/W4','tests/argcount/argcheck_test.cpp','/Foobj/argcheck/','/Feobj/argcheck/argcheck_test.exe'],env=env,capture_output=True,text=True,errors='replace',creationflags=0x40); print(r.stdout,r.stderr)
if not r.returncode: r=subprocess.run([os.path.abspath('obj/argcheck/argcheck_test.exe')],capture_output=True,text=True); print(r.stdout,r.stderr,'exit',r.returncode)
