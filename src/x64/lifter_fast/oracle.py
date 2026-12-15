# EXACT=1 ORAD=orae: the exact translation as the body (shows what is a fault of the oracle itself)
# oracle.py LISTFILE|random:N[:SEED] [--tol 1e-5 ...]: fast translation (bodies) against the exact one in the oracle of fn_tools/ora. Own ora.exe in obj/fast/ora.
import sys,os,re,glob,subprocess,random
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.abspath(H+'/..'); sys.path.insert(0,H); sys.path.insert(0,R+'/boot'); D=R+'/obj/fast/'+os.environ.get('ORAD','ora'); OR=os.path.abspath(R+'/../fn_tools/ora'); os.makedirs(D,exist_ok=True)
def gen(V):
    import summ as S,gen_all as G,fast as FA,re
    H_=S.table(); G.init(H_); FA.load(); out=[];why={};use=set()
    for v in V:
        r=G.lift1(v)
        if v in G.WHY or not r[1] or r[1].startswith('ERR'): why[v]=G.WHY.get(v,str(r[1])[:200]); continue
        use|=set(re.findall(r'\bs_(\w{8})\b',r[1])); out.append((v,r[1].replace('void f_%08X('%v,'static void w_%08X('%v)))
    return out,why,use
if __name__=='__main__':
    import run_lock; a=sys.argv[1:]; L=a.pop(0)
    env=dict(l.rstrip('\n').split('=',1) for l in open(R+'/proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';'); tool=lambda t:next(p+'\\'+t for p in P if os.path.exists(p+'\\'+t))
    if L.startswith('random:'):
        import summ as S; p=L.split(':'); V=random.Random(int(p[2]) if len(p)>2 else 1).sample(sorted(v for v in S.table() if v<0xBF6000),int(p[1]))
    else: V=[int(l.split()[0],16) for l in open(L) if l.strip()]
    out,why,use=gen(V); print('translated',len(out),'exact',len(why),dict(list(why.items())[:0])); [print('  %08X %s'%x) for x in list(why.items())[:25]]
    have=set(re.findall(r'\bFn s_(\w{8}) =',open(OR+'/gen/g_table.cpp').read())); lost=[v for v,t in out if set(re.findall(r'\bs_(\w{8})\b',t))-have or '%08X'%v not in have]; out=[x for x in out if x[0] not in lost]; print('not in the oracle:',['%08X'%v for v in lost][:20])
    PER=200; O=[]
    for f in glob.glob(D+'/fast_*'): os.remove(f)
    def run(c,w):
        r=subprocess.run(c,env=env,capture_output=True,text=True,errors='replace',creationflags=0x08000040,cwd=OR)
        if r.returncode: print(w,'FAILED\n'+'\n'.join([l for l in (r.stdout+r.stderr).splitlines() if 'error' in l][:25])); sys.exit(1)
    for k in range(0,len(out),PER):
        q=out[k:k+PER]; b=''.join(t for _,t in q); u=sorted(set(re.findall(r'\bs_(\w{8})\b',b))); f='%s/fast_%d.cpp'%(D,k//PER)
        open(f,'w').write('#include "int.h"\n#define X32_FAST_OWN_BASE\n#include "x32fast.h"\nnamespace x32 {\n'+''.join('extern Fn s_%s;\n'%x for x in u)+b+''.join('static Rep q_%08X(0x%08X, "fast", "f%08X", w_%08X);\n'%(v,v,v,v) for v,_ in q)+'}\n')
        with run_lock.cl(): run([tool('cl.exe'),'/nologo','/c','/O1','/GS-','/EHs','/std:c++20','/w','/bigobj','/Irt','/I.','/I'+R+'/runtime','/D_CRT_SECURE_NO_WARNINGS','/Fo'+f[:-4]+'.obj',f],f)
        O.append(f[:-4]+'.obj')
    l=[x for x in open(OR+'/obj/link.rsp').read().split('\n') if '/o_' not in x]; glue=[x for x in open(OR+'/obj/link.rsp').read().split('\n') if '/c_entry' in x or '/c_ultra' in x]
    open(D+'/link.rsp','w').write('\n'.join('"%s"'%x for x in l+O if x))
    run([tool('link.exe'),'/nologo','/OUT:'+D+'/ora.exe','/BASE:0x70000000','/DYNAMICBASE:NO','/LARGEADDRESSAWARE','/INCREMENTAL:NO','/OPT:NOREF,NOICF','@'+D+'/link.rsp','user32.lib','advapi32.lib','winmm.lib','dbghelp.lib','shell32.lib','ole32.lib','gdi32.lib'],'link')
    env2=dict(os.environ,ORA=D+'/ora.exe'); reg=sum('\tfast\t' in l for l in subprocess.run([D+'/ora.exe','list'],capture_output=True,text=True,cwd=OR,creationflags=0x08000000).stdout.splitlines())
    if os.path.exists(D+'/result.tsv'): open(D+'/result.tsv','w').close()
    r=subprocess.run([sys.executable,'-B',OR+'/orabatch.py','--module','fast','-j',os.environ.get('OJ','6'),'--out',D+'/result.tsv']+(a or ['--tol','1e-5']),env=env2,cwd=OR,creationflags=0x08000000).returncode
    n=sum(1 for _ in open(D+'/result.tsv',encoding='utf-8')); print('registered',reg,'with a verdict',n)
    if reg!=len(out) or n<reg: sys.exit('ORACLE: %d of %d functions got a verdict: this run proves nothing'%(n,len(out)))
    sys.exit(r)
