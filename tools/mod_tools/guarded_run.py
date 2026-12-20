# guarded_run.py (L 13/12, after our jobs took 6.5 GB and the user's game fell to 21 fps): runs one background job so that it can't disturb the user's game.
#   python -I guarded_run.py [--mem-mb 3000] [--wait-only] [--log FILE] -- <command ...>
# 1. Waits until no bsp_hybrid.exe runs from hybrid\out\game (checked every 20 s; then 60 s more, in case the user restarts it).
# 2. Starts the command in a Windows job object: idle priority for the WHOLE process tree (children can't raise it), at most --mem-mb for the tree together,
#    everything is killed when this script ends or is killed.
# 3. Game starts while the job runs -> the whole tree is stopped within 5 s, then waits again and starts the command anew (jobs continue from their files).
# 4. SPEED MEASUREMENTS (coordinator 13/12): while MOD\pipeline\MEASURE_ON_MAIN.txt exists or a test copy's game runs on this PC, builds / tests started through
#    this script wait and are stopped like for the user's game. --agent (the Codex / claude2 runners: they mostly read and write text) goes on, but capped at 2 % CPU.
#    NOT for Codex: its commands run under a sandbox account outside our job object, the cap doesn't reach them, so run_codex_loop.ps1 waits like a build.
# 5. 14/12 01:00, the user: "keep building while I use the PC", "draft, test on the laptop while I play". So the user's game no longer stops the jobs: they go on at idle
#    priority, capped at 20 % CPU each (two jobs = 40 %), and a new one only starts with 4 GB of free memory. The file MOD\pipeline\PAUSE_WHILE_PLAYING.txt brings rules 1 and 3 back at once.
# Exit code = the command's. If the game's path can't be read, any bsp_hybrid.exe counts (safe side).
import ctypes as C, os, subprocess, sys, time
from ctypes import wintypes as W
C.windll.kernel32.SetErrorMode(0x8003)   # coordinator 13/12: a crashing test program must not open an error window on the user's desktop (children inherit this)
GAME = (r'C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game\bsp_hybrid.exe'.lower(), r'C:\BSP\BSP_Source\out\game\bsp_hybrid.exe'.lower())  # coordinator 13/12: the user plays from either
k = C.WinDLL('kernel32', use_last_error=True)
k.CreateToolhelp32Snapshot.restype = W.HANDLE; k.OpenProcess.restype = W.HANDLE; k.CreateJobObjectW.restype = W.HANDLE
for f, a in (('Process32FirstW', [W.HANDLE, C.c_void_p]), ('Process32NextW', [W.HANDLE, C.c_void_p]), ('CloseHandle', [W.HANDLE]),
             ('QueryFullProcessImageNameW', [W.HANDLE, W.DWORD, W.LPWSTR, C.c_void_p]), ('CreateJobObjectW', [C.c_void_p, W.LPCWSTR]),
             ('SetInformationJobObject', [W.HANDLE, C.c_int, C.c_void_p, W.DWORD]), ('AssignProcessToJobObject', [W.HANDLE, W.HANDLE]),
             ('TerminateJobObject', [W.HANDLE, W.UINT])): getattr(k, f).argtypes = a
class PE(C.Structure):
    _fields_ = [('dwSize', W.DWORD), ('cntUsage', W.DWORD), ('pid', W.DWORD), ('heap', C.c_size_t), ('mod', W.DWORD), ('threads', W.DWORD), ('ppid', W.DWORD), ('pri', W.LONG), ('flags', W.DWORD), ('exe', C.c_wchar * 260)]
FLAG = r'C:\BSP\Battlestation Pacifics\MOD\pipeline\MEASURE_ON_MAIN.txt'
AGENT = False
PAUSE = r'C:\BSP\Battlestation Pacifics\MOD\pipeline\PAUSE_WHILE_PLAYING.txt'
PLAY_CAP = 2000   # 1/100 percent of the whole PC, per job, while the user plays (user 14/12: 30-40 % in total is fine; usually two jobs run)
def game(): return (os.path.exists(PAUSE) and running(True)) or (not AGENT and measuring())
def free_gb():
    class M(C.Structure): _fields_ = [('len', W.DWORD), ('load', W.DWORD)] + [(n, C.c_ulonglong) for n in ('tp', 'ap', 'tf', 'af', 'tv', 'av', 'x')]
    m = M(); m.len = C.sizeof(M); k.GlobalMemoryStatusEx(C.byref(m)); return m.ap / 2**30
def blocked(): return game() or (running(True) and free_gb() < 4)
LOCK = r'C:\BSP\Battlestation Pacifics\MOD\analysis\GAME_LOCK.txt'
def harbour():   # auto-test's speed series holds this lock, also between two passes
    try: return open(LOCK, errors='replace').read(60).upper().lstrip('\ufeff').startswith('PIPE-HARBOUR')
    except OSError: return False
