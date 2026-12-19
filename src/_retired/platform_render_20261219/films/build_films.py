# builds imports/films/films32.exe (32 bits), the process that holds binkw32.dll for boot\live.ini films=1
import os,sys,subprocess
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); os.environ.update(J='1',PRI='0x40'); O='obj/at32'
r=subprocess.run([sys.executable,'-B','proto/cc.py','32',O,'-O1','-EHsc','-std:c++20','-W3','-MT','--','imports/films/films32.cpp'],capture_output=True,text=True); print(r.stdout.strip())
if 'failed 0' not in r.stdout: sys.exit(1)
e=dict(l.rstrip('\n').split('=',1) for l in open('proto/env32.txt',errors='replace') if '=' in l); p=next(x+'\\link.exe' for x in e[next(k for k in e if k.upper()=='PATH')].split(';') if os.path.exists(x+'\\link.exe'))
r=subprocess.run([p,'/nologo','/SUBSYSTEM:WINDOWS','/OUT:imports/films/films32.exe',O+'/films32.obj'],env=e,capture_output=True,text=True); print(r.stdout); sys.exit(r.returncode)
