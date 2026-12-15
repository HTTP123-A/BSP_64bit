# peek.py ADDRESS[:count] ... : 32-bit words of the running boot.exe (other program: PEEK=boot_b2.exe) (guest addresses are host addresses)
import ctypes as C,os,struct,sys,subprocess
p=[l.split()[1:2]+l.split()[4:5] for l in subprocess.run(['tasklist'],capture_output=True,text=True).stdout.splitlines() if l.startswith(os.environ.get('PEEK','boot.exe'))]; p.sort(key=lambda x:int(x[1].replace(',','').replace('.','')))
k=C.windll.kernel32; k.OpenProcess.restype=C.c_void_p; h=k.OpenProcess(0x10,0,int(p[-1][0]))
def r(a):
    b=C.create_string_buffer(4); n=C.c_size_t(); return struct.unpack('<I',b.raw)[0] if k.ReadProcessMemory(C.c_void_p(h),C.c_void_p(a),b,4,C.byref(n)) else 0
if __name__=='__main__':
    for x in sys.argv[1:]:
        a,_,n=x.partition(':'); A=0
        for i,t in enumerate(a.split('>')): A=(A and r(A))+int(t,16) if i else int(t,16)   # E188A8>5D4 = [[E188A8]+5D4]
        print(x,' '.join('%08X'%r(A+4*i) for i in range(int(n or 1))))
