"""nowin.py: no console window from our tools, ever (the PC has a person working at it).
`import nowin` (or nowin.install()) makes every subprocess.Popen/run/call of this process start with CREATE_NO_WINDOW on Windows:
  - flags without a console choice get CREATE_NO_WINDOW (a console program started by a process that has no console - pythonw, Task Scheduler,
    a detached gate - otherwise gets its own visible window);
  - DETACHED_PROCESS / CREATE_NEW_CONSOLE are replaced by CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP: DETACHED_PROCESS makes CREATE_NO_WINDOW void
    and leaves the child with no console at all, so each of ITS children (git, ssh, cl, python ..) flashes a window. A hidden console is inherited
    by them, and the child still outlives the parent (no job object is involved).
Checked by tools/checks/no_console_windows.py."""
import os, subprocess
NO_WINDOW, DETACHED, NEW_CONSOLE, NEW_GROUP = 0x08000000, 0x00000008, 0x00000010, 0x00000200
def flags(f=0):
    if os.name != 'nt': return f
    if f & (DETACHED | NEW_CONSOLE): f = (f & ~(DETACHED | NEW_CONSOLE)) | NEW_GROUP
    return f | NO_WINDOW
def install():
    if os.name != 'nt' or getattr(subprocess.Popen, '_nowin', False): return
    real = subprocess.Popen.__init__
    def init(self, *a, **k):
        k['creationflags'] = flags(k.get('creationflags', 0)); real(self, *a, **k)
    subprocess.Popen.__init__ = init; subprocess.Popen._nowin = True
install()
