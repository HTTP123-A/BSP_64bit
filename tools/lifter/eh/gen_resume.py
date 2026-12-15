# gen_resume.py: exception tables of the exe -> eh/resume.tsv (function<TAB>landing;landing) + eh/entries.tsv (code reached only through those tables).
# Sources: SafeSEH list of the load config (every handler of the exe), FuncInfo of __CxxFrameHandler3, scope tables of __except_handler3 / 4. usage: python -B eh/gen_resume.py [exe out_dir starts.txt]
# 3rd column: one letter per landing: C = catch (the CRT sets esp to the owner's frame before it jumps), E = __except block (esp is still deep, only ebp is right)
# The same script reads the small test programs (tests/eh): there the starts come from the linker map.
import sys,os,re,struct,bisect,collections
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,os.path.join(H,'..')); sys.dont_write_bytecode=True
import capstone
from capstone import x86 as X
EXE=sys.argv[1] if len(sys.argv)>1 else os.path.normpath(H+'/../../../assets/ref/bsp_hybrid.exe'); OUT=sys.argv[2] if len(sys.argv)>2 else H
raw=open(EXE,'rb').read(); pe=struct.unpack_from('<I',raw,60)[0]; opt=pe+24; tab=opt+struct.unpack_from('<H',raw,pe+20)[0]; B=struct.unpack_from('<I',raw,opt+28)[0]
SEC=[struct.unpack_from('<IIII',raw,tab+40*i+8)+(struct.unpack_from('<I',raw,tab+40*i+36)[0],) for i in range(struct.unpack_from('<H',raw,pe+6)[0])]
img=bytearray(struct.unpack_from('<I',raw,opt+56)[0]+16)
for vs,va,rs,ra,_ in SEC: n=min(rs,max(vs,1),len(img)-va); img[va:va+n]=raw[ra:ra+n]
img=bytes(img); T0=B+SEC[0][1]; T1=T0+SEC[0][0]
u=lambda v:struct.unpack_from('<I',img,v-B)[0]
s=lambda v:struct.unpack_from('<i',img,v-B)[0]
code=lambda v:T0<=v<T1
inimg=lambda v:B<=v<B+len(img)-64
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def ins(v): return next(md.disasm(img[v-B:v-B+16],v),None)
def text(pat): return [T0+m.start() for m in re.finditer(b'(?=%s)'%pat,img[T0-B:T1-B],re.S)]
def le(v): return re.escape(struct.pack('<I',v))
note=collections.Counter(); bad=[]
# ---- starts of functions
def starts():
    if len(sys.argv)>3: return {int(l.split()[0],16) for l in open(sys.argv[3]) if l.strip()}
    import uidis as U, csv
    k={v for v in U.STARTS if code(v)}
    for l in open(U.NAMES_DIR+'/bsp_names.tsv',encoding='utf-8',errors='replace'):
        try: v=int(l.split('\t')[0],16)
        except ValueError: continue
        if code(v): k.add(v)
    for q in text(rb'\xe8...[\x00\xff]'):      # direct call targets that look like a function start
        t=(q+5+s(q+1))&0xffffffff
        if code(t) and (img[t-B-1] in(0xcc,0xc3,0x90) or img[t-B-3]==0xc2 or img[t-B-5]==0xe9): k.add(t)
    return k
ST=starts(); SL=sorted(ST)
def owner(site):
    """function that holds the registration at site: the nearest start below whose own control flow reaches it"""
    b=site-B
    for n,pat in ((10,b'\x55\x8b\xec\x6a.\x68....'),(2,b'\x6a.'),(5,b'\x68....')):          # push ebp; mov ebp, esp; push -1 / -2; push table | push size; push table; call __SEH_prolog4: nothing can stand before that
        if re.fullmatch(pat,img[b-n:b],re.S) and (n==10 or img[b+5]==0xE8 and (site+10+s(site+6))&0xffffffff in SEHP): return site-n
    i=bisect.bisect_right(SL,site)-1
    for k in range(i,max(i-6,-1),-1):
        if site in walk(SL[k])[1]: return SL[k]
    bad.append('no function start found for the registration at %08X'%site); return None
