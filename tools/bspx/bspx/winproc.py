"""Windows helpers with ctypes only (no PowerShell, no pip): process list with full paths, "is this file locked",
who holds a file (Restart Manager), and a job object that caps the memory of a whole process tree.
Every function returns something harmless on Linux, so the module can be imported everywhere."""
import ctypes
import os

IS_WIN = os.name == 'nt'

if IS_WIN:
    from ctypes import wintypes as W
    K = ctypes.WinDLL('kernel32', use_last_error=True)

    class _PE(ctypes.Structure):
        _fields_ = [('size', W.DWORD), ('usage', W.DWORD), ('pid', W.DWORD), ('heap', ctypes.c_size_t), ('module', W.DWORD),
                    ('threads', W.DWORD), ('parent', W.DWORD), ('base', W.LONG), ('flags', W.DWORD), ('name', W.WCHAR * 260)]

    class _BASIC(ctypes.Structure):
        _fields_ = [('a', ctypes.c_longlong), ('b', ctypes.c_longlong), ('flags', W.DWORD), ('mn', ctypes.c_size_t), ('mx', ctypes.c_size_t),
                    ('active', W.DWORD), ('aff', ctypes.c_size_t), ('pri', W.DWORD), ('sched', W.DWORD)]

    class _EXT(ctypes.Structure):
        _fields_ = [('basic', _BASIC), ('io', ctypes.c_ulonglong * 6), ('procmem', ctypes.c_size_t), ('jobmem', ctypes.c_size_t),
                    ('peakproc', ctypes.c_size_t), ('peakjob', ctypes.c_size_t)]

    K.CreateToolhelp32Snapshot.restype = W.HANDLE
    K.CreateToolhelp32Snapshot.argtypes = [W.DWORD, W.DWORD]
    K.Process32FirstW.argtypes = K.Process32NextW.argtypes = [W.HANDLE, ctypes.POINTER(_PE)]
    K.OpenProcess.restype = W.HANDLE
    K.OpenProcess.argtypes = [W.DWORD, W.BOOL, W.DWORD]
    K.QueryFullProcessImageNameW.argtypes = [W.HANDLE, W.DWORD, W.LPWSTR, ctypes.POINTER(W.DWORD)]
    K.CloseHandle.argtypes = [W.HANDLE]
    K.CreateFileW.restype = W.HANDLE
    K.CreateFileW.argtypes = [W.LPCWSTR, W.DWORD, W.DWORD, W.LPVOID, W.DWORD, W.DWORD, W.HANDLE]
    K.CreateJobObjectW.restype = W.HANDLE
    K.CreateJobObjectW.argtypes = [W.LPVOID, W.LPCWSTR]
    K.SetInformationJobObject.argtypes = [W.HANDLE, ctypes.c_int, W.LPVOID, W.DWORD]
    K.AssignProcessToJobObject.argtypes = [W.HANDLE, W.HANDLE]
    K.TerminateJobObject.argtypes = [W.HANDLE, W.UINT]
    K.ResumeThread.argtypes = [W.HANDLE]
    INVALID = W.HANDLE(-1).value


def processes():
    """[(pid, name, full path or None)] of every process (path None when Windows does not tell us)."""
    if not IS_WIN:
        return []
    out = []
    s = K.CreateToolhelp32Snapshot(2, 0)
    e = _PE()
    e.size = ctypes.sizeof(_PE)
    ok = K.Process32FirstW(s, ctypes.byref(e))
    while ok:
        out.append((e.pid, e.name, None))
        ok = K.Process32NextW(s, ctypes.byref(e))
    K.CloseHandle(s)
    res = []
    for pid, name, _ in out:
        p = None
        h = K.OpenProcess(0x1000, False, pid)            # PROCESS_QUERY_LIMITED_INFORMATION
        if h:
            b = ctypes.create_unicode_buffer(1024)
            n = W.DWORD(1024)
            if K.QueryFullProcessImageNameW(h, 0, b, ctypes.byref(n)):
                p = b.value
            K.CloseHandle(h)
        res.append((pid, name, p))
    return res


