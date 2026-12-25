import struct,capstone,re,glob,os,bisect,sys
d=open('C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe','rb').read()
pe=struct.unpack_from('<I',d,60)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,so+40*i) for i in range(ns)]
def off(va):
    r=va-0x400000
    for n,vs,vaa,rs,ro in secs:
        if vaa<=r<vaa+max(vs,rs): return ro+r-vaa
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
o0=off(0x401000); sites=[]
for p in range(o0,o0+0x8E1000):
    if d[p]==0xE8:
        t=(struct.unpack_from('<i',d,p+1)[0]+p+5-o0+0x401000)&0xffffffff
        if t in(0xC0F700,0xBF9410): sites.append((p-o0+0x401000,t))
# function starts: out_fn.txt of the register test
starts=sorted(int(l,16) for l in open(sys.argv[1]))   # starts.txt (function starts of the register test), given on the command line
reg={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('D:/BSP_work/k5/reg1/out_registered.txt')}
win={}
for l in open('D:/BSP_work/k5/reg1/out_rows.txt'):
    a,m,_,on=l.rstrip('\n').split('\t'); 
    if on=='1': win.setdefault(a,[]).append(m)
res={}
for s,t in sites:
    # skip prologue chkstk: mov eax, imm right before and within first 16 bytes of a function
    f=starts[bisect.bisect_right(starts,s)-1]
    prev=list(md.disasm(d[off(s-5):off(s)],s-5))
    const= len(prev)==1 and prev[0].mnemonic=='mov' and prev[0].op_str.startswith('eax, 0x')
    if t==0xBF9410 and const and s-f<0x20: continue
    res.setdefault(f,[]).append((s,t,const))
for f,v in sorted(res.items()):
    a='%08X'%f
    print('%s\t%s\t%s\t%s'%(a,','.join('%X%s'%(s,'' if t==0xC0F700 else '(chk%s)'%('c' if c else 'v')) for s,t,c in v),'+'.join(win.get(a,['-'])),reg.get(a,'-')))
