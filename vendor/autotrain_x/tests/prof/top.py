# top.py NAME [from ms] [to ms] [n] : where the CPU time of a profile went. self = RIP, incl = anywhere on the stack (stale return addresses possible)
import sys,collections,re
a=sys.argv; nm=a[1]; lo=float(a[2]) if len(a)>2 else 0; hi=float(a[3]) if len(a)>3 else 1e9; n=int(a[4]) if len(a)>4 else 30
S=[];N={}
for l in open('obj/prof/%s.tsv'%nm):
    p=l.rstrip('\n').split('\t')
    if p[0]=='S': S.append(p)
    elif p[0]=='N': N[p[1]]=p[2]
    else: print(*p)
s=collections.Counter();c=collections.Counter();th=collections.Counter();tot=0;par=collections.defaultdict(collections.Counter);sl=collections.Counter()
for p in S:
    t=float(p[1])
    if not lo<=t<hi: continue
    w=float(p[3]); tot+=w; th[p[2]]+=w; sl[int(t//1000)]+=w; x=N.get(p[4],'?'+p[4][:-3]); s[x]+=w; r=[N.get(y,'?') for y in p[5:]]
    for y in {x,*r}: c[y]+=w
    for y in r:
        if y.startswith('boot') and y!=x: par[x][y]+=w; break
print('Mcycles %.0f, threads: %s'%(tot,', '.join('%s %.0f%%'%(k,100*v/tot) for k,v in th.most_common(6)))); print('per second:',' '.join('%d:%.0f'%k for k in sorted(sl.items())))
f=lambda x:re.sub(r'^boot!(x32::)?','',x)[:70]
print('--- self'); [print('%5.1f%%  %-60s <- %s'%(100*v/tot,f(k),', '.join('%s %.0f%%'%(f(q),100*z/v) for q,z in par[k].most_common(3)))) for k,v in s.most_common(n)]
print('--- incl'); [print('%5.1f%%  %s'%(100*v/tot,f(k))) for k,v in c.most_common(n*2)]
