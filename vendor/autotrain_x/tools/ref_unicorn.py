# reference: the exe's own bytes in Unicorn (MOD\migrate\lua\vm64\tools\exevm.py), same calls as proto/main.cpp
import sys,struct,hashlib,time
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\migrate\lua\vm64\tools')
from exevm import ExeLua,A
H=r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64'
out=[]
def hexv(t,v):
    if t=='number': return 'n:%016x(%.17g)'%(struct.unpack('<Q',v)[0],struct.unpack('<d',v)[0])
    if t=='string': return 's:'+v.decode('latin-1')
    return t
def cap(vm,L):
    out.append('cap '+' | '.join(hexv(*vm.tvalue(vm.stack_slot(L,i))) for i in range(1,vm.nargs(L)+1))); return 0
I=lambda *a:struct.pack('<%dI'%len(a),*[x&0xffffffff for x in a])
for pc in('pc24','pc53'):
    t0=time.time(); vm=ExeLua(pc,r'C:\BSP\BSP_Source\out\ref\bsp.exe'); vm.open(); vm.register('__cap',cap); u=vm.cpu
    out.append('== '+pc); e=vm.run(open(H+r'\proto\script.lua','rb').read()); out.append('script error: '+str(e and e.decode()))
    def mem(n):
        p=vm.heap.malloc(n); u.mem_write(p,bytes((n+15)&~15)); return p
    def cs(s): p=mem(len(s)+1); u.mem_write(p,s+b'\0'); return p
    def z(p):
        b=bytes(u.mem_read(p,4096)); return b[:b.index(0)].decode('latin-1')
    owner=mem(0x600); vm.fastcall(0xB66C00,owner,0,I(vm.L))
    ss=mem(0x600); buf=mem(0x10000); vm.w32(ss+0x50C,buf); vm.w32(0x109CECC,ss)
    g,o2,o3=mem(0x20),mem(0x20),mem(0x20)
    vm.fastcall(0xB67980,owner,0,I(g)); vm.fastcall(0xB67800,g,0,I(o2,cs(b'T'))); vm.fastcall(0xB67800,g,0,I(o3,cs(b'K')))
    def flush(n):
        k=vm.r32(ss+0x520); out.append('%s %d bytes\n%s'%(n,k,bytes(u.mem_read(buf,k)).decode('latin-1'))); vm.w32(ss+0x520,0)
    vm.fastcall(0x43C530,o2,0,I(5,0)); flush('DumpSourceText')
    w=mem(0x10); vm.w32(w,0xCE4104); vm.fastcall(0x435D30,0,0,I(w,o3,o2)); flush('WriteArchive')
    for kind in (0,1,3,6,7,9,10):
        p=mem(0x30); u.mem_write(p,I(0,kind,0)+struct.pack('<3f',1234.56789,-0.001,3e7)+I(0,0)); r=vm.fastcall(0x8F0E20,p,0); out.append('prop %d %s'%(kind,z(r) if r else 0))
    def hh(a,n): return hashlib.md5(bytes(u.mem_read(a,n))).hexdigest()
    heap=vm.heap.next-0x10000000
    out.append('memory .data %s heap %X %s'%(hh(0xE18000,0x109F800-0xE18000),heap,hh(0x10000000,heap)))
    open(H+r'\out\ref_%s.bin'%pc,'wb').write(bytes(u.mem_read(0xE08000,0x109F800-0xE08000))+bytes(u.mem_read(0x10000000,heap)))
    print(pc,'%.1f s'%(time.time()-t0),flush=True)
open(H+r'\out\ref.txt','w',encoding='utf-8',newline='\n').write('\n'.join(out)+'\n')
