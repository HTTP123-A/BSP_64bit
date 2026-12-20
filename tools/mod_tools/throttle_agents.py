# throttle_agents.py (L 13/12): one-time helper for agent jobs that were started before guarded_run.py knew --agent: caps each running tree at 2 % CPU while a measurement runs.
# Ends when none of them is left. Stops nothing. New jobs don't need it.
import ctypes as C, os, sys, time, json, subprocess
from ctypes import wintypes as W
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import guarded_run as g
def trees():
    q = "Get-CimInstance Win32_Process | Select-Object ProcessId,ParentProcessId,CommandLine | ConvertTo-Json -Compress"
    P = json.loads(subprocess.run(['powershell', '-NoProfile', '-Command', q], capture_output=True, text=True, errors='replace').stdout)
    kids = {}
    for p in P: kids.setdefault(p['ParentProcessId'], []).append(p['ProcessId'])
    out = {}
    for p in P:
        c = p['CommandLine'] or ''
        if 'guarded_run.py' in c and ('run_codex_loop' in c or 'run_job.ps1' in c) and '--agent' not in c and 'python' in c.split('-I')[0].lower():
            todo, s = list(kids.get(p['ProcessId'], [])), []
            while todo: x = todo.pop(); s.append(x); todo += kids.get(x, [])
            out[p['ProcessId']] = s
    return out
jobs, old = {}, None
while True:
    m = g.measuring()
    if m != old or m:
        T = trees()
        if not T: print('no old jobs left', flush=True); break
        n = 0
        for root, pids in T.items():
            if root not in jobs: jobs[root] = (g.k.CreateJobObjectW(None, None), set())
            j, inside = jobs[root]
            for pid in pids:
                if pid in inside: continue
                h = g.k.OpenProcess(0x0101, False, pid)   # SET_QUOTA | TERMINATE, needed to assign
                if h:
                    if g.k.AssignProcessToJobObject(j, h): inside.add(pid); n += 1
                    g.k.CloseHandle(h)
            ok = g.cap(j, m)
        if m != old or n: print(time.strftime('%H:%M:%S'), 'measuring' if m else 'free', len(T), 'trees,', n, 'processes added, cap ok', ok, flush=True)
        old = m
    time.sleep(20)
