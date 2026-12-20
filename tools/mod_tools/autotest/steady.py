# harbour passes, only intervals with the full harbour scene (world draws >= 1500, START+12 s .. END)
import re,glob,os,sys,statistics as st
R=r'C:\BSP\Battlestation Pacifics\MOD\analysis\campaign_matrix'; sec=lambda x:sum(float(a)*b for a,b in zip(x.split(':'),(3600,60,1)))
for run in sys.argv[1:]:
    W={}; G={}
    for l in open(f'{R}\\{run}\\harbour.txt',encoding='utf-8-sig'):
        m=re.match(r'(\S+) (p\d+\w+) (START|END)',l)
        if m: W.setdefault(m[2],{})[m[3]]=sec(m[1])
    for f in sorted(glob.glob(f'{R}\\{run}\\cases\\*r4host.log')):
        i=os.path.basename(f).split('.')[0]; X=[]; F=[]
        for l in open(f,errors='replace'):
            m=re.match(r'\[(\d+:\d+:[\d.]+)\]',l)
            if not m or not W[i]['START']-30<=sec(m[1])<=W[i]['END']+12: continue
            t=sec(m[1]); q=re.search(r'frametime: avg ([\d.]+).*over (\d+) frames',l)
            if q: F.append((t-float(q[1])*int(q[2])/1000,t,float(q[1]),int(q[2])))
            if 'r7 S0 by pass class' in l: X.append((t,{k:int(v) for k,v in re.findall(r'(\w+) (\d+)/\d+ bad',l)}))
        o=[]
        for (a,A),(b,B) in zip(X,X[1:]):
            if a<W[i]['START']+12 or b>W[i]['END']: continue
            Z=[(ms,n*max(0,min(b,e)-max(a,s))/(e-s)) for s,e,ms,n in F if min(b,e)>max(a,s)]; n=sum(z[1] for z in Z)
            if n<50: continue
            ms=sum(x*y for x,y in Z)/n; n=(b-a)*1000/ms; d={k:(B.get(k,0)-A.get(k,0))/n for k in('shadow','reflect','world')}
            if d['world']>=1500: o.append((ms,d))
        if o: M=st.mean(x[0] for x in o); G.setdefault(re.sub(r'p\d+','',i),[]).append(M); print(run,i,f"{M:.1f} ms",{k:round(st.mean(x[1][k] for x in o)) for k in o[0][1]},len(o),'intervals')
    print(run,'MEAN',{k:(round(st.mean(v),1),[round(x,1) for x in v]) for k,v in G.items()})
