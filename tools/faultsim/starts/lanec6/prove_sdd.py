# scalar deleting destructor proof: exe bytes match the MSVC template exactly; the C++ text is the plain-form template calling the same D and free.
import re,sys,struct,capstone,glob
d=open('C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe','rb').read()
pe=struct.unpack_from('<I',d,60)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,so+40*i) for i in range(ns)]
def off(va):
    r=va-0x400000
    for n,vs,vaa,rs,ro in secs:
        if vaa<=r<vaa+max(vs,rs): return ro+r-vaa
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
A={}
for l in open('C:/BSP/laneC6_wt/src/x64/clean/own/exe/addresses.h',encoding='utf-8'):
    m=re.match(r'\s*inline constexpr uint32_t (\w+) = 0x([0-9A-Fa-f]+);',l)
    if m: A.setdefault(m.group(1),set()).add(int(m.group(2),16))
texts={}
for f in glob.glob('C:/BSP/laneC6_wt/src/x64/clean/own/lanec_*/*.cpp'):
    s=open(f,encoding='utf-8',errors='replace').read()
    for m in re.finditer(r'^// ([0-9A-F]{6,8})\n(.*?)(?=^// [0-9A-F]{6,8}\n|^x32::Rep rows|\Z)',s,re.M|re.S): texts[int(m.group(1),16)]=m.group(2)
pat=['push esi','mov esi, ecx','call D','test byte ptr [esp + 8], 1','je J','push esi','call 0xbf6989','add esp, 4','mov eax, esi','pop esi','ret 4']
for l in open(sys.argv[1]):
    v=int(l.split()[0],16); o=off(v); ins=list(md.disasm(d[o:o+64],v))[:11]
    s=['%s %s'%(i.mnemonic,i.op_str) for i in ins]; ok=len(s)==11; D=None; F=None
    for p,q in zip(pat,s):
        if p=='call D' and q.startswith('call 0x'): D=int(q[5:],16); continue
        if p=='je J' and q=='je 0x%x'%ins[8].address: continue
        if p=='call 0xbf6989' and q in('call 0xbf6989','call 0xbf65ac'): F=int(q[5:],16); continue
        if p!=q: ok=False
    t=texts.get(v,'')
    calls=re.findall(r'enter\(c, entry - (\d), game::exe::fn::(?:\w+::)*(\w+), game::exe::fn::(?:\w+::)*\w+ \+ 0x(\w+)\)',t)
    tok=ok and len(calls)==2 and D in A.get(calls[0][1],()) and calls[0][0]=='4' and calls[0][2]=='8' and F in A.get(calls[1][1],()) and calls[1][0]=='8' and calls[1][2]=='15' \
        and 'if ((part<u8>(arg1, 0) & 1) == 0) goto' in t and 'eax = esi;' in t and 'esi = word4;' in t and 'c.esp = entry + 8; return;' in t and 'word8 = esi;' in t and 'esi = ecx;' in t and 'word4 = esi;' in t
    print('%08X\t%s\t%s'%(v,'SDD_PROVEN' if tok else ('exe-template' if ok else '-'),'%X'%D if D else ''))
