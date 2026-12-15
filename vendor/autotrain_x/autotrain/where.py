# where.py PID EXE : what the busy threads of a running program of ours do now. Reads registers and the stack of each thread (suspended for a moment) and names the addresses with the pdb beside EXE; ends nothing
import ctypes as C, ctypes.wintypes as W, sys, time, struct
k = C.WinDLL('kernel32', use_last_error=True); d = C.WinDLL('dbghelp'); P = C.c_void_p; Q = C.c_uint64
for f, r, a in ((k.OpenProcess, P, [W.DWORD, W.BOOL, W.DWORD]), (k.OpenThread, P, [W.DWORD, W.BOOL, W.DWORD]), (k.SuspendThread, W.DWORD, [P]), (k.ResumeThread, W.DWORD, [P]), (k.GetThreadContext, W.BOOL, [P, P]), (k.CloseHandle, W.BOOL, [P]),
                (k.ReadProcessMemory, W.BOOL, [P, Q, P, C.c_size_t, P]), (k.CreateToolhelp32Snapshot, P, [W.DWORD, W.DWORD]), (k.Thread32First, W.BOOL, [P, P]), (k.Thread32Next, W.BOOL, [P, P]), (k.GetThreadTimes, W.BOOL, [P, P, P, P, P]),
                (d.SymInitialize, W.BOOL, [P, C.c_char_p, W.BOOL]), (d.SymLoadModuleEx, Q, [P, P, C.c_char_p, C.c_char_p, Q, W.DWORD, P, W.DWORD]), (d.SymFromAddr, W.BOOL, [P, Q, P, P])):
    f.restype, f.argtypes = r, a


class TE(C.Structure):
    _fields_ = [('size', W.DWORD), ('usage', W.DWORD), ('tid', W.DWORD), ('pid', W.DWORD), ('a', W.LONG), ('b', W.LONG), ('c', W.DWORD)]


pid, exe = int(sys.argv[1]), sys.argv[2]
data = open(exe, 'rb').read(4096); pe = struct.unpack_from('<I', data, 60)[0]; base = struct.unpack_from('<Q', data, pe + 48)[0]; size = struct.unpack_from('<I', data, pe + 80)[0]
h = k.OpenProcess(0x1FFFFF & ~1, False, pid) or k.OpenProcess(0x410, False, pid); me = P(1)
d.SymInitialize(me, None, False); d.SymLoadModuleEx(me, None, exe.encode(), None, base, 0, None, 0)


def name(a):
    b = C.create_string_buffer(88 + 600); struct.pack_into('<I', b, 0, 88); struct.pack_into('<I', b, 80, 600); off = Q()
    return b.raw[84:].split(b'\0')[0].decode('latin1')[:110] if d.SymFromAddr(me, a, C.byref(off), b) else '?'


def threads():
    s = k.CreateToolhelp32Snapshot(4, 0); t = TE(); t.size = C.sizeof(t); out = []; ok = k.Thread32First(s, C.byref(t))
    while ok:
        if t.pid == pid: out.append(t.tid)
        ok = k.Thread32Next(s, C.byref(t))
    k.CloseHandle(s); return out


T = {t: k.OpenThread(0x5A, False, t) for t in threads()}


def used(t):
    x = [Q() for _ in range(4)]; k.GetThreadTimes(T[t], *map(C.byref, x)); return (x[2].value + x[3].value) / 1e7


u = {t: used(t) for t in T}; time.sleep(1); u = {t: used(t) - u[t] for t in T}
for t in sorted(T, key=lambda x: -u[x])[:4]:
    print('== thread', t, 'busy %.0f %%' % (u[t] * 100))
    for _ in range(3):
        raw = C.create_string_buffer(1232 + 16); at = (C.addressof(raw) + 15) & ~15; struct.pack_into('<I', raw, at - C.addressof(raw) + 48, 0x10000B)
        k.SuspendThread(T[t]); ok = k.GetThreadContext(T[t], at); c = C.string_at(at, 1232); rsp, rip = struct.unpack_from('<Q', c, 152)[0], struct.unpack_from('<Q', c, 248)[0]
        m = C.create_string_buffer(12000); k.ReadProcessMemory(h, rsp, m, 12000, None); k.ResumeThread(T[t])
        seen = []
        for q in struct.unpack('<1500Q', m.raw):
            if base + 4096 < q < base + size:
                n = name(q)
                if not seen or seen[-1] != n: seen.append(n)
        print('  ', hex(rip), name(rip) if base < rip < base + size else '(system)', '<-', ' <- '.join(seen[:22])); time.sleep(.2)
