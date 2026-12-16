"""select_rows.py ROWS CHOICE OUTPREFIX : for every lane C row (ROWS: address per line) find the relinked judge that holds the SAME body as the
game (CHOICE: address, module, job of lane C's choice.tsv), and write OUTPREFIX_<judge>.lst with "ADDR" or "ADDR#k" (k-th older registration).
Judges: list_<judge>.txt in the current dir (output of `judge list`). Rows without the chosen body in any judge -> OUTPREFIX_missing.txt."""
import sys,os,glob,collections
rows=[l.split()[0].upper().zfill(8) for l in open(sys.argv[1]) if l.strip()]
ch={}
for l in open(sys.argv[2]):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2: ch[p[0].upper().zfill(8)]=p[1]
pref=[x for x in (sys.argv[4].split(',') if len(sys.argv)>4 else ['fs1','fs7a','fs7b','fs5','fs6','fs2'])]
reg={}
for j in pref:
    f='list_%s.txt'%j
    if not os.path.exists(f): continue
    d=collections.defaultdict(list)
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if len(p)>=2: d[p[0].split('#')[0]].append(p[1])
    reg[j]=d
out=collections.defaultdict(list); miss=[]; only={}
for a in rows:
    m=ch.get(a); got=None
    for j in pref:
        L=reg.get(j,{}).get(a,[])
        mm=m if m in L else m+'_plain' if (m or '')+'_plain' in L else None
        if mm: k=L.index(mm); got=(j,a if k==0 else '%s#%d'%(a,k)); only.setdefault(j,[]).append('%s\t%s'%(a,mm)); break
    if got: out[got[0]].append(got[1])
    else: miss.append('%s\t%s'%(a,m))
for j,L in out.items(): open('%s_%s.lst'%(sys.argv[3],j),'w').write('\n'.join(L)+'\n')
[open('%s_%s.only'%(sys.argv[3],j),'w').write('\n'.join(L)+'\n') for j,L in only.items()]
open(sys.argv[3]+'_missing.txt','w').write('\n'.join(miss)+'\n')
print(' '.join('%s %d'%(j,len(L)) for j,L in out.items()),'missing',len(miss))
