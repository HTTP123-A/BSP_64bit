# world.py A B : two world.txt, step by step: units only in one, largest and median distance, hp and dead differences
import sys,re,statistics as st
def rd(p):
    W={}; k=None
    for l in open(p,errors='replace'):
        a=l.split()
        if a[0]=='STEP': k=int(a[1]); W[k]={}
        elif a[0]!='END' and len(a)>=12: W[k][(a[0],a[1])]=(tuple(map(float,a[7:10])),float(a[11]),a[5],a[3])
    return W
A,B=rd(sys.argv[1]),rd(sys.argv[2]); print('steps',len(A),len(B))
for k in sorted(set(A)&set(B)):
    a,b=A[k],B[k]; c=set(a)&set(b); D=sorted(((sum((x-y)**2 for x,y in zip(a[u][0],b[u][0]))**.5,u) for u in c),reverse=True)
    if D: print('step %5d units %d/%d common %d  same place %d  median %.3g  95%% %.3g  max %.3g (%s)  hp differs %d  dead differs %d'%(k,len(a),len(b),len(c),sum(d==0 for d,_ in D),st.median(d for d,_ in D),D[len(D)//20][0],D[0][0],D[0][1][0],sum(a[u][1]!=b[u][1] for u in c),sum(a[u][2]!=b[u][2] for u in c)))
