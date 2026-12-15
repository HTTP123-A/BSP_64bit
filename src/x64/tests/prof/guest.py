# guest.py NAME [n] : hot guest functions of obj/prof/NAME.tsv (new prof.exe, no thread is stopped). self = the function runs (our C++ and the driver count for the function that called them), all = it is on the stack
import sys,collections,bisect,re,glob
nm=sys.argv[1]; K=int(sys.argv[2]) if len(sys.argv)>2 else 30; p=nm if nm.endswith('.tsv') else 'obj/prof/%s.tsv'%nm
F=sorted({int(x,16) for x in re.findall(r'^Fn s_(\w{8}) =',open('game_core/gen/g_table.cpp').read(),re.M)}); EX={}
for l in open('../../../migrate/bsp_names.tsv',encoding='utf-8',errors='replace'): a=l.rstrip('\n').split('\t'); EX[int(a[0],16)]=a[1]
fn=lambda v:F[bisect.bisect_right(F,v)-1]; T={}; S=[]; t0=0
for l in open(p):
    a=l.rstrip('\n').split('\t')
    if a[0]=='H': T[a[1]]=a[2]
    elif a[0]=='S': S.append((a[2],float(a[3]),int(a[4],16),[int(x,16) for x in a[5:]]))
M=[s for s in S if T.get(s[0])=='main']; print('%d samples, main thread %d'%(len(S),len(M))); me=collections.Counter(); al=collections.Counter(); un=0; step=0
for _,_,c,r in M:
    q=[fn(x) for x in r]; un+=c==0; me[fn(c) if c else 'indirect call in %08X'%q[0]]+=1; step+=0x875BB0 in q or (c and fn(c)==0x875BB0)
    for x in set(q)|({fn(c)} if c else set()): al[x]+=1
N=max(1,len(M)); print('in the fixed step %.1f %%, callee of an indirect call unknown %.1f %%'%(100*step/N,100*un/N)); name=lambda x:'%08X %s'%(x,EX.get(x,'')) if isinstance(x,int) else x
print('self:'); [print('  %5.1f %%  %s'%(100*v/N,name(x))) for x,v in me.most_common(K)]; print('all:'); [print('  %5.1f %%  %s'%(100*v/N,name(x))) for x,v in al.most_common(K)]
o=collections.Counter()
for t,m,_,_ in S: o[t]+=m
print('Mcycles by thread:',', '.join('%s %s %.0f'%(t,T.get(t,'?'),v) for t,v in o.most_common(10)))
