# x32insn.py - one x86-32 instruction -> one C++ statement group (see x32lift.py, include/x32lift.h).
import os
from capstone import x86 as X
R32=['eax','ecx','edx','ebx','esp','ebp','esi','edi']
R16={'ax':'eax','cx':'ecx','dx':'edx','bx':'ebx','sp':'esp','bp':'ebp','si':'esi','di':'edi'}
R8L={'al':'eax','cl':'ecx','dl':'edx','bl':'ebx'}; R8H={'ah':'eax','ch':'ecx','dh':'edx','bh':'ebx'}
T={1:'u8',2:'u16',4:'u32'}; S={1:'s8',2:'s16',4:'s32'}
MUT=os.environ.get('X32_MUTATE')   # test of the test: deliberately wrong translation
class Unsupported(Exception): pass
def rn(i,r): return i.reg_name(r)
def ea(i,o):
    m=o.mem; p=[]
    if m.segment and rn(i,m.segment)=='fs': p.append('X32_FS')
    if m.base: p.append(rn(i,m.base))
    if m.index: p.append(rn(i,m.index)+('*%du'%m.scale if m.scale!=1 else ''))
    d=m.disp&0xffffffff
    if d or not p:
        if p and d>=0x80000000: return '%s - 0x%xu'%(' + '.join(p),(1<<32)-d)
        p.append('0x%xu'%d)
    return ' + '.join(p)
def rd(i,o,size=None):
    sz=size or o.size
    if o.type==X.X86_OP_REG:
        n=rn(i,o.reg)
        if n in R32: return n
        if n in R16: return '(u16)'+R16[n]
        if n in R8L: return '(u8)'+R8L[n]
        if n in R8H: return '(u8)(%s >> 8)'%R8H[n]
        raise Unsupported('reg '+n)
    if o.type==X.X86_OP_IMM: return '0x%xu'%(o.imm&((1<<(8*sz))-1))
    return {1:'m8',2:'m16',4:'m32'}[sz]+'(%s)'%ea(i,o)
def wr(i,o,e):
    if o.type==X.X86_OP_REG:
        n=rn(i,o.reg)
        if n in R32: return '%s = %s;'%(n,e)
        if n in R16: r=R16[n]; return '%s = (%s & 0xffff0000u) | (u16)(%s);'%(r,r,e)
        if n in R8L: r=R8L[n]; return '%s = (%s & 0xffffff00u) | (u8)(%s);'%(r,r,e)
        if n in R8H: r=R8H[n]; return '%s = (%s & 0xffff00ffu) | ((u32)(u8)(%s) << 8);'%(r,r,e)
        raise Unsupported('reg '+n)
    return {1:'m8',2:'m16',4:'m32'}[o.size]+'(%s) = (%s)(%s);'%(ea(i,o),T[o.size],e)
CC={'e':('zf','z'),'ne':('!zf','z'),'b':('cf','c'),'ae':('!cf','c'),'be':('cf | zf','cz'),'a':('!(cf | zf)','cz'),
    'l':('lt','l'),'ge':('!lt','l'),'le':('lt | zf','lz'),'g':('!(lt | zf)','lz'),'s':('sf','s'),'ns':('!sf','s'),
    'o':('of','o'),'no':('!of','o'),'p':('pf','p'),'np':('!pf','p')}
def ccof(m):
    for pre in('j','set','cmov'):
        if m.startswith(pre) and m[len(pre):] in CC: return CC[m[len(pre):]]
def uses(i):
    m=i.mnemonic; cc=ccof(m)
    if m=='jecxz': return set()
    if cc: return set(cc[1])
    if m in('sbb','adc','rcr','rcl','cmc'): return {'c'}
    if m=='lahf': return set('szpc')
    if m=='pushfd': return set(ALL)
    if m=='fcmovbe': return set('cz')
    if m=='fcmovnb': return {'c'}
    return set()
ALL=set('czsopl')
CLD={0xBF87D9}
def kills(i):
    m=i.mnemonic
    if m=='sahf': return set('szpc')
    if m=='popfd': return ALL
    if m in('cmp','test','add','sub','and','or','xor','neg','sbb','adc','comiss','ucomiss','fcomi','fcompi','fucomi','fucompi','call','ret','imul','mul','div','idiv'): return ALL
    if m in('inc','dec'): return ALL-{'c'}
    if m in('shl','shr','sar','sal'): return ALL if i.operands[1].type==X.X86_OP_IMM else set()
    return set()