def locked(path):
    """True when the file can not be opened for read+write with no sharing (another process holds it, or it is read only)."""
    if not IS_WIN:
        try:
            with open(path, 'r+b'):
                return False
        except OSError:
            return True
    h = K.CreateFileW(path, 0x80000000 | 0x40000000, 0, None, 3, 0x80, None)   # GENERIC_READ|WRITE, share none, OPEN_EXISTING
    if h == INVALID or h is None:
        return True
    K.CloseHandle(h)
    return False


def holders(paths):
    """Names and pids of the processes that hold any of these files (Restart Manager). [] when not known."""
    if not IS_WIN or not paths:
        return []
    try:
        rm = ctypes.WinDLL('rstrtmgr')

        class _UPI(ctypes.Structure):
            _fields_ = [('pid', W.DWORD), ('ft', W.FILETIME)]

        class _INFO(ctypes.Structure):
            _fields_ = [('proc', _UPI), ('app', W.WCHAR * 256), ('svc', W.WCHAR * 64), ('type', ctypes.c_int), ('status', W.DWORD),
                        ('session', W.DWORD), ('restartable', W.BOOL)]
        sess = W.DWORD()
        key = ctypes.create_unicode_buffer(64)
        if rm.RmStartSession(ctypes.byref(sess), 0, key):
            return []
        try:
            arr = (W.LPCWSTR * len(paths))(*paths)
            if rm.RmRegisterResources(sess, len(paths), arr, 0, None, 0, None):
                return []
            need = W.UINT(0)
            have = W.UINT(0)
            why = W.DWORD()
            rm.RmGetList(sess, ctypes.byref(need), ctypes.byref(have), None, ctypes.byref(why))
            if not need.value:
                return []
            info = (_INFO * need.value)()
            have = W.UINT(need.value)
            if rm.RmGetList(sess, ctypes.byref(need), ctypes.byref(have), info, ctypes.byref(why)):
                return []
            return ['%s %d' % (info[i].app, info[i].proc.pid) for i in range(have.value)]
        finally:
            rm.RmEndSession(sess)
    except (OSError, AttributeError):
        return []


IDLE, NORMAL = 0x40, 0x20


def job(mem_mb=None, priority=None):
    """A job object: everything in it ends when the handle is closed (or bspx dies); optional memory cap for the whole tree
    (allocations above it fail) and a priority class that children can not raise. -> handle"""
    j = K.CreateJobObjectW(None, None)
    if not j:
        raise ctypes.WinError(ctypes.get_last_error())
    x = _EXT()
    x.basic.flags = 0x2000                                  # KILL_ON_JOB_CLOSE
    if mem_mb:
        x.basic.flags |= 0x200                              # JOB_MEMORY
        x.jobmem = int(mem_mb) << 20
    if priority:
        x.basic.flags |= 0x20                               # PRIORITY_CLASS
        x.basic.pri = priority
    if not K.SetInformationJobObject(j, 9, ctypes.byref(x), ctypes.sizeof(x)):
        e = ctypes.WinError(ctypes.get_last_error())
        K.CloseHandle(j)
        raise e
    return j


def assign_and_resume(j, popen):
    """The child was started with CREATE_SUSPENDED: put it into the job, then let it run (no grandchild can escape)."""
    if not K.AssignProcessToJobObject(j, W.HANDLE(int(popen._handle))):
        e = ctypes.WinError(ctypes.get_last_error())
        popen.kill()
        raise e
    ctypes.WinDLL('ntdll').NtResumeProcess(W.HANDLE(int(popen._handle)))


def close(j):
    if j:
        K.CloseHandle(j)


def peak_mb(j):
    """the largest memory the whole job held so far (MB)."""
    x = _EXT()
    n = W.DWORD()
    K.QueryInformationJobObject.argtypes = [W.HANDLE, ctypes.c_int, W.LPVOID, W.DWORD, ctypes.POINTER(W.DWORD)]
    if K.QueryInformationJobObject(j, 9, ctypes.byref(x), ctypes.sizeof(x), ctypes.byref(n)):
        return x.peakjob >> 20
    return None
