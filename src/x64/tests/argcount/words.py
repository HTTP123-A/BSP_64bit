# words.py EXE -> tools/checks/call_words.tsv: how many stack words every named function of the exe takes (tools/checks/call_words.py reads it). About 8 minutes with 4 processes.
#   =N  va..        ret 4*N
#   0:N va..        plain ret (the caller clears): it reads N words, or the exe's callers clear N; 0:N|M both numbers occur; 0:N+ the last one starts a list of any length;
#                   0:* its whole body is ret (a log function that was cut off), it does not care; 0:? cannot be told
#   ?   va..        no ret found (jumps to Windows or another library, or never returns)
#   slot OFFSET N*tables..       virtual calls: words taken at that byte offset over all tables of the exe
#   in VA OFFSET:N,N ..          what the exe's function VA hands over at its own virtual calls of that offset (more than one number: other calls near it leave it open)
import collections,functools,multiprocessing,os,re,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
if __name__=='__main__': os.environ['BSP_GUEST_EXE']=os.path.abspath(sys.argv[1])
import exe
exe.ins=functools.lru_cache(20000)(exe.ins.__wrapped__); plain=exe.pops; POP={}; KNOWN={}; SL={}      # a small cache: 4 processes with every instruction kept need 8 GB
def pops(va):      # a tail call through a table beside a ret n: ret n; else what the callers show
    p=plain(va); q=p-{None}; return frozenset([POP[va]]) if va in POP else q if len(q)==1 else p
exe.pops=pops
def start(sl,pop,known): SL.update(sl); POP.update(pop); KNOWN.update(known)
def one(va):
    reads=set()
    try: c=exe.calls(va,SL,reads,KNOWN.get(va,{}))
    except Exception: c=None
    return va,pops(va),c,reads
def every(F,*a):
    with multiprocessing.Pool(4,start,(SL,*a),maxtasksperchild=20) as p: return {r[0]:r[1:] for r in p.imap_unordered(one,F,chunksize=40)}
def epilogue(a):   # pops and a ret: an 'add esp' or 'pop ecx' before them drops the caller's own locals, not words of a call
    for _ in range(8):
        i=exe.ins(a)
        if not i or i.mnemonic=='ret': return True
        if i.mnemonic not in('pop','leave') and not(i.mnemonic=='add' and i.op_str.startswith('esp, ')): return False
        a+=i.size
def cleared(s):    # words the caller takes back right behind its call at s, 0 = none seen
    a=s+exe.ins(s).size
    for k in range(14):
        i=exe.ins(a)
        if not i or i.mnemonic in('call','ret','push') or i.mnemonic[0]=='j': return 0
        n=int(i.op_str[5:],0)//4 if i.mnemonic=='add' and i.op_str.startswith('esp, ') else int(k==0 and i.op_str=='ecx') if i.mnemonic=='pop' else None
        if n is not None: return 0 if epilogue(a+i.size) else n
        a+=i.size
    return 0
def usual(sites):  # what most callers take back (some take back the words of several calls at once), 0 = hardly any does
    c=collections.Counter(cleared(s) for s in sites); z=c.pop(0,0); return c.most_common(1)[0][0] if sum(c.values())*4>z else 0
def main():
    R=exe.G+'/../..'; SL.update({k:dict(v) for k,v in exe.vt_slots()[0].items()})
    F={int(a,16) for f in('src/x64/clean/own/exe/addresses.h','src/x64/tests/argcount/argcount.inc') for a in re.findall(r'(?:constexpr uint32_t \w+ = |\{)0x([0-9A-Fa-f]+)',open(R+'/'+f,encoding='utf8').read())}
    F=sorted(a for a in F if exe.text(a)); A=every(F,{},{}); vote=collections.defaultdict(set); known={}
    for va,(p,c,_) in A.items():
        for s,k,t,q in c or ():
            if q and len(q)==1 and None not in q:
                known.setdefault(va,{})[s]=min(q)
                if k=='d': vote[t].add(min(q))
    A=every(F,{va:min(vote[va]) for va,(p,_,_) in A.items() if (len(p)!=1 or None in p) and len(vote[va])==1},known); called=collections.defaultdict(set); out=collections.defaultdict(list); lines=[]
    for va,(p,c,_) in A.items():
        for s,k,t,q in c or ():
            if k=='d': called[t].add(s)
    for va in F:
        p,c,reads=A[va]
        if len(p)!=1 or None in p: out['?'].append(va); continue
        if min(p): out['=%d'%(min(p)//4)].append(va); continue
        n=max([k for k in reads if isinstance(k,int)],default=-1)+1; at=max([k[1] for k in reads if isinstance(k,tuple)],default=-1); low=usual(called[va])
        if exe.ins(va).mnemonic=='ret': k='*'
        elif None in reads or c is None: k=str(low) if called[va] else '?'
        elif at>=0 and at>=n-1: k='%d+'%at if at else '0+'
        else: k=str(n) if low<=n else '%d|%d'%(n,low)
        out['0:'+k].append(va)
    for va in F:
        p,c,_=A[va]; seen=collections.defaultdict(set)
        for s,k,t,q in c or ():
            if k=='v': seen[t]|={known[va][s]} if s in known.get(va,{}) else q
            if k=='t' and len(p)==1 and None not in p: seen[t]|=p
        if seen: lines.append('in\t%X\t%s'%(va,' '.join('%X:%s'%(t,','.join(str(x//4) for x in sorted(z for z in q if z is not None))) for t,q in sorted(seen.items()))))
    T=['# made by src/x64/tests/argcount/words.py (what the lines mean stands there)']+['%s\t%s'%(k,' '.join('%X'%a for a in out[k][i:i+30])) for k in sorted(out,key=lambda k:(k[0],len(k),k)) for i in range(0,len(out[k]),30)]
    T+=['slot\t%X\t%s'%(o,' '.join('%d*%d'%(n//4,m) for n,m in sorted((n,m) for n,m in SL[o].items() if n is not None))) for o in sorted(SL)]+lines
    open(R+'/tools/checks/call_words.tsv','w',encoding='utf8',newline='\n').write('\n'.join(T)+'\n'); print({k:len(v) for k,v in out.items()},len(lines))
if __name__=='__main__': main()
