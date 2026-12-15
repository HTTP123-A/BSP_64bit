# hot.py FROM TO NAME... : cycles per frame of the main thread in a 60 Hz phase. A thread that waits most of the time must not be weighed by cycles per sample (the sample sees the wait, the
# cycles came from the work before it): here every sample outside a wait counts the same and they share the cycles of the thread. Joins obj/prof/cnt.txt (count.py run) when present.
import sys,collections,re,os
lo,hi=float(sys.argv[1]),float(sys.argv[2]); c=collections.Counter(); cyc=sec=0; ns=0
for nm in sys.argv[3:]:
    N={};S=[]
    for l in open('obj/prof/%s.tsv'%nm):
        p=l.rstrip('\n').split('\t')
        if p[0]=='S' and lo<=float(p[1])<hi: S.append(p)
        elif p[0]=='N': N[p[1]]=p[2].replace('boot!','').replace('x32::','')
    mt=re.search(r't(\d+)\] boot',open('obj/prof/%s.log'%nm,errors='replace').read())[1]; S=[p for p in S if p[2]==mt]; sec+=(float(S[-1][1])-float(S[0][1]))/1e3
    for p in S:
        cyc+=float(p[3]); n=N.get(p[4],'?')
        if re.search(r'!(Zw|Nt)(Wait|Delay|Yield)',n): continue
        ns+=1; c[n]+=1
fr=sec*60; print('main thread %.2f Mcycles per frame (60 Hz assumed), %d samples at work'%(cyc/fr,ns)); C={}
if os.path.exists('obj/prof/cnt.txt'): C={l.split()[0]:l.split()[1:] for l in open('obj/prof/cnt.txt')}
k=collections.Counter()
for n,v in c.items(): k['translated' if n.startswith('f_') else 'system calls, dlls' if '!' in n else 'host code']+=v
print(', '.join('%s %.0f%%'%(a,100*b/ns) for a,b in k.most_common())); i=0
for n,v in c.most_common():
    if not n.startswith('f_'): continue
    i+=1; kc=1e3*v/ns*cyc/fr; e=C.get(n[2:]); print(n[2:],'%.1f%% %8.1f kcycles/frame'%(100*v/ns,kc),'%9s calls %10s instr/frame  %.2f cycles/instr'%(e[0],e[1],kc*1e3/float(e[1])) if e and float(e[1]) else '')
    if i==int(os.environ.get('N','40')): break