SPEED_ONLY = False   # --speed-only (Codex, coordinator 13/12 11:40): ordinary test flights don't stop it, speed measurements and the user's game do
def measuring(): return os.path.exists(FLAG) or harbour() or (not SPEED_ONLY and running(False))
def running(user):   # user: the installed build; else: a test copy
    s = k.CreateToolhelp32Snapshot(2, 0); e = PE(); e.dwSize = C.sizeof(PE); ok = k.Process32FirstW(s, C.byref(e)); hit = False
    while ok and not hit:
        if e.exe.lower().startswith('bsp_hybrid') and e.exe.lower().endswith('.exe'):
            h = k.OpenProcess(0x1000, False, e.pid); p = ''
            if h:
                b = C.create_unicode_buffer(1024); n = W.DWORD(1024)
                if k.QueryFullProcessImageNameW(h, 0, b, C.byref(n)): p = b.value.lower()
                k.CloseHandle(h)
            hit = (not p and e.exe.lower() == 'bsp_hybrid.exe') or p in GAME if user else bool(p) and p not in GAME and '\\mod\\hybrid\\out\\' in p
        ok = k.Process32NextW(s, C.byref(e))
    k.CloseHandle(s); return hit
class BASIC(C.Structure):
    _fields_ = [('a', C.c_longlong), ('b', C.c_longlong), ('flags', W.DWORD), ('mn', C.c_size_t), ('mx', C.c_size_t), ('active', W.DWORD), ('aff', C.c_size_t), ('pri', W.DWORD), ('sched', W.DWORD)]
class EXT(C.Structure):
    _fields_ = [('basic', BASIC), ('io', C.c_ulonglong * 6), ('procmem', C.c_size_t), ('jobmem', C.c_size_t), ('peakproc', C.c_size_t), ('peakjob', C.c_size_t)]
def job(mb):
    j = k.CreateJobObjectW(None, None); x = EXT()
    x.basic.flags = 0x2000 | 0x20 | 0x200   # KILL_ON_JOB_CLOSE | PRIORITY_CLASS | JOB_MEMORY
    x.basic.pri = 0x40; x.jobmem = mb << 20  # IDLE_PRIORITY_CLASS
    if not k.SetInformationJobObject(j, 9, C.byref(x), C.sizeof(x)): raise C.WinError(C.get_last_error())
    return j
def cap(j, rate):   # JobObjectCpuRateControlInformation: hard cap in 1/100 percent of the whole PC
    v = (W.DWORD * 2)(0x1 | 0x4 if rate else 0, rate)
    return bool(k.SetInformationJobObject(j, 15, C.byref(v), 8))
def wait(say):
    told = False
    while True:
        if not blocked():
            if not told: return
            time.sleep(60)
            if not blocked(): say('going on'); return
        if not told: say('the game (pause file / less than 4 GB free) or a measurement is running: waiting'); told = True
        time.sleep(20)
def main():
    a = sys.argv[1:]; cmd = a[a.index('--') + 1:] if '--' in a else []; opt = a[:a.index('--')] if '--' in a else a
    mb = int(opt[opt.index('--mem-mb') + 1]) if '--mem-mb' in opt else 3000; log = opt[opt.index('--log') + 1] if '--log' in opt else None
    global AGENT, SPEED_ONLY; AGENT = '--agent' in opt; SPEED_ONLY = '--speed-only' in opt
    def say(t):
        t = time.strftime('%H:%M:%S ') + 'guard: ' + t; print(t, flush=True)
        if log: open(log, 'a', encoding='utf-8').write(t + '\n')
    while True:
        wait(say)
        if '--wait-only' in opt: return 0
        j = job(mb); p = subprocess.Popen(cmd, stdin=subprocess.DEVNULL, creationflags=0x4)   # CREATE_SUSPENDED: no child can escape the job
        if not k.AssignProcessToJobObject(j, W.HANDLE(int(p._handle))): k.TerminateJobObject(j, 1); p.kill(); raise C.WinError(C.get_last_error())
        C.WinDLL('ntdll').NtResumeProcess(W.HANDLE(int(p._handle)))
        slow = 0
        while p.poll() is None and not (stop := game()):
            m = 200 if AGENT and measuring() else PLAY_CAP if running(True) else 0
            if m != slow:
                slow = m; ok = cap(j, m); say((f'capped at {m // 100} % CPU' if m else 'full speed') + ('' if ok else ' FAILED'))
            time.sleep(5)
        if p.poll() is None and stop:
            k.TerminateJobObject(j, 75); p.wait(); k.CloseHandle(j); say('game started: job stopped, it goes on after the game'); continue
        k.CloseHandle(j); return p.returncode
if __name__ == '__main__': sys.exit(main())
