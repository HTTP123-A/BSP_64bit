# fast.py: the fast translation of one function. Same control flow and memory writes as the exact one (x32lift.py), but
#   x87 stack     C++ locals: s3f (a 24-bit value: float, SSE) or s3d (double: results of sin, integers, md(..) and whatever touches them); place = height above the entry
#   compares      fcom / fnstsw / test ah / jcc = one float compare
#   xmm0..7       float locals when the function uses scalar single instructions only
#   registers     written back to c at a call only when they changed and the callee reads them (obj/fast/summ.pkl)
# Not bit-exact by order of the owner: a value the exe keeps at 53 bits on worker threads can be rounded to 24 bits here.
import re,pickle,os
import cfg as C,x32lift as L,x32insn as I,summ as S
from x32insn import ea,rd,wr,setf,ccof
X=I.X; REG=S.REG
class No(Exception): pass
SUM=None; NOX=[]
EXACT={int(l.split()[0],16) for l in open(os.path.dirname(os.path.abspath(__file__))+'/exact.txt') if l.split() and l[0]!='#'}      # not proven equal by the oracle: these stay exact
_s=os.path.dirname(os.path.abspath(__file__))+'/safe.txt'; SAFE={int(l.split()[0],16) for l in open(_s) if l.split()} if os.path.exists(_s) else set()
def load():
    global SUM
    SUM=pickle.load(open(os.path.dirname(os.path.abspath(__file__))+'/../obj/fast/summ.pkl','rb')); SUM['bad']=set(SUM['fail'])
INDEX_CHECK=0xBF6713      # the library's "index out of range" stop: left out
INLINE={0xBF7420,0xBF7030,0xBF701A,INDEX_CHECK}      # calls that become a few C++ instructions here
SSE1={'movss','movaps','addss','subss','mulss','divss','sqrtss','minss','maxss','cvtsi2ss','cvttss2si','comiss','ucomiss','xorps','andps','orps','movd'}
def fl(n): return repr(n)
def x87op(i):
    by=bytes(i.bytes); k=0
    while by[k] in(0x9b,0x2e,0x3e,0x66,0x36,0x26): k+=1
    op=by[k]
    if not 0xd8<=op<=0xdf: return None
    mr=by[k+1]; return op,(mr>>3)&7,mr<0xc0,mr&7,mr
