# newest.py FILES.. (outputs of "real --big" in the order they were run): which names did every 500 sets add? The stop rule: 2,000 sets without a new name = take another recording.
import sys,collections
K={l.split('\t')[0] for l in open('intended.tsv',encoding='utf8') if l[0]!='#'}; seen={}; sets=0; dry=0
for f in sys.argv[1:]:
    n=0; new=[]
    for l in open(f,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if p[0]=='BIG': n+=1
        if p[0]!='FOUND' or p[4][:8] in K and ' + ' not in p[4]: continue
        ch=p[7].startswith('CHANGED'); k=(p[4],ch)
        if (p[4],False) in seen or k in seen: seen[k]=seen.get(k,0)+1 if k in seen else 1; continue
        seen[k]=1; new.append(k)
    sets+=n; r=sum(not c for _,c in new); dry=0 if r else dry+n
    print('%s\tsets %d\tnew as recorded %d\tnew with changed memory %d\tall sets %d\tsince the last new one as recorded %d'%(f,n,r,len(new)-r,sets,dry))
print('names as recorded',sum(not c for _,c in seen),'only with changed memory',sum(c for _,c in seen))
for (k,c),n in sorted(seen.items(),key=lambda x:-x[1]):
    if not c: print(n,k[:110])
