# battle.py NAME FROM TO [n] : profile obj/ft/NAME.tsv between two mission clock times (s): ms a frame of the game's thread, self and with callees, and the tree from the frame down
import sys,collections,bisect,re
nm,lo,hi=sys.argv[1],float(sys.argv[2]),float(sys.argv[3]); K=int(sys.argv[4]) if len(sys.argv)>4 else 40; log=open('obj/ft/%s.log'%nm,errors='replace').read()
R=[(float(a)*1e3,int(b),float(c)) for a,b,c in re.findall(r'\[ *([\d.]+) t\d+\] ring: frame (\d+): .*?mission clock ([\d.]+)',log)]; W=[r for r in R if lo<=r[2]<=hi]; t0,t1=W[0][0],W[-1][0]; fr=W[-1][1]-W[0][1]; ms=(t1-t0)/fr
F=sorted({int(x,16) for x in re.findall(r'^Fn s_(\w{8}) =',open('game_core/gen/g_table.cpp').read(),re.M)}); EX={}
for l in open('../../../migrate/bsp_names.tsv',encoding='utf-8',errors='replace'): a=l.rstrip('\n').split('\t'); EX[int(a[0],16)]=a[1]
fn=lambda v:F[bisect.bisect_right(F,v)-1]; T={}; me=collections.Counter(); al=collections.Counter(); un=collections.Counter(); N=0; ch=collections.Counter(); par=collections.defaultdict(collections.Counter); oth=collections.Counter(); site=collections.defaultdict(collections.Counter)
for l in open('obj/ft/%s.tsv'%nm):
    a=l.rstrip('\n').split('\t')
    if a[0]=='H': T[a[1]]=a[2]
    if a[0]!='S' or not t0<=float(a[1])<t1: continue
    if T.get(a[2])!='main': oth[a[2]+' '+T.get(a[2],'?')]+=float(a[3]); continue
    N+=1; c=int(a[4],16); r=[int(x,16) for x in a[5:]]; q=[fn(x) for x in r]; k=fn(c) if c else 'call '+'%08X'%r[0]
    me[k]+=1; par[k][q[0]]+=1
    st=([k] if c else [])+q
    for x in set(st): al[x]+=1
u=ms/max(1,N); nme=lambda x:('%08X %s'%(x,EX.get(x,''))) if isinstance(x,int) else x+' in '+'%08X %s'%(fn(int(x[5:],16)),EX.get(fn(int(x[5:],16)),''))
print('%s clock %.0f..%.0f: %d frames, %.1f ms a frame, %d samples'%(nm,W[0][2],W[-1][2],fr,ms,N))
print('--- self ms a frame <- caller'); [print('%5.2f  %s <- %s'%(v*u,nme(x)[:75],', '.join('%s %.0f%%'%(nme(p)[:40],100*z/v) for p,z in par[x].most_common(2)))) for x,v in me.most_common(K)]
print('--- with callees'); [print('%5.2f  %s'%(v*u,nme(x)[:75])) for x,v in al.most_common(K*2)]
print('--- other threads, Mcycles a frame: '+', '.join('%s %.1f'%(k,v/fr) for k,v in oth.most_common(6)))
