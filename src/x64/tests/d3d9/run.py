# run.py: builds tests/d3d9/c_d3dx.cpp for 32 and 64 bits with the harness of tests/imports and compares the text. 32 bits = the real d3dx9_40.dll (reference, test only); the object checks run in the 64-bit program. No window.
import os
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); p=H+'/tests/imports/run.py'; s=open(p,encoding='utf-8').read()
for a,b in (("glob.glob('imports/*.cpp')+","glob.glob('imports/*.cpp')+glob.glob('d3d9/*.cpp')+"),("'tests/imports/c_%s.cpp'%n","'tests/d3d9/c_%s.cpp'%n"),
            ("['/LARGEADDRESSAWARE'] if","['/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/OPT:NOREF,NOICF','/STACK:67108864'] if")):
    assert a in s or 'LARGE' in a and '0x3F0000' in s,a; s=s.replace(a,b)
import sys; sys.argv=[p,'d3dx']; 
g={'__file__':p,'__name__':'__main__'}
try: exec(compile(s,p,'exec'),g)
except SystemExit as e:
    if e.code: raise
cc,link,T,HOST,EXE=(g[k] for k in('cc','link','T','HOST','EXE'))
# the same program once more with the record ring switched on; fake_host.exe reads it
import subprocess,tempfile
D=os.path.abspath('obj/at64'); fh=D+'/fake_host.exe'; cc('64',T+'64',HOST,['tests/d3d9/fake_host.cpp']); link('64','obj/at64/fake_host.exe',['obj/at64/fake_host.obj'],[])
os.makedirs(D+'/boot',exist_ok=True); ini=D+'/boot/d3d9.ini'; open(ini,'w').write('[d3d9]\nrenderer=1\nhost=%s\n'%fh.replace('/','\\'))
try:
    r=subprocess.run([D+'/d3dx64.exe',EXE],cwd=tempfile.mkdtemp(prefix='g64r_'),capture_output=True,text=True,errors='replace',timeout=120,creationflags=0x08000040)
    print('\n'.join(l[:200] for l in (r.stdout+r.stderr).splitlines() if 'ring:' in l or 'check' in l)); import time; time.sleep(1); print(open(D+'/fake_host.txt').read())
finally: os.remove(ini)
