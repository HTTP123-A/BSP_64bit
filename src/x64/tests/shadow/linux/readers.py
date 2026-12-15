# readers.py OUT RECIPES - which functions answer something in eax/al: some caller in the exe reads eax after the call before writing it (also handed through by a caller that answers itself).
# One line per function: address, "eax" or "al" (widest reading), one call that reads it. Virtual calls are not covered.
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))+'/../../argcount'); import exe,bisect
from capstone.x86 import *
F=sorted({int(l.split()[1],16) for l in open(sys.argv[2]) if l.startswith('F ')})
E={X86_REG_EAX:4,X86_REG_AX:2,X86_REG_AL:1,X86_REG_AH:2}
def first_use(a):                                            # -> ('read',n) / 'written' / 'ret' / None
    for _ in range(40):
        i=exe.ins(a)
        if not i: return None
        m=i.mnemonic
        if m=='call':
            return ('read',4) if any(o.type==X86_OP_REG and o.reg in E or o.type==X86_OP_MEM and X86_REG_EAX in(o.mem.base,o.mem.index) for o in i.operands) else 'written'
        if m.startswith('ret'): return 'ret'
        if m=='jmp':
            if i.operands[0].type!=X86_OP_IMM: return None
            a=i.operands[0].imm&0xffffffff; continue
        if m in('lahf','fnstsw','cpuid','rdtsc'): return 'written'
        ops=i.operands
        if m in('xor','sub','sbb') and len(ops)==2 and ops[0].type==ops[1].type==X86_OP_REG and ops[0].reg==ops[1].reg and ops[0].reg in E: return ('read',4) if m=='sbb' else 'written'
        if m in('or','and') and len(ops)==2 and ops[0].type==X86_OP_REG and ops[0].reg==X86_REG_EAX and ops[1].type==X86_OP_IMM and ops[1].imm in(0,-1,0xffffffff): return 'written'
        for o in ops:
            if o.type==X86_OP_MEM and X86_REG_EAX in(o.mem.base,o.mem.index): return ('read',4)
        rd=[E[o.reg] for o in ops if o.type==X86_OP_REG and o.reg in E and o.access&1]
        if m in('cdq','cwde','cbw'): rd.append(4)
        if rd: return ('read',max(rd))
        if any(o.type==X86_OP_REG and o.reg in E and o.access&2 for o in ops) or X86_REG_EAX in i.regs_write or X86_REG_AX in i.regs_write: return 'written'
        a+=i.size
    return None
import struct
M=exe.M; S=set(F); R={}; T=[]
for a in range(0x401000,exe.T1-5):
    if M[a-0x400000]!=0xE8: continue
    t=(a+5+struct.unpack_from('<i',M,a-0x400000+1)[0])&0xffffffff
    if t not in S: continue
    u=first_use(a+5)
    if u=='ret':
        b=a
        while not(M[b-0x400001]==0xCC and b%16==0): b-=1      # the call may stand in a small function that the list does not have: then nobody is asked
        f=F[bisect.bisect(F,a)-1]
        if f==b: T.append((t,f,a))
    elif u and u[0]=='read' and u[1]>R.get(t,(0,0))[0]: R[t]=(u[1],a)
while 1:
    n=0
    for t,f,a in T:
        if f in R and R[f][0]>R.get(t,(0,0))[0]: R[t]=(R[f][0],a); n+=1
    if not n: break
with open(sys.argv[1],'w',newline='\n') as o:
    for v in sorted(R): o.write('%08X\t%s\t%08X\n'%(v,'al' if R[v][0]==1 else 'eax',R[v][1]))
print(len(F),'functions,',len(R),'answer')