TEST=len(sys.argv)>3                                                # test image: its handlers and the SEH prolog lie in the CRT of the exe, outside this image
SEHP=({0xC07C00} if TEST else set())|{q for q in text(rb'\x68....\x64\xff\x35\0\0\0\0\x8b\x44\x24\x10')}       # __SEH_prolog4 and its variants
# ---- control flow of a funclet: every `ret` with the constant in eax
def walk(v,roots=()):
    seen={}; work=[(v,None)]+[(r,None) for r in roots]; rets=set(); calls=[]; body=set()
    while work:
        a,ax=work.pop()
        while True:
            if (a,ax) in seen or len(seen)>60000: break
            seen[a,ax]=1; body.add(a); i=ins(a)
            if i is None: bad.append('cannot decode %08X in the funclet %08X'%(a,v)); break
            m=i.mnemonic; o=i.operands
            if m.startswith('ret'): rets.add(ax); break
            if m in('int3','hlt','ud2'): break
            if m=='jmp':
                if o[0].type==X.X86_OP_IMM: a=o[0].imm&0xffffffff; continue
                if o[0].type==X.X86_OP_MEM and o[0].mem.index and o[0].mem.scale==4:
                    k=o[0].mem.disp&0xffffffff
                    while code(u(k)) and abs(u(k)-v)<0x8000: work.append((u(k),ax)); k+=4
                else: rets.add('jmp')
                break
            if i.group(X.X86_GRP_JUMP): work.append((o[0].imm&0xffffffff,ax))
            if m=='call':
                calls.append((a,o[0].imm&0xffffffff if o[0].type==X.X86_OP_IMM else None)); ax=None
                if calls[-1][1] in NORETF: break
            elif m=='mov' and i.reg_name(o[0].reg)=='eax' and o[1].type==X.X86_OP_IMM: ax=o[1].imm&0xffffffff
            elif m=='lea' and i.reg_name(o[0].reg)=='eax': ax=None
            elif X.X86_REG_EAX in i.regs_access()[1] or X.X86_REG_AX in i.regs_access()[1] or X.X86_REG_AL in i.regs_access()[1]: ax=None
            a+=i.size
    return rets,body,calls
thr=collections.Counter((q+9+s(q+5))&0xffffffff for q in text(rb'\x6a\0\x6a\0\xe8...[\0\xff]')); NORETF={thr.most_common(1)[0][0]} if thr else set()   # _CxxThrowException: most called target after push 0; push 0 (= rethrow)
if len(sys.argv)>3: NORETF.add(0xBF6885)
print('_CxxThrowException',['%08X (%d rethrow sites)'%(x,thr[x]) for x in NORETF])
def states(body):                                                            # values stored to the state variable [ebp-4]
    r=set()
    for a in body:
        m=re.match(rb'\xc7\x45\xfc(....)|\xc6\x45\xfc(.)',img[a-B:a-B+7],re.S)
        if m: r.add(struct.unpack('<i',m[1])[0] if m[1] else m[2][0])
    return r
# ---- handlers: SafeSEH list, else every `push handler; mov eax, fs:[0]`
lc=struct.unpack_from('<I',raw,opt+96+80)[0]; HND=[]
if lc and u(B+lc)>=0x48: HND=[B+u(u(B+lc+0x40)+4*k) for k in range(u(B+lc+0x44))]
for q in text(rb'\x68....(?:\x64\xa1\0\0\0\0|\x64\xff\x35\0\0\0\0)'):
    if (code(u(q+1)) or TEST) and u(q+1) not in HND: note['handler not in the SafeSEH list']+=1; HND.append(u(q+1))
if TEST:                                                                     # no SafeSEH list there: handlers given to __EH_prolog3 in eax
    for q in text(rb'\xb8....\xe8'):
        h=u(q+1)
        if code(h) and h not in HND and re.search(rb'\xb8....\xe9',img[h-B:h-B+64],re.S): HND.append(h)
