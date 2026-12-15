# parallel cl: python cc.py <64|32> <objdir> <flags...> -- files   (idle priority); prints failures, time
import sys,subprocess,os,time,concurrent.futures as F
H=os.path.dirname(os.path.abspath(__file__)); arch,obj=sys.argv[1:3]; k=sys.argv.index('--'); fl=sys.argv[3:k]; files=sys.argv[k+1:]
import glob
files=[g for f in files for g in (sorted(glob.glob(f)) if '*' in f else [f])]
env=dict(l.rstrip('\n').split('=',1) for l in open(H+'/env%s.txt'%arch,errors='replace') if '=' in l)
cl=next(p+'\\cl.exe' for p in env[next(x for x in env if x.upper()=='PATH')].split(';') if os.path.exists(p+'\\cl.exe'))
os.makedirs(obj,exist_ok=True)
def one(f):
    o=obj+'/'+os.path.basename(f).rsplit('.',1)[0]+'.obj'
    if os.path.exists(o) and os.path.getsize(o)>0 and os.path.getmtime(o)>max(os.path.getmtime(f),os.path.getmtime(H+'/x32lift.h')): return f,0,''
    r=subprocess.run([cl,'/nologo','/c',f,'/Fo'+o]+fl,env=env,capture_output=True,creationflags=int(os.environ.get("PRI","0x40"),16))
    return f,r.returncode,(r.stdout+r.stderr).decode('mbcs','replace')
t=time.time(); bad=0
with F.ThreadPoolExecutor(int(os.environ.get('J','10'))) as p:
    for f,rc,o in p.map(one,files):
        e=[l for l in o.splitlines() if 'error' in l or 'fatal' in l]
        if rc: bad+=1; print('FAIL',os.path.basename(f),len(e),'\n   '.join(e[:int(os.environ.get('E','3'))]),flush=True)
print('compiled',len(files),'failed',bad,'%.0f s'%(time.time()-t))
