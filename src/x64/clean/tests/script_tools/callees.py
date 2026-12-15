import json,sys,collections
from ess import F,N,nm,SKIP,PURE,unk
B=sorted(int(k) for k in json.load(open('bind.json')))
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
C=collections.defaultdict(list)
for v in B:
    if lo<=v<hi:
        for a,t in F(v).get('calls',[]):
            if t not in SKIP and t not in PURE and not 0xB65000<=t<0xB6A200 and not 0xBF0000<=t<0xCE0000: C[t].append(v)
for t in sorted(C):
    d=F(t); print('%s pops=%s in=%s res=%s n=%d x%d'%(nm(t),d.get('pops') if (d.get('pops') or 0)>=0 else unk(t),''.join(x[1] for x in (d.get('xin') or [])),str(d.get('res'))[:8],d.get('n',0),len(C[t])))
