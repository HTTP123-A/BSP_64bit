# HOW TO MAKE THE FAST BUILD AGAIN (folder guest64; nothing generated is in git):
#   NP=8 python -u -B lifter_fast/summ.py ; python -u -B lifter_fast/summ2.py        facts about all functions -> obj/fast/summ.pkl (2 minutes)
#   python -B lifter_fast/gen_all.py game_fast/gen ; python -B lifter_fast/gen_more.py     (2 minutes). Switches: EXACT=1 all exact; NOX87=1 x87 stack exact, only registers, flags, xmm in locals; lifter_fast/safe.txt = functions without x87 locals
#   OD=game_fast/obj_fast J=2 python -u -B lifter_fast/build.py                      -> game_fast/game_fast.lib (about 10 minutes with 6 compilers)
#   with x87 depth check after every call (faults go to xchk.txt beside the exe): CF=-DX32_CHECK OD=game_fast/obj_check LIB=game_fast/game_fastx.lib
#   the set with NOX87=1: GG=game_safe for gen_more.py and build.py, OD=game_safe/obj_safe LIB=game_safe/game_safe.lib
#   private boot.exe: GAME=game_fast/game_fast.lib python -B tests/prof/link.py obj/fast/bf ; exact one: without GAME, obj/fast/be
#   in the common build: link game_fast/game_fast.lib instead of game_core/game_core.lib; back to exact = game_core.lib again
#   oracle: python -B lifter_fast/oracle.py lifter_fast/tools/l55.txt   or   random:N:SEED      tools/ run from obj/fast (copy them there): pair.py two builds side by side, run1.py one run, world.py compares world.txt
# build.py : compiles game_fast/gen -> game_fast/game_fast.lib. J compilers (through the shared slots), O=-O1 default. FIRST=files that go first (list file)
import sys,os,glob,subprocess,time,concurrent.futures as F
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/..'); sys.path.insert(0,'boot'); import run_lock
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';'); tool=lambda t:next(p+'\\'+t for p in P if os.path.exists(p+'\\'+t))
OD=os.environ.get('OD','game_fast/obj'); LIB=os.environ.get('LIB','game_fast/game_fast.lib'); os.makedirs(OD,exist_ok=True)
J=int(os.environ.get('J','2')); hd=max(os.path.getmtime('runtime/'+h) for h in('x32lift.h','x32fast.h')); G=sorted(glob.glob(os.environ.get('GG','game_fast')+'/gen/*.cpp')); G=[g for g in G if not sys.argv[1:] or any(a in g for a in sys.argv[1:])]
def one(g):
    o=OD+'/'+os.path.basename(g)[:-4]+'.obj'
    if os.path.exists(o) and os.path.getmtime(o)>max(os.path.getmtime(g),hd): return 0
    with run_lock.cl():
        t=time.time(); r=subprocess.run([tool('cl.exe'),'/nologo','/c',g,'/Fo'+o+'.new','-Od' if 'g_table' in g else os.environ.get('O','-O1'),'-GS-','-EHsc','-std:c++20','-Iruntime','-w','-bigobj',*os.environ.get('CF','').split()],env=env,capture_output=True,text=True,errors='replace',creationflags=0x08000040)
    if r.returncode: print('FAIL',g,'\n'.join([l for l in r.stdout.splitlines() if 'error' in l][:6]),flush=True); return 2
    os.replace(o+'.new',o); print(os.path.basename(g),'%.0f s'%(time.time()-t),flush=True); return 1
with F.ThreadPoolExecutor(J) as p: r=list(p.map(one,G))
print('compiled',r.count(1),'failed',r.count(2),'up to date',r.count(0))
if not r.count(2) and not sys.argv[1:]:
    open(OD+'/lib.rsp','w').write('\n'.join('"%s/%s.obj"'%(OD,os.path.basename(g)[:-4]) for g in G)); x=subprocess.run([tool('lib.exe'),'/nologo','/OUT:'+LIB,'@'+OD+'/lib.rsp'],env=env,capture_output=True,text=True,creationflags=0x08000000); print(x.stdout,x.returncode)
