# playing.py - is a program running that was started from one of the folders in local.json ("owner_folders")?  Answers 0 = yes (a game process runs, or its path cannot be read), 1 = no, really nothing runs, 2 = this script failed (error printed): NOT a safe answer.
# Only exit 1 means "closed". Every caller must install/write only on exactly 1 (!= 1 -> do not write).
# Asks Windows directly, without PowerShell: process list, then the full path of every process whose name fits.
import ctypes, json, os, sys
sys.excepthook = lambda t, v, tb: (print('playing.py: INTERNAL ERROR at load (%s: %s): do not install' % (t.__name__, v), file=sys.stderr), os._exit(2))   # a Python crash is exit 1 by default = would read as closed
from ctypes import wintypes as w
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); K = ctypes.WinDLL('kernel32', use_last_error=True)
NAMES = ('bsp.exe', 'bsp_hybrid.exe', 'battlestationspacific.exe', 'boot.exe', 'bsp64.exe'); START = 'battlestations'
class Entry(ctypes.Structure):
    _fields_ = [('size', w.DWORD), ('usage', w.DWORD), ('pid', w.DWORD), ('heap', ctypes.c_void_p), ('module', w.DWORD), ('threads', w.DWORD), ('parent', w.DWORD), ('base', w.LONG), ('flags', w.DWORD), ('name', w.WCHAR * 260)]
K.CreateToolhelp32Snapshot.restype = K.OpenProcess.restype = w.HANDLE; K.Process32FirstW.argtypes = K.Process32NextW.argtypes = [w.HANDLE, ctypes.POINTER(Entry)]
K.QueryFullProcessImageNameW.argtypes = [w.HANDLE, w.DWORD, w.LPWSTR, ctypes.POINTER(w.DWORD)]; K.CloseHandle.argtypes = [w.HANDLE]
def processes():
    s = K.CreateToolhelp32Snapshot(2, 0); e = Entry(); e.size = ctypes.sizeof(Entry); ok = K.Process32FirstW(s, e)
    while ok: yield e.pid, e.parent, e.name; ok = K.Process32NextW(s, e)
    K.CloseHandle(s)
def path(pid):
    h = K.OpenProcess(0x1000, False, pid)
    if not h: return None
    b = ctypes.create_unicode_buffer(1024); n = w.DWORD(1024); ok = K.QueryFullProcessImageNameW(h, 0, b, n); K.CloseHandle(h); return b.value if ok else None
def main():
    folders = [f.lower().rstrip('\\') + '\\' for f in json.load(open(ROOT + '/local.json'))['owner_folders']]
    for pid, parent, name in processes():
        if name.lower() in NAMES or name.lower().startswith(START):
            p = path(pid); print(pid, parent, name, p)
            if p is None or any(p.lower().startswith(f) for f in folders): sys.exit(0)
    sys.exit(1)

if __name__ == '__main__':
    try:
        main()
    except SystemExit:
        raise
    except Exception as x:                                   # 16/12: a crash used to exit 1 (= closed). Now 2 with the error printed; never 1.
        print('playing.py: INTERNAL ERROR, cannot tell (%s: %s): do not install' % (type(x).__name__, x), file=sys.stderr)
        sys.exit(2)
