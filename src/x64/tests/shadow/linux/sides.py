# sides.py FILES.. (FN lines of real) -> ADDRESS n sides: branch sides (0 .. 2n-1, order of coverage_.py) that recorded or invented calls reached, only for functions whose C++ never differed in these runs
import sys,collections
S={}; bad=set(); N={}
for f in sys.argv[1:]:
    for l in open(f,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if p[0]!='FN' or len(p)<18: continue
        n=list(map(int,p[7:13]))
        if n[2] or n[5]: bad.add(p[1])
        if sum(n):
            s=S.setdefault(p[1],set()); N[p[1]]=int(p[6])//2
            for q in p[16:18]: s|={i for i,c in enumerate(q) if c=='1'}
k=0
for v in sorted(S):
    if v not in bad and S[v]: print('%s\t%d\t%s'%(v,N[v],','.join(map(str,sorted(S[v]))))); k+=1
print(k,'functions,',len(bad),'left out because something differed',file=sys.stderr)
