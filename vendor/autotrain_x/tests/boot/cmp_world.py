# cmp_world.py A B: two world.txt (boot/autostart.cpp, dump=N): per step, units paired by kind + id + order; prints the first difference and the growth of the position difference
import sys
def rd(p):
    R=[]
    for l in open(p):
        f=l.split()
        if f[0]=='STEP': R.append([int(f[1]),f[3],l.split('mission')[-1].strip(),[]])
        elif f[0]!='END': R[-1][3].append(((f[0],f[1],f[3]),tuple(map(float,f[7:10])),float(f[11]),f[5],tuple(f[7:10])+(f[11],)))
    return R
A,B=rd(sys.argv[1]),rd(sys.argv[2]); same=0; first=None; rows=[]
for a,b in zip(A,B):
    def key(L):
        n={}; D={}
        for k,*r in L: n[k]=n.get(k,0)+1; D[k+(n[k],)]=r
        return D
    x,y=key(a[3]),key(b[3]); both=[k for k in x if k in y]; eq=sum(x[k]==y[k] for k in both)
    far=sorted(((sum((p-q)**2 for p,q in zip(x[k][0],y[k][0]))**.5,k) for k in both),reverse=True)[:1]; hp=sum(x[k][1]!=y[k][1] for k in both)
    ok=a[0]==b[0] and a[2]==b[2] and len(x)==len(y)==eq
    if ok and first is None: same+=1
    elif first is None: first=a[0]; print('first difference at step',a[0],'/',b[0],'mission',a[2],b[2],'units',len(x),len(y),'equal',eq); [print('  ',k,x[k][3],'|',y[k][3]) for k in both if x[k]!=y[k]][:0]; print('\n'.join('   %s  %s | %s'%(k,x[k][3],y[k][3]) for k in [k for k in both if x[k]!=y[k]][:8])); print('   only A',[k for k in x if k not in y][:5],'only B',[k for k in y if k not in x][:5])
    rows.append((a[2],a[0],len(x),len(y),eq,far[0] if far else None,hp))
print('records',len(A),len(B),'- equal from the start:',same)
for r in rows[::max(1,len(rows)//12)]: print('%s step %5d units %d/%d equal %d, farthest %.3f %s, other hp %d'%(r[0],r[1],r[2],r[3],r[4],r[5][0] if r[5] else 0,r[5][1] if r[5] else '',r[6]))
