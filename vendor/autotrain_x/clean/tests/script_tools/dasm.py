import sys,struct,capstone
d=open(r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\obj\bsp_guest.exe','rb').read(); p=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,p+6)[0]; o=p+24+struct.unpack_from('<H',d,p+20)[0]; B=struct.unpack_from('<I',d,p+52)[0]
def at(va):
    for i in range(n):
        vs,v,rs,r=struct.unpack_from('<IIII',d,o+40*i+8)
        if v<=va-B<v+max(vs,rs): return r+va-B-v
a,e=int(sys.argv[1],16),int(sys.argv[2],16)
for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(d[at(a):at(a)+e-a],a): print('%X %s %s'%(i.address,i.mnemonic,i.op_str))
