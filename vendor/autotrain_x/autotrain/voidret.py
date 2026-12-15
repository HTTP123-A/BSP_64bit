# taken from agents/sub/scene64/obj/tools/voidret.py (the scene lane); here: "or eax, -1" is no read
# voidret.py: rows of own/scene whose C++ function is void: does a caller in the exe read eax (or al, st0 is not looked at) after the call?
import re,glob,sqlite3,struct,capstone,sys,pickle
D=sqlite3.connect('C:/BSP/Battlestation Pacifics/MOD/agents/sub/fn_tools/ctx.db'); N=dict(D.execute('select va,n from f'))
b=open(r'C:\BSP\BSP_Source\out\ref\bsp_hybrid.exe','rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]; S=[struct.unpack_from('<IIII',b,so+40*i+8) for i in range(ns)]
def rd(v,n):
    v-=0x400000
    for vs,va,rs,ro in S:
        if va<=v<va+max(vs,rs): return b[ro+v-va:ro+v-va+n]
    return b''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
R=capstone.x86; EAX={R.X86_REG_EAX,R.X86_REG_AX,R.X86_REG_AL,R.X86_REG_AH}
rows={}
for g in [f for a in sys.argv[1:] for f in (glob.glob(a) if '*' in a else [a])] or glob.glob('*.cpp'):
    t=open(g,encoding='utf8').read(); void=set(re.findall(r'^\s*(?:template <[^\n]*?> )?(?:static |inline )?void (\w+)\(',t,re.M)); src=t
    for m in re.finditer(r'\{?0x([0-9A-F]{6}), "\w+", (?:"[^"]*", )?GAME_\w+\(\(?(\w+)',src): 
        if m[2] in void: rows[int(m[1],16)]=(g,m[2])
    for m in re.finditer(r'[A-Z_]+\(0x([0-9A-F]{6}), (?:"[^"]*", )?(\w+)',src):
        if m[2] in void: rows[int(m[1],16)]=(g,m[2])
text=next((va,ro,rs) for vs,va,rs,ro in S); va,ro,rs=text; code=b[ro:ro+rs]; base=0x400000+va
callers={}
for m in re.finditer(rb'[\xe8]',code):
    i=m.start()
    if i+5>len(code): continue
    to=base+i+5+struct.unpack_from('<i',code,i+1)[0]
    if to in rows: callers.setdefault(to,[]).append(base+i+5)
def reads(at):
    seen=0; todo=[at]; done=set()
    while todo and seen<60:
        a=todo.pop()
        for i in md.disasm(rd(a,80),a):
            if i.address in done: break
            done.add(i.address); seen+=1
            r,w=i.regs_access(); r=set(r); w=set(w)
            if i.mnemonic=='xor' and i.op_str in('eax, eax','al, al','ax, ax'): break
            if i.mnemonic=='or' and i.op_str=='eax, 0xffffffff' or i.mnemonic=='and' and i.op_str=='eax, 0': break      # sets eax, the old value does not matter
            if i.mnemonic=='call' or i.mnemonic.startswith('ret'): 
                if i.mnemonic=='call' and r&EAX: return '%X %s %s'%(i.address,i.mnemonic,i.op_str)
                return ('ret' if i.mnemonic.startswith('ret') else None)
            if r&EAX and not(i.mnemonic=='lahf' or i.mnemonic=='push' and False): return '%X %s %s'%(i.address,i.mnemonic,i.op_str)
            if w&EAX: break
            if i.mnemonic[0]=='j' and i.op_str.startswith('0x'):
                todo.append(int(i.op_str,16))
                if i.mnemonic=='jmp': break
    return None
print(len(rows),'void rows')
data={v for v in rows if b.count(struct.pack('<I',v))}
for v,(g,n) in sorted(rows.items()):
    L=list(md.disasm(rd(v,16*(N.get(v) or 30)),v))[:N.get(v) or 30]; last=next((i for i in reversed(L) if set(i.regs_access()[1])&EAX),None)
    out={reads(c) for c in callers.get(v,())}; hard=[o for o in out if o and o!='ret']
    if hard: print('READ  %X %s %s | exe last eax: %s | %s'%(v,g,n,last and last.mnemonic+' '+last.op_str,hard[:3]))
    elif last is not None and last.mnemonic=='mov' and re.match(r'eax, (esi|edi|ebx|ecx|ebp|edx|dword ptr \[esp)',last.op_str) and L.index(last)>=len(L)-9 : print(('VIRT ' if v in data else '')+'MAYBE %X %s %s | %s | ret follows in %s of %d callers'%(v,g,n,last.op_str,sum(o=='ret' for o in out),len(callers.get(v,()))))
