# python frames.py RUN [RUN2 ...] : frame times per mission from the last session of a flight (analysis\campaign_matrix\RUN): average, median p99 and worst p99 of the 600-frame blocks between HUD picture and 170 s later
import re,sys,os,statistics as st
R=r'C:\BSP\Battlestation Pacifics\MOD\analysis\campaign_matrix'; sec=lambda x:sum(float(a)*b for a,b in zip(x.split(':'),(3600,60,1)))
for run in sys.argv[1:]:
    M=os.path.exists(f'{R}\\{run}\\steer.txt')   # main runs (midwmain.ps1): the line is written at the END of the 180 s
    E=[(m[2],sec(m[1])) for m in (re.match(r'\ufeff?(\S+) '+(r'\d+ (\w+) clean' if M else r'(\w+) control='),l) for l in open(f'{R}\\{run}\\'+('steer.txt' if M else 'flight.txt'),encoding='utf-8-sig')) if m]
    # 14/12: a quick flight writes when each mission was in control and how long it was played: short missions (90 s) and missions that ended early are counted only in that time
    T=open(f'{R}\\{run}\\'+('steer.txt' if M else 'flight.txt'),encoding='utf-8-sig').read(); C={m[2]:sec(m[1]) for m in re.finditer(r'(?m)^\ufeff?(\S+) (\w+) in control after',T)}; P={m[1]:int(m[2]) for m in re.finditer(r'(?m)^\S+ (\w+) played (\d+) s',T)}
    F=[]; last=1e9
    for l in reversed(open(f'{R}\\{run}\\cases\\bsp_r4host.log',errors='replace').read().splitlines()):
        m=re.match(r'\[(\d+:\d+:[\d.]+)\]',l)
        if not m: continue
        t=sec(m[1])
        if t>last+5: break
        last=t; q=re.search(r'frametime: avg ([\d.]+).*?p99 ([\d.]+) max ([\d.]+) ms over (\d+)',l)
        if q: F.append((t,float(q[1]),float(q[2]),float(q[3]),int(q[4])))
    for n,(k,h) in enumerate(E):   # the line is written at the end of the control check; the mission runs on until the next one is loaded
        b=E[n+1][1]-190 if n+1<len(E) else h+100; lo,hi=(h-185,h+3) if M else (h-100,b+25)
        if k in C and P.get(k,999)<170: lo,hi=C[k],C[k]+P[k]
        X=[f for f in F if lo<f[0]-f[1]*f[4]/1000 and f[0]<hi]
        if X: print(run,k,f"avg {sum(x[1]*x[4] for x in X)/sum(x[4] for x in X):.1f} ms | p99 median {st.median(x[2] for x in X):.0f} worst {max(x[2] for x in X):.0f} | longest {max(x[3] for x in X):.0f} | {len(X)} blocks")
