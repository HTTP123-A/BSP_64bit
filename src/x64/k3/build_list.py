# build_list.py LIST [J] : port.py build for the module names in LIST (too many for one command line). Idle; port.py's run_lock compiler slots.
import ctypes, os, sys, concurrent.futures as F
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, W + '/clean'); os.chdir(W)
import port
names = [l.strip() for l in open(sys.argv[1]) if l.strip()]
with F.ThreadPoolExecutor(int(sys.argv[2]) if len(sys.argv) > 2 else 8) as p:
    for n, k, e in p.map(port.build, names): print(n, 'entries', k, 'FAILED\n' + e if e else 'ok', flush=True)
