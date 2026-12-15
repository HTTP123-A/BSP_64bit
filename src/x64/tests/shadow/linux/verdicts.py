# verdicts.py COMMIT LIST FILES.. : lines FN of real (several recordings) -> the agreed table (stdout): address switch name lane verdict branches_reached branches_all made_up_cases real_cases difference source note sides
# verdict: equal / rounding / different (on calls as recorded) / different_changed (only with changed memory: a hint) / not_called; LIST = output of "real list" (all functions of the tree)
import sys,collections
K={}
for l in open('intended.tsv',encoding='utf8'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2: K[p[0]]=p[1]+': '+p[2]
R=collections.OrderedDict(); orr=lambda a,b:''.join('1' if '1' in x else '0' for x in zip(a,b)) if a and b else a or b
for f in sys.argv[3:]:
    for l in open(f,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if p[0]!='FN' or len(p)<18: continue
        q=R.setdefault(p[1],[[0]*6,'','','',p[6],[]]); n=list(map(int,p[7:13])); q[0]=[a+b for a,b in zip(q[0],n)]; q[1]=orr(q[1],orr(p[16],p[17]))
        if n[2] and not q[2]: q[2]=p[13] or p[15] or p[14]
        if n[5] and not q[3]: q[3]=p[14] or p[15]
        if sum(n): q[5].append(f.split('_')[-1])
print('# tree',sys.argv[1]); print('\t'.join('address switch name lane verdict branches_reached branches_all made_up_cases real_cases difference source note sides'.split()))
for l in open(sys.argv[2]):
    a=l.rstrip('\n').split('\t'); q=R.get(a[0]); g=a[4] if int(a[4])>=0 else '0'
    if not q or not sum(q[0]): print('\t'.join([a[0],a[1],a[2],'shadow','not_called','0',str(2*int(g)),'0','0','','recorded',K.get(a[0],''),''])); continue
    n=q[0]; v='different' if n[2] else 'different_changed' if n[5] else 'rounding' if n[1] or n[4] else 'equal'
    print('\t'.join([a[0],a[1],a[2],'shadow',v,str(q[1].count('1')),q[4],'0','%d+%d changed'%(sum(n[:3]),sum(n[3:])),(q[2] or q[3])[:200],'recorded '+','.join(q[5]),K.get(a[0],''),q[1]]))
