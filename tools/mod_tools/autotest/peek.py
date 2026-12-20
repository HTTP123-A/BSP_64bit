# python peek.py ADDR... : read only. Disassembles ~0x90 bytes before each address of out\game's exe and shows string operands
import sys,struct,re
from capstone import *
F=r'C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game\bsp_hybrid.exe'; b=open(F,'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(n)]
def off(v):
    v-=0x400000
    for vs,va,rs,ro in S:
        if va<=v<va+max(vs,rs) and v-va<rs: return ro+v-va
def st(v):
    q=off(v) if 0x400000<v<0x2000000 else None
    if q is None: return ''
    m=re.match(rb'[ -~]{4,160}',b[q:q+160]); return m.group().decode() if m else ''
md=Cs(CS_ARCH_X86,CS_MODE_32)
for a in sys.argv[1:]:
    a=int(a,16); best=[]
    for back in range(0x90,0x70,-1):
        I=list(md.disasm(b[off(a)-back:off(a)+16],a-back))
        if any(i.address==a for i in I) and len(I)>len(best): best=I
    print('==',hex(a))
    for i in best:
        t=' '.join(st(int(x,16)) for x in re.findall(r'0x[0-9a-f]{6,8}',i.op_str)); print(f'{i.address:08X} {i.mnemonic} {i.op_str}'+(f'   ; "{t.strip()}"' if t.strip() else ''))
