# capped.py PROGRAM ARGS...: runs a test with at most 1 GB of memory and 150 s (Job object; child processes count, too), at idle priority
import sys,subprocess,ctypes,struct
k=ctypes.windll.kernel32; k.CreateJobObjectW.restype=ctypes.c_void_p; j=ctypes.c_void_p(k.CreateJobObjectW(None,None)); b=bytearray(144)
struct.pack_into('<I',b,16,0x200|0x100|0x2000); struct.pack_into('<QQ',b,112,1<<30,1<<30)      # process memory, job memory, end everything with the job
if not k.SetInformationJobObject(j,9,(ctypes.c_char*144).from_buffer(b),144): sys.exit('no cap: not started')
p=subprocess.Popen([__import__("os").path.abspath(sys.argv[1])]+sys.argv[2:],creationflags=0x44)                       # idle, suspended
if not k.AssignProcessToJobObject(j,ctypes.c_void_p(int(p._handle))): p.kill(); sys.exit('no cap: not started')
ctypes.windll.ntdll.NtResumeProcess(ctypes.c_void_p(int(p._handle)))
try: sys.exit(p.wait(150))
except subprocess.TimeoutExpired: k.TerminateJobObject(j,9); sys.exit('time limit')
