# run_draw.py [rounds]: builds sink.dll + drawtest.exe (runtime, imports, d3d9, the whole translation, clean/draw_calls.cpp) and runs it. No window.
import os,sys,subprocess,glob
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); sys.path.insert(0,'boot'); import run_lock; env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
def tool(n): return next(p+'/'+n for p in P if os.path.exists(p+'/'+n))
def run(c):
    with run_lock.cl(): r=subprocess.run(c,env=env,capture_output=True,creationflags=0x40)
    if r.returncode: sys.exit((r.stdout+r.stderr).decode('mbcs','replace')[-3500:])
O='obj/draw'; os.makedirs(O+'/boot',exist_ok=True); os.environ['J']='1'
f=['runtime/*.*','eh/*.cpp','imports/*.cpp','d3d9/*.cpp','clean/replace.cpp','clean/draw_calls.cpp','clean/lowstack.asm']; src=[x.replace('\\','/') for g in f for x in glob.glob(g) if x.endswith(('.cpp','.asm'))]
r=subprocess.run([sys.executable,'-B','build.py','--only']+src,capture_output=True,text=True); print(r.stdout.strip()[-1500:])
if r.returncode: sys.exit(1)
for s in('sink','drawtest'): run([tool('cl.exe'),'/nologo','/c','/O2','/GS-','/EHsc','/std:c++20','/w','/Fo%s/%s.obj'%(O,s),'tests/d3d9/%s.cpp'%s])
run([tool('link.exe'),'/nologo','/DLL','/OUT:%s/sink.dll'%O,O+'/sink.obj'])
rsp=['/OUT:%s/drawtest.exe'%O,'/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/INCREMENTAL:NO','/OPT:NOREF,NOICF','/STACK:16777216',O+'/drawtest.obj']+['obj/only/%s.obj'%os.path.basename(x)[:-4] for x in src]+['game_core/game_core.lib','dbghelp.lib']
open(O+'/l.rsp','w').write('\n'.join('"%s"'%x for x in rsp)); run([tool('link.exe'),'/nologo','@'+O+'/l.rsp'])
open(O+'/boot/d3d9.ini','w').write('[d3d9]\nrenderer=2\nlib=%s\\obj\\draw\\sink.dll\n'%H)
r=subprocess.run([os.path.abspath(O+'/drawtest.exe'),'C:/BSP/BSP_Source/out/ref/bsp.exe']+sys.argv[1:],capture_output=True,text=True,errors='replace',timeout=600,creationflags=0x40); print(r.stdout[-3500:]); print('exit',r.returncode)
