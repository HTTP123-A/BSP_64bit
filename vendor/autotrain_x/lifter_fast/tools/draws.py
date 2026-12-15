# draws.py SUFFIX.. : with the picture: ms a frame against draws a frame (ring lines), per build: mean, and least-squares time at 1000/2000/4000 draws; rest = time outside the renderer
import re,sys,glob,statistics as S
D='clean/obj/t/lgwf/'
for suf in sys.argv[1:]:
    print('set',suf)
    for e in('c','f','b3'):
        P=[];M=[]
        for r in sorted(glob.glob(D+e+suf+'[0-9]')):
            try: t=open(r+'/guest64.log',errors='replace').read()
            except OSError: continue
            q=[(int(d),float(a),float(b),float(k)) for a,b,d,k in re.findall(r', ([\d.]+) ms a frame, slowest [\d.]+, ([\d.]+) ms of it in the renderer.*?, (\d+) draws and .*?mission clock (-?[\d.]+)',t) if float(k)>1]
            P+=q
            if q: M.append('%.1f/%d'%(S.mean(x[1] for x in q),S.mean(x[0] for x in q)))
        if len(P)<4: continue
        def fit(ys):
            xs=[p[0] for p in P]; mx,my=S.mean(xs),S.mean(ys); k=sum((x-mx)*(y-my) for x,y in zip(xs,ys))/sum((x-mx)**2 for x in xs); s=S.pstdev([y-my-k*(x-mx) for x,y in zip(xs,ys)]); return ' '.join('%.1f'%(my+k*(d-mx)) for d in(1000,2000,4000))+' (scatter %.1f)'%s
        print('%-3s %3d blocks | frame at 1000/2000/4000 draws: %s | outside the renderer: %s | run mean ms/draws %s'%(e,len(P),fit([p[1] for p in P]),fit([p[1]-p[2] for p in P]),' '.join(M)))
