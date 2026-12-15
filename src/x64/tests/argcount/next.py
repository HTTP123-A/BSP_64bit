# next.py - the pattern of 522F10: a word given to an argumentless getter belongs to a LATER call. For every open place (clean gives w > 0 words) the calls behind it are followed
# until one of known need: if the pushes between are too few for it, the word given to the getter is missing there.
import sys,os,pickle,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G)
r=pickle.load(open('obj/argm.pkl','rb')); SL=pickle.load(open('obj/argc_slots.pkl','rb'))
cnt=collections.defaultdict(set)           # (exe function, slot) -> words in clean code
for k in r:
    for f,l,va,name,x,w,S in r[k]:
        for v in va: cnt[v,x].add(w)
own=collections.defaultdict(set)
for k in r:
    for f,l,va,name,x,w,S in r[k]:
        for a,p in S: own[int(a,16)]|=va
def slotof(L,i):   # slot of an indirect call: last load of the register with a displacement
    o=i.operands[0]
    if o.type==3: return o.mem.disp
    reg=i.op_str
    for j in reversed(L[:L.index(i)]):
        if j.mnemonic=='mov' and j.op_str.startswith(reg+', dword ptr ['): 
            return j.operands[1].mem.disp
        if j.mnemonic=='mov' and j.op_str.startswith(reg+','): return None
    return None
st=collections.Counter(); P=0
for k in('OPEN','right'):
    for f,l,va,name,x,w,S in sorted(r[k],key=lambda q:q[:2]):
        if w==0 or (k=='right' and any(p==[4*w] for a,p in S)): continue
        res=[]
        for a,p in S:
            a=int(a,16); L=[]; b=a
            for _ in range(60):
                i=exe.ins(b)
                if not i: break
                L.append(i); b+=i.size
                if i.mnemonic in('ret','jmp'): break
            d=0; v='?'; why=''
            for i in L[1:]:
                if i.mnemonic=='push': d+=1
                elif i.mnemonic=='pop': d-=1
                elif i.mnemonic in('sub','add') and i.op_str.startswith('esp,'):
                    n=int(i.op_str.split(',')[1],0)//4; d+=n if i.mnemonic=='sub' else -n
                    if d<0: v='?'; why='stack given back'; break
                elif i.mnemonic=='call':
                    if i.operands[0].type==2:
                        q=exe.pops(i.operands[0].imm)
                        if len(q)!=1 or None in q: why='call %s'%i.op_str; break
                        n=next(iter(q))//4
                        if n>0: v='fits' if d==n or d>n else 'SHORT'; why='%s needs %d has %d'%(i.op_str,n,d); break
                        continue
                    s=slotof(L,i); q=set().union(*(cnt.get((o,s),set()) for o in own[a])) if s is not None else set()
                    if not q: why='slot %s unknown'%(s if s is None else '%X'%s); break
                    if d in q and d>0: v='fits'; why='slot %X takes %s'%(s,q); break
                    if q=={0} or 0 in q and d==0: continue
                    if min(x for x in q if x)>d: v='SHORT'; why='slot %X takes %s has %d'%(s,q,d); break
                    break
                elif i.mnemonic.startswith('j') and d>0: why='branch'; break
            else: v='fits' if d==0 else '?'; why='end %d'%d if not why else why
            if L and L[-1].mnemonic=='ret' and v=='?' and not why.startswith('slot'): v='end'
            res.append((v,'%X'%a,why))
        good=any(v in('fits','end') for v,_,_ in res); kind='ok' if good else 'SHORT' if any(v=='SHORT' for v,_,_ in res) else 'open'; st[kind]+=1
        if kind!='ok': print('%s %s:%d %s slot %X w%d %s'%(kind,f.split('merge/')[-1].replace('clean/gen_src/modules/',''),l,name,x,w,res[:3]))
print(dict(st))
