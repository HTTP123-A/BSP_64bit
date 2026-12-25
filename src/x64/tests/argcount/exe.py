# exe.py - what the exe does: pops(va) = bytes a function takes off the stack (ret n), vtables, and for every call inside a function the number of argument bytes its callee pops.
import struct,re,collections,functools,os,itertools
from capstone import *; from capstone.x86 import *
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); B=open(os.environ.get('BSP_GUEST_EXE') or G+'/obj/bsp_guest.exe','rb').read()
_pe=struct.unpack_from('<I',B,0x3c)[0]; _n=struct.unpack_from('<H',B,_pe+6)[0]; _o=_pe+24+struct.unpack_from('<H',B,_pe+20)[0]
S=[struct.unpack_from('<IIII',B,_o+40*i+8) for i in range(_n)]; T0=0x401000; T1=T0+S[0][0]
M=bytearray(max(v+max(vs,rs) for vs,v,rs,r in S)+4096)
for vs,v,rs,r in S: M[v:v+rs]=B[r:r+rs]
M=bytes(M); u32=lambda a: struct.unpack_from('<I',M,a-0x400000)[0]
PATCHED=[(0x400000+v,0x400000+v+rs) for i,(vs,v,rs,r) in enumerate(S) if i and struct.unpack_from('<I',B,_o+40*i+36)[0]&0x20000000]   # .ultra, .ultra2: functions whose first bytes jump there
text=lambda a: T0<=a<T1 or any(x<=a<y for x,y in PATCHED)
md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True
@functools.lru_cache(None)
def ins(a):
    for i in md.disasm(M[a-0x400000:a-0x400000+16],a,1): return i
def jumptable(i):   # jmp [reg*4+table]
    o=i.operands[0]
    if o.type==X86_OP_MEM and o.mem.scale==4 and text(o.mem.disp&0xffffffff):
        t=o.mem.disp&0xffffffff; r=[]
        while len(r)<600 and text(u32(t+4*len(r))): r.append(u32(t+4*len(r)))
        return r
    return None
@functools.lru_cache(None)
def pops(va,depth=0):   # set of ret n; None in it = leaves to somewhere unknown
    seen=set(); st=[va]; out=set()
    if not text(va): return frozenset([None])
    while st:
        a=st.pop()
        while a not in seen and text(a):
            seen.add(a); i=ins(a)
            if not i or len(seen)>60000: out.add(None); break
            if i.id in(X86_INS_RET,): out.add(i.operands[0].imm if i.operands else 0); break
            if i.id==X86_INS_INT3: break
            if i.id==X86_INS_JMP:
                o=i.operands[0]
                if o.type==X86_OP_IMM: a=o.imm; continue
                t=jumptable(i)
                if t: st+=t
                else: out.add(None)
                break
            if i.group(X86_GRP_JUMP) and i.operands[0].type==X86_OP_IMM: st.append(i.operands[0].imm)
            a+=i.size
    return frozenset(out)
def vtables():
    refs=set()
    for k in range(T0-0x400000,T1-0x400000-4):
        v=struct.unpack_from('<I',M,k)[0]
        if T1<=v<0x400000+len(M)-4 and not v&3 and text(u32(v)): refs.add(v)
    return refs
def vt_slots():   # slot offset -> Counter of ret n over all vtables
    R=sorted(vtables()); Z=set(R); out=collections.defaultdict(collections.Counter); ex={}
    for v in R:
        k=0
        while text(u32(v+4*k)) and (k==0 or v+4*k not in Z) and k<300:
            t=u32(v+4*k)
            for p in pops(t): out[4*k][p]+=1; ex.setdefault((4*k,p),(v,t))
            k+=1
    return out,ex
REG={X86_REG_EAX,X86_REG_EBX,X86_REG_ECX,X86_REG_EDX,X86_REG_ESI,X86_REG_EDI,X86_REG_EBP}
def add(e,k=0,s=None):
    e=dict(e); e[1]=e.get(1,0)+k
    if s is not None: e[s]=e.get(s,0)+1
    return e
