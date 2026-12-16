# x32lift.py - translate exe functions (x86-32 machine code) into C++ for include/x32lift.h. Nothing is guessed: every
# instruction becomes one statement group (x32insn.py), flags come from a liveness pass, x87 from the opcode bytes.
# usage: python x32lift.py list.txt out_dir prefix     (list.txt: one hex VA per line, '#' comments)
import sys,os,re
HERE=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,HERE)
import cfg as C, uidis as U
from x32insn import *
FLIN={int(l.split()[0],16):set(l.split()[1]) for l in open(os.path.dirname(os.path.abspath(__file__))+'/flags_in.txt')}   # names in the middle of a block: they take the flags of their jumper (flags_in.py)
FLSAVE='c.fl = (u16)((cf & 1u) | (u32)!!zf << 1 | (u32)!!sf << 2 | (u32)!!of << 3 | (pf & 1u) << 4 | (u32)!!lt << 5); '
FLLOAD=' cf = c.fl & 1u; zf = (c.fl >> 1) & 1u; sf = (c.fl >> 2) & 1u; of = (c.fl >> 3) & 1u; pf = (c.fl >> 4) & 1u; lt = (c.fl >> 5) & 1u;'
FLRET={0xC083D5,0x125162A}   # guest64: functions that answer in the flags (gen_all.py prints the callers it finds)
FTOL={0xBF7420,0xBF7030}          # CRT helpers working on ST0: translated to intrinsics, run for real in the tests
CRT={0xBF7420:'eax = cvtt(ST(0)); FPOP();',   # the exe takes cvttsd2si when the processor has SSE2 (flag 109EEA4): 80000000 for what does not fit, edx stays; none of its 239 callers reads edx. The way without SSE2 (BF7456, 4 callers of its own, 64 bits) is translated as it stands
     0xBF7030:'ST(0) = x32::xsqrt(c.cw, ST(0));'}
if os.environ.get('X32LIFT_BF7420')=='ftol2': CRT[0xBF7420]='{ s64 v_ = ftol2(ST(0)); FPOP(); eax = (u32)v_; edx = (u32)((u64)v_ >> 32); }'   # the TRAIN3 rule: only to rebuild the B10.x game_core (d16f2960 = TRAIN3 files + a cvtt g_900), tools/build/core_c.py gen; remove when the player links an all-cvtt core
_retn={}
def retn(t,depth=0):
    """bytes popped by the callee's ret"""
    if t in _retn: return _retn[t]
    _retn[t]=None
    if U.off(t) is None or depth>6: return None
    f=C.func(t,8000)
    for a in sorted(f.ins):
        i=f.ins[a]
        if i.mnemonic.startswith('ret'):
            _retn[t]=i.operands[0].imm if i.operands else 0; return _retn[t]
    for x in f.tails:
        n=retn(x,depth+1)
        if n is not None: _retn[t]=n; return n
    return None
def successors(f):
    succ={}
    for a,i in f.ins.items():
        m=i.mnemonic; nx=a+i.size; s=[]
        if a in f.pushret: s=[f.pushret[a]] if f.pushret[a] in f.ins and f.pushret[a] not in f.tails else []
        elif m.startswith('ret') or m in('int3','hlt'): pass
        elif m=='jmp':
            if a in f.jt: s=[t for t in (f.jt[a] or []) if t in f.ins]
            else:
                t=i.operands[0].imm&0xffffffff
                if t in f.ins and t not in f.tails: s=[t]
        elif m in C.JCC:
            t=i.operands[0].imm&0xffffffff; s=[nx] if nx in f.ins else []
            if t in f.ins and t not in f.tails: s.append(t)
        elif nx in f.ins: s=[nx]
        succ[a]=s
    f.succ=succ
