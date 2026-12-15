# all events with a bank, our player against the real fmod_event.dll, tone banks (obj/at32/events2 = planes.fev + copies of the .fsb of the game through ev_tone.py), three distances each.
# First ev_dump.py, run.py evplay (builds ours) and ev_ref.cpp.   python -B ev_all.py e|n   (e = engines, n = all others)
import re,os,sys,subprocess,pickle
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); D=H+r'\obj\at32\events2'; import ev_tone
ev=[];st=[]
for l in open(H+r'\obj\at32\fev.txt').read().splitlines():
    m=re.match(r'( *)(group|event 8) (\S+)',l)
    if m:
        d=len(m[1]); st=[x for x in st if x[0]<d]; st.append((d,m[3]))
        if m[2]!='group': ev.append('planes/'+'/'.join(x[1] for x in st))
W=((0,.1),(.1,.3),(.3,.6),(.6,1))
def ref(e,a='',z=1,u=100,f='r.wav',w=W):
    r=subprocess.run([H+r'\obj\at32\ev_ref.exe',f,str(u),str(z),e,*a.split()],cwd=D,capture_output=True,text=True,creationflags=0x40)
    if 'getEvent' in r.stdout: return r.stdout.strip()
    return [ev_tone.measure(D+'\\'+f,None,*x) for x in w]
import numpy as np, wave
def ours(L):   # list of (event, args, z, updates)
    O=H+r'\obj\at64\evrun'; os.makedirs(O,exist_ok=True); env=dict(os.environ,G64_EV='\n'.join('%s\\w%d.raw|%d|%g|%s|%s'%(O,i,u,z,e,a) for i,(e,a,z,u) in enumerate(L)),G64_EVDIR=D); env.pop('G64_FILM',0)
    r=subprocess.run([H+r'\obj\at64\evplay64.exe',r'C:\BSP\BSP_Source\out\ref\bsp.exe'],cwd=O,env=env,capture_output=True,text=True,errors='replace',creationflags=0x40); out=[]
    for i in range(len(L)): x=np.fromfile(O+r'\w%d.raw'%i,'<f4').reshape(-1,2); out.append(x)
    return out,r.stdout
def theirs(L):
    out=[]
    for e,a,z,u in L:
        r=subprocess.run([H+r'\obj\at32\ev_ref.exe','b.wav',str(u),str(z),e,*a.split()],cwd=D,capture_output=True,text=True,creationflags=0x40); 
        if 'getEvent' in r.stdout: out.append(None); continue
        w=wave.open(D+r'\b.wav'); out.append(np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,w.getnchannels())[:,:2]/32768.)
    return out
def env(x,n=12): k=len(x)//n; return [float(np.sqrt((x[i*k:(i+1)*k]**2).mean())) for i in range(n)]
def peaks(x,a,b):
    x=x[int(len(x)*a):int(len(x)*b)]; n=len(x); s=np.abs(np.fft.rfft(x*np.hanning(n)[:,None],4*n,axis=0)).max(1); k=int(s.argmax()); return round(k*48000/4/n,1)
def show(L,n=12):
    a,log=ours(L); b=theirs(L); c=0
    for (e,ar,z,u),x,y in zip(L,a,b):
        if y is None: print(e.split('/')[-1],'-'); continue
        p,q=env(x,n),env(y,n); bad=max(abs(i-j) for i,j in zip(p,q))>0.06*max(max(q),.01); c+=bad
        print('BAD' if bad else 'ok ',e.split('/')[-1],ar,z); 
        if bad: print('   ours',' '.join('%.3f'%v for v in p),peaks(x,0,.2),peaks(x,.5,.9)); print('   real',' '.join('%.3f'%v for v in q),peaks(y,0,.2),peaks(y,.5,.9))
    print('bad',c,'of',len(L)); return log
mx={}; cur=None; par={}
for l in open(H+r'\obj\at32\fev.txt').read().splitlines():
    m=re.match(r' +event 8 (\S+) \[(.*)\]',l)
    if m: cur=m[1]; mx[cur]=float(m[2].split(',')[8]); par[cur]=[]
    m=re.match(r' +param (\S+) ',l)
    if m and cur: par[cur].append(m[1])
def A(e,r,l,extra=''):
    p=par[e.split('/')[-1]]; return ' '.join((['rpm=%g'%r] if 'rpm' in p else [])+(['load=%g'%l] if 'load' in p else []))
if __name__=="__main__":
    sel=[e for e in ev if (sys.argv[1]=='e')==('engine' in e.split('/')[2])]
    L=[(e,A(e,r,l),round(mx[e.split('/')[-1]]*f,2)+.5,14) for e in sel for f,r,l in ((0,.3,.2),(.1,.6,.9),(.35,.9,.6))]
    a,log=ours(L); b=theirs(L); n=bad=0
    for (e,ar,z,u),x,y in zip(L,a,b):
        if y is None: continue
        n+=1; k=2000; p=float(np.sqrt((x[k:12000]**2).mean())); q=float(np.sqrt((y[k:12000]**2).mean()))
        if abs(p-q)>.05*q+.0007: bad+=1; print(e.split('/')[-1],ar,z,'ours %.4f real %.4f'%(p,q),peaks(x,.2,.8),peaks(y,.2,.8))
    print(n,'cases, different',bad); print(set(re.sub(r'^\[.*?\] ','',x) for x in log.splitlines() if 'not done' in x))
