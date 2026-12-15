# combined verdict: normal run and --calls run, list those not equal in either / never proven
import collections
def rd(f): return {l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(f,encoding='utf8') if l.count('\t')>=5}
a,b=rd('res.tsv'),rd('resc.tsv'); c=collections.Counter()
for v in sorted(a,key=lambda v:(a[v][1],v)):
    x,y=a[v],b.get(v,['']*6); s={x[3],y[3]}
    bad=[k for k in (x,y) if k[3] not in('equal','nocase')]
    k='diff' if bad else 'equal' if 'equal' in s else 'nocase'; c[k]+=1
    if x[3]=='equal' and k=='diff': c['inlined']+=1; c['diff']-=1; k='equal'
    if k!='equal': print(v[2:],x[1][5:],x[2],x[3],y[3],x[4],y[4],'|',(x[5][:210] if x[3] not in('equal',) else ''),'||',(y[5][:210] if y[3]!='equal' else ''))
print(c)