entries=set(); KD={}; resume=collections.defaultdict(set); info={}; other=[]
pushes=collections.defaultdict(list)
for q in text(rb'\x68....'): pushes[u(q+1)].append(q)
for q in text(rb'\xb8....\xe8'): pushes[u(q+1)].append(q)        # mov eax, stub; call __EH_prolog3
for h in HND:
    if not code(h): other.append(h); continue
    entries.add(h); m=re.search(rb'\xb8(....)\xe9(....)',img[h-B:h-B+64],re.S); f=struct.unpack('<I',m[1])[0] if m else 0
    if inimg(f) and u(f)&~7==0x19930520: info[h]=f
    else: other.append(h)
CXX=collections.Counter(); trys=0
for h,f in sorted(info.items()):
    mag,nst,unw,ntry,tr=(u(f+4*k) for k in range(5)); note['FuncInfo %08X'%mag]+=1
    for k in range(nst):
        to,act=s(unw+8*k),u(unw+8*k+4)
        if not -1<=to<nst: bad.append('unwind map of %08X'%f)
        if act:
            if TEST and not code(act): continue
            if code(act): entries.add(act); note['unwind actions']+=1
            else: bad.append('unwind action %08X of %08X'%(act,f))
    site=[q for q in pushes.get(h,[]) if code(q)]
    if not ntry:
        if not site: note['cleanup only, stub never registered']+=1
        continue
    own={owner(q) for q in site if any(x in img[q-B-8:q-B+12] for x in (b'\x64\xa1\0\0\0\0',b'\x64\xff\x35\0\0\0\0')) or img[q-B]==0xb8}; own.discard(None)
    if len(own)!=1: bad.append('handler %08X (FuncInfo %08X): %d owners %s sites %s'%(h,f,len(own),[hex(x) for x in own],[hex(x) for x in site])); continue
    F=own.pop(); trys+=ntry; TB=[]
    for k in range(ntry):
        lo,hi,ch,nc,ha=struct.unpack_from('<iiiiI',img,tr+20*k-B); C=[u(ha+16*j+12) for j in range(nc)]; CXX[nc]+=1
        for c in C:
            entries.add(c); note['catch blocks']+=1
            if not code(c): bad.append('catch block %08X of %08X'%(c,f))
        TB.append((lo,hi,ch,C))
    # inner tries first in the map. A try with lo > hi(outer) and ch <= ch(outer) lies inside a catch block of the outer one: its landing is in that block
    def inner(c,x):                                                          # catch block that holds the landing x of a try inside it, else the function
        k=next(k for k,e in enumerate(TB) if c in e[3]); lo,hi,ch,_=TB[k]; enc=sorted((c2-h2,C2) for l2,h2,c2,C2 in TB if h2<lo and ch<=c2)
        if not enc: return F
        note['landings of a try inside a catch block']+=1; C2=enc[0][1]       # the closest one. Several blocks: the one whose code enters a state of the inner try
        if len(C2)==1: return C2[0]
        hit=[d for d in C2 if any(lo<=v<=hi for v in states(walk(d,resume[d])[1]))]
        if len(hit)!=1: bad.append('landing %08X: %d possible catch blocks'%(x,len(hit)))
        return hit[0] if hit else F
    seen=set(); ch2=True; final={}
    while ch2:                                                               # a block that got landings of its own has more code and perhaps more ways out
        ch2=False
        for c in [c for e in TB for c in e[3]]:
            r,_,_=walk(c,sorted(resume[c])); final[c]=r
            for x in r:
                if not isinstance(x,int) or (c,x) in seen: continue
                seen.add((c,x)); ch2=True
                if not code(x): bad.append('landing %08X of catch %08X'%(x,c)); continue
                o=inner(c,x); resume[o].add(x); KD[x]='C'
                if o!=F: note['landings inside catch blocks']+=1
    for c,r in final.items():
        if 'jmp' in r: bad.append('catch block %08X leaves by an indirect jump'%c)
        if None in r: bad.append('catch block %08X of %08X: a return without a constant'%(c,F))
        if not any(isinstance(x,int) for x in r): note['catch blocks that never continue (rethrow / exit)']+=1
