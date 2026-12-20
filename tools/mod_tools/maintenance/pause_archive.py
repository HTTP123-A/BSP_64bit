# python pause_archive.py stop|go : freezes / continues archive_hybrid_out.py (the owner plays)
import sys,ctypes,subprocess,json
n=ctypes.windll.ntdll; k=ctypes.windll.kernel32; k.OpenProcess.restype=ctypes.c_void_p
o=subprocess.run(['powershell','-NoProfile','-Command',"$a=Get-CimInstance Win32_Process -Filter \"Name='python.exe'\"; $r=$a|?{$_.CommandLine -like '*archive_hybrid_out*'}|%{$_.ProcessId}; $a|?{$r -contains $_.ProcessId -or $r -contains $_.ParentProcessId}|%{$_.ProcessId}"],capture_output=True,text=True).stdout.split()
f=n.NtSuspendProcess if sys.argv[1]=='stop' else n.NtResumeProcess
for p in o:
    h=k.OpenProcess(0x0800,False,int(p))
    if h: f(ctypes.c_void_p(h)); k.CloseHandle(ctypes.c_void_p(h))
print(sys.argv[1],len(o),'processes')