def analyse(f):
    """test data: argument bytes popped by every call, calls that return a float"""
    order=sorted(f.ins); pos={a:k for k,a in enumerate(order)}
    successors(f); succ=f.succ
    known={}; guess={}
    for a in order:
        i=f.ins[a]
        if i.mnemonic!='call': continue
        op=i.operands[0]
        if op.type==X.X86_OP_IMM:
            n=retn(op.imm&0xffffffff)
            if n is None: guess[a]=0
            else: known[a]=n
        else: guess[a]=None
    def spimm(i):
        o=i.operands
        if len(o)==2 and o[0].type==X.X86_OP_REG and i.reg_name(o[0].reg)=='esp' and o[1].type==X.X86_OP_IMM:
            k=o[1].imm&0xffffffff
            return k if k<0x80000000 else k-(1<<32)
    def run(N):
        depth={f.start:(0,None)}; work=[f.start]; badn=[]
        while work:
            a=work.pop(); d,eb=depth[a]
            i=f.ins[a]; m=i.mnemonic; k=spimm(i)
            if m=='push': d-=4
            elif m=='pop':
                d+=4
                if i.op_str=='ebp': eb=None
            elif m=='mov' and i.op_str=='ebp, esp': eb=d
            elif m=='mov' and i.op_str=='esp, ebp' and eb is not None: d=eb
            elif m=='leave' and eb is not None: d=eb+4
            elif m=='lea' and i.op_str.startswith('esp, [ebp') and eb is not None:
                dd=i.operands[1].mem.disp; d=eb+dd
            elif m=='sub' and k is not None: d-=k
            elif m=='add' and k is not None: d+=k
            elif m=='call': d+=known.get(a,N.get(a,0) or 0)
            elif m.startswith('ret') and d!=0: badn.append(a)
            for t in succ[a]:
                if t in depth:
                    if depth[t][0]!=d: badn.append(t)
                else: depth[t]=(d,eb); work.append(t)
        return badn
    N={a:0 for a in guess}
    def local_args(a):
        n=0; b=a; idx=pos[a]; skip=0
        while idx>0:
            idx-=1; i=f.ins[order[idx]]; m=i.mnemonic
            if order[idx]+i.size!=b: break
            b=order[idx]
            if m=='call': skip+=known.get(b,N.get(b,0) or 0)//4; continue
            k=spimm(i)
            if m=='push':
                if skip: skip-=1
                else: n+=1
            elif m=='pop': break
            elif m in C.JCC or m=='jmp' or m.startswith('ret'): break
            elif m=='add' and k is not None: skip+=k//4
            elif m=='sub' and k is not None:
                if k>32: break
                kk=k//4
                if skip>=kk: skip-=kk
                else: n+=kk-skip; skip=0
        for j in range(pos[a]+1,min(pos[a]+5,len(order))):   # cdecl: add esp, N right after
            i=f.ins[order[j]]
            if i.mnemonic in('call','push','pop') or i.mnemonic in C.JCC: break
            k=spimm(i)
            if i.mnemonic=='add' and k is not None and n and k<=4*n: return 0
        return n
    est={}
    for a in sorted(guess):
        est[a]=local_args(a) if guess[a] is None else 2
        N[a]=4*est[a] if guess[a] is None else 0
    best=len(run(N)); it=0
    while best and it<8:
        it+=1; imp=None
        for a in sorted(guess):
            old=N[a]
            for cand in range(0,4*max(est[a],1)+12,4):
                if cand==old: continue
                N[a]=cand; bb=len(run(N))
                if bb<best: best=bb; imp=(a,cand)
                if not best: break
            N[a]=old
            if not best: break
        if not imp: break
        N[imp[0]]=imp[1]
    f.esp_bad=best; f.npop={**known,**N}
    f.retf=set()
    for _ in range(80):
        dep={f.start:(0,None)}; work=[f.start]; fix=None
        while work and fix is None:
            a=work.pop(); d,last=dep[a]; i=f.ins[a]
            if i.mnemonic=='call':
                t=i.operands[0].imm if i.operands[0].type==X.X86_OP_IMM else None
                if t in FTOL: d+=-1 if t==0xBF7420 else 0
                else:
                    if a in f.retf: d+=1
                    last=a
            else:
                need,delta=x87depth(i)
                if need>d:
                    if last is not None and last not in f.retf: fix=last; break
                    d=need
                d+=delta
            for t in succ[a]:
                if t not in dep: dep[t]=(d,last); work.append(t)
        if fix is None: break
        f.retf.add(fix)
    return f
