# stats.py engine.log|bsp_debug.log SCENE [seconds]: losses per class and script lines from "Loading scene ...SCENE" on, within the given log seconds after the first "killed" / script line
import sys,re,datetime,collections
p,sc=sys.argv[1],sys.argv[2]; T=float(sys.argv[3]) if len(sys.argv)>3 else 1e9; on=False; t0=None; K=collections.Counter(); X=collections.Counter(); first=[]
for l in open(p,errors='replace'):
    m=re.match(r'(\d+-\d+-\d+ \d+:\d+:\d+),(\d+) \w+ \[engine\] (.*)',l)
    if not m: continue
    if 'Loading scene' in m[3]:
        if on: break
        on=sc in m[3]; continue
    if not on: continue
    t=datetime.datetime.fromisoformat(m[1]).timestamp()+int(m[2])/1000
    k=re.match(r'Entity \d+ killed: .*\((\w+)\)',m[3])
    if k:
        t0=t0 or t
        if t-t0<T: K[k[1]]+=1
    elif t0 is None or t-t0<T:
        s=re.sub(r'\d+','#',m[3])[:90]; X[s]+=1
        if X[s]==1: first.append(s)
print(dict(K.most_common())); print(len(X),'kinds of other lines'); open(sys.argv[4],'w').write('\n'.join(first)) if len(sys.argv)>4 else None
