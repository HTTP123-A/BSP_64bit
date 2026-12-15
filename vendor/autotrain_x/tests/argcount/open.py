# open.py - the OPEN and WRONG virtual calls of match.py (obj/argm.pkl) at the code of the exe: pushes in the straight piece before the call, and what the next call needs.
# own = no doubt left (the next fixed call or the block itself explains every push); the rest is printed with its exe code.
import sys,os,pickle,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G)
r=pickle.load(open('obj/argm.pkl','rb'))
def back(at):      # straight code that ends at at: the longest chain that meets it
    for s in range(96,0,-1):
        L=[]; p=at-s
        while p<at:
            i=exe.ins(p)
            if not i: break
            L.append(i); p+=i.size
        if p==at: return L
    return []
def fwd(at,n=14):
    L=[]
    while len(L)<n:
        i=exe.ins(at)
        if not i: break
        L.append(i); at+=i.size
    return L
def delta(i):      # words put on the stack
    if i.mnemonic=='push': return 1
    o=i.op_str.replace(' ','')
    if i.mnemonic in('sub','add') and o.startswith('esp,'): v=int(o[4:],0); return (v if i.mnemonic=='sub' else -v)//4
    if i.mnemonic=='pop': return -1
    return 0
def judge(at,w):
    L=back(at); k=max([j for j,i in enumerate(L) if i.mnemonic in('call','ret','jmp')],default=-1); B=L[k+1:]; P=sum(delta(i) for i in B if not (i.mnemonic=='push' and i.op_str in('ebx','ebp') and 0)); N=[]; A=fwd(at)
    call=A[0]; a=0; nx=None
    for i in A[1:]:
        if i.mnemonic=='call': nx=i; break
        if i.mnemonic.startswith('j') or i.mnemonic=='ret': nx=i; break
        a+=delta(i)
    left=P-w          # words that stay for a later call when clean is right
    if P==0 and w==0: return 'ok',P,left
    if nx is not None and nx.mnemonic=='call' and nx.operands[0].type==2:
        q=exe.pops(nx.operands[0].imm); q=set(q) if q else set()
        if len(q)==1 and None not in q:
            n=next(iter(q))//4
            if n>0: return ('ok' if a+left==n else 'BAD' if a+left<n and P>=0 else '?'),P,left
    return '?',P,left
show=lambda i: ('CALL ' if i.mnemonic=='call' else i.mnemonic+' ')+i.op_str.replace('dword ptr ','')
st=collections.Counter(); seen=collections.defaultdict(list)
for key in('WRONG','OPEN'):
    for f,l,va,name,x,w,S in r.get(key,()):
        J=[(judge(int(a,16),w),a) for a,p in S]
        v='ok' if any(j[0]=='ok' for j,a in J) else 'BAD' if all(j[0]=='BAD' for j,a in J) else '?'
        st[key,v]+=1
        if v!='ok': seen[v,x,w,tuple(a for a,p in S)].append((f,l,name,J))
print(dict(st),len(seen))
for (v,x,w,S),L in sorted(seen.items(),key=lambda t:(t[0][0]=='?',-t[0][2]>=0,t[0][3])):
    print('## %s slot %X words %d  %s'%(v,x,w,' '.join('%s:%d %s'%(f.split('merge/')[-1].replace('clean/gen_src/modules/',''),l,n) for f,l,n,_ in L[:3])))
    for (j,a) in L[0][3][:3]:
        B=back(int(a,16)); print('   %s P%d left%d: %s'%(a,j[1],j[2],'; '.join(map(show,B[-11:]+[*fwd(int(a,16),9)]))))