for o in [o for o in resume if not resume[o]]: del resume[o]
# ---- __except_handler3 / 4: scope tables
def table(t,kind):
    b=t+(16 if kind==4 else 0); out=[]; k=0; none=-2 if kind==4 else -1
    while inimg(b+12*k) and (k==0 or b+12*k not in TAB):          # tables of __except_handler3 follow each other without a gap
        e,fi,ha=s(b+12*k),u(b+12*k+4),u(b+12*k+8)
        if not(e==none or 0<=e<k) or not code(ha) or (fi and not code(fi)): break
        out.append((e,fi,ha)); k+=1
    return out
seh=[]
for h in other:
    for q in pushes.get(h,[]):
        if img[q-B-5]==0x68 and img[q-B-7] ==0x6a:                         # push -1/-2; push table; push handler; mov eax, fs:[0]
            lvl=struct.unpack_from('b',img,q-B-6)[0]
            if lvl in(-1,-2) and inimg(u(q-4)): seh.append((owner(q),u(q-4),4 if lvl==-2 else 3,h))
            continue
        if img[q-B+5:q-B+12]==b'\x64\xff\x35\0\0\0\0' and code(q):         # __SEH_prolog4: push handler; push fs:[0]; mov eax, [esp+10h]
            if img[q-B+12:q-B+16]!=b'\x8b\x44\x24\x10': continue
            n=0
            for c in text(rb'\x68....\xe8...[\0\xff]'):
                if (c+10+s(c+6))&0xffffffff==q and inimg(u(c+1)): seh.append((owner(c),u(c+1),4,h)); n+=1
            note['calls of the SEH prolog %08X'%q]+=n
if TEST:
    for c in text(rb'\x68....\xe8...[\0\xff]'):
        if (c+10+s(c+6))&0xffffffff==0xC07C00 and inimg(u(c+1)): seh.append((owner(c),u(c+1),4,0xC07C90))
TAB={x[1] for x in seh}
for F,t,kind,h in seh:
    R=table(t,kind)
    if not R: bad.append('scope table %08X of %s is empty'%(t,hex(F or 0))); continue
    for e,fi,ha in R:
        if fi:
            entries.add(fi); note['__except blocks']+=1
            if F: resume[F].add(ha); KD[ha]='E'
        else: entries.add(ha); note['__finally blocks']+=1
info3=[h for h in other if not any(x[3]==h for x in seh)]
# ---- CRT: _CallSETranslator puts its own label into the guard record; TranslatorGuardHandler jumps there
for q in text(rb'\xb8....\x8b\x4d\x0c\x89\x01\x33\xc0\x40'):
    if code(u(q+1)): resume[owner(q)].add(u(q+1)); KD[u(q+1)]='C'; note['_CallSETranslator label']+=1
resume.pop(None,None)
dup=collections.Counter(x for L in resume.values() for x in L)
for x,n in dup.items():
    if n>1: bad.append('landing %08X has %d owners %s'%(x,n,['%08X'%o for o,L in resume.items() if x in L]))
for o,L in resume.items():
    for x in L:
        if x in entries: bad.append('%08X is landing and entry'%x)
open(OUT+'/resume.tsv','w',newline='\n').write(''.join('%08X\t%s\t%s\n'%(o,';'.join('%08X'%x for x in sorted(L)),''.join(KD[x] for x in sorted(L))) for o,L in sorted(resume.items())))
open(OUT+'/entries.tsv','w',newline='\n').write(''.join('%08X\n'%x for x in sorted(entries|{o for o in resume if o not in ST})))
print('try blocks',trys,'functions with landings',len(resume),'landings',sum(map(len,resume.values())),'of them in catch blocks',[('%08X'%o,['%08X'%x for x in L]) for o,L in sorted(resume.items()) if o in entries][:40]); print('entries',len(entries),'+ owners no name list knows'); print(dict(note)); print('handlers without a table:',['%08X'%x for x in info3]); print('functions that are in no start list:',['%08X'%o for o in resume if o not in ST and o not in entries]); print('PROBLEMS',len(bad)); print('\n'.join(bad[:60]))
