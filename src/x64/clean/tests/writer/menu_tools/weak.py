import re
def rd(f): return {l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(f,encoding='utf8') if l.count('\t')>=5}
a,b=rd('res.tsv'),rd('resc.tsv'); n=0
for v in sorted(a):
    x,y=a[v],b[v]
    if x[3]!='equal' and y[3]!='equal': continue
    g=lambda z:sum(int(q) for q in re.findall(r'(\d+) exe ',z[5].split('(')[0]))
    ok=[int(z[4]) for z in (x,y) if z[3]=='equal']; bad=min(g(z) for z in (x,y) if z[3]=='equal')
    if max(ok)<100 or bad>=600: n+=1; print(v[2:],x[1][5:],x[2],x[3],x[4],y[3],y[4],g(x),g(y))
print(n)