def setf(live,**e):
    out=[]
    for k,n in(('c','cf'),('z','zf'),('s','sf'),('o','of'),('p','pf'),('l','lt')):
        if k in live: out.append('%s = %s;'%(n,e.get(k,'0')))
    return ' '.join(out)
def alu(i,live):
    m=i.mnemonic; a=i.operands[0]; b=i.operands[1] if len(i.operands)>1 else None
    sz=a.size; t,s=T[sz],S[sz]; sh=8*sz-1
    A=rd(i,a); B=rd(i,b,sz) if b is not None else None
    if b is not None and m in('shl','sal','shr','sar'): B=None
    if m=='test':
        if not live: return ''
        ex=A if a.type==b.type==X.X86_OP_REG and a.reg==b.reg else '%s & %s'%(A,B)
        return '{ %s r_ = (%s)(%s); %s }'%(t,t,ex,setf(live,c='0',z='r_ == 0',s='(%s)r_ < 0'%s,o='0',p='par8((u8)r_)',l='(%s)r_ < 0'%s))
    if m=='cmp':
        if not live: return ''
        f=setf(live,c='a_ < b_',z='a_ == b_',s='(%s)(%s)(a_ - b_) < 0'%(s,t),o='(((a_ ^ b_) & (a_ ^ (a_ - b_))) >> %d) & 1u'%sh,p='par8((u8)(a_ - b_))',l='(%s)a_ < (%s)b_'%(s,s))
        if MUT=='cmp': f=f.replace('a_ < b_','a_ <= b_')
        return '{ %s a_ = (%s)(%s), b_ = (%s)(%s); %s }'%(t,t,A,t,B,f)
    op={'add':'+','sub':'-','and':'&','or':'|','xor':'^'}.get(m)
    if MUT=='alu' and op=='-' and 'esp' not in A: op='+'
    if m=='xor' and a.type==b.type==X.X86_OP_REG and a.reg==b.reg:
        return wr(i,a,'0')+' '+setf(live,c='0',z='1',s='0',o='0',p='1',l='0')
    if op in('&','|','^'):
        if not live: return wr(i,a,'%s %s %s'%(A,op,B))
        return '{ %s r_ = (%s)(%s %s %s); %s %s }'%(t,t,A,op,B,wr(i,a,'r_'),setf(live,c='0',z='r_ == 0',s='(%s)r_ < 0'%s,o='0',p='par8((u8)r_)',l='(%s)r_ < 0'%s))
    if op in('+','-'):
        if not live: return wr(i,a,'%s %s %s'%(A,op,B))
        if m=='add': f=setf(live,c='r_ < a_',z='r_ == 0',s='(%s)r_ < 0'%s,o='((~(a_ ^ b_) & (a_ ^ r_)) >> %d) & 1u'%sh,p='par8((u8)r_)',l='((s64)(%s)a_ + (s64)(%s)b_) < 0'%(s,s))
        else: f=setf(live,c='a_ < b_',z='r_ == 0',s='(%s)r_ < 0'%s,o='(((a_ ^ b_) & (a_ ^ r_)) >> %d) & 1u'%sh,p='par8((u8)r_)',l='(%s)a_ < (%s)b_'%(s,s))
        return '{ %s a_ = (%s)(%s), b_ = (%s)(%s); %s r_ = (%s)(a_ %s b_); %s %s }'%(t,t,A,t,B,t,t,op,wr(i,a,'r_'),f)
    if m in('sbb','adc'):
        o='-' if m=='sbb' else '+'
        f=setf(live,c=('(u64)a_ < (u64)b_ + c0_' if o=='-' else '((u64)a_ + b_ + c0_) >> %d'%(8*sz)),z='r_ == 0',s='(%s)r_ < 0'%s,p='par8((u8)r_)',l='((s64)(%s)a_ %s (s64)(%s)b_ %s (s64)c0_) < 0'%(s,o,s,o))
        return '{ %s a_ = (%s)(%s), b_ = (%s)(%s); u32 c0_ = cf; %s r_ = (%s)(a_ %s b_ %s c0_); %s %s }'%(t,t,A,t,B,t,t,o,o,wr(i,a,'r_'),f)
    if m in('inc','dec'):
        o='+' if m=='inc' else '-'
        if not live: return wr(i,a,'%s %s 1u'%(A,o))
        l='((s64)(%s)r0_ %s 1) < 0'%(s,o)
        return '{ %s r0_ = (%s)(%s); %s r_ = (%s)(r0_ %s 1u); %s %s }'%(t,t,A,t,t,o,wr(i,a,'r_'),setf(live-{'c'},z='r_ == 0',s='(%s)r_ < 0'%s,l=l,p='par8((u8)r_)'))
    if m=='neg':
        return '{ %s a_ = (%s)(%s), r_ = (%s)(0u - a_); %s %s }'%(t,t,A,t,wr(i,a,'r_'),setf(live,c='a_ != 0',z='r_ == 0',s='(%s)r_ < 0'%s,l='(%s)a_ > 0'%s,p='par8((u8)r_)'))
    if m=='not': return wr(i,a,'~%s'%A)
    if m in('shl','sal','shr','sar'):
        imm=b.type==X.X86_OP_IMM
        if not imm and live: raise Unsupported('shift by cl flags')
        n='%du'%(b.imm&31) if imm else '(ecx & 31u)'
        if m in('shl','sal'): ex='a_ << %s'%n; cy='(a_ >> (%du - %s)) & 1u'%(8*sz,n)
        elif m=='shr': ex='a_ >> %s'%n; cy='(a_ >> (%s - 1u)) & 1u'%n
        else: ex='(%s)a_ >> %s'%(s,n); cy='((%s)a_ >> (%s - 1u)) & 1u'%(s,n)
        return '{ %s a_ = (%s)(%s), r_ = (%s)(%s); %s %s }'%(t,t,A,t,ex,wr(i,a,'r_'),setf(live,c=cy,z='r_ == 0',s='(%s)r_ < 0'%s,l='(%s)r_ < 0'%s,p='par8((u8)r_)'))
    raise Unsupported(m)
