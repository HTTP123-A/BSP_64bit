# sites.py - all call places of the exe whose argument count is certain: slot -> Counter(bytes), and for fixed cdecl targets too. -> obj/argc_sites.pkl
import sys,os,pickle,collections,re
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G)
SL=pickle.load(open('obj/argc_slots.pkl','rb')); F=set()
for k in range(exe.S[0][0]-5):
    if exe.M[0x1000+k]==0xE8:
        t=(0x401000+k+5+int.from_bytes(exe.M[0x1001+k:0x1005+k],'little',signed=True))&0xffffffff
        if exe.text(t) and (exe.M[t-0x400001] in(0xCC,0xC3) or exe.M[t-0x400003] in(0xC2,) or t%16==0): F.add(t)
for v in exe.vtables():
    k=0
    while exe.text(exe.u32(v+4*k)) and k<300: F.add(exe.u32(v+4*k)); k+=1
k=int(sys.argv[1]); n=int(sys.argv[2]); F=sorted(F)[k::n]; st=collections.defaultdict(collections.Counter); bad=0
for va in F:
    if va>=0xBF6000: continue
    try: c=exe.calls(va,SL)
    except Exception: c=None
    if c is None: bad+=1; continue
    for a,kk,t,p in c:
        if kk=='v' and len(p)==1: st[t][next(iter(p))]+=1
pickle.dump(dict(st),open('obj/argc_sites%d.pkl'%k,'wb')); print(len(F),'functions',bad,'not followed')
