# cost.py PROFILE COUNT TIME from_ms to_ms Mcycles_per_frame : joins a sampling run, a count.py run and a count.py time run of the same screen
# The last number only sets the scale: chosen so that 00709EF0 agrees with its thread cycles measured directly on a PC 37 % busy (3.49 Mcycles a frame with callees). On a full PC everything costs about 1.5 times that.
import sys,collections,re
P,C,T,lo,hi,tot=sys.argv[1:7]; lo,hi,tot=float(lo),float(hi),float(tot)
def rd(n):
    d=collections.defaultdict(list)
    for l in open('obj/prof/%s.cnt'%n): _,t,va,c,i=l.split(); d[va].append((float(t),int(c),int(i)))
    r={}
    for va,x in d.items():
        a=next(y for y in x if y[0]*1000>=lo); b=x[-1]; r[va]=((b[1]-a[1]),(b[2]-a[2]))
    f=r['00737A50'][0]; return {k:(v[0]/f,v[1]/f) for k,v in r.items()},f/(b[0]-a[0])
c,fc=rd(C); t,ft=rd(T); N={}; S=collections.Counter(); ns=0; mt=re.search(r't(\d+)\] boot',open('obj/prof/%s.log'%P,errors='replace').read())[1]
for l in open('obj/prof/%s.tsv'%P):
    p=l.rstrip('\n').split('\t')
    if p[0]=='S' and p[2]==mt and lo<=float(p[1])<hi: S[p[4]]+=1
    elif p[0]=='N': N[p[1]]=p[2].replace('boot!','').replace('x32::','')
F=collections.Counter()
for k,v in S.items():
    n=N.get(k,'?')
    if not re.search(r'!(Zw|Nt)(Wait|Delay|Yield)',n): F[n]+=v; ns+=v
k=tot*1e3/ns; print('%s: %.1f / %.1f frames a second, %d samples; main thread %.1f Mcycles a frame'%(P,fc,ft,ns,tot)); print('function  calls/frame  exe instr/frame  kcycles/frame self  cycles/instr   kticks/frame with callees (measured)')
si=sc=0
for n,v in F.most_common():
    va=n[2:] if n.startswith('f_') else None
    if va not in c: continue
    q,i=c[va]; kc=v*k; si+=i; sc+=kc; print('%s %9.1f %12.0f %12.1f %12.2f %14.1f'%(va,q,i,kc,kc*1e3/i if i else 0,t[va][1]/1e3))
print('sum: %.0f instr, %.0f kcycles, %.2f cycles/instr'%(si,sc,sc*1e3/si))
h=[(n,v) for n,v in F.most_common(60) if not n.startswith('f_')][:14]; print('not translated: '+', '.join('%s %.0f'%(n[:50],v*k) for n,v in h))
