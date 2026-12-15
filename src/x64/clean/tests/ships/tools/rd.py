import struct,sys
f=open(r'C:\BSP\BSP_Source\out\ref\bsp_hybrid.exe','rb').read(); pe=struct.unpack_from('<I',f,0x3c)[0]; n=struct.unpack_from('<H',f,pe+6)[0]; o=pe+24+struct.unpack_from('<H',f,pe+20)[0]
def rd(va,k):
    for i in range(n):
        vs,v,rs,r=struct.unpack_from('<IIII',f,o+40*i+8)
        if v<=va-0x400000<v+rs: return f[r+va-0x400000-v:][:k]
for a in sys.argv[1:]:
    va,k,t=(a.split(':')+['I'])[:3]; print(va,[hex(x) if t=='I' else x for x in struct.unpack('<%d%s'%(int(k),t),rd(int(va,16),int(k)*(1 if t=='B' else 4)))])