def bad(s): raise Unsupported('x87 '+s)
def x87(i):
    by=bytes(i.bytes); k=0
    while by[k] in(0x9b,0x2e,0x3e,0x66): k+=1
    op,mr=by[k],by[k+1]; r=(mr>>3)&7; mem=mr<0xc0; n=mr&7
    A=ea(i,[o for o in i.operands if o.type==X.X86_OP_MEM][0]) if mem else None
    def pick(d,key): return d[key] if key in d else bad('%02x %02x'%(op,mr))
    def ar(r,d,s):   # d = d op s
        if MUT=='x87' and r in(0,4): r=4-r
        if r in(2,3): bad('fcom')
        return {0:'add(c.cw, %s, %s)'%(d,s),1:'mul(c.cw, %s, %s)'%(d,s),4:'sub(c.cw, %s, %s)'%(d,s),5:'sub(c.cw, %s, %s)'%(s,d),6:'div(c.cw, %s, %s)'%(d,s),7:'div(c.cw, %s, %s)'%(s,d)}[r]   # guest64: exact double -> 24-bit rounding
    if op in(0xd8,0xdc,0xda,0xde) and mem:
        src={0xd8:'(double)mf(%s)',0xdc:'md(%s)',0xda:'(double)(s32)m32(%s)',0xde:'(double)(s16)m16(%s)'}[op]%A
        return 'ST(0) = x32::x%s;'%ar(r,'ST(0)',src)
    if op==0xd8: return 'ST(0) = x32::x%s;'%ar(r,'ST(0)','ST(%d)'%n)
    if op==0xd9:
        if mem: return pick({0:'FPUSH((double)mf(%s));'%A,2:'mf(%s) = (float)ST(0);'%A,3:'mf(%s) = (float)ST(0); FPOP();'%A,5:'c.cw = m16(%s);'%A,7:'m16(%s) = c.cw;'%A},r)
        if r==0: return '{ double v_ = ST(%d); FPUSH(v_); }'%n
        if r==1: return '{ double v_ = ST(0); ST(0) = ST(%d); ST(%d) = v_; }'%(n,n)
        return pick({0xd0:';',0xe0:'ST(0) = -ST(0);',0xe1:'ST(0) = fabs(ST(0));',0xe8:'FPUSH(1.0);',0xeb:'FPUSH(3.14159265358979323846);',0xee:'FPUSH(0.0);',0xfa:'ST(0) = x32::xsqrt(c.cw, ST(0));',0xfe:'x32::x87_sin(&ST(0));',0xff:'x32::x87_cos(&ST(0));',0xf3:'{ double v_ = ST(0); FPOP(); x32::x87_patan(&ST(0), &v_); }',0xfb:'{ double v_ = ST(0); x32::x87_sin(&ST(0)); x32::x87_cos(&v_); FPUSH(v_); }',0xed:'FPUSH(0.69314718055994530942);',0xf1:'{ double v_ = ST(0); FPOP(); x32::x87_yl2x(&ST(0), &v_); }',0xfc:'ST(0) = (double)rnd(ST(0), c.cw);'},mr)
    if op==0xdb:
        if mem: return pick({0:'FPUSH((double)(s32)m32(%s));'%A,2:'m32(%s) = fi32(rnd(ST(0), c.cw));'%A,3:'m32(%s) = fi32(rnd(ST(0), c.cw)); FPOP();'%A},r)
        if r in(5,6): return ('cmp',n,0)
        bad('db %02x'%mr)
    if op==0xdd:
        if mem: return pick({0:'FPUSH(md(%s));'%A,2:'md(%s) = ST(0);'%A,3:'md(%s) = ST(0); FPOP();'%A},r)
        return pick({2:'ST(%d) = ST(0);'%n,3:'ST(%d) = ST(0); FPOP();'%n},r)
    if op in(0xdc,0xde):
        if r in(2,3): bad('fcompp')
        rr={0:0,1:1,4:5,5:4,6:7,7:6}[r]   # ST(i) = ST(i) op ST0; E0/F0 = reversed
        return 'ST(%d) = x32::x%s;'%(n,ar(rr,'ST(%d)'%n,'ST(0)'))+(' FPOP();' if op==0xde else '')
    if op==0xdf:
        if mem: return pick({0:'FPUSH((double)(s16)m16(%s));'%A,3:'m16(%s) = (u16)rnd(ST(0), c.cw); FPOP();'%A,5:'FPUSH((double)(s64)m64(%s));'%A,7:'m64(%s) = (u64)rnd(ST(0), c.cw); FPOP();'%A},r)
        if r in(5,6): return ('cmp',n,1)
    bad('%02x %02x'%(op,mr))
