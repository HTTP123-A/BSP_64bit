# host disassembly around an address of boot.exe
import sys,struct,capstone
a=int(sys.argv[1],16); d=open('boot.exe','rb').read(); B=0x3f0000
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
for i in range(n):
    vs,va,rs,ro=struct.unpack_from('<4I',d,o+40*i+8)
    if va<=a-B<va+rs: off=ro+a-B-va
m=capstone.Cs(3,8)
for s in range(140,156):
    L=list(m.disasm(d[off-s:off+40],a-s))
    if any(i.address==a for i in L) : break
for i in L: print('%X %s %s%s'%(i.address,i.mnemonic,i.op_str,'   <<<' if i.address==a else ''))
