# dis.py ADDRESS [bytes] : the exe's code there
import capstone,struct,sys,os
os.chdir(os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..')); d=open('obj/bsp_guest.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; o=struct.unpack_from('<H',d,pe+20)[0]; b=struct.unpack_from('<I',d,pe+52)[0]; a=int(sys.argv[1],16); n=int(sys.argv[2],0) if len(sys.argv)>2 else 0x80
for i in range(ns):
    vs,v,rs,rp=struct.unpack_from('<IIII',d,pe+24+o+40*i+8)
    if v<=a-b<v+max(vs,rs):
        for x in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(d[rp+a-b-v:rp+a-b-v+n],a):
            if x.mnemonic=='int3': break
            print('%X %s %s'%(x.address,x.mnemonic,x.op_str))