def lift(v,lifted,need_meta=True):
    f=C.func(v)
    if f.bad: raise Unsupported('cfg '+hex(f.bad[0]))
    analyse(f) if need_meta else successors(f)
    order=sorted(f.ins)
    live={a:set() for a in order}; LI={a:set() for a in order}
    tl={}   # jumps out of the function
    for a in order:
        i=f.ins[a]; m=i.mnemonic; nx=a+i.size
        if a in f.pushret: t=f.pushret[a]; tl[a]=[t] if t in f.tails or t not in f.ins else []
        elif (m=='jmp' and a not in f.jt) or m in C.JCC:
            t=i.operands[0].imm&0xffffffff; tl[a]=[t] if t in f.tails or t not in f.ins else []
        if not(m=='jmp' or m.startswith('ret') or m=='int3') and nx not in f.ins: tl.setdefault(a,[]).append(nx)
    ch=True
    while ch:
        ch=False
        for a in reversed(order):
            i=f.ins[a]; out=set(ALL) if v in FLRET and i.mnemonic.startswith('ret') else set()
            for t in f.succ[a]: out|=LI[t]
            for t in tl.get(a,()): out|=FLIN.get(t,set())
            inn=set() if i.mnemonic=='call' else uses(i)|(out-kills(i))
            if v in FLRET and i.mnemonic.startswith('ret'): inn=set(ALL)   # the ret hands the flags to the caller (c.fl), so it USES them; with kills(ret)=ALL the
                                                                         # flag setters before it were dropped (0x125162A: last cmp / 'or eax,1' lost, ZF stayed 1: no plane dropped bombs or torpedoes)
            if i.mnemonic=='call' and out and (i.operands[0].type!=2 or i.operands[0].imm&0xffffffff not in FLRET): f.flagcall=a
            if out!=live[a] or inn!=LI[a]: live[a]=out; LI[a]=inn; ch=True
    def tail(site,t):
        return (FLSAVE if t in FLIN else '')+('TAILF(0x%08Xu, f_%08X, 0x%08Xu);'%(site,t,t) if t in lifted else 'TAILD(0x%08Xu, 0x%08Xu);'%(site,t))
    rows=[]; gotos=set(C.ROOTS.get(v,()))
    def go(t): gotos.add(t); return 'goto L_%08X;'%t
    if v in FLIN: rows.append((None,FLLOAD,''))
    if order[0]!=v: rows.append((None,go(v),''))
    for k,a in enumerate(order):
        i=f.ins[a]; m=i.mnemonic; nx=a+i.size; cm=m+' '+i.op_str
        if m=='call':
            op=i.operands[0]; np=f.npop.get(a,0) or 0; fl=1 if a in f.retf else 0
            if op.type==X.X86_OP_IMM:
                t=op.imm&0xffffffff; cm+=' '+U.NAMES.get(t,'')
                if t in CRT: s=CRT[t]
                elif t in lifted: s='CALLF(0x%08Xu, f_%08X, 0x%08Xu, %d, %d);'%(nx,t,t,np,fl)
                else: s='CALLD(0x%08Xu, 0x%08Xu, %d, %d);'%(nx,t,np,fl)
            if op.type==X.X86_OP_IMM and t in FLRET: s+=' cf = c.fl & 1u; zf = (c.fl >> 1) & 1u; sf = (c.fl >> 2) & 1u; of = (c.fl >> 3) & 1u; pf = (c.fl >> 4) & 1u; lt = (c.fl >> 5) & 1u;'
            elif op.type!=X.X86_OP_IMM: s='CALLI(0x%08Xu, %s, %d, %d);'%(nx,rd(i,op),np,fl)
        elif m=='jmp':
            if a in f.pushret: t=f.pushret[a]; s=go(t) if t in f.ins and t not in f.tails else tail(a,t)
            elif a in f.jt:
                op=i.operands[0]
                if f.jt[a]: s='switch (m32(%s)) { %s default: x32::trap(c, 0x%08Xu); return; }'%(ea(i,op),' '.join('case 0x%08Xu: %s'%(t,go(t)) for t in f.jt[a] if t in f.ins),a)
                else: s='TAILI(0x%08Xu, %s);'%(a,rd(i,op))
            else:
                t=i.operands[0].imm&0xffffffff
                s=go(t) if t in f.ins and t not in f.tails else tail(a,t)
        elif m in C.JCC:
            t=i.operands[0].imm&0xffffffff; cond='!ecx' if m=='jecxz' else ccof(m)[0]
            s='if (%s) %s'%(cond,go(t) if t in f.ins and t not in f.tails else '{ %s }'%tail(a,t))
        elif a in f.pushret: t=f.pushret[a]; s='esp += 4; '+(go(t) if t in f.ins and t not in f.tails else tail(a,t))
        elif m.startswith('ret'): s=('c.fl = (u16)((cf & 1u) | (u32)!!zf << 1 | (u32)!!sf << 2 | (u32)!!of << 3 | (pf & 1u) << 4 | (u32)!!lt << 5); ' if v in FLRET else '')+'RET(%d);'%(i.operands[0].imm if i.operands else 0)
        else: s=insn(i,live[a])
        rows.append((a,s,cm))
        if not(m=='jmp' or m.startswith('ret') or m=='int3'):
            if nx not in f.ins: rows.append((None,tail(a,nx),''))
            elif k+1>=len(order) or order[k+1]!=nx: rows.append((None,go(nx),''))
    out=[]
    for a,s,cm in rows:
        if a in gotos: out.append('L_%08X: X32_TICK(0x%08Xu);'%(a,a))
        out.append('    %-60s // %s%s'%(s or ';','%08X '%a if a else '',cm))
    if getattr(f,'flagcall',0): print('FLAGS used after the call at %08X'%f.flagcall,flush=True)
    nm=U.NAMES.get(v,'')
    f.txt='// %08X %s\nvoid f_%08X(Cpu& c) {\n    REGS_\n%s\n}\n'%(v,nm,v,'\n'.join(out))
    return f
