"""table.py: joins r_* (recorded calls), c_* (calls inside them), i_* (calls on real objects), each also with changes; made300, plants (pr*, pm*); prints shares.
real.tsv = verdict table in the columns agreed with aa59dfd7825b6ea29, one line per function that could be judged"""
import glob,collections
one=lambda s:(s or '').count('1')
def orr(a,b): return b if a is None else a if not b else ''.join('1' if x=='1' or y=='1' else '0' for x,y in zip(a,b))
KN={}
for l in open('known.tsv'): p=l.rstrip('\n').split('\t'); KN[p[0]]=p[1:]
new=lambda p:dict(m=p[2],n=p[3],r=None,a=None,R=[0]*3,M=[0]*3,by=[0]*6,d='',e='',w='',k=int(p[6]),g='')
def read(*pat):
    F={}
    for g in pat:
        for f in sorted(x for x in glob.glob(g) if x[-1] in 't0123456789'):
            for l in open(f,errors='replace'):
                p=l.rstrip('\n').split('\t')
                if p[0]!='FN' or len(p)<20: continue
                q=F.setdefault(p[1],new(p)); q['r']=orr(q['r'],p[16]); q['a']=orr(q['a'],p[17]); b=list(map(int,p[19].split(',')))
                q['R']=[x+int(y) for x,y in zip(q['R'],p[7:10])]; q['M']=[x+int(y) for x,y in zip(q['M'],p[10:13])]; q['by']=[x+y for x,y in zip(q['by'],b)]
                if int(p[8]) and not int(p[9]) and not q['g']: q['g']=p[13]
                if int(p[9]) and not q['d']: q['d']=f[:-4]+' '+p[13]
                if any(b[:5]) and not q['e']: q['e']=f[:-4]+' '+p[14]
                q['w']=q['w'] or p[15]
    return F
A=dict(recorded=read('r_*.out*'),inside=read('c_*.out*'),objects=read('i_*.out*'))
def part(v,names,which): s=None; [s:=orr(s,A[n][v][which]) for n in names if v in A[n]]; return s
allv=set().union(*A.values()); o=open('real.tsv','w'); o.write('address\tswitch\tname\tlane\tverdict\tbranches reached\tbranches all\tmade-up cases compared\treal cases compared\tdifference\tsource\tnote\tsides\n'); V=collections.Counter()
for v in sorted(allv):
    g=A['recorded'].get(v); c=A['inside'].get(v); i=A['objects'].get(v); T=[x for x in(g,c) if x]; q=(T or [i])[0]; real=sum(sum(x['R']) for x in T); chg=sum(sum(x['M']) for x in T); inv=sum(i['R'])+sum(i['M']) if i else 0
    sides=part(v,A,'a'); sh=one(sides)/q['k'] if q['k'] else 1; d=next((x['d'] for x in T if x['R'][2]),''); e=next((x['e'] for x in T if any(x['by'][:5])),''); h=(i['d'] if i['R'][2] else i['e'] if any(i['by'][:5]) else '') if i else ''; rd=next((x['g'] for x in T if x['g']),'')
    w=KN[v][0] if v in KN and d else 'look' if d else 'equal' if real and real+chg+inv>=20 and sh>=.8 else 'weak' if real or inv else 'untested'
    V[w]+=1; V['differs only in changed cases']+=bool(e and not d); V['differs only on real objects']+=bool(h and not d and not e); V['rounding in real calls']+=bool(rd and not d)
    note='; '.join(x for x in('reached by recorded calls: '+('yes' if g and sum(g['R']) else 'only inside others' if real else 'no'),'%d changed'%chg,'%d on real objects'%inv,KN[v][1] if v in KN else '','CHANGED CASE: '+e[:200] if e else '','REAL OBJECT: '+h[:200] if h else '','rounding: '+rd[:80] if rd else '') if x)
    o.write('\t'.join(map(str,(v,q['m'],q['n'],'',w,one(sides),q['k'],inv,real,d,'real',note,sides or '')))+'\n')
print('functions seen',len(allv),dict(V)); [print('  %-9s %5d functions, judged %d'%(n,len(F),sum(1 for q in F.values() if sum(q['R'])))) for n,F in A.items()]
M={}
for f in glob.glob('made300.out*'):
    for l in open(f,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if p[0]=='FN': M[p[1]]=p
L=[l.strip() for l in open('s300.txt')]; K={l.split('\t')[0]:int(l.split('\t')[4]) for l in open('list.tsv')}; D=[v for v in L if v in M]
def shares(D,t):
    T=sum(2*K[v] for v in D)
    if not T: return
    print(t,len(D),'functions,',T,'sides'); mk=lambda v:M[v][10] if v in M and len(M[v][10])==2*K[v] else None
    for n,f in(('made-up alone',mk),('recorded calls',lambda v:part(v,['recorded'],'r')),('+ calls inside them',lambda v:part(v,['recorded','inside'],'r')),('+ changes',lambda v:part(v,['recorded','inside'],'a')),('+ real objects',lambda v:part(v,A,'a')),('all together',lambda v:orr(mk(v),part(v,A,'a')) )):
        x=[one(f(v)) for v in D]; print('  %-20s %5.1f %% of the sides; %3d functions at 80 %%'%(n,100*sum(x)/T,sum(a>=1.6*K[v] for a,v in zip(x,D))))
    J=lambda n:sum(1 for v in D if any(v in A[k] and sum(A[k][v]['R']) for k in n)); print('  with at least one case that returns: made-up %d, recorded %d, + inside %d, + real objects %d'%(sum(int(M[v][7])>0 for v in D if v in M),J(['recorded']),J(['recorded','inside']),J(A)))
shares(D,'RANDOM'); shares([v for v in D if v in A['recorded'] or v in A['inside']],'of these, called in the three battles:')
P=collections.defaultdict(dict)
for k,g in(('made','pm.out*'),('real','pr_*.out*')):
    for f in glob.glob(g):
        for l in open(f,errors='replace'):
            p=l.rstrip('\n').split('\t')
            if p[0]=='PLANT':
                q=P[(p[1],p[3],p[4])]; rank={'real':3,'found':3,'changed':2,'missed':1}.get(p[2],0)
                if rank>q.get(k,(0,))[0]: q[k]=(rank,p[2])
PL=[l.rstrip('\n').split('\t') for l in open('plants.tsv')]; X=[(p[4],P.get((p[0],p[4],p[5]),{})) for p in PL]
fm=lambda q:q.get('made',(0,))[0]==3; fr=lambda q:q.get('real',(0,))[0]==3; fc=lambda q:q.get('real',(0,))[0]>=2
def row(n,Y): k=len(Y) or 1; print('  %-22s %3d: made-up %3d %%, recorded %3d %%, + changes %3d %%, any %3d %%; not tried %d'%(n,len(Y),100*sum(map(fm,Y))/k,100*sum(map(fr,Y))/k,100*sum(map(fc,Y))/k,100*sum(fm(q) or fc(q) for q in Y)/k,sum(not q for q in Y)))
print('PLANTED FAULTS'); [row(k,[q for a,q in X if a==k]) for k in dict.fromkeys(a for a,_ in X)]; row('all',[q for _,q in X])