def sub(a,b): d={k:a.get(k,0)-b.get(k,0) for k in set(a)|set(b)}; return {k:v for k,v in d.items() if v or k==1}
PROLOG=[(0,bytes.fromhex('5064FF35000000008D44240C2B64240C')),(5,bytes.fromhex('64FF35000000008B442410896C24108D6C24102BE0'))]
def prolog(t): return text(t) and any(M[t-0x400000+k:t-0x400000+k+len(b)]==b for k,b in PROLOG)   # _EH_prolog3.., _SEH_prolog4: they set ebp up as 'push ebp; mov ebp, esp' does
def calls(va,SL=None,reads=None,known=None):
    """[(site, kind, target or slot, set of possible argument bytes)] kind 'd' direct, 'v' virtual (slot offset), 'i' other indirect, with known also 't' (virtual, jumped to). depth = bytes pushed; a call adds -x
    known {site: bytes}: counts found by an earlier pass. With it, reads is exact: words read, ('&', k) for a word whose address is taken, None only where it cannot be told"""
    start={1:0}; D={va:(start,None,{})}; st=[va]; eq=[]; sites={}; free=set(); ends=0
    while st:
        a=st.pop(); d,bp,regs=D[a]; seen=True
        while True:
            i=ins(a)
            if not i: break
            nxt=a+i.size; o=i.operands; m=i.mnemonic; regs=dict(regs)
            if reads is not None:
                for q in o:
                    if q.type==X86_OP_MEM and q.mem.base in(X86_REG_ESP,X86_REG_EBP):
                        e=d if q.mem.base==X86_REG_ESP else bp
                        if e is None: continue
                        odd=[k for k,v_ in e.items() if v_ and k!=1]
                        if odd:
                            if known is None or not any(k in free for k in odd): reads.add(None)
                            continue
                        k=(q.mem.disp-e.get(1,0)-4)//4
                        if 0<=k<64 and not(m=='lea' and o[0].reg in(X86_REG_ESP,X86_REG_EBP)): reads.add(('&',k) if m=='lea' and known is not None else k)
                if known is None and m=='jmp' and o[0].type==X86_OP_IMM and not va<=o[0].imm<va+0x4000: reads.add(None)
            if m=='push': d=add(d,4)
            elif m=='pushal': d=add(d,32)
            elif m=='popal': d=add(d,-32)
            elif m=='pop':
                d=add(d,-4)
                if o[0].type==X86_OP_REG: regs.pop(o[0].reg,None); bp=None if o[0].reg==X86_REG_EBP else bp
            elif m=='leave': d=add(bp,-4) if bp else None; bp=None
            elif m in('sub','add') and o[0].type==X86_OP_REG and o[0].reg==X86_REG_ESP:
                if o[1].type==X86_OP_IMM: d=add(d,o[1].imm if m=='sub' else -o[1].imm)
                else: return None
            elif m=='and' and o[0].type==X86_OP_REG and o[0].reg==X86_REG_ESP: s=('A',a); free.add(s); d=add(d,0,s)
            elif m=='mov' and o[0].type==X86_OP_REG and o[0].reg==X86_REG_ESP: 
                if o[1].type==X86_OP_REG and o[1].reg==X86_REG_EBP and bp: d=bp
                else: return None
            elif m=='lea' and o[0].reg==X86_REG_ESP:
                if o[1].mem.base==X86_REG_ESP and not o[1].mem.index: d=add(d,-o[1].mem.disp)
                elif o[1].mem.base==X86_REG_EBP and bp: d=add(bp,-o[1].mem.disp)
                else: return None
            elif m=='mov' and o[0].type==X86_OP_REG and o[0].reg==X86_REG_EBP: bp=d if o[1].type==X86_OP_REG and o[1].reg==X86_REG_ESP else None
            elif m=='call':
                x=('x',a)
                if o[0].type==X86_OP_IMM:
                    t=o[0].imm
                    p=pops(t); sites[a]=('d',t,p)
                    if known is not None and prolog(t): free.add(('A',a)); d=add(d,0,('A',a)); bp={1:4}
                    elif len(p)==1 and None not in p: d=add(d,-next(iter(p)))
                    elif known and a in known: d=add(d,-known[a])
                    else: d=sub(d,{x:1}); 
                else:
                    if o[0].type==X86_OP_REG: k=regs.get(o[0].reg)
                    elif o[0].mem.base and not o[0].mem.index: k=('v',o[0].mem.disp)
                    elif not o[0].mem.base: k=('g',o[0].mem.disp&0xffffffff)
                    else: k=None
                    k=k or ('i',0); sites[a]=(k[0],k[1],None); d=add(d,-known[a]) if known and a in known else sub(d,{x:1})
                for r in(X86_REG_EAX,X86_REG_ECX,X86_REG_EDX): regs.pop(r,None)
            if m=='mov' and o[0].type==X86_OP_REG and o[0].reg in REG:
                r=o[0].reg; regs.pop(r,None)
                if o[1].type==X86_OP_MEM and o[1].mem.base and not o[1].mem.index and o[1].mem.base not in(X86_REG_ESP,X86_REG_EBP): regs[r]=('v',o[1].mem.disp)
                elif o[1].type==X86_OP_MEM and not o[1].mem.base and not o[1].mem.index: regs[r]=('g',o[1].mem.disp&0xffffffff)
                elif o[1].type==X86_OP_REG and o[1].reg in regs: regs[r]=regs[o[1].reg]
            elif m not in('call','push','pop','cmp','test') and o and o[0].type==X86_OP_REG: regs.pop(o[0].reg,None)
            if d is None: return None
            T=[]; stop=False
            if i.id==X86_INS_RET: eq.append(d); ends+=1; break
            if i.id==X86_INS_INT3: break
            if i.id==X86_INS_JMP:
                stop=True
                if o[0].type==X86_OP_IMM: T=[o[0].imm]
                else:
                    T=jumptable(i)
                    if not T:                           # tail call through a pointer
                        eq.append(d)
                        if known is not None and reads is not None: reads.add(None)
                        k=regs.get(o[0].reg) if o[0].type==X86_OP_REG else ('v',o[0].mem.disp) if o[0].mem.base and not o[0].mem.index else None
                        if known is not None and k and k[0]=='v': sites[a]=('t',k[1],None)      # its words are those of this function
                        break
            elif i.group(X86_GRP_JUMP) and o[0].type==X86_OP_IMM: T=[o[0].imm]
            if not stop: T=T+[nxt]
            if len(T)==1 and T[0]==nxt and nxt not in D and not stop: a=nxt; D[a]=(d,bp,regs); continue
            for t in T:
                if not text(t): continue
                if t in D:
                    e=sub(D[t][0],d)
                    if any(v for v in e.values()): eq.append(e)
                else: D[t]=(d,bp,regs); st.append(t)
            break
        if len(D)>80000: return None
    dom={}
    for a,(k,t,p) in sites.items():
        if k=='d' and len(p)==1 and None not in p: continue
        dom[('x',a)]=set(range(0,68,4)) if k!='v' or SL is None or t not in SL or None in SL[t] else {p for p in SL[t]}
        if k=='d': dom[('x',a)]={q for q in p if q is not None} or set(range(0,68,4))
    E=[e for e in eq if not any(s in free for s in e) and any(k!=1 and v for k,v in e.items())]
    for _ in range(6):
        ch=False
        for e in E:
            vs=[k for k in e if k!=1 and e[k]]
            n=1
            for k in vs: n*=max(1,len(dom[k]))
            if n>200000: continue
            ok=[set() for _ in vs]
            for c in itertools.product(*[dom[k] for k in vs]):
                if sum(e[k]*x for k,x in zip(vs,c))+e.get(1,0)==0:
                    for s,x in zip(ok,c): s.add(x)
            if vs and ok[0]:
                for k,s in zip(vs,ok):
                    if s!=dom[k]: dom[k]=s; ch=True
        if not ch: break
    return [(a,k,t,frozenset(dom[('x',a)]) if ('x',a) in dom else p) for a,(k,t,p) in sorted(sites.items())]
if __name__=='__main__':
    import sys,time; t=time.time(); SL,ex=vt_slots(); print('slots',len(SL),'%.0f s'%(time.time()-t)); print('16C',SL[0x16C],'168',SL[0x168],'4',SL[4])
    for v in [int(x,16) for x in sys.argv[1:]]:
        for s in calls(v,SL) or ['?']: print('%X %s %X %s'%(s[0],s[1],s[2],sorted(s[3])) if s!='?' else s)