def main():
    lst=[int(l.split('#')[0].split()[0],16) for l in open(sys.argv[1],encoding='utf-8') if l.split('#')[0].strip()]
    outd=sys.argv[2]; prefix=sys.argv[3]; per=int(os.environ.get('X32_PER','30'))
    module = None
    if len(sys.argv) != 4:
        if len(sys.argv) != 6 or sys.argv[4] != '--mod' or not re.fullmatch(r'[a-z][a-z0-9_]*', sys.argv[5]):
            sys.exit('usage: x32lift.py list out_dir prefix [--mod module]')
        module = sys.argv[5]
    ns = 'x32::' + module if module else 'x32'
    table = module + '_table' if module else 'g_table'
    os.makedirs(outd,exist_ok=True)
    lifted=set(lst)
    while True:
        fails=[]; res={}
        for v in sorted(lifted):
            try: res[v]=lift(v,lifted)
            except Unsupported as e: fails.append((v,str(e)))
        if not fails: break
        for v,e in fails: print('SKIP %08X %s: %s'%(v,U.NAMES.get(v,''),e)); lifted.discard(v)
    ok=sorted(res)
    for fn in os.listdir(outd):
        if fn.startswith(prefix+'_'): os.remove(os.path.join(outd,fn))
    for k in range(0,len(ok),per):
        with open('%s/%s_%02d.cpp'%(outd,prefix,k//per),'w',newline='\n') as o:
            o.write('// generated by tools/x32lift.py from the exe machine code (BattlestationsPacific, Steam image). Do not edit.\n#include "%s_decl.h"\nnamespace %s {\n'%(prefix,ns))
            for v in ok[k:k+per]: o.write(res[v].txt+'\n')
            o.write('}\n')
    with open('%s/%s_decl.h'%(outd,prefix),'w',newline='\n') as o:
        o.write('// generated by tools/x32lift.py\n#pragma once\n#include "x32lift.h"\nnamespace %s {\n'%ns+''.join('void f_%08X(Cpu& c);   // %s\n'%(v,U.NAMES.get(v,'')) for v in ok)+'}\n')
    if module:
        with open('%s/%s_decl.h'%(outd,prefix),'a',newline='\n') as o:
            o.write('namespace x32 { extern const Entry %s[]; extern const u32 %s_n; }\n'%(table,table))
    with open('%s/%s_table.cpp'%(outd,prefix),'w',newline='\n') as o:
        o.write('// generated by tools/x32lift.py: address -> lifted function (sorted)\n#include "%s_decl.h"\nnamespace x32 {\n%sextern const Entry %s[] = {\n'%(prefix,'' if module else 'struct Entry { u32 va; Fn fn; };\n',table)+''.join('    {0x%08Xu, %sf_%08X},\n'%(v,(module+'::') if module else '',v) for v in ok)+'};\nextern const u32 %s_n = %du;\n}\n'%(table,len(ok)))
    with open('%s/%s_meta.tsv'%(outd,prefix),'w',newline='\n') as o:
        o.write('va\tname\tinsns\tesp_bad\tcalls\n')
        for v in ok:
            f=res[v]; calls=';'.join('%x:%d:%d'%(a,f.npop.get(a) or 0,1 if a in f.retf else 0) for a in sorted(f.ins) if f.ins[a].mnemonic=='call')
            o.write('%08X\t%s\t%d\t%d\t%s\n'%(v,U.NAMES.get(v,''),len(f.ins),f.esp_bad,calls))
    print('lifted',len(ok),'instructions',sum(len(f.ins) for f in res.values()),'esp unbalanced',[hex(v) for v in ok if res[v].esp_bad])
if __name__=='__main__': main()
