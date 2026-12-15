# build_hot.py OUTDIR from=obj/train2a_rt [hot=game_hot] [set=game_fast2] [opt="/O2 /arch:AVX2"] [gl] [pgi | pgo=FOLDER with boot.pgd and *.pgc] : boot.exe = common build + fast set + hot functions compiled on their own (gen_hot.py)
#   gl = whole-program optimisation of the hot files; pgi = instrumented (run it beside pgort140.dll, writes boot!N.pgc); pgo= uses those counts
import sys,os,re,glob,subprocess,hashlib,shutil,time,concurrent.futures as CF
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/..'); sys.path.insert(0,'boot'); import run_lock
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';'); tool=lambda t:next(p+'\\'+t for p in P if os.path.exists(p+'\\'+t))
D=sys.argv[1]; W=sys.argv[2:]; A=dict(x.split('=',1) for x in W if '=' in x); HOT=A.get('hot','game_hot'); SET=A.get('set','game_fast2'); FR=A['from']; opt=A.get('opt','/O2 /arch:AVX2').split(); gl='gl' in W or 'pgi' in W or 'pgo' in A; os.makedirs(D,exist_ok=True)
OD=HOT+'/obj_'+hashlib.md5((' '.join(opt)+str(gl)).encode()).hexdigest()[:6]; os.makedirs(OD,exist_ok=True); hd=max(os.path.getmtime('runtime/'+h) for h in('x32lift.h','x32fast.h'))
def cc(f):
    tb='g_table' in f; o=(HOT+'/g_table.obj') if tb else OD+'/'+os.path.basename(f)[:-4]+'.obj'
    if not os.path.exists(o) or os.path.getmtime(o)<max(hd,os.path.getmtime(f)):
        with run_lock.cl():
            t=time.time(); r=subprocess.run([tool('cl.exe'),'/nologo','/c',f,'/Fo'+o+'.new']+(['/Od'] if tb else opt+(['/GL'] if gl else []))+['/GS-','/EHsc','/std:c++20','/Iruntime','/w','/bigobj'],env=env,capture_output=True,text=True,errors='replace',creationflags=0x08000040)
            if r.returncode: print('FAIL',f,r.stdout[-1500:]); return None
        os.replace(o+'.new',o); print(os.path.basename(f),'%.0f s'%(time.time()-t),flush=True)
    return o
with CF.ThreadPoolExecutor(int(os.environ.get('J','6'))) as p: O=list(p.map(cc,sorted(glob.glob(HOT+'/gen/*.cpp'))))
if None in O: sys.exit(1)
base=[o for o in glob.glob(SET+'/obj/*.obj') if 'g_table' not in o]; t=open(FR+'/link.rsp').read(); assert t.count('"game_core/game_core.lib"')==1
t=t.replace('"game_core/game_core.lib"','\n'.join('"%s"'%o.replace('\\','/') for o in O+base)); t=re.sub(r'"/OUT:[^"]*"','"/OUT:%s/boot.exe"'%D,t); t=re.sub(r'"/PDB:[^"]*"','"/PDB:%s/boot.pdb"'%D,t); t=re.sub(r'"/MAP:[^"]*"','"/MAP:%s/boot.map"'%D,t); t=re.sub(r'"obj/rt/',lambda m:'"'+FR+'/',t).replace('clean/clean.lib',FR+'/clean.lib')
if gl: t+='\n/LTCG\n/CGTHREADS:4'
if 'pgi' in W: t+='\n/GENPROFILE:PGD=%s/boot.pgd'%D
if 'pgo' in A:
    q=A['pgo']; shutil.copy2(q+'/boot.pgd',D+'/boot.pgd'); [shutil.copy2(x,D) for x in glob.glob(q+'/*.pgc')]; t+='\n/USEPROFILE:PGD=%s/boot.pgd'%D
open(D+'/link.rsp','w').write(t); s=time.time()
with run_lock.cl(): r=subprocess.run([tool('link.exe'),'/nologo','@%s/link.rsp'%D],env=env,capture_output=True,text=True,errors='replace',creationflags=0x08000040)
print('\n'.join(l for l in r.stdout.splitlines() if 'LNK4281' not in l and 'LNK4254' not in l)[-2500:],r.returncode,'link %.0f s'%(time.time()-s))
if not r.returncode: print(D+'/boot.exe',hashlib.md5(open(D+'/boot.exe','rb').read()).hexdigest())
sys.exit(r.returncode)
