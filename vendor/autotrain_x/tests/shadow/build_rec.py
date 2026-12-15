# build_rec.py : boot.exe of the train in RT (default obj/train3_rt) with the recorder -> obj/shadow/boot.exe
import sys,os,subprocess,time
H=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); sys.path.insert(0,'boot'); import run_lock; RT=os.environ.get('RT','obj/train3_rt')
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';'); tool=lambda n: next(p+'\\'+n for p in P if os.path.exists(p+'\\'+n))
def go(*a):
    r=subprocess.run([tool(a[0]),'/nologo',*a[1:]],env=env,capture_output=True,text=True,errors='replace',creationflags=0x08004000); print(r.stdout[-3000:],r.returncode); r.returncode and sys.exit(1)
COMMIT=os.environ.get('SRC','d139ccb')   # the sources RT was built from
for f in subprocess.run(['git','ls-tree','-r','--name-only',COMMIT,'runtime','clean/clean.h'],capture_output=True,text=True,creationflags=0x08000000).stdout.split():
    o='obj/shadow/src/'+f; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'wb').write(subprocess.run(['git','show',COMMIT+':'+f],capture_output=True,creationflags=0x08000000).stdout)
s=open('obj/shadow/src/runtime/mem.cpp',encoding='utf8').read(); assert s.count('best, MEM_RESERVE, PAGE_NOACCESS')==1; s=s.replace('best, MEM_RESERVE, PAGE_NOACCESS','best, MEM_RESERVE | MEM_WRITE_WATCH, PAGE_NOACCESS'); open('obj/shadow/src/runtime/mem.cpp','w',encoding='utf8').write(s)
while run_lock.held('quiet'): time.sleep(5)
with run_lock.cl():
    go('cl.exe','/c','obj/shadow/src/runtime/mem.cpp','/Foobj/shadow/rec_mem.obj','-O2','-GS-','-EHsc','-std:c++20','-W1','-Iobj/shadow/src/runtime')
    go('cl.exe','/c','tests/shadow/rec_rt.cpp','/Foobj/shadow/rec_rt.obj','-O2','-GS-','-EHsc','-std:c++20','-W1','-Iobj/shadow','-Iobj/shadow/src/runtime','-D_CRT_SECURE_NO_WARNINGS')
    s=open('obj/train3t_freeze/link.rsp').read().replace('obj/train3t_rt/rt.obj','obj/shadow/rec_rt.obj').replace('obj/train3t_rt/mem.obj','obj/shadow/rec_mem.obj').replace('obj/train3t_rt/',RT+'/').replace('obj/train3t_freeze/boot','obj/shadow/boot'); open('obj/shadow/link.rsp','w').write(s); go('link.exe','@obj/shadow/link.rsp')
