# weak_table.py LIST OUT.tsv FARM.out.. : second proof of generated functions on real memory. w_ = calls inside recorded battle calls, v_ = calls that the exe's own callers made when started on real objects
import sys,collections
orr=lambda a,b:''.join('1' if '1' in x else '0' for x in zip(a,b)) if a and b else a or b
L=[l.strip() for l in open(sys.argv[1]) if l.strip()]; R={v:dict(rec=[0,0,0],exe=[0,0,0],chg=[0,0,0],s='',sc='',d='',dc='',n='',src=set(),died=0) for v in L}
for f in sys.argv[3:]:
    for l in open(f,errors='replace'):
        p=l.rstrip('\n').split('\t'); t=p[0]; p=p[1:]
        if len(p)>1 and p[0]=='DIED' and p[1] in R: R[p[1]]['died']+=1
        if len(p)<18 or p[0]!='FN' or p[1] not in R: continue
        q=R[p[1]]; n=list(map(int,p[7:13])); k='rec' if t[0]=='w' else 'exe'
        for i in range(3): q[k][i]+=n[i]; q['chg'][i]+=n[3+i]
        q['s']=orr(q['s'],p[16]); q['sc']=orr(q['sc'],p[17]); q['n']=p[3]
        if sum(n): q['src'].add(t.split('_')[1])
        if n[2] and not q['d']: q['d']=p[13] or p[15]
        if n[5] and not q['dc']: q['dc']=p[14]
C=collections.Counter(); ok=[]
with open(sys.argv[2],'w',encoding='utf8',newline='\n') as o:
    o.write('address\tverdict\trecorded_calls\tcalls_by_the_exe\tchanged_cases\tsides_as_recorded\tsides_with_changed\tsides_all\tbattles\tname\tdifference\n')
    for v in L:
        q=R[v]; real=sum(q['rec'])+sum(q['exe']); bad=q['rec'][2]+q['exe'][2]
        e='not called' if not real else 'differs' if bad else 'differs only with changed memory' if q['chg'][2] else 'equal' if real>=20 else 'equal, under 20 calls'
        if q['died'] and e[:5]=='equal': e='test died'
        C[e]+=1; e=='equal' and ok.append(v)
        o.write('\t'.join([v,e,'%d/%d'%(sum(q['rec'][:2]),sum(q['rec'])),'%d/%d'%(sum(q['exe'][:2]),sum(q['exe'])),str(sum(q['chg'])),str(q['s'].count('1')),str(q['sc'].count('1')),str(len(q['s'])),','.join(sorted(q['src'])),q['n'],(q['d'] or q['dc'])[:220]])+'\n')
open(sys.argv[2][:-4]+'_ok.txt','w',newline='\n').write(''.join(v+'\n' for v in ok))
for k,n in C.most_common(): print(n,k)
