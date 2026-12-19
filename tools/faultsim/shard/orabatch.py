"""orabatch.py [--list FILE | --module M | --va 879070,41E870 | --random N] [-j 12] [--out result.tsv] [--timeout 60] [--part 1/3] [--unicorn] [options of ora: --n 300 --seed 1 --all --calls --dump F --tol X]
Many oracle processes side by side, one line per function: va, module, name, verdict, cases, detail. Without a choice: every registered body. --part 1/3: the first third (to share the list between machines).
Verdicts: equal | diff | crash (the C++ faults where the exe returns) | abi (stack bytes, kept registers, x87 depth) | nocase (no made-up case returned normally: nothing proven) | timeout | died (the process was lost; the others go on) | nobody.
--unicorn: the translation itself against the machine code in Unicorn; --random N picks functions for it."""
import sys,os,subprocess,threading,queue,collections,time,random
H=os.path.dirname(os.path.abspath(__file__)); ORA=os.environ.get('ORA') or os.path.join(H,'ora.exe' if os.name=='nt' else 'ora')
a=sys.argv[1:]
def opt(n,d=None):
    if n in a: i=a.index(n); v=a[i+1]; del a[i:i+2]; return v
    return d
if '-h' in a or '--help' in a: print(__doc__); sys.exit()
lst,mod,vas,rnd=opt('--list'),opt('--module'),opt('--va'),opt('--random'); J=int(opt('-j',12)); out=opt('--out'); T=float(opt('--timeout',60)); part=opt('--part'); rest=a
K=lambda t:(lambda s:(lambda p:'%08X'%int(p[0],16)+('#'+p[1] if len(p)>1 else ''))(s[0].split('#'))+('@'+s[1] if len(s)>1 else ''))(t.strip().split('@'))   # 17.12 faultsim: VA@N = this row with N cases          # one job = '0046DF00' or '0046DF00#1' (an older registration of the same address)
bodies={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in subprocess.run([ORA,'list'],capture_output=True,text=True).stdout.splitlines()}
if lst: L=[K(l.split()[0]) for l in open(lst,encoding='utf-8') if l.strip() and l[0]!='#']
elif vas: L=[K(x) for x in vas.split(',')]
elif rnd:
    L=[p for p in (l.split(' ',10) for l in open(os.path.join(H,'recipes.txt'),encoding='utf-8') if l[0]=='F') if int(p[9])>=6]; L=[K(p[1]) for p in L if int(p[1],16)<0xC85000]; random.Random(int(a[a.index('--seed')+1]) if '--seed' in a else 1).shuffle(L); L=L[:int(rnd)]
else: L=sorted(v for v in bodies if (bodies[v][1]==mod if mod else bodies[v][1]!='selftest'))
if part: i,n=map(int,part.split('/')); L=L[i-1::n]
TM={}; q=queue.Queue(); [q.put(v) for v in dict.fromkeys(L)]; R={}; lock=threading.Lock(); f=open(out,'w',encoding='utf-8') if out else None; t0=time.time()
def put(v,line):
    with lock:
        R[v]=line
        if f: f.write(line+'\n'); f.flush()
        else: print(line,flush=True)
def worker():
    p=None; n=0
    def start():
        p=subprocess.Popen([ORA,'worker']+rest,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL if '--unicorn' in rest else None,text=True,encoding='utf-8',errors='replace',cwd=H,creationflags=0x08000040 if os.name=='nt' else 0)
        p.lines=queue.Queue(); threading.Thread(target=lambda:([p.lines.put(l.rstrip('\n')) for l in p.stdout],p.lines.put(None)),daemon=True).start(); return p
    def read(p,t):
        while True:
            try: l=p.lines.get(timeout=t)
            except queue.Empty: return 'hang'
            if l is None or l.count('\t')>=5: return l
    while True:
        try: v=q.get_nowait()
        except queue.Empty: break
        _t=time.time()
        for again in(0,1):                                                       # a process an earlier case damaged: once more in a new one
            if p is None or p.poll() is not None: p=start()
            b=bodies.get(v.split('@')[0],['','-','?']); why=None
            try: p.stdin.write(v+'\n'); p.stdin.flush(); l=read(p,T)
            except OSError: l=None
            if l is not None: break
            p.wait(); rc=p.returncode; p=None
        if l is None: why='died','exit code %s (twice)'%rc
        elif l=='hang': p.kill(); p.wait(); why='timeout','no answer in %g s'%T
        if why: put(v,'%s\t%s\t%s\t%s\t0\t%s'%(v.split('@')[0],b[1],b[2],*why)); p=None
        else: put(v,l)
        TM[v]=time.time()-_t
    if p and p.poll() is None: p.stdin.close(); p.wait()
W=[threading.Thread(target=worker) for _ in range(min(J,max(1,len(R) or len(L))))]; [w.start() for w in W]; [w.join() for w in W]
if os.environ.get("ORA_TIMES"): open(os.environ["ORA_TIMES"],"w").write("".join("%s\t%.1f\n"%x for x in sorted(TM.items(),key=lambda x:-x[1])))
c=collections.Counter(l.split('\t')[3] for l in R.values()); cs=sum(int(l.split('\t')[4]) for l in R.values()); ex=''
if '--unicorn' in rest:
    t=[l.split('\t')[5].split() for l in R.values() if l.split('\t')[5].startswith('time ')]; n=sum(int(x[1]) for x in t); u=sum(int(x[2]) for x in t); ex='; time in the functions: translation %.1f ms, Unicorn %.1f ms = %.0f times'%(n/1e6,u/1e6,u/max(n,1))
print('SUMMARY %d functions in %.1f s, %d cases compared: %s%s'%(len(R),time.time()-t0,cs,', '.join('%s %d'%x for x in c.most_common()),ex)); sys.exit(0 if set(c)<={'equal','nocase'} else 1)