def sse(i):
    m=i.mnemonic; a,b=i.operands[0],i.operands[1]
    def xn(o): return 'c.x[%s]'%rn(i,o.reg)[3:]
    isx=lambda o:o.type==X.X86_OP_REG and rn(i,o.reg).startswith('xmm')
    def fs(o): return xn(o)+'.f[0]' if isx(o) else 'mf(%s)'%ea(i,o)
    def us(o): return xn(o)+'.u[0]' if isx(o) else 'm32(%s)'%ea(i,o)
    z='%s.u[1] = %s.u[2] = %s.u[3] = 0;'%((xn(a),)*3) if isx(a) else ''
    if m=='movss':
        if isx(a) and isx(b): return '%s.u[0] = %s.u[0];'%(xn(a),xn(b))
        if isx(a): return '%s.u[0] = %s; %s'%(xn(a),us(b),z)
        return '%s = %s;'%(us(a),us(b))
    if m=='movaps' and isx(a) and isx(b): return '%s = %s;'%(xn(a),xn(b))
    if m=='movd': return '%s.u[0] = %s; %s'%(xn(a),rd(i,b),z) if isx(a) else wr(i,a,xn(b)+'.u[0]')
    if m in('xorps','andps','orps') and isx(a):
        o={'x':'^','a':'&','o':'|'}[m[0]]
        if isx(b) and a.reg==b.reg and m=='xorps': return 'memset(&%s, 0, 16);'%xn(a)
        if isx(b): return ' '.join('%s.u[%d] %s= %s.u[%d];'%(xn(a),k,o,xn(b),k) for k in range(4))
        return ' '.join('%s.u[%d] %s= m32(%s + %du);'%(xn(a),k,o,ea(i,b),4*k) for k in range(4))
    if m in('addss','subss','mulss','divss'): return '%s.f[0] = %s.f[0] %s %s;'%(xn(a),xn(a),{'a':'+','s':'-','m':'*','d':'/'}[m[0]],fs(b))
    if m=='sqrtss': return '%s.f[0] = sqrtf(%s);'%(xn(a),fs(b))
    if m=='minss': return '{ float a_ = %s.f[0], b_ = %s; %s.f[0] = a_ < b_ ? a_ : b_; }'%(xn(a),fs(b),xn(a))
    if m=='maxss': return '{ float a_ = %s.f[0], b_ = %s; %s.f[0] = a_ > b_ ? a_ : b_; }'%(xn(a),fs(b),xn(a))
    if m=='cvtsi2ss': return '%s.f[0] = (float)(s32)%s;'%(xn(a),rd(i,b))
    if m=='cvttss2si': return wr(i,a,'cvtt(%s)'%fs(b))
    raise Unsupported(m)
