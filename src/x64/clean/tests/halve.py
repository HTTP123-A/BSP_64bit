# halve.py MODULE [on: other switch words ...] : finds the single functions of a switch that stop the game. Start of the game only (or MISSION= PLAY= in the environment), hidden, through bootrun.py.
#   BOOT, GAME_BASE, INI, LIMIT (seconds until a run without a fault ends by itself) as for bootrun.py. Prints every address found; goes on with it switched off until a run is clean.
import sys,os,re,subprocess,tempfile
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); mod=sys.argv[1]; more=sys.argv[2:]; base=open(os.environ['INI'],encoding='latin1').read()
from pathlib import Path
A=sorted({l.split('\t')[0] for l in open(H+'/out_rows.txt') if l.split('\t')[1].strip()==mod}); print(len(A),'functions of',mod,flush=True); n=0
fixed=set(re.findall(r'(?m)^(0[0-9A-F]{7})=0',base))
def bad(on):        # only these functions of the module on
    global n; n+=1; f=H+'/obj/t/halve.ini'; on=set(on)
    open(f,'w',encoding='latin1').write(re.sub(r'(?m)^%s=.*\n'%mod,'',base)+'%s=0\n'%mod+''.join(a+'=1\n' for a in sorted(on-fixed)))
    e=dict(os.environ,INI=f); r=subprocess.run([sys.executable,'-B',H+'/tests/bootrun.py','mission' if 'MISSION' in os.environ else 'run','halve',*more],env=e,capture_output=True,text=True,errors='replace',cwd=os.path.dirname(H),creationflags=0x08000000)
    t=open(H+'/obj/t/boot/halve/all.txt',encoding='latin1').read(); s=[l.split(']',1)[1].strip()[:170] for l in t.splitlines() if re.search(r'guest fault|STOP:|same fault 1000',l)]
    ok=not s and ('RESULT' in t if 'MISSION' in os.environ else 'QUIT' in t); print('   %4d on: %s'%(len(on),'clean' if ok else 'BAD '+(s[0] if s else 'no end: '+r.stdout[-200:])),flush=True); return not ok
found=[]; L=A
while len(found)<12:
    if not bad(L): break
    G=L; rest=[]                                    # rest = known to be needed together is not looked at: single faults only
    while len(G)>1:
        a,b=G[:len(G)//2],G[len(G)//2:]
        if bad(a): G=a
        elif bad(b): G=b
        else: print('   only together:',len(G),'functions from',G[0],'to',G[-1]); break
    print('FOUND',' '.join(G[:40]),flush=True); found+=G; L=[x for x in L if x not in set(G)]
print('runs',n,'found',*found)
