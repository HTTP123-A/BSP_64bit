import sqlite3,zlib,json,struct,sys,re,collections
from capstone import *; from capstone.x86 import *
H='C:/BSP/Battlestation Pacifics/MOD/agents/sub/fn_tools'
db=sqlite3.connect('file:%s/ctx.db?mode=ro'%H.replace(' ','%20'),uri=True); U=lambda d:json.loads(zlib.decompress(d))
IMG=open(H+'/../guest64/obj/bsp_guest.exe','rb').read(); pe=struct.unpack_from('<I',IMG,0x3c)[0]; ns=struct.unpack_from('<H',IMG,pe+6)[0]; so=pe+24+struct.unpack_from('<H',IMG,pe+20)[0]
SEC=[struct.unpack_from('<IIII',IMG,so+40*i+8) for i in range(ns)]
def rd(va,n):
    for vs,v,rs,rp in SEC:
        o=va-0x400000-v
        if 0<=o<rs: return IMG[rp+o:rp+o+n]
    return None
N={v:(n or '',p) for v,n,p in db.execute('select va,name,n from f')}
FD={}
def F(v):
    if v not in FD:
        r=db.execute('select d from f where va=?',(v,)).fetchone(); FD[v]=U(r[0]) if r else {}
    return FD[v]
# slot -> pops, from all vtables of things with IsKind etc
SL=collections.defaultdict(collections.Counter)
for n,d in db.execute("select name,d from vt"):
    d=U(d)
    if len(d)>0x48: 
        for i,f in enumerate(d): 
            p=F(f).get('pops')
            if p is not None and (n or '') : SL[i*4][p]+=1
def unk(v,dep=0):
    d=F(v); r=[x for x in d.get('rets') or [] if x>=0]
    if r: return r[0]
    for t in d.get('tails') or []:
        t=t[1] if isinstance(t,list) else t
        q=F(t).get('pops')
        if q is not None: return q if q>=0 else unk(t,dep+1) if dep<4 else 0
    return 0
def spop(o): return SL[o].most_common(1)[0][0] if SL.get(o) else None
def nm(v): 
    x=N.get(v,('',0))[0].replace('BSP_','').replace('LuaBinding_','LB_'); return x+'@%X'%v if x else 'f_%X'%v
md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True
R32={}
for g in (('eax','ax','al','ah'),('ebx','bx','bl','bh'),('ecx','cx','cl','ch'),('edx','dx','dl','dh'),('esi','si'),('edi','di'),('ebp','bp'),('esp',)):
    for x in g: R32[x]=g[0]
SKIP={0xB67700,0xB669A0,0x419CC0,0xBD1510,0xB66C00,0xB679B0,0x41DD40,0xBF7680,0x122F751}
PURE={0x888AA0:'unit',0xB66290:'int',0xB66250:'bool',0xB662B0:'text',0xB662D0:'ptr',0x888D20:'ptrfield',0x888960:'ptrfield',0x888BE0:'ptrfield',0x8889C0:'isUnit',0xB660A0:'isString',0xB66050:'isNumber',0xB65FB0:'isNil',0xB661B0:'isTable',0xB663F0:'nargs',0xB66A60:'isInteger'}
def text(a):
    b=rd(a,200)
    if not b: return None
    b=b.split(b'\0')[0]
    return repr(b.decode('latin1')) if b and all(32<=c<127 for c in b) else ("''" if b==b'' and 0xCE3000<=a<0xE00000 else None)