class F:
    def __init__(s,v,f,rows,gotos,x87=True):
        s.x87=x87; s.inl=INLINE if x87 else {INDEX_CHECK}|{s.target(f.ins[a]) for a,t,_ in rows if a in f.ins and f.ins[a].mnemonic=='call' and s.target(f.ins[a]) in INLINE and not t.startswith('CALL')}      # x87=False: the x87 stack stays in c as in the exact translation, only registers, flags and xmm are locals
        s.va=v; s.f=f; s.ins=f.ins; s.rows=rows; s.gotos=gotos; s.used=set(); s.net=SUM['net'].get(v) or 0
        s.flip=set(SUM['flip'].get(v,())); s.order=sorted(f.ins); s.low=SUM['low'].get(v,0)
    # ---- x87 depth, as summ.py found it
    def eff(s,a):
        i=s.ins[a]; t=s.target(i)
        if t in S.FIXED: return S.FIXED[t]
        if t and (t in SUM['bad'] or SUM['net'].get(t) is None): raise No('x87 of %X unknown'%t)      # then the caller keeps the exact x87 stack too (x87=False)
        return ((SUM['net'].get(t) or 0) if t else 0)+(1 if a in s.flip else 0),(SUM['low'].get(t,0) if t else 0)
    def target(s,i): o=i.operands[0]; return o.imm&0xffffffff if o.type==2 else 0
    def depths(s):
        st=s.va if s.va in s.ins else s.order[0]; D={st:0}; w=[st]; s.start=st
        if not s.x87:
            while w:
                for t in s.f.succ[w.pop()]:
                    if t not in D: D[t]=0; w.append(t)
            s.D=D; s.IN={a:{} for a in D}; return
        while w:
            a=w.pop(); d=D[a]; i=s.ins[a]
            if i.mnemonic=='call':
                e,l=s.eff(a)
                if d-l< -s.low: raise No('args of a call at %X'%a)
                d+=e
            else:
                n,dl=I.x87depth(i)
                if n>d+s.low: raise No('x87 underflow at %X'%a)
                d+=dl
            for t in s.f.succ[a]:
                if t not in D: D[t]=d; w.append(t)
                elif D[t]!=d: raise No('x87 join at %X'%t)
        s.D=D
    # ---- one x87 instruction. ty: {place: 'f'/'d'}; returns code, changed in place
    def v(s,p,ty):
        t=ty.get(p)
        if t is None: raise No('x87 place %d without a value'%p)
        n='s%s%s'%(p if p>=0 else 'm%d'%-p,t); s.used.add(n); return n
    def set(s,p,ty,t,e): ty[p]=t; return '%s = %s;'%(s.v(p,ty),e)
    def arith(s,dst,ty,op,a,ta,b,tb):
        if ta==tb=='f': return s.set(dst,ty,'f','%s %s %s'%(a,op,b))
        return s.set(dst,ty,'d','x32::fr(c.cw, (double)%s %s (double)%s)'%(a,op,b))
    def one(s,a,i,d,ty,q):
        z=x87op(i); op,r,mem,n,mr=z; A=ea(i,[o for o in i.operands if o.type==3][0]) if mem else None; T=d
        def st(k): return s.v(T-k,ty),ty[T-k]
        def cmp(b,tb,live=None):
            x,t=st(0); k='f' if t==tb=='f' else 'd'; q['k']=k; q['a']=a; s.used.add('qa'+k); s.used.add('qb'+k); return 'qa%s = %s; qb%s = %s;'%(k,x,k,b)
        if op in(0xd8,0xdc,0xda,0xde) and mem:
            b,tb={0xd8:('mf(%s)','f'),0xdc:('md(%s)','d'),0xda:('(double)(s32)m32(%s)','d'),0xde:('(float)(s16)m16(%s)','f')}[op]; b=b%A
            if op==0xdc and s.const24(i): b='(float)md(%s)'%A; tb='f'
            if r in(2,3): return cmp(b,tb)
            x,t=st(0); o='+*  --//'[r]; return s.arith(T,ty,o,*((b,tb,x,t) if r in(5,7) else (x,t,b,tb)))
        if op==0xd8 or op in(0xdc,0xde) and not mem:
            if op==0xde and mr==0xd9: x,t=st(1); return cmp(x,t)
            if r in(2,3): x,t=st(n); return cmp(x,t)
            if op==0xd8: rr=r; dst=T; x=st(0); y=st(n)
            else: rr={0:0,1:1,4:5,5:4,6:7,7:6}[r]; dst=T-n; x=st(n); y=st(0)
            o='+*  --//'[rr]
            if rr in(5,7): x,y=y,x
            return s.arith(dst,ty,o,*x,*y)
        if op==0xd9 and mem:
            if r==0: return s.set(T+1,ty,'f','mf(%s)'%A)
            if r in(2,3): x,t=st(0); return 'mf(%s) = %s%s;'%(A,'(float)' if t=='d' else '',x)
            if r==5: return 'c.cw = m16(%s);'%A
            if r==7: return 'm16(%s) = c.cw;'%A
        if op==0xd9:
            if r==0: x,t=st(n); return s.set(T+1,ty,t,x)
            if r==1:
                x,t=st(0); y,u=st(n)
                if n==0: return ''
                if t==u: return '{ const %s v_ = %s; %s = %s; %s = v_; }'%('float' if t=='f' else 'double',x,x,y,y)
                e1=s.set(T,ty,u,y); e2=s.set(T-n,ty,t,x); return e1+' '+e2      # different types = different variables
            C1={0xe8:('f','1.0f'),0xee:('f','0.0f'),0xeb:('d','3.14159265358979323846'),0xec:('d','0.301029995663981195214'),0xed:('d','0.693147180559945309417'),0xe9:('d','3.32192809488736234787'),0xea:('d','1.44269504088896340736')}
            if mr in C1: return s.set(T+1,ty,*C1[mr])
            if mr==0xd0: return ''
            x,t=st(0)
            if mr==0xe0: return '%s = -%s;'%(x,x)
            if mr==0xe1: return '%s = fabs%s(%s);'%(x,'f' if t=='f' else '',x)
            if mr==0xfa: return '%s = sqrtf(%s);'%(x,x) if t=='f' else '%s = x32::fr(c.cw, sqrt(%s));'%(x,x)
            if mr in(0xfe,0xff): return s.set(T,ty,'d','%s((double)%s)'%('sin' if mr==0xfe else 'cos',x))
            if mr==0xfb: return '{ const double v_ = %s; %s %s } c.sw = 0;'%(x,s.set(T,ty,'d','sin(v_)'),s.set(T+1,ty,'d','cos(v_)'))
            if mr==0xf2: return s.set(T,ty,'d','tan((double)%s)'%x)+' '+s.set(T+1,ty,'f','1.0f')+' c.sw = 0;'
            if mr==0xf3: y,_=st(1); return s.set(T-1,ty,'d','atan2((double)%s, (double)%s)'%(y,x))
            if mr==0xf1: y,_=st(1); return s.set(T-1,ty,'d','(double)%s * log2((double)%s)'%(y,x))
            if mr==0xfc: return s.set(T,ty,'d','nearbyint((double)%s)'%x)
            if mr==0xe4: return cmp('0.0f','f')
            raise No('x87 d9 %02x'%mr)
        if op==0xdb and mem:
            if r==0: return s.set(T+1,ty,'d','(double)(s32)m32(%s)'%A)
            if r in(2,3): x,t=st(0); return 'm32(%s) = x32::fist(%s, c.cw);'%(A,x)
        if op in(0xdb,0xdf) and not mem and r in(5,6):
            x,t=st(0); y,u=st(n); k='float' if t==u=='f' else 'double'; return '{ const %s a_ = %s, b_ = %s; %s }'%(k,x,y,setf(s.live[a],c='!(a_ >= b_)',z='!(a_ < b_ || a_ > b_)',p='(a_ != a_ || b_ != b_)'))
        if op==0xdd and mem:
            if r==0: return s.set(T+1,ty,'f','(float)md(%s)'%A) if s.const24(i) else s.set(T+1,ty,'d','md(%s)'%A)
            if r in(2,3): x,t=st(0); return 'md(%s) = %s;'%(A,x)
        if op==0xdd and not mem and r in(2,3):
            x,t=st(0); return '' if n==0 else s.set(T-n,ty,t,x)
        if op==0xdf and mem:
            if r==0: return s.set(T+1,ty,'f','(float)(s16)m16(%s)'%A)
            if r==5: return s.set(T+1,ty,'d','(double)(s64)m64(%s)'%A)
            if r==3: x,t=st(0); return 'm16(%s) = (u16)rnd(%s, c.cw);'%(A,x)
            if r==7: x,t=st(0); return 'm64(%s) = (u64)rnd(%s, c.cw);'%(A,x)
        if op==0xdf and mr==0xe0: return None
        raise No('x87 %02x %02x'%(op,mr))
    def const24(s,i):      # a double constant of the exe that a float holds exactly
        import struct,uidis as U
        o=[o for o in i.operands if o.type==3][0]; v=o.mem.disp&0xffffffff
        if o.mem.base or o.mem.index or not 0xCE3000<=v<0xE18000 or U.off(v) is None: return False
        q=struct.unpack_from('<d',U.b,U.off(v))[0]
        try: return q==struct.unpack('<f',struct.pack('<f',q))[0]
        except (OverflowError,ValueError): return False
    def rt(s,t): return 'f' if t and t in SUM.get('rt',()) else 'd'
    def types(s):
        """types at every instruction: f only when f on every way in"""
        low=range(1-s.low,1); IN={s.start:{p:'d' for p in low}}; w=[s.start]; s.live={a:set(I.ALL) for a in s.ins}
        while w:
            a=w.pop(); i=s.ins[a]; ty=dict(IN[a]); d=s.D[a]; s.step(a,i,d,ty,{})
            for t in s.f.succ[a]:
                dt=s.D[t]; new={p:k for p,k in ty.items() if p<=dt}; old=IN.get(t)
                if old is None: IN[t]=new; w.append(t)
                else:
                    m={p:'f' if old[p]==new.get(p)=='f' else 'd' for p in old if p in new}
                    if m!=old: IN[t]=m; w.append(t)
        s.IN=IN
    def step(s,a,i,d,ty,q):
        if i.mnemonic=='call':
            e,l=s.eff(a); t=s.target(i)
            if t==0xBF7030: return ''
            for p in range(d-l+1,d+1): ty.pop(p,None)
            for p in range(d-l+1,d+e+1): ty[p]=s.rt(t)
            return ''
        if x87op(i):
            r=s.one(a,i,d,ty,q); nd=d+I.x87depth(i)[1]
            for p in [p for p in ty if p>nd]: del ty[p]
            return r
        return ''
    # ---- registers
    def clean(s):
        """registers whose copy in c is right, before each instruction"""
        CL={s.start:0xFF}; w=[s.start]
        while w:
            a=w.pop(); i=s.ins[a]; c=CL[a]
            t=s.target(i) if i.mnemonic=='call' else None
            c=c&~(1 if s.x87 else 5) if t==0xBF7420 and t in s.inl else c if t in s.inl else 0xFF if t is not None else c&~S.usedef(i)[1]
            for t in s.f.succ[a]:
                n=CL.get(t); m=c if n is None else n&c
                if m!=n: CL[t]=m; w.append(t)
        s.CL=CL; LV={a:0 for a in s.ins}; OUT=dict(LV); ch=True; end=SUM.get('rl',{}).get(s.va,0xFFFF)|1   # eax always: a clean C++ caller may ask for it. LV: live registers
        while ch:
            ch=False
            for a in reversed(s.order):
                i=s.ins[a]; u,d=S.usedef(i); o=0
                for t in s.f.succ[a]: o|=LV[t]
                if a in s.out: o|=end|s.rd(s.out[a])
                if i.mnemonic.startswith('ret') and not a in s.f.pushret: o|=end
                if i.mnemonic=='call':
                    t=s.target(i); n=o&~(1 if s.x87 else 5) if t==0xBF7420 and t in s.inl else o if t in s.inl else s.rd(t)|(o&(S_keep(t)|0xFF))|u
                else: n=u|(o&~d)
                if n!=LV[a] or o!=OUT[a]: LV[a]=n; OUT[a]=o; ch=True
        s.LV=LV; s.OUT=OUT
    def rd(s,t): return S.eff(t,s.va,SUM['R'],SUM['K'])[0]
    def spill(s,a,t,after):
        return s.rd(t)|(after&S_keep(t))|(after&0xFF)      # also what the exe's callee overwrites: a clean C++ body may leave it alone (void instead of the exe's pointer in eax), then the old value counts, as in the exact translation
    def save(s,a,need,skip=0):
        c=s.CL[a]; return ' '.join('c.%s = %s;'%(r,r) for k,r in enumerate(REG) if not c>>k&1 and need>>k&1 and not skip>>k&1)
    # ---- xmm
    def xmm(s):
        m={i.mnemonic for i in s.ins.values() if 'xmm' in i.op_str}; s.sse=bool(m) and m<=SSE1
        if not m: s.sse=False; return
        if s.sse:
            for a,i in s.ins.items():
                if i.mnemonic in('movaps','movd','xorps','andps','orps') and i.operands[0].type==3: s.sse=False
            if s.LV[s.start]>>8: s.sse=False
            for a,i in s.ins.items():
                if i.mnemonic=='call' and s.target(i) not in s.inl and (s.OUT[a]>>8): s.sse=False                                  # kept over a call by agreement of the linker
                if (i.mnemonic.startswith('ret') or a in s.out) and end_x(s.va): s.sse=False
    def ssei(s,a,i):
        m=i.mnemonic; o=i.operands; isx=lambda q:q.type==1 and i.reg_name(q.reg).startswith('xmm'); n=lambda q:'x'+i.reg_name(q.reg)[3:]
        def val(q): 
            if isx(q): s.used.add(n(q)); return n(q)
            return 'mf(%s)'%ea(i,q)
        def bits(q): return '_fu(%s)'%val(q) if isx(q) else rd(i,q,4)
        if m in('movss','movaps'): return '%s = %s;'%(val(o[0]),val(o[1]))
        if m=='movd': return '%s = _uf(%s);'%(val(o[0]),rd(i,o[1])) if isx(o[0]) else wr(i,o[0],bits(o[1]))
        if m in('xorps','andps','orps'):
            if m=='xorps' and isx(o[1]) and o[0].reg==o[1].reg: return '%s = 0.0f;'%val(o[0])
            b=bits(o[1]) if isx(o[1]) else 'm32(%s)'%ea(i,o[1]); return '%s = _uf(_fu(%s) %s %s);'%(val(o[0]),val(o[0]),{'x':'^','a':'&','o':'|'}[m[0]],b)
        if m in('addss','subss','mulss','divss'): x=val(o[0]); return '%s = %s %s %s;'%(x,x,{'a':'+','s':'-','m':'*','d':'/'}[m[0]],val(o[1]))
        if m=='sqrtss': return '%s = sqrtf(%s);'%(val(o[0]),val(o[1]))
        if m in('minss','maxss'): x=val(o[0]); return '{ const float b_ = %s; %s = %s %s b_ ? %s : b_; }'%(val(o[1]),x,x,'<' if m=='minss' else '>',x)
        if m=='cvtsi2ss': return '%s = (float)(s32)%s;'%(val(o[0]),rd(i,o[1]))
        if m=='cvttss2si': return wr(i,o[0],'cvtt(%s)'%val(o[1]))
        if m in('comiss','ucomiss'): return '{ const float a_ = %s, b_ = %s; %s }'%(val(o[0]),val(o[1]),setf(s.live[a],c='!(a_ >= b_)',z='!(a_ < b_ || a_ > b_)',p='(a_ != a_ || b_ != b_)'))
        raise No('sse '+m)
    # ---- compare, fnstsw ax, test ah
    ZF={1:'{a} >= {b}',5:'{a} >= {b}',4:'{a} == {a} && {b} == {b}',0x40:'({a} < {b} || {a} > {b})',0x44:'({a} < {b} || {a} > {b})',0x41:'{a} > {b}',0x45:'{a} > {b}'}
    PF={1:'{a} >= {b}',5:'!({a} < {b})',4:'{a} == {a} && {b} == {b}',0x40:'({a} < {b} || {a} > {b})',0x44:'!({a} == {b})',0x41:'!({a} <= {b})',0x45:'{a} > {b}'}
    def emit(s,live):
        s.live=live; s.out={}
        for a,i in s.ins.items():      # ways out of the function that are jumps
            m=i.mnemonic; nx=a+i.size; t=None
            if a in s.f.pushret: t=s.f.pushret[a]; t=t if t in s.f.tails or t not in s.ins else None
            elif m=='jmp' and a in s.f.jt and not s.f.jt[a]: t=0
            elif m=='jmp' and a not in s.f.jt or m in C.JCC: t=i.operands[0].imm&0xffffffff; t=t if t in s.f.tails or t not in s.ins else None
            if t is not None: s.out[a]=t
            elif not(m=='jmp' or m.startswith('ret') or m in('int3','hlt')) and nx not in s.ins: s.out[a]=nx
        s.depths(); s.x87 and s.types(); s.live=live; s.clean(); s.xmm(); out=[]; q={}; eq={}; prev=None
        heads=set(s.gotos)
        for a,txt,cm in s.rows:
            if a is None:
                out.append((a,s.leave(txt,prev) if prev is not None else txt,cm)); continue
            if a not in s.D: out.append((a,'',cm+' (not reached)')); prev=None; continue
            i=s.ins[a]; d=s.D[a]; ty=dict(s.IN[a]); m=i.mnemonic; prev=a
            if a in heads: q={}; eq={}
            z=x87op(i); t=txt
            if m=='call': t=s.call(a,i,d,ty,txt); q={}; eq={}
            elif z and not s.x87: pass
            elif z:
                if z[0]==0xdf and z[4]==0xe0:
                    if q.get('k'): k=q['k']; t='eax = x32::swof(qa%s, qb%s);'%(k,k); eq={'k':k}
                    else: t='eax = (eax & 0xffff0000u) | c.sw;'
                else:
                    o=dict(q); t=s.step(a,i,d,ty,q)
                    if q!=o: eq={}; t+='' if s.sees(a) else ' c.sw = x32::swof(qa%s, qb%s);'%(q['k'],q['k'])
            elif m=='test' and eq and i.op_str.startswith('ah, ') and i.operands[1].type==2 and (i.operands[1].imm&0xff) in s.ZF:
                k=eq['k']; n=i.operands[1].imm&0xff; g=dict(a='qa'+k,b='qb'+k); t=setf(live[a],c='0',z=s.ZF[n].format(**g),s='0',o='0',p=s.PF[n].format(**g),l='0')
            elif m=='sahf' and eq:
                k=eq['k']; g=dict(a='qa'+k,b='qb'+k); t=setf(live[a],c='!({a} >= {b})'.format(**g),z='!({a} < {b} || {a} > {b})'.format(**g),s='0',p='({a} != {a} || {b} != {b})'.format(**g),o='of',l='of != 0')
            elif s.sse and 'xmm' in i.op_str: t=s.ssei(a,i)
            if S.usedef(i)[1]&1 and not(z and z[0]==0xdf and z[4]==0xe0): eq={}
            if m.startswith('ret') and a not in s.f.pushret: t=s.ret(a,d,ty,txt)
            elif a in s.out and not(m not in C.JCC and m!='jmp' and a not in s.f.pushret): t=s.leave(t,a,d,ty)
            # a place that is a double on the other side
            cv=[]
            for x in s.f.succ[a]:
                for p,k in s.IN[x].items():
                    if k=='d' and ty.get(p)=='f': f_='s%sf'%(p if p>=0 else 'm%d'%-p); g_=f_[:-1]+'d'; s.used|={f_,g_}; cv.append('%s = %s;'%(g_,f_))
            if cv: cv=' '.join(dict.fromkeys(cv)); t=cv+' '+t if m=='jmp' or m in C.JCC or a in s.f.pushret else (t or '')+' '+cv
            s.end=(d if m=='call' else 0,ty); s.tyout=ty; out.append((a,t,cm))
        dec=[]
        for n in sorted(s.used): dec.append(('float ' if n[0]=='x' or n[-1]=='f' else 'double ')+n+' = 0;')
        if not s.x87: return out,' '.join(dec)
        low=''.join(' s%sd = c.st[c.top & 7]; c.top = (c.top + 1) & 7;'%(p if p>=0 else 'm%d'%-p) for p in range(0,-s.low,-1))
        for p in range(0,-s.low,-1):
            n='s%sd'%(p if p>=0 else 'm%d'%-p)
            if n not in s.used: dec.append('double %s = 0;'%n)
        return out,' '.join(dec)+low+' XTOP_'
    def sees(s,a):      # the compare at a is only asked by an fnstsw ax further on in the same block
        while True:
            x=s.f.succ[a]
            if len(x)!=1: return False
            a=x[0]; i=s.ins[a]
            if a in s.gotos or i.mnemonic=='call': return False
            z=x87op(i)
            if z and z[0]==0xdf and z[4]==0xe0: return True
            if z and (z[0] in(0xd8,0xdc,0xda,0xde) and z[1] in(2,3) or z[0]==0xdd and z[2] and z[1]==7): return False
    def push(s,ps,ty): return ' '.join('c.top = (c.top - 1) & 7; c.st[c.top] = %s;'%s.v(p,ty) for p in ps)
    def call(s,a,i,d,ty,txt):
        t=s.target(i); nx=a+i.size
        if t==INDEX_CHECK: return '; /* index check */'
        if not s.x87: return s.call0(a,i,t,txt)
        if t==0xBF7420: x=s.v(d,ty); return 'eax = (u32)_mm_cvttsd_si32(_mm_set_sd((double)%s));'%x      # its SSE2 branch, as on every PC of today: 80000000h outside of 32 bits, edx untouched
        if t==0xBF7030: x=s.v(d,ty); k=ty[d]; return ('%s = sqrtf(%s);' if k=='f' else '%s = x32::fr(c.cw, sqrt(%s));')%(x,x)
        if t==0xBF701A: x,y=s.v(d,ty),s.v(d-1,ty); ty.pop(d); return s.set(d-1,ty,'d','atan2((double)%s, (double)%s)'%(y,x))
        e,l=s.eff(a); r=s.push(range(d-l+1,d+1),ty); m=re.match(r'(CALL[FDI])\((0x\w+), (.*), \d+, \d+\);(.*)$',txt)
        if not m: raise No('call text '+txt[:60])
        k,site,arg,rest=m.groups(); r+=' const u32 t_ = %s;'%arg if k=='CALLI' else ''
        need=s.spill(a,t,s.OUT[a]); r+=' esp -= 4; m32(esp) = %s; c.esp = esp; %s '%(site,s.save(a,need,0x10))
        if k=='CALLF': fn,tv=arg.split(', '); r+='FGO(%s, %s);'%(tv,fn)
        elif k=='CALLD': r+='x32::call(c, %s);'%arg
        else: r+='x32::call(c, t_);'
        r+=' LD_'
        for p in range(d-l+1,d+1): ty.pop(p,None)
        for p in range(d+e,d-l,-1): k_=s.rt(t); r+=' '+s.set(p,ty,k_,('(float)' if k_=='f' else '')+'c.st[c.top & 7]')+' c.top = (c.top + 1) & 7;'
        r+=' XCHK_'
        return '{ %s }%s'%(r.strip(),rest)
    def call0(s,a,i,t,txt):
        if t in s.inl: return txt
        m=re.match(r'(CALL[FDI])\((0x\w+), (.*), \d+, \d+\);(.*)$',txt)
        if not m: raise No('call text '+txt[:60])
        k,site,arg,rest=m.groups(); r='const u32 t_ = %s; '%arg if k=='CALLI' else ''
        r+='esp -= 4; m32(esp) = %s; c.esp = esp; %s '%(site,s.save(a,s.spill(a,t,s.OUT[a]),0x10))
        if k=='CALLF': fn,tv=arg.split(', '); r+='FGO(%s, %s);'%(tv,fn)
        else: r+='x32::call(c, %s);'%(arg if k=='CALLD' else 't_')
        return '{ %s LD_ }%s'%(r,rest)
    def results(s,d,ty,net):
        if not s.x87: return ''
        if d!=net: raise No('leaves %d, net %d'%(d,net))
        return s.push(range(1-s.low,d+1),ty)
    def ret(s,a,d,ty,txt):
        m=re.match(r'(.*)RET\((\d+)\);$',txt)
        if not m: raise No('ret text')
        sv=s.save(a,SUM.get('rl',{}).get(s.va,0xFF)|1,0x10); return '{ %s%s esp += %du; c.esp = esp; %s return; }'%(m[1],s.results(d,ty,s.net),4+int(m[2]),sv)
    def leave(s,txt,a,d=None,ty=None):      # a jump out of the function
        m=re.search(r'TAIL([FDI])\((.*)\);',txt)
        if not m: return txt
        i=s.ins[a]
        if d is None:
            d=s.D[a]; ty=dict(s.IN[a])
            if i.mnemonic=='call': return txt.replace(m[0],'{ SV_ %s }'%self_tail(m))      # behind a call that does not come back
            if s.x87: s.step(a,i,d,ty,{}); d+=I.x87depth(i)[1]
        t=s.out.get(a,0); net=s.net-((SUM['net'].get(t) or 0) if t else 0)
        if t==0: net=0 if d==0 else d
        low=SUM['low'].get(t,0) if t else 0
        if low and s.x87: raise No('tail call with x87 arguments')
        return txt.replace(m[0],'{ %s SV_ %s }'%(s.results(d,ty,net),self_tail(m)))
