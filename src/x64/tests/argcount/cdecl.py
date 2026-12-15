# cdecl.py - calls with arguments to a function that ends with a plain ret: how many words does that function read? More given than read = suspicious (a thiscall getter would take none)
import sys,os,pickle,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G); out,_=pickle.load(open('obj/argc.pkl','rb')); SL=pickle.load(open('obj/argc_slots.pkl','rb'))
g=collections.defaultdict(list)
for f,l,pos,n,(k,x),w,odd in out:
    if k=='d' and exe.pops(x)-{None}=={0}: g[x].append((f,l,w))
for x,L in sorted(g.items()):
    rd=set()
    try: c=exe.calls(x,SL,rd)
    except Exception: c=None
    top=max([k for k in rd if k is not None],default=-1)+1; unk=None in rd or c is None
    for w in sorted({w for _,_,w in L}):
        if w==top or(w>=top and unk and w) : continue
        q=[(f.replace('clean/gen_src/',''),l) for f,l,v in L if v==w]; print('%X reads %d%s given %d x%d %s'%(x,top,'?' if unk else '',w,len(q),q[:3]))