def ess(va,out=print):
    d=F(va); end=d['end']; code=rd(va,d['bytes']); I=list(md.disasm(code,va))
    tgt=collections.defaultdict(list); 
    for i in I:
        if i.group(CS_GRP_JUMP) and i.operands[0].type==X86_OP_IMM: tgt[i.operands[0].imm].append(i.address)
    reg={r:r+'0' for r in('eax','ebx','edx','esi','edi','ebp')}; reg['ecx']='L'; esp=0; st={}; fp=[]; strs={}; cnt=[0]; wr={}; saved={}; flags=''; jumps=0; lines=[]; dead=False; setregs=set(); depth_base=[]; used=set(); since=0; base=[None]
    p=lambda s:lines.append((i.address,s))
    def new(): cnt[0]+=1; return 'v%d'%cnt[0]
    def ea(o):
        m=o.mem; dsp=m.disp
        if m.base==X86_REG_ESP and m.index==0: return ('s',esp+dsp)
        b=reg[R32[i.reg_name(m.base)]] if m.base and m.base!=X86_REG_ESP else None; x=reg[R32[i.reg_name(m.index)]]+('*%d'%m.scale if m.scale>1 else '') if m.index else None
        if m.base==X86_REG_ESP: return ('m','&s%d+%s'%(esp+dsp,x),0)
        if b and b.startswith('&s') and not x:
            k=re.fullmatch(r'&s(-?\d+)',b)
            if k: return ('s',int(k[1])+dsp)
        if b is None and x is None: return ('g',dsp&0xffffffff)
        if b is None: return ('m','[%X+%s]'%(dsp&0xffffffff,x),0)
        return ('m',b+('+'+x if x else ''),dsp)
    def siz(o): return {1:'b',2:'w',4:'',8:'q',10:'t',16:'x'}.get(o.size,'?')
    def get(o,fl=False):
        if o.type==X86_OP_REG:
            r=i.reg_name(o.reg)
            if r in R32:
                if R32[r]=='esp': return '&s%d'%esp
                return reg[R32[r]]
            return reg.get(r,r)
        if o.type==X86_OP_IMM:
            v=o.imm&0xffffffff; t=text(v) if 0xCE3000<=v<0xE10000 else None
            if t: return t
            return str(o.imm) if -4096<o.imm<4096 else '0x%X'%v
        e=ea(o)
        if e[0]=='s': return st.get(e[1],'s%d'%e[1]) if o.size!=8 or not fl else st.get(e[1],'s%d'%e[1])
        if e[0]=='g':
            if 0xCE3000<=e[1]<0xE00000 and (fl):
                b=rd(e[1],8); return '%.9g'%struct.unpack('<d' if o.size==8 else '<f',b[:8 if o.size==8 else 4])[0]
            return 'g%s_%X'%(siz(o),e[1])
        return '%s->%s%s'%(e[1],siz(o)+'_' if siz(o) else '_', '%X'%e[2] if e[2] is not None and e[2]>=0 else str(e[2]))
    def put(o,v,fl=False):
        if o.type==X86_OP_REG:
            r=i.reg_name(o.reg)
            if r in R32:
                if R32[r]!='esp': reg[R32[r]]=v; setregs.add(R32[r])
            else: reg[r]=v
            return
        e=ea(o)
        if e[0]=='s': st[e[1]]=v; wr[e[1]]=siz(o); strs.pop(e[1],None); return
        if e[0]=='g': p('g%s_%X = %s'%(siz(o),e[1],v)); return
        p('%s->%s%s = %s'%(e[1],siz(o)+'_' if siz(o) else '_','%X'%e[2] if e[2] is not None and e[2]>=0 else str(e[2]),v))
    def arg(v):
        k=re.fullmatch(r'&s(-?\d+)',v)
        if not k: return v
        o=int(k[1])
        if o in strs: return 'S'+strs[o]
        L=[]
        while o+4*len(L) in st and len(L)<8: L.append(st[o+4*len(L)])
        return v+('{%s}'%', '.join(L) if L else '')
    IN={}                                                     # state at jump targets
    def snap(): return (dict(reg),esp,dict(st),list(fp),dict(strs))
    prev_term=False
    for i in I:
        a=i.address
        if a in tgt:
            back=[x for x in tgt[a] if x>=a]
            if prev_term and a in IN: reg,esp,st,fp,strs=IN[a][0]; reg=dict(reg);st=dict(st);fp=list(fp);strs=dict(strs)
            cand=IN.get(a,[])+([] if prev_term else [snap()])
            if len(cand)>1:
                for r in list(reg):
                    vs=[]; 
                    for c in cand:
                        if c[0].get(r) not in vs: vs.append(c[0].get(r))
                    if len(vs)>1:
                        n='%s_%X'%(r,a); reg[r]=n; lines.append((a,'  ~%s = %s'%(n,' | '.join(map(str,vs)))))
                for o in list(st):
                    vs=[]
                    for c in cand:
                        if c[2].get(o) not in vs: vs.append(c[2].get(o))
                    if len(vs)>1: 
                        n='s%d_%X'%(o,a); st[o]=n; lines.append((a,'  ~%s = %s'%(n,' | '.join(map(str,vs)))))
            if back:
                hi=max(back); w=set(); ws=set(); e2=esp
                for q in I:
                    if a<=q.address<=hi:
                        try: _,wq=q.regs_access()
                        except CsError: wq=[]
                        for x in wq:
                            n=q.reg_name(x)
                            if n in R32 and R32[n]!='esp': w.add(R32[n])
                for r in sorted(w):
                    if r in reg and reg[r] not in('x','ecx?','edx?'): n='%s_L%X'%(r,a); lines.append((a,'  loop %s (was %s)'%(n,reg[r]))); reg[r]=n
                # stack slots written within the loop: forget
                for o in list(st): 
                    if not st[o].startswith("'") and not re.fullmatch(r'-?\d+',st[o]): pass
            lines.append((a,'L%X:'%a))
        prev_term=False; m=i.mnemonic; O=i.operands; t=m.split()[-1]
        if m=='push': since+=1; v=get(O[0]); esp-=4; st[esp]=v; strs.pop(esp,None)
        elif m=='pop': v=st.get(esp,'s%d'%esp); put(O[0],v); esp+=4
        elif m in('mov','movzx','movsx','movss','movsd','movd','movaps','movups','movlps','movq'):
            if i.op_str.startswith('fs:') or 'fs:' in i.op_str: 
                if O[0].type==X86_OP_REG: put(O[0],'SEH')
                continue
            v=get(O[1],m not in('mov','movzx','movsx')); 
            if O[0].type==X86_OP_REG and O[0].size==1 and v in('0','1'): pass
            put(O[0],v)
        elif m=='lea':
            e=ea(O[1]); put(O[0],'&s%d'%e[1] if e[0]=='s' else '(%s%s)'%(e[1],'%+d'%e[2] if abs(e[2] or 0)<10 else '+%X'%e[2]) if e[0]=='m' else '0x%X'%e[1])
        elif m in('add','sub') and O[0].type==X86_OP_REG and O[0].reg==X86_REG_ESP: esp+=O[1].imm if m=='add' else -O[1].imm
        elif m=='xor' and O[0].type==O[1].type==X86_OP_REG and O[0].reg==O[1].reg: put(O[0],'0')
        elif m in('xorps','pxor') and O[0].reg==O[1].reg: put(O[0],'0.0')
        elif m=='or' and O[1].type==X86_OP_IMM and O[1].imm in(-1,0xffffffff): put(O[0],'-1')
        elif m in('add','sub','and','or','xor','shl','sar','shr','imul','mulss','addss','subss','divss','adc','sbb','mulps','addps','minss','maxss'):
            op=dict(add='+',sub='-',imul='*',shl='<<',sar='>>',shr='>>>',mulss='*',addss='+',subss='-',divss='/',**{'and':'&','or':'|','xor':'^'}).get(m,m)
            if len(O)==1: reg['eax']='(eax*%s)'%get(O[0])
            elif len(O)==3: put(O[0],'(%s*%s)'%(get(O[1]),get(O[2])))
            else: put(O[0],'(%s %s %s)'%(get(O[0],m.endswith('ss')),op,get(O[1],m.endswith('ss')))); 
            flags=get(O[0])
        elif m in('inc','dec'): put(O[0],'(%s%s1)'%(get(O[0]),'+' if m=='inc' else '-')); flags=get(O[0])
        elif m in('neg','not'): put(O[0],'%s(%s)'%(m,get(O[0]))); flags=get(O[0])
        elif m in('cmp',): flags='%s ? %s'%(get(O[0]),get(O[1]))
        elif m=='test': 
            x,y=get(O[0]),get(O[1]); flags='%s ? 0'%x if x==y else '%s & %s'%(x,y)
            if i.op_str.startswith('ah,'): flags=reg.get('fcmp','')+' ah&'+y
        elif m in('comiss','ucomiss'): flags='%s <=> %s'%(get(O[0],1),get(O[1],1))
        elif m.startswith('set'): put(O[0],'(%s %s)'%(m,flags))
        elif m.startswith('cvt'): put(O[0],'%s(%s)'%(m,get(O[1],m[3:5] in('ss','sd'))))
        elif m=='call':
            ta=O[0].imm if O[0].type==X86_OP_IMM else None
            fd=F(ta) if ta else {}
            if ta:
                pops=fd.get('pops'); name=nm(ta)
                if pops is not None and pops<0: pops=unk(ta)
            else:
                name=get(O[0]); e=ea(O[0]) if O[0].type==X86_OP_MEM else None
                k=re.search(r'->_([0-9A-F]+)$',name); so_=int(k[1],16) if k else None
                pops=spop(so_) if so_ is not None and '->_0->' in name else None
                if e and e[0]=='g' or pops is None: pops=None
                mm_=re.fullmatch(r'(.*)->_0->_([0-9A-F]+)',name)
                if mm_ and mm_[1]==reg['ecx']: name='%s.v%s'%(mm_[1],mm_[2]); setregs-={'ecx','edx'}; isv=1
                else: name='CALL '+name; isv=0
            if not ta and base[0] is not None and 0<=base[0]-esp<=64: pops=base[0]-esp; nargs=pops//4
            # following add esp ?
            args=[]; nargs=(pops or 0)//4; nxt=[x for x in I if x.address>a][:3]
            cd=0
            for x in nxt:
                if x.mnemonic=='add' and x.op_str.startswith('esp, ') and not pops: cd=x.operands[1].imm//4; break
                if x.mnemonic in('call','push','ret','pop'): break
            if pops is None and not cd and not ta: pops=4*since; nargs=since
            for k_ in range(max(nargs,cd)): args.append(arg(st.get(esp+4*k_,'?')))
            if ta in SKIP:
                if ta==0x41DD40: 
                    b=re.fullmatch(r'&s(-?\d+)',reg['ecx']); 
                    if b: st[int(b[1])]='len@'+b[1]; st[int(b[1])+4]='buf@'+b[1]
                    else: p('Resize(%s, %s)'%(reg['ecx'],', '.join(args)))
                elif ta==0xBF7680:
                    b=re.fullmatch(r'buf@(-?\d+)',args[0]) if args else None
                    if b: strs[int(b[1])]=args[1]
                    else: p('memcpy(%s)'%', '.join(args))
                elif ta==0xB679B0: lines.clear(); lines.append((a,'---'))
                esp+=pops or 0; reg['eax']='x'; setregs=set(); since=0
                if ta==0xB679B0: base[0]=esp
                continue
            if ta==0xB677E0: esp+=8; reg['eax']='arg%s'%st.get(esp-4,'?'); o=re.fullmatch(r'&s(-?\d+)',st.get(esp-8,'')); 
            elif ta in PURE or ta==0xB66270:
                v=(PURE.get(ta) or 'num')+'('+reg['ecx'].replace('arg','')+')' if ta!=0xB663F0 else 'nargs'
                if ta==0xB66270: fp.append(v)
                else: reg['eax']=v
            elif ta==0x41E870 and (b:=re.fullmatch(r'&s(-?\d+)',reg['ecx'])): strs[int(b[1])]=args[0]; st[int(b[1])]='len@'+b[1]; st[int(b[1])+4]='buf@'+b[1]; esp+=4; reg['eax']=reg['ecx']
            else:
                v=new(); R=[]
                if 'ecx' in setregs or not ta and not isv: R.append('ecx='+arg(reg['ecx']))
                if 'edx' in setregs and (not ta and not isv or 'edx' in (fd.get('xin') or [])): R.append('edx='+arg(reg['edx']))
                for r in('eax','esi','edi','ebx'): 
                    if ta and r in (fd.get('xin') or []): R.append(r+'='+reg[r])
                fl='float' in str(fd.get('res','')) or 'st0' in str(fd.get('res',''))
                nx=nxt[0].mnemonic if nxt else ''
                if nx in('fstp','fmul','fadd','fcomp','fld','fsub','fdiv','fcom','fst') and nx!='fld' or fl: fp.append(v); 
                if ta in(0x75B430,0x8E1380): wr.clear()
                if ta and args and args[0].startswith('&s') and ta in(0x77C2A0,0x76A9F0,0x770B50,0x770BD0,0x770C40):
                    o_=int(re.match(r'&s(-?\d+)',args[0])[1]); args[0]='MSG{'+', '.join('+%X%s=%s'%(z-o_,wr[z],arg(st.get(z,'?'))) for z in sorted(wr) if o_<=z<o_+0x80)+'}'
                q='' if ta or pops is not None or not name.count('->_0->') else ' POPS?'
                if not ta and pops is None:                            # take all pushed since the frame base
                    k_=0
                p('%s = %s(%s)%s'%(v,name,', '.join(R+args),q)); reg['eax']=v
                for x in re.findall(r'&s(-?\d+)',' '.join(R+args)):       # content may change
                    for z in range(0,32,4):
                        if int(x)+z in st and int(x)+z<0 and z<12: st[int(x)+z]='%s.s%d'%(v,int(x)+z)
                    strs.pop(int(x),None)
                reg['ecx']='ecx?'; reg['edx']='edx?'
            if ta not in(0xB677E0,0x41E870): esp+=pops or 0
            setregs=set(); since=0
            if ta==0xB66400: p('RESULTS')
        elif m[0]=='f':
            def mm(): return get(O[0],True)
            if m in('fld','fild'): fp.append(mm() if O[0].type==X86_OP_MEM else (fp[-1-(O[0].reg-X86_REG_ST0)] if len(fp)>O[0].reg-X86_REG_ST0 else 'st?'))
            elif m=='fldz': fp.append('0.0')
            elif m=='fld1': fp.append('1.0')
            elif m in('fstp','fst','fistp','fisttp'):
                v=fp[-1] if fp else 'st?'
                if O and O[0].type==X86_OP_MEM: put(O[0],v)
                elif m=='fstp' and O[0].reg!=X86_REG_ST0 and len(fp)>O[0].reg-X86_REG_ST0: fp[-1-(O[0].reg-X86_REG_ST0)]=v
                if m!='fst' and fp: fp.pop()
            elif m in('fcomp','fcom','fcompp','fucomp','fucompp','fcomi','fcompi','fucompi','fcomip','fucomip','fucomi','fucom'):
                y=mm() if O and O[0].type==X86_OP_MEM else (fp[-1-((O[-1].reg-X86_REG_ST0) if O else 1)] if len(fp)>1 else 'st?'); reg['fcmp']='%s <=> %s'%(fp[-1] if fp else 'st?',y); flags=reg['fcmp']
                for _ in range(2 if m.endswith('pp') else 1 if m.endswith('p') or m.endswith('pi') else 0): fp and fp.pop()
            elif m=='fnstsw': reg['eax']='fsw'
            elif m=='fxch' : 
                k=O[-1].reg-X86_REG_ST0 if O else 1
                if len(fp)>k: fp[-1],fp[-1-k]=fp[-1-k],fp[-1]
            elif m in('fchs','fabs','fsqrt','fsin','fcos'): fp and fp.__setitem__(-1,m[1:]+'(%s)'%fp[-1])
            elif m[:4] in('fadd','fsub','fmul','fdiv') or m[:5] in('fiadd','fimul','fisub','fidiv'):
                o_={'add':'+','sub':'-','mul':'*','div':'/'}[m.replace('fi','f')[1:4]]; rv='r' in m[4:]
                if O and O[0].type==X86_OP_MEM: x,y=fp[-1] if fp else 'st?',mm(); fp and fp.pop(); fp.append('(%s %s %s)'%((y,o_,x) if rv else (x,o_,y)))
                else:
                    k=max([o.reg-X86_REG_ST0 for o in O] or [1])
                    if len(fp)>k:
                        pp='p' in m[4:]; dst=(O[0].reg-X86_REG_ST0) if O else 1; src=k if dst==0 else 0
                        if len(O)==1: dst,src=(k,0) if pp else (0,k)
                        x,y=fp[-1-dst],fp[-1-src]; fp[-1-dst]='(%s %s %s)'%((y,o_,x) if rv else (x,o_,y)); pp and fp.pop()
            else: p('?? '+m+' '+i.op_str)
        elif m=='ret': p('RET '+reg['eax']); prev_term=True
        elif m=='jmp':
            if O[0].type==X86_OP_IMM:
                IN.setdefault(O[0].imm,[]).append(snap()); p('goto L%X'%O[0].imm)
            else: p('JMP '+i.op_str)
            prev_term=True
        elif m[0]=='j':
            T=O[0].imm; IN.setdefault(T,[]).append(snap())
            if 'buf@' in flags or 'len@' in flags: tgt[T]=[x for x in tgt[T] if x!=a] if len(tgt[T])>1 else []; IN.get(T,[]).pop(); 
            else: p('if (%s: %s) goto L%X'%(flags,m,T))
            if not tgt.get(T): tgt.pop(T,None)
        elif m in('cdq','cwde','nop','leave','wait','fwait','prefetchnta','lock xadd'): 
            if m=='cdq': reg['edx']='sign(%s)'%reg['eax']
        else: p('?? '+m+' '+i.op_str)
    live={int(x,16) for _,s in lines for x in re.findall(r'goto L([0-9A-F]+)',s)}
    f=0
    out('== %X %s'%(va,nm(va)))
    keep=[]; need=''
    for a,s in reversed(lines):
        k=re.match(r'  (?:~|loop )(\S+)',s)
        if k and not re.search(re.escape(k[1])+r'(?![0-9A-F])',need): continue
        need+=' '+(s if not k else s.replace(k[1],'',1)); keep.append((a,s))
    for a,s in reversed(keep):
        if s=='---': continue
        if s.endswith(':') and s[0]=='L' and int(s[1:-1],16) not in live: continue
        if 'ResultCount' in s: continue
        if s=='RESULTS': out('   RESULTS'); continue
        if s.startswith('RET') : continue
        out('   '+s)
if __name__=='__main__':
    for x in sys.argv[1:]: ess(int(x,16))
