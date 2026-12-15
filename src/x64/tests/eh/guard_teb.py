# guard_teb.py : does VirtualProtect(PAGE_GUARD) on memory that is not the stack change StackLimit (TEB+10h) of the calling thread? One thread, no game.
import ctypes as C
k=C.windll.kernel32; n=C.windll.ntdll
class TBI(C.Structure): _fields_=[('st',C.c_long),('teb',C.c_void_p),('pid',C.c_void_p),('tid',C.c_void_p),('aff',C.c_void_p),('pr',C.c_long),('bp',C.c_long)]
b=TBI(); n.NtQueryInformationThread(C.c_void_p(-2),0,C.byref(b),C.sizeof(b),None); t=lambda: [hex(C.c_uint64.from_address(b.teb+o).value) for o in(8,0x10,0x1478)]
k.VirtualAlloc.restype=C.c_void_p; k.VirtualAlloc.argtypes=[C.c_void_p,C.c_size_t,C.c_ulong,C.c_ulong]; k.VirtualProtect.argtypes=[C.c_void_p,C.c_size_t,C.c_ulong,C.POINTER(C.c_ulong)]
base=C.c_uint64.from_address(b.teb+8).value; lim=C.c_uint64.from_address(b.teb+0x10); print('stack',t()); o=C.c_ulong()
for name,at in(('anywhere',None),('above the stack',base+0x100000000&~0xffff),('close above',(base+0x200000)&~0xffff),('below 4 GB',0x20000000)):
    p=k.VirtualAlloc(at,0x40000,0x3000,4)
    if not p: print(name,'no memory there'); continue
    old=lim.value; r=k.VirtualProtect(p+0x10000,0x1000,0x104,C.byref(o)); now=lim.value; lim.value=old
    print('%-16s block %x guard -> %d, StackLimit %x -> %x %s'%(name,p,r,old,now,'CHANGED' if now!=old else 'same'))
