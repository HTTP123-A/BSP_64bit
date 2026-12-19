"""playing_wait.py: the main PC is the owner's gaming PC (24 GB; background jobs once dropped fps 57 -> 22). Before each gate step: wait while the game runs.
C:\\BSP\\BSP_Source\\tools\\build\\playing.py answers 0 = playing (or not sure), 1 = not playing; any other code (lane D: 2 = error) = unknown, wait too.
Also puts this process (and so its children) at IDLE priority. Heavy work stays on big / A40 / pctest. (16.12 fault-sim agent 4, coordinator rule)"""
import os, subprocess, sys, time
PLAYING = r'C:\BSP\BSP_Source\tools\build\playing.py'
def idle_priority():
    if os.name == 'nt':
        import ctypes; k = ctypes.windll.kernel32; k.GetCurrentProcess.restype = ctypes.c_void_p; k.SetPriorityClass.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
        k.SetPriorityClass(k.GetCurrentProcess(), 0x40)   # IDLE_PRIORITY_CLASS, inherited by child processes
WAITED = [0.0]   # seconds this process spent waiting for the game (18.12 faultsim3: the gate report separates work time from waiting)
def wait_not_playing(what=''):
    said = False; t0 = time.time()
    while True:
        try: rc = subprocess.run([sys.executable, '-B', PLAYING], capture_output=True, timeout=60).returncode
        except Exception: rc = -1
        if rc == 1: WAITED[0] += time.time() - t0 if said else 0; return
        if not said: print('%s waiting: game running or unknown (playing.py exit %s)%s' % (time.strftime('%H:%M'), rc, (' before ' + what) if what else ''), flush=True); said = True
        time.sleep(60)