def insn(i,live):
    m=i.mnemonic; o=i.operands; b0=bytes(i.bytes)[0]
    if m=='mov': return wr(i,o[0],rd(i,o[1],o[0].size))
    if m=='lea': return wr(i,o[0],ea(i,o[1]))
    if m=='push':
        if o[0].type==X.X86_OP_IMM: e='0x%xu'%(o[0].imm&0xffffffff)
        else:
            if o[0].size!=4: raise Unsupported('push %s'%i.op_str)
            e=rd(i,o[0])
        return '{ u32 v_ = %s; esp -= 4; m32(esp) = v_; }'%e if 'esp' in e else 'esp -= 4; m32(esp) = %s;'%e
    if m=='pop':
        if o[0].type==X.X86_OP_REG: return '%s = m32(esp);%s'%(rn(i,o[0].reg),'' if rn(i,o[0].reg)=='esp' else ' esp += 4;')
        return '{ u32 v_ = m32(esp); esp += 4; %s }'%wr(i,o[0],'v_')
    if m in('cmp','test','add','sub','and','or','xor','neg','not','inc','dec','sbb','adc','shl','shr','sar','sal'):
        if m=='sbb' and o[0].type==o[1].type==X.X86_OP_REG and o[0].reg==o[1].reg and not live: return wr(i,o[0],'0u - cf')
        return alu(i,live)
    if m=='imul':
        if live: raise Unsupported('imul flags')
        if len(o)==3: return wr(i,o[0],'%s * %s'%(rd(i,o[1]),rd(i,o[2],4)))
        if len(o)==2: return wr(i,o[0],'%s * %s'%(rd(i,o[0]),rd(i,o[1])))
        return '{ s64 r_ = (s64)(s32)eax * (s64)(s32)%s; eax = (u32)r_; edx = (u32)((u64)r_ >> 32); }'%rd(i,o[0])
    if m=='mul':
        return '{ u64 r_ = (u64)eax * (u64)%s; eax = (u32)r_; edx = (u32)(r_ >> 32); %s }'%(rd(i,o[0]),setf(live,c='edx != 0',o='edx != 0'))
    if m=='div': return '{ u64 n_ = ((u64)edx << 32) | eax; u32 d_ = %s; eax = (u32)(n_ / d_); edx = (u32)(n_ %% d_); }'%rd(i,o[0])
    if m=='idiv': return '{ s64 n_ = (s64)(((u64)edx << 32) | eax); s64 d_ = (s32)%s; eax = (u32)(n_ / d_); edx = (u32)(n_ %% d_); }'%rd(i,o[0])
    if m=='cdq': return 'edx = (u32)((s32)eax >> 31);'
    if m=='cwde': return 'eax = (u32)(s32)(s16)eax;'
    if m=='movzx': return wr(i,o[0],'(u32)(%s)%s'%(T[o[1].size],rd(i,o[1])))
    if m=='movsx': return wr(i,o[0],'(u32)(s32)(%s)%s'%(S[o[1].size],rd(i,o[1])))
    if m.startswith('set'): return wr(i,o[0],'(%s) ? 1 : 0'%ccof(m)[0])
    if m.startswith('cmov'): return 'if (%s) %s'%(ccof(m)[0],wr(i,o[0],rd(i,o[1])))
    if m=='xchg' and X.X86_OP_MEM in(o[0].type,o[1].type) and o[0].size==4:   # always atomic on the chip: locks
        q,r=(o[0],o[1]) if o[0].type==X.X86_OP_MEM else (o[1],o[0]); return wr(i,r,'(u32)_InterlockedExchange((long*)&m32(%s), (long)%s)'%(ea(i,q),rd(i,r)))
    if m=='xchg': return '{ u32 a_ = %s, b_ = %s; %s %s }'%(rd(i,o[0]),rd(i,o[1]),wr(i,o[0],'b_'),wr(i,o[1],'a_'))
    if m=='leave': return 'esp = ebp; ebp = m32(esp); esp += 4;'
    if m=='cld' and i.address in CLD: return 'c.df = 1;'   # only behind an std: elsewhere the direction is forward already
    if m in('nop','cld','wait','int3'): return ''
    if m=='lahf': return 'eax = (eax & 0xffff00ffu) | (((sf ? 0x80u : 0u) | (zf ? 0x40u : 0u) | (pf ? 4u : 0u) | 2u | (cf ? 1u : 0u)) << 8);'
    if m=='rep movsd': return 'for (; ecx; --ecx) { X32_TICK(0x%08Xu); m32(edi) = m32(esi); edi += 4; esi += 4; }'%i.address
    if m=='rep movsb': return 'for (; ecx; --ecx) { X32_TICK(0x%08Xu); m8(edi) = m8(esi); ++edi; ++esi; }'%i.address
    if m=='movsd' and b0==0xa5: return 'm32(edi) = m32(esi); edi += 4; esi += 4;'
    if m=='movsw': return 'm16(edi) = m16(esi); edi += 2; esi += 2;'
    if m=='movsb': return 'm8(edi) = m8(esi); ++edi; ++esi;'
    if m=='rep stosd': return 'for (; ecx; --ecx) { X32_TICK(0x%08Xu); m32(edi) = eax; edi += 4; }'%i.address
    if m=='stosd': return 'm32(edi) = eax; edi += 4;'
    if m=='rep stosb': return 'for (; ecx; --ecx) { X32_TICK(0x%08Xu); m8(edi) = (u8)eax; ++edi; }'%i.address
    if m in('comiss','ucomiss'):
        A='c.x[%s].f[0]'%rn(i,o[0].reg)[3:]
        B='c.x[%s].f[0]'%rn(i,o[1].reg)[3:] if o[1].type==X.X86_OP_REG else 'mf(%s)'%ea(i,o[1])
        return '{ float a_ = %s, b_ = %s; %s }'%(A,B,setf(live,c='!(a_ >= b_)',z='!(a_ < b_ || a_ > b_)',p='(a_ != a_ || b_ != b_)'))
    if 0xd8<=b0<=0xdf:
        r=x87(i)
        if isinstance(r,tuple):
            # only CF ZF PF are written by fcomi; SF OF cleared -> "less" is never true
            return '{ double a_ = ST(0), b_ = ST(%d); %s%s }'%(r[1],setf(live,c='!(a_ >= b_)',z='!(a_ < b_ || a_ > b_)',p='(a_ != a_ || b_ != b_)'),' FPOP();' if r[2] else '')
        return r
    if m=='cvttss2si' and o[1].type==X.X86_OP_MEM: return wr(i,o[0],'cvtt((double)mf(%s))'%ea(i,o[1]))
    if len(o)==2 and any(q.type==X.X86_OP_REG and rn(i,q.reg).startswith('xmm') for q in o): return sse(i)
    raise Unsupported(m+' '+i.op_str)
