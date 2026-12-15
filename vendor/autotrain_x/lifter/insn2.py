# insn2.py: instructions the project's x32insn.py refuses (SSE2 double math, fcom/fnstsw, string ops with DF ...). Nearly all sit in the exe's CRT math library.
from capstone import x86 as X
import x32insn as I
from x32insn import ea,rd,wr,rn,setf,T,S,Unsupported
OP2={'mulpd':'pd','addpd':'pd','subpd':'pd','andpd':'pd','orpd':'pd','xorpd':'pd','andnpd':'pd','unpcklpd':'pd','unpckhpd':'pd','cmpltpd':'pd','cmpeqpd':'pd','cmpneqpd':'pd','cmpnlepd':'pd','divpd':'pd','minpd':'pd','maxpd':'pd',
 'mulsd':'sd','addsd':'sd','subsd':'sd','divsd':'sd','minsd':'sd','maxsd':'sd','cmpltsd':'sd','cmpeqsd':'sd','cmpnlesd':'sd','cmplesd':'sd',
 'psubd':'epi32','pcmpeqd':'epi32','paddd':'epi32','paddq':'epi64','psubq':'epi64','pmaxsw':'epi16','pxor':'si','pand':'si','pandn':'si','por':'si',
 'mulps':'ps','addps':'ps','subps':'ps','divps':'ps','unpcklps':'ps','unpckhps':'ps','andnps':'ps','cmpltss':'ss','cmpless':'ss'}
NM={'psubd':'sub','pcmpeqd':'cmpeq','paddd':'add','paddq':'add','psubq':'sub','pmaxsw':'max','pxor':'xor','pand':'and','pandn':'andnot','por':'or','andnpd':'andnot','andnps':'andnot','unpcklpd':'unpacklo','unpckhpd':'unpackhi','unpcklps':'unpacklo','unpckhps':'unpackhi'}
SEG=dict(ss=0x2b,cs=0x23,ds=0x2b,es=0x2b,fs=0x53,gs=0x2b)
def isx(i,o): return o.type==X.X86_OP_REG and rn(i,o.reg).startswith('xmm')
def n(i,o): return rn(i,o.reg)[3:]
def dbl(i,o): return 'c.x[%s].d[0]'%n(i,o) if isx(i,o) else 'md(%s)'%ea(i,o)
def v128(i,o,k):
    if isx(i,o): return 'xg%s(c, %s)'%(k,n(i,o))
    if k=='sd' or o.size==8: return 'xl8%s(%s)'%(k,ea(i,o))
    if o.size==4: return 'xl4%s(%s)'%(k,ea(i,o))
    return 'xl%s(%s)'%(k,ea(i,o))
