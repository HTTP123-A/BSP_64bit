# cfg.py: recursive-descent CFG of exe functions (capstone, read only).
import sys,os,struct,re,bisect
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import uidis as U, capstone
from capstone import x86 as X
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
STARTS=U.STARTS; NAMES=U.NAMES
def rd32(v):
    o=U.off(v); return None if o is None else struct.unpack_from('<I',U.b,o)[0]
TEXT=(0x401000,0xCE2137)
def nextstart(v):
    i=bisect.bisect_right(STARTS,v); return STARTS[i] if i<len(STARTS) else v+0x8000
class Fn: pass
ROOTS={}   # function -> landing points inside it that only exceptions / longjmp reach (eh/resume.tsv)
JCC={'ja','jae','jb','jbe','je','jne','jg','jge','jl','jle','js','jns','jo','jno','jp','jnp','jecxz'}
def one(v):
    o=U.off(v)
    if o is None or not U.code(v): return None
    for i in md.disasm(U.b[o:o+16],v): return i
def func(v,lim=40000,inside=True):
    f=Fn(); f.start=v; f.ins={}; f.jt={}; f.tails=set(); f.bad=[]; f.pushret={}
    end=nextstart(v); f.end=end
    work=[v]+ROOTS.get(v,[])
    def target(t):
        # inside this function? else tail call
        if t==v: return True
        if t in NAMES: return False
        if v<=t<end: return True
        # chunk elsewhere that is not a known function: take it as part of the function
        return True
    while work:
        a=work.pop(); prev=None
        while a not in f.ins:
            i=one(a)
            if i is None: f.bad.append(a); break
            f.ins[a]=i
            if len(f.ins)>lim: f.bad.append(a); return f
            m=i.mnemonic
            if m=='ret' and not i.operands and prev is not None and prev.mnemonic=='push' and prev.operands[0].type==X.X86_OP_IMM and U.code(prev.operands[0].imm&0xffffffff):   # push address; ret = a jump (our patches)
                t=prev.operands[0].imm&0xffffffff; f.pushret[a]=t
                if target(t): work.append(t)
                else: f.tails.add(t)
                break
            prev=i
            if m.startswith('ret') or m in('int3','hlt','ud2'): break
            if m=='jmp':
                op=i.operands[0]
                if op.type==X.X86_OP_MEM and not op.mem.base and not op.mem.index and 0xCE1000<=op.mem.disp<0xCE2000 and U.code(rd32(op.mem.disp)):   # jmp [constant in a cave of ours] = a plain jump
                    t=rd32(op.mem.disp); f.pushret[a]=t
                    if target(t): work.append(t)
                    else: f.tails.add(t)
                elif op.type==X.X86_OP_IMM:
                    t=op.imm&0xffffffff
                    if target(t): work.append(t)
                    else: f.tails.add(t)
                elif op.type==X.X86_OP_MEM and op.mem.disp and U.off(op.mem.disp&0xffffffff) is not None and op.mem.index:
                    base=op.mem.disp&0xffffffff; ts=[]
                    if op.mem.scale==4:
                        k=0
                        # table may have a bias: entries while they point into text near the function
                        while True:
                            e=rd32(base+4*k)
                            if e is None or not (v-0x3000<=e<end+0x3000): 
                                if k<8 and not ts: k+=1; continue
                                break
                            ts.append(e); k+=1
                            if k>400: break
                    f.jt[a]=sorted(set(ts)); work+=ts
                else: f.jt[a]=None   # indirect tail jump
                break
            if m in JCC:
                t=i.operands[0].imm&0xffffffff
                if target(t): work.append(t)
                else: f.tails.add(t)
            a+=i.size
            if a!=v and a in NAMES and a>=end: f.tails.add(a); f.fall=a; break
    return f
def uilist():
    out=[]
    for l in open(U.MOD+'/native64/REMAINING_32BIT.md',encoding='utf-8'):
        if l.startswith('| UI/menu | 00'):
            p=[x.strip() for x in l.split('|')]; out.append((int(p[2],16),p[3],p[5],p[6],p[7]))
    return out
if __name__=='__main__':
    from collections import Counter
    h=Counter(); callee=Counter(); tot=0; icalls=0; bad=[]
    for v,n,*_ in uilist():
        f=func(v); tot+=len(f.ins)
        if f.bad: bad.append((hex(v),n,[hex(x) for x in f.bad[:3]],len(f.ins)))
        for i in f.ins.values():
            h[i.mnemonic]+=1
            if i.mnemonic=='call':
                if i.operands[0].type==X.X86_OP_IMM: callee[i.operands[0].imm&0xffffffff]+=1
                else: icalls+=1
            if 'fs:' in i.op_str: h['FS']+=1
        for a,t in f.jt.items():
            if not t: bad.append((hex(v),n,'indirect jmp',hex(a),f.ins[a].op_str))
    print(tot,icalls,len(callee)); print(h); print(bad)
    ui={x[0] for x in uilist()}
    for a,c in callee.most_common(150): print('%08X %d %s %s'%(a,c,NAMES.get(a,'?'),'UI' if a in ui else ''))
