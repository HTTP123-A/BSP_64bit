# cls.py NAME [from ms] [to ms] [tid|main] : CPU by kind (translated code, runtime, system calls by caller)
import sys,collections
a=sys.argv; lo=float(a[2]); hi=float(a[3]); N={}; S=[]
for l in open('obj/prof/%s.tsv'%a[1]):
    p=l.rstrip('\n').split('\t')
    if p[0]=='S' and lo<=float(p[1])<hi: S.append(p)
    elif p[0]=='N': N[p[1]]=p[2].replace('boot!','').replace('x32::','')
T=collections.Counter()
for p in S: T[p[2]]+=float(p[3])
tid=T.most_common(1)[0][0] if len(a)<5 or a[4]=='main' else a[4]; c=collections.Counter(); g=collections.Counter(); tot=0; low=collections.Counter()
for p in S:
    if p[2]!=tid: continue
    w=float(p[3]); tot+=w; n=N.get(p[4],'?'); r=[N.get(x,'?') for x in p[5:]]; f=next((x for x in [n]+r if x.startswith('f_')),'-')
    k='translated' if n.startswith('f_') else 'kernel '+n if n.split('!')[-1][:2] in('Zw','Nt') else 'dll '+n.split('!')[0] if '!' in n else 'host code'
    c[k]+=w; 
    if k!='translated': g[(k,f)]+=w
    low[f]+=w
print('thread',tid,'%.0f Mcycles'%tot)
for k,v in c.most_common(14): print('%5.1f%% %s'%(100*v/tot,k))
print('system / host time by the translated function that asked:'); [print('%5.1f%% %s <- %s'%(100*v/tot,*k)) for k,v in g.most_common(22)]
