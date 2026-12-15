# iv.py PREFIX.. : runs X<suffix>; per 10 s interval the best and the median of the rounds, ms per frame
import re,sys,glob,os,statistics as S
D='clean/obj/t/lgwf/'
for suf in sys.argv[1:]:
    print('set',suf)
    for e in('c','f','a1','b1','b2','b3'):
        R=[]
        for r in glob.glob(D+e+suf+'[0-9]'):
            t=open(r+'/guest64.log',errors='replace').read(); m=re.search(r'\[\s*([\d.]+) t\d+\] MISSION first simulated',t)
            if not m: continue
            p=[(float(m[1]),0)]+[(float(a),int(b)) for a,b in re.findall(r'\[\s*([\d.]+) t\d+\] MISSION played [\d.]+ s game time, (\d+) frames',t)]
            R.append([1000*(y[0]-x[0])/(y[1]-x[1]) for x,y in zip(p,p[1:])])
        if not R: continue
        n=min(map(len,R)); Q=list(zip(*[r[:n] for r in R])); print('%-3s rounds %d  best %.2f  median %.2f  means %s'%(e,len(R),S.mean(map(min,Q)),S.mean(map(S.median,Q)),' '.join('%.1f'%S.mean(r) for r in R)),' | best per interval',' '.join('%.1f'%min(q) for q in Q))
