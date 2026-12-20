import sys,ctypes as C
dll=sys.argv[1]; dh=C.WinDLL('dbghelp'); H=C.c_void_p(0x4242)
class SYM(C.Structure): _fields_=[('S',C.c_ulong),('T',C.c_ulong),('R',C.c_uint64*2),('I',C.c_ulong),('Size',C.c_ulong),('MB',C.c_uint64),('F',C.c_ulong),('V',C.c_uint64),('A',C.c_uint64),('Rg',C.c_ulong),('Sc',C.c_ulong),('Tag',C.c_ulong),('NL',C.c_ulong),('MNL',C.c_ulong),('Name',C.c_char*1024)]
class LINE(C.Structure): _fields_=[('S',C.c_ulong),('K',C.c_void_p),('N',C.c_ulong),('F',C.c_char_p),('A',C.c_uint64)]
dh.SymSetOptions(0x12); dh.SymInitialize(H,dll.rsplit('\\',1)[0].encode(),False); dh.SymLoadModuleEx.argtypes=[C.c_void_p,C.c_void_p,C.c_char_p,C.c_char_p,C.c_uint64,C.c_ulong,C.c_void_p,C.c_ulong]; dh.SymLoadModuleEx.restype=C.c_uint64
B=0x10000000; print('base',hex(dh.SymLoadModuleEx(H,None,dll.encode(),None,B,0,None,0))); dh.SymFromAddr.argtypes=[C.c_void_p,C.c_uint64,C.c_void_p,C.c_void_p]; dh.SymGetLineFromAddr64.argtypes=[C.c_void_p,C.c_uint64,C.c_void_p,C.c_void_p]
for a in sys.argv[2:]:
    s=SYM(); s.S=88; s.MNL=1000; d=C.c_uint64(); r=dh.SymFromAddr(H,B+int(a,16),C.byref(d),C.byref(s)); l=LINE(); l.S=C.sizeof(LINE); e=C.c_ulong(); q=dh.SymGetLineFromAddr64(H,B+int(a,16),C.byref(e),C.byref(l)); print(a,s.Name.decode('latin1')[:140] if r else '?','+%X'%d.value,(l.F.decode('latin1').split('\\')[-1],l.N) if q else '')
