# no_object.py : calls of our C++ into the game with object 0 (call(ADDRESS, 0, {...})) where the exe's function uses ecx before it sets it: the object was forgotten (007EE8B0 on 14 Dec 2026).
import threading,os as _o; _t=threading.Timer(900,lambda:(print('TIME LIMIT: 15 minutes, stopped',flush=True),_o._exit(3))); _t.daemon=True; _t.start()
import sys,os,re,glob,struct,collections,capstone; from capstone import x86
C=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); G=os.path.dirname(C); d=open(next(p for p in(G+'/obj/train1b_freeze/bsp_guest.exe',G+'/obj/bsp_guest.exe') if os.path.exists(p)),'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; b=struct.unpack_from('<I',d,pe+52)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def at(a,k=15*40):
    for vs,va,rs,rp in S:
        if b+va<=a<b+va+rs: return d[rp+a-b-va:][:k]
    return b''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; ECX={x86.X86_REG_ECX,x86.X86_REG_CX,x86.X86_REG_CL,x86.X86_REG_CH}; EDX={x86.X86_REG_EDX,x86.X86_REG_DX,x86.X86_REG_DL,x86.X86_REG_DH}; memo={}
def uses(a,R,deep=0):                # 'uses' / 'sets' / '' (neither seen): along every path, a use on any path counts
    k=(a,R is ECX)
    if k in memo: return memo[k]
    memo[k]=''; seen=set(); todo=[a]; res=''
    while todo and len(seen)<400:
        p=todo.pop()
        if p in seen: continue
        i=next(md.disasm(at(p,16),p),None)
        if not i: continue
        seen.add(p); r,w=i.regs_access(); m=i.mnemonic
        if m=='push' and i.operands[0].type==x86.X86_OP_REG and i.operands[0].reg in R: todo.append(p+i.size); continue     # push ecx: mostly room for a local
        if m in('xor','sub') and i.operands[0].type==i.operands[1].type==x86.X86_OP_REG and i.operands[0].reg==i.operands[1].reg and i.operands[0].reg in R: continue
        if m in('call','jmp') and i.operands[0].type==x86.X86_OP_IMM:
            t=i.operands[0].imm
            if m=='jmp' and abs(t-a)<0x4000: todo.append(t); continue
            if deep<3 and uses(t,R,deep+1)=='uses': res='uses'; break
            continue                  # a call changes ecx and edx
        if set(r)&R: res='uses'; break
        if set(w)&R or m in('call','jmp') or m.startswith('ret') or m=='int3': continue
        if m[0]=='j': todo.append(i.operands[0].imm)
        todo.append(p+i.size)
    memo[k]=res; return res
F=[f for f in glob.glob(C+'/own/**/*.*',recursive=True) if f.endswith(('.cpp','.h','.inc'))]; T={f:open(f,encoding='latin1').read() for f in F}; K=collections.defaultdict(dict); ALL=collections.defaultdict(set)
for f,t in T.items():
    for q,v in re.findall(r'\b(k\w+)\s*=\s*0x0*([0-9A-Fa-f]{6,7})\b',t): K[f][q]=int(v,16); ALL[q].add(int(v,16))
STREAM={0xBD2F10,0xBD2FC0,0xBD2FD0,0xBD2F40,0xA94C50,0x4C0890}   # ecx is a value there and 0 is proper: the random stream (streams.py), shaking on or off, the controlled unit
bad=0; seen=0; unknown=0
for f,t in sorted(T.items()):
    for m in re.finditer(r'\b(call\w*)\s*(?:<[^;(]*?>)?\(\s*([\w:]+)\s*,\s*(0|nullptr)\s*([,)])',t):
        if m[1] not in('call','callFloat','callRegisters','callFloatRegisters','callExact'): continue
        name=m[2].split('::')[-1]; a=[int(name,16)] if name.startswith('0x') else [K[f][name]] if name in K[f] else [] if len(ALL.get(name,()))!=1 else sorted(ALL[name])
        if not a: unknown+=1; print('by hand:',name,os.path.basename(f),' '.join('%X'%v for v in ALL.get(name,()))); continue
        seen+=1
        for v in a:
            if v not in STREAM and uses(v,ECX)=='uses': bad+=1; l=t.count('\n',0,m.start())+1; print('NO OBJECT %06X %s:%d  %s'%(v,f[len(C)+1:].replace('\\','/'),l,t.splitlines()[l-1].strip()[:150]))
print('calls with object 0:',seen,'| wrong:',bad,'| name not resolved:',unknown)
