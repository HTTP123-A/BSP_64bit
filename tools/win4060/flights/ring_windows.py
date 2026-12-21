import os,re,sys,statistics as S
def rd(run):
    out=[]
    for l in open(os.path.dirname(os.path.abspath(__file__))+f'/../../../out/w4060/{run}/guest64.log',errors='replace'):
        m=re.search(r'ring: frame \d+: ([\d.]+) frames a second, ([\d.]+) ms a frame, slowest ([\d.]+), ([\d.]+) ms of it in the renderer, ([\d.]+) waiting for its thread \(([\d.]+) busy.*?([\d.]+) draws.*mission clock ([\d.]+)',l)
        if m: out.append([float(x) for x in m.groups()])
    return out
wins=[tuple(map(float,w.split('-'))) for w in sys.argv[2].split(',')]
for run in sys.argv[1].split(','):
    r=rd(run)
    for a,b in wins:
        k=[x for x in r if a<=x[7]<=b]
        if k: print(run,f'{a:.0f}-{b:.0f}','fps %.0f  frame %.2f  game-in-renderer %.2f  waiting %.2f  renderer thread busy %.2f  draws %.0f  n %d'%(*[S.mean(x[i] for x in k) for i in (0,1,3,4,5,6)],len(k)))
