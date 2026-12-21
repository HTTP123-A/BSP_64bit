import os,re,sys
run,a,b=sys.argv[1],float(sys.argv[2]),float(sys.argv[3]); n={}
for l in open('C:/BSP/BSP_Source/tools/lifter/names/bsp_names.tsv',encoding='utf-8',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1:
        try: n[int(p[0],16)]=p[1]
        except: pass
clock=-1; B=[]
for l in open(os.path.dirname(os.path.abspath(__file__))+'/../../../out/w4060/%s/guest64.log'%run,errors='replace'):
    m=re.search(r'mission clock (-?[\d.]+)',l)
    if m: clock=float(m[1])
    m=re.search(r'time of calls, a frame \((\d+) frames, ([\d.]+) ms',l)
    if m: B.append([clock,int(m[1]),float(m[2]),{}]); continue
    m=re.search(r'\]\s+([0-9A-F]{8})\s+([\d.]+) calls\s+([\d.]+) ms, alone\s+([\d.]+)',l)
    if m and B: B[-1][3][int(m[1],16)]=tuple(map(float,m.groups()[1:]))
s=[x for x in B if a<=x[0]<=b]; W=sum(x[1] for x in s); T={}
print(run,'lines at clock',[x[0] for x in s],'ms a frame',[x[2] for x in s])
for x in s:
    for k,v in x[3].items():
        t=T.setdefault(k,[0,0,0])
        for i in range(3): t[i]+=v[i]*x[1]/W
print('%-61s %8s %8s %8s'%('function','calls','all ms','alone'))
for k,v in sorted(T.items(),key=lambda x:-x[1][2]):
    if v[2]>=.004 or v[1]>=.02: print('%08X %-52s %8.1f %8.3f %8.3f'%(k,n.get(k,'?')[:52],*v))