def fcmp(a,b): return 'c.sw = (%s != %s || %s != %s) ? 0x4500 : %s < %s ? 0x100 : %s == %s ? 0x4000 : 0;'%(a,a,b,b,a,b,a,b)
def more(i,live):
    m=i.mnemonic; o=i.operands; by=bytes(i.bytes)
    k=0
    while by[k] in(0x9b,0x66,0x2e,0x3e): k+=1
    op=by[k]; mr=by[k+1] if k+1<len(by) else 0
    if m=='repz ret': return 'RET(0);'
    if m=='pushal': return '{ const u32 s_ = esp; m32(s_ - 4u) = eax; m32(s_ - 8u) = ecx; m32(s_ - 12u) = edx; m32(s_ - 16u) = ebx; m32(s_ - 20u) = s_; m32(s_ - 24u) = ebp; m32(s_ - 28u) = esi; m32(s_ - 32u) = edi; esp = s_ - 32u; }'
    if m=='popal': return 'edi = m32(esp); esi = m32(esp + 4u); ebp = m32(esp + 8u); ebx = m32(esp + 16u); edx = m32(esp + 20u); ecx = m32(esp + 24u); eax = m32(esp + 28u); esp += 32u;'
    if m=='pushfd': return 'esp -= 4; m32(esp) = 0x202u | ((u32)c.pad << 16) | (cf & 1u) | (pf & 1u) << 2 | (u32)!!zf << 6 | (u32)!!sf << 7 | (u32)!!of << 11;'   # pad = the bit the CPUID test flips
    if m=='popfd': return '{ const u32 w_ = m32(esp); esp += 4; c.pad = (u16)((w_ >> 16) & 0x20u); %s }'%setf(live,c='w_ & 1u',p='(w_ >> 2) & 1u',z='(w_ >> 6) & 1u',s='(w_ >> 7) & 1u',o='(w_ >> 11) & 1u',l='((w_ >> 7) & 1u) != ((w_ >> 11) & 1u)')
    if m=='mov' and o[1].type==X.X86_OP_REG and i.reg_name(o[1].reg) in SEG: return wr(i,o[0],'0x%xu'%SEG[i.reg_name(o[1].reg)])
    if m=='fcmovbe': return 'if (cf | zf) ST(0) = ST(%d);'%(mr&7)
    if m=='fcmovnb': return 'if (!cf) ST(0) = ST(%d);'%(mr&7)
    if m=='fnsave': return 'x32::fnsave(c, %s);'%ea(i,o[0])
    if m=='frstor': return 'x32::frstor(c, %s);'%ea(i,o[0])
    if m=='fnstenv': return 'x32::fnstenv(c, %s);'%ea(i,o[0])
    if m=='fldenv': return 'x32::fldenv(c, %s);'%ea(i,o[0])
    if 0xd8<=op<=0xdf:
        r=(mr>>3)&7; mem=mr<0xc0; A=ea(i,[q for q in o if q.type==X.X86_OP_MEM][0]) if mem else None
        P=' FPOP();'
        if op in(0xd8,0xdc,0xda,0xde) and mem and r in(2,3):
            src={0xd8:'(double)mf(%s)',0xdc:'md(%s)',0xda:'(double)(s32)m32(%s)',0xde:'(double)(s16)m16(%s)'}[op]%A
            return '{ double a_ = ST(0), b_ = %s; %s }%s'%(src,fcmp('a_','b_'),P if r==3 else '')
        if op==0xd8 and r in(2,3): return '{ double a_ = ST(0), b_ = ST(%d); %s }%s'%(mr&7,fcmp('a_','b_'),P if r==3 else '')
        if op==0xde and mr==0xd9: return '{ double a_ = ST(0), b_ = ST(1); %s }%s%s'%(fcmp('a_','b_'),P,P)
        if op==0xdf and mr==0xe0: return 'eax = (eax & 0xffff0000u) | (u16)(c.sw | (c.top << 11));'
        if op==0xdd and mem and r==7: return 'm16(%s) = (u16)(c.sw | (c.top << 11));'%A
        if op==0xdb and mem and r==5: return 'FPUSH(ld80(%s));'%A
        if op==0xdb and mem and r==7: return 'st80(%s, ST(0)); FPOP();'%A
        if op==0xdb and mr in(0xe2,0xe3): return 'c.sw = 0;'
        s={0xf0:'x32::x87_2xm1(&ST(0));',0xf5:'ST(0) = remainder(ST(0), ST(1)); c.sw = 0;',0xf8:'ST(0) = fmod(ST(0), ST(1)); c.sw = 0;',0xfd:'ST(0) = ldexp(ST(0), (int)ST(1));',
           0xf2:'x32::x87_tan(&ST(0)); FPUSH(1.0); c.sw = 0;',0xec:'FPUSH(0.301029995663981195214);',0xed:'FPUSH(0.693147180559945309417);',0xe9:'FPUSH(3.32192809488736234787);',0xea:'FPUSH(1.44269504088896340736);',
           0xe4:'{ double a_ = ST(0), b_ = 0.0; %s }'%fcmp('a_','b_'),0xe5:'c.sw = fxam(ST(0));',0xfc:'ST(0) = (double)nearbyint(ST(0));',0xfb:'{ double a_ = ST(0); x32::x87_sin(&ST(0)); x32::x87_cos(&a_); FPUSH(a_); c.sw = 0; }'}.get(mr) if op==0xd9 else None
        if s: return s
        raise Unsupported('x87')
    if m=='sahf': return '{ u32 h_ = eax >> 8; %s }'%setf(live,c='h_ & 1u',z='(h_ >> 6) & 1u',s='(h_ >> 7) & 1u',p='(h_ >> 2) & 1u',o='of',l='((h_ >> 7) & 1u) != of')
    if m in('std','cld'): return 'c.df = %s;'%('(u32)-1' if m=='std' else '1')
    w={'movsd':4,'movsw':2,'movsb':1}.get(m.split()[-1]) if by[0] in(0xa4,0xa5,0xf3,0x66) and by[-1] in(0xa4,0xa5) else None
    if w:
        t={4:'m32',2:'m16',1:'m8'}[w]; one='%s(edi) = %s(esi); edi += %du * c.df; esi += %du * c.df;'%(t,t,w,w)
        return 'for (; ecx; --ecx) { %s }'%one if m.startswith('rep') else one
    w={'stosd':4,'stosw':2,'stosb':1}.get(m.split()[-1])
    if w:
        one='m%d(edi) = (u%d)eax; edi += %du * c.df;'%(8*w,8*w,w); return 'for (; ecx; --ecx) { %s }'%one if m.startswith('rep') else one
    if m in('repe cmpsb','repne scasb'):
        if m[3]=='e': b='for (; ecx; ) { --ecx; a_ = m8(esi); b_ = m8(edi); esi += c.df; edi += c.df; if (a_ != b_) break; }'
        else: b='a_ = (u8)eax; for (; ecx; ) { --ecx; b_ = m8(edi); edi += c.df; if (a_ == b_) break; }'
        return '{ u8 a_ = 0, b_ = 0; %s %s }'%(b,setf(live,c='a_ < b_',z='a_ == b_',s='(s8)(a_ - b_) < 0',l='(s8)a_ < (s8)b_'))
    if m=='xlatb': return 'eax = (eax & 0xffffff00u) | m8(ebx + (u8)eax);'
    if m in('rol','ror') and not live:
        sz=o[0].size; b='%du'%(o[1].imm&31) if o[1].type==X.X86_OP_IMM else '(ecx & 31u)'; return wr(i,o[0],'rot%s<%s>(%s, %s)'%(m[2],T[sz],rd(i,o[0]),b))
    if m in('shld','shrd') and not live:
        b='%du'%(o[2].imm&31) if o[2].type==X.X86_OP_IMM else '(ecx & 31u)'; return wr(i,o[0],'%s(%s, %s, %s)'%(m,rd(i,o[0]),rd(i,o[1]),b))
    if m=='rcr' and o[1].type==X.X86_OP_IMM and o[1].imm==1: return '{ u32 a_ = %s; u32 k_ = cf; cf = a_ & 1u; %s }'%(rd(i,o[0]),wr(i,o[0],'(a_ >> 1) | (k_ << 31)'))
    if m in('bt','bts') and (o[0].type==X.X86_OP_REG or o[1].type==X.X86_OP_IMM):
        s='{ u32 a_ = %s, b_ = %s & 31u; cf = (a_ >> b_) & 1u; '%(rd(i,o[0]),rd(i,o[1],4)); return s+(wr(i,o[0],'a_ | (1u << b_)') if m=='bts' else '')+' }'
    if m in('bt','bts'): return '{ u32 b_ = %s, p_ = %s + ((s32)b_ >> 5) * 4; b_ &= 31u; cf = (m32(p_) >> b_) & 1u; %s }'%(rd(i,o[1]),ea(i,o[0]),'m32(p_) |= 1u << b_;' if m=='bts' else '')
    if m=='rdtsc': return '{ u64 t_ = rdtsc(); eax = (u32)t_; edx = (u32)(t_ >> 32); }'
    if m=='cpuid': return 'cpuid_(eax, ebx, ecx, edx);'
    if m=='stmxcsr': return 'm32(%s) = 0x1F80u;'%ea(i,o[0])
    if m=='ldmxcsr' or m in('fwait','mfence','lfence','sfence','pause','emms'): return ';'
    if m=='lock xadd': return '{ u32 a_ = xadd_((long*)&m32(%s), %s); %s }'%(ea(i,o[0]),rd(i,o[1]),wr(i,o[1],'a_'))
    if m=='lock cmpxchg': return '{ u32 a_ = eax; eax = cas_((long*)&m32(%s), %s, eax); %s }'%(ea(i,o[0]),rd(i,o[1]),setf(live,z='a_ == eax'))
    if m=='cvttsd2si' and o[1].type==X.X86_OP_MEM: return wr(i,o[0],'cvtt(md(%s))'%ea(i,o[1]))
    if not o or not any(isx(i,q) for q in o): raise Unsupported(m)
    a=o[0]; b=o[1]
    if m in OP2:
        k=OP2[m]; f=NM.get(m) or (m[:-2])
        ty={'pd':'d','sd':'d','ps':'s','ss':'s'}.get(k,'i'); suf='si128' if k=='si' else k
        if m.startswith('cmp') or k in('pd','sd','ps','ss') or True:
            src=v128(i,b,{'d':'pd','s':'ps','i':'si'}[ty]) if not(k=='sd' and not isx(i,b)) else 'xl8pd(%s)'%ea(i,b)
        return 'xs(c, %s, _mm_%s_%s(xg%s(c, %s), %s));'%(n(i,a),f,suf,{'d':'pd','s':'ps','i':'si'}[ty],n(i,a),src)
    if m=='sqrtsd': return 'c.x[%s].d[0] = sqrt(%s);'%(n(i,a),dbl(i,b))
    if m in('movsd','movlpd'):
        if isx(i,a): return 'c.x[%s].d[0] = %s;%s'%(n(i,a),dbl(i,b),' c.x[%s].d[1] = 0.0;'%n(i,a) if m=='movsd' and not isx(i,b) else '')
        return 'md(%s) = c.x[%s].d[0];'%(ea(i,a),n(i,b))
    if m in('movhpd','movhps'): return 'c.x[%s].d[1] = md(%s);'%(n(i,a),ea(i,b)) if isx(i,a) else 'md(%s) = c.x[%s].d[1];'%(ea(i,a),n(i,b))
    if m in('movapd','movdqa','movdqu','movaps','movups'):
        return 'xs(c, %s, %s);'%(n(i,a),v128(i,b,'si')) if isx(i,a) else '_mm_storeu_si128((__m128i*)&m8(%s), xgsi(c, %s));'%(ea(i,a),n(i,b))
    if m=='movq': return '{ double v_ = %s; c.x[%s].d[0] = v_; c.x[%s].d[1] = 0.0; }'%(dbl(i,b),n(i,a),n(i,a)) if isx(i,a) else 'md(%s) = c.x[%s].d[0];'%(ea(i,a),n(i,b))
    if m in('psrlq','psllq','psrld','pslld','psrldq','pslldq','psrad'):
        if b.type==X.X86_OP_IMM:
            f={'psrlq':'_mm_srli_epi64','psllq':'_mm_slli_epi64','psrld':'_mm_srli_epi32','pslld':'_mm_slli_epi32','psrldq':'_mm_srli_si128','pslldq':'_mm_slli_si128','psrad':'_mm_srai_epi32'}[m]; return 'xs(c, %s, %s(xgsi(c, %s), %d));'%(n(i,a),f,n(i,a),b.imm)
        f={'psrlq':'_mm_srl_epi64','psllq':'_mm_sll_epi64','psrld':'_mm_srl_epi32','pslld':'_mm_sll_epi32'}[m]; return 'xs(c, %s, %s(xgsi(c, %s), %s));'%(n(i,a),f,n(i,a),v128(i,b,'si'))
    if m=='pshufd': return 'xs(c, %s, _mm_shuffle_epi32(%s, %d));'%(n(i,a),v128(i,b,'si'),o[2].imm&255)
    if m=='shufpd': return 'xs(c, %s, _mm_shuffle_pd(xgpd(c, %s), %s, %d));'%(n(i,a),n(i,a),v128(i,b,'pd'),o[2].imm&255)
    if m=='shufps': return 'xs(c, %s, _mm_shuffle_ps(xgps(c, %s), %s, %d));'%(n(i,a),n(i,a),v128(i,b,'ps'),o[2].imm&255)
    if m=='pextrw': return wr(i,a,'(u32)_mm_extract_epi16(xgsi(c, %s), %d)'%(n(i,b),o[2].imm&7))
    if m=='pinsrw': return 'xs(c, %s, _mm_insert_epi16(xgsi(c, %s), %s, %d));'%(n(i,a),n(i,a),'(int)'+rn(i,b.reg) if b.type==X.X86_OP_REG else 'm16(%s)'%ea(i,b),o[2].imm&7)
    if m=='pmovmskb': return wr(i,a,'(u32)_mm_movemask_epi8(xgsi(c, %s))'%n(i,b))
    if m=='movmskpd': return wr(i,a,'(u32)_mm_movemask_pd(xgpd(c, %s))'%n(i,b))
    if m=='cvtsd2si': return wr(i,a,'cvtt(nearbyint(%s))'%dbl(i,b))
    if m=='cvttsd2si': return wr(i,a,'cvtt(%s)'%dbl(i,b))
    if m=='cvtsi2sd': return 'c.x[%s].d[0] = (double)(s32)%s;'%(n(i,a),rd(i,b))
    if m=='cvtsd2ss': return 'c.x[%s].f[0] = (float)%s;'%(n(i,a),dbl(i,b))
    if m=='cvtss2sd': return 'c.x[%s].d[0] = (double)%s;'%(n(i,a),'c.x[%s].f[0]'%n(i,b) if isx(i,b) else 'mf(%s)'%ea(i,b))
    if m=='cvtdq2pd': return 'xs(c, %s, _mm_cvtepi32_pd(%s));'%(n(i,a),v128(i,b,'si'))
    if m=='cvtps2pd': return 'xs(c, %s, _mm_cvtps_pd(%s));'%(n(i,a),v128(i,b,'ps'))
    if m=='movd': return wr(i,a,'c.x[%s].u[0]'%n(i,b))
    if m in('comisd','ucomisd'): return '{ double a_ = %s, b_ = %s; %s }'%(dbl(i,a),dbl(i,b),setf(live,c='!(a_ >= b_)',z='!(a_ < b_ || a_ > b_)',p='(a_ != a_ || b_ != b_)'))
    raise Unsupported(m)