def x87depth(i):
    """(stack depth needed, depth change) of an x87 instruction; (0,0) for the rest"""
    by=bytes(i.bytes); k=0
    if by[0] in(0x9b,0x66) and len(by)>2: k=1
    op=by[k]
    if op<0xd8 or op>0xdf: return 0,0
    mr=by[k+1]; r=(mr>>3)&7; mem=mr<0xc0; n=mr&7
    if mem:
        if op in(0xd8,0xda,0xdc,0xde): return 1,(-1 if r==3 else 0)
        if op==0xd9: return {0:(0,1),2:(1,0),3:(1,-1)}.get(r,(0,0))
        if op==0xdb: return {0:(0,1),1:(1,-1),2:(1,0),3:(1,-1),5:(0,1),7:(1,-1)}.get(r,(0,0))
        if op==0xdd: return {0:(0,1),1:(1,-1),2:(1,0),3:(1,-1)}.get(r,(0,0))
        return {0:(0,1),1:(1,-1),2:(1,0),3:(1,-1),5:(0,1),7:(1,-1)}.get(r,(0,0))
    if op==0xd8: return n+1,(-1 if r==3 else 0)
    if op==0xd9:
        if r==0: return n+1,1
        if r==1: return n+1,0
        if 0xe8<=mr<=0xee: return 0,1
        if mr in(0xf1,0xf3): return 2,-1
        if mr==0xfb: return 1,1
        if mr==0xd0: return 0,0
        return 1,0
    if op==0xdb: return (n+1,0) if r in(5,6) else (0,0)
    if op==0xdc: return n+1,0
    if op==0xdd: return (1,0) if r==2 else (1,-1) if r==3 else (0,0)
    if op==0xde: return n+1,-1
    return (n+1,-1) if r in(5,6) else (0,0)
