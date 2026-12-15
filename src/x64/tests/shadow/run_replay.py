# run_replay.py NAME [SHOTS] : all recorded calls of D:/BSP_dumps/shadow/NAME through obj/shadow/replay.exe, J=3 processes at idle priority -> obj/shadow/NAME.tsv (one line per function) and NAME_diff.tsv
import sys,os,subprocess,threading,queue,time,collections
H=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); sys.path.insert(0,'boot'); import run_lock
n=sys.argv[1]; D=r'D:\BSP_dumps\shadow'+'\\'+n; SH=[int(x) for x in sys.argv[2].split(',')] if len(sys.argv)>2 else sorted(int(f[6:-4]) for f in os.listdir(D) if f.startswith('calls_')); J=int(os.environ.get('J','3')); EXE=os.path.abspath(os.environ.get('EXE','obj/shadow/replay.exe'))
S={}; X=[]; mx=threading.Lock(); q=queue.Queue(); [q.put((s,p)) for s in SH for p in range(J)]
def part(s,p):
    skip=[]
    while True:
        while run_lock.held('quiet'): time.sleep(5)
        r=subprocess.Popen([EXE,D,str(s),str(p),str(J),*(['--not',','.join(skip)] if skip else []),*(['--export','obj/shadow/%s_%d_%d.cas'%(n,s,p)] if 'EXPORT' in os.environ else [])],stdout=subprocess.PIPE,stderr=open('obj/shadow/%s_err.txt'%n,'a'),text=True,errors='replace',creationflags=0x08000040); last=[time.time()]; cur=None; done=False; hung=[False]
        def watch():
            while r.poll() is None:
                time.sleep(2)
                if time.time()-last[0]>90: hung[0]=True; r.kill()      # our own test program, it has no files open for writing
        threading.Thread(target=watch,daemon=True).start()
        for l in r.stdout:
            last[0]=time.time(); a=l.rstrip('\n').split('\t')
            if a[0]=='BEGIN': cur=(int(a[1]),a[2])
            elif a[0]=='END':
                if len(a)>10:
                    with mx:
                        t=S.setdefault(a[1],[a[2],a[3],[0]*7,'',set()]); t[2]=[x+int(y) for x,y in zip(t[2],a[4:11])]; t[3]=''.join('1' if '1' in x else '0' for x in zip(t[3],a[11])) if t[3] else a[11]; a[12] and t[4].add(a[12])
            elif a[0] in('DIFF','ROUND','NEWMEM'):
                with mx: X.append([a[1],str(s),a[0]]+a[2:])
            elif a[0]=='DONE': done=True
        r.wait()
        if done: return
        if cur is None: print('shot',s,'part',p,'does not start, code',r.returncode,flush=True); return
        if cur[1]:
            with mx: X.append([cur[1],str(s),'HANG' if hung[0] else 'DIED',str(r.returncode)])
        if not cur[1] or cur[1] in skip: return
        skip.append(cur[1])
def w():
    while True:
        try: s,p=q.get_nowait()
        except queue.Empty: return
        t=time.time(); part(s,p); print('shot',s,'part',p,'%.0f s'%(time.time()-t),flush=True)
T=[threading.Thread(target=w) for _ in range(J)]; [t.start() for t in T]; [t.join() for t in T]
with open('obj/shadow/%s.tsv'%(n+os.environ.get('TAG','')),'w',encoding='utf8') as f:
    for v,t in sorted(S.items()): f.write('\t'.join([v,t[0],t[1]]+[str(x) for x in t[2]]+['%d/%d'%(t[3].count('1'),len(t[3])) if t[3] else '',' | '.join(sorted(t[4]))[:300],t[3]])+'\n')
open('obj/shadow/%s_diff.tsv'%(n+os.environ.get('TAG','')),'w',encoding='utf8').write('\n'.join('\t'.join(x) for x in sorted(X))+'\n')
c=collections.Counter(); [c.update([('only exe faults' if not sum(t[2][:3]) else 'DIFF' if t[2][2] else 'rounding' if t[2][1] else 'equal')]) for t in S.values()]; print(len(S),'functions',dict(c),'calls compared',sum(sum(t[2][:3]) for t in S.values()),'other',collections.Counter(x[2] for x in X))