def self_tail(m):
    k,a=m[1],m[2]; site,rest=a.split(', ',1)
    if k=='F': fn,t=rest.split(', '); return 'FGO(%s, %s); return;'%(t,fn)
    if k=='D': return 'x32::call(c, %s); return;'%rest
    return 'x32::call(c, %s); return;'%rest
def S_keep(t): return (SUM['K'].get(t,S.ALLR)&(0xFF if S.crt(t) else S.ALLR)) if t else 0xFE
def end_x(v): return SUM.get('rl',{}).get(v,0)>>8
def lift(v,f,live,rows,gotos,names):
    """text of the function, or No with the reason"""
    if v in EXACT and os.environ.get('NOEXACT')!='1': raise No('exact.txt')
    if C.ROOTS.get(v): raise No('has landing points')
    if 0xBF6000<=v<0xC4B000: raise No('C library')
    if v in L.FLIN or v in L.FLRET: raise No('flags cross its border')
    for i in f.ins.values():
        if i.mnemonic in('pushfd','popfd','fnsave','frstor','fldenv','fnstenv','std','pushal','popal'): raise No(i.mnemonic)
    x=not(os.environ.get('NOX87')=='1' or v in SAFE or v in SUM['bad'])      # NOX87=1: no function with x87 locals; lifter_fast/safe.txt: these functions not
    try: g=F(v,f,rows,gotos,x); out,dec=g.emit(live)
    except No:
        if not x: raise
        g=F(v,f,rows,gotos,False); out,dec=g.emit(live); NOX.append(v)
    tx=[]
    for a,s,cm in out:
        if a in gotos: tx.append('L_%08X:;'%a)
        if s: tx.append('    '+s)
    return 'void f_%08X(Cpu& c) {\n    REGS_\n    %s\n%s\n}\n'%(v,dec,'\n'.join(tx))
