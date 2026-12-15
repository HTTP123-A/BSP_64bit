"""ai_ora.py [FILE ...] | test [orabatch options]: own/ai/*.cpp against the translation with the oracle of fn_tools.
 without arguments: compiles the changed files one by one (idle priority) and links a private oracle with only these bodies -> obj/ai/ora.exe
 stage [GROUP [NAME]]: the tests of tests/ai with made-up battles. test: every function of the module, 2 processes, each capped at 1 GB and 150 s of processor time. A float may be off by 1e-5 of its size, in both x87 modes."""
import sys, os, glob, subprocess, ctypes, re
from ctypes import wintypes as w
C = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.dont_write_bytecode = True; sys.path.insert(0, C)
import port
port.run_lock.D = os.path.normpath(C + '/../../guest64/obj/locks')                       # one set of compiler slots for all lanes
ORA = os.path.normpath(C + '/../../fn_tools/ora'); O = C + '\\obj\\ai'; os.makedirs(O, exist_ok=True)
tool = lambda t: next(p + '\\' + t for p in port.P if os.path.exists(p + '\\' + t))

def run(a, what, cwd=C):
    with port.run_lock.cl(): r = subprocess.run(a, env=port.env, capture_output=True, creationflags=0x40, cwd=cwd)
    t = (r.stdout + r.stderr).decode('mbcs', 'replace')
    if r.returncode: sys.exit(what + ' FAILED\n' + '\n'.join([l for l in t.splitlines() if 'error' in l or ': note' in l][:60]))
    return '\n'.join(l for l in t.splitlines() if 'warning' in l)

F = ['/nologo', '/c', '/O2', '/GS-', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/W3', '/wd4996', '/wd4244', '/wd4267', '/FI' + C + '\\pre_x64.h', '/D_CRT_SECURE_NO_WARNINGS', '/I' + C]
def build(names):
    for d in ('shared', 'ai'):
        heads = max(os.path.getmtime(h) for h in glob.glob(C + '/own/shared/*.h') + glob.glob(C + '/own/%s/*.h' % d))
        for f in sorted(glob.glob(C + '\\own\\%s\\*.cpp' % d)):
            o = O + '\\%s_%s.obj' % (d, os.path.basename(f)[:-4])
            if names and os.path.basename(f) not in names or not names and os.path.exists(o) and os.path.getmtime(o) > max(heads, os.path.getmtime(f)): continue
            print(os.path.basename(f), run([port.CL] + F + ['/Fo' + o, f], os.path.basename(f)), flush=True)
    T = []
    for f in [C + '\\tests\\writer\\harness.cpp'] + sorted(glob.glob(C + '\\tests\\ai\\*.cpp')):                # the test program: obj/ai/test.exe [group] [part of a name]
        o = O + '\\t_' + os.path.basename(f)[:-4] + '.obj'; T.append(o)
        hs = max(os.path.getmtime(h) for h in glob.glob(C + '/own/shared/*.h') + glob.glob(C + '/own/ai/*.h') + glob.glob(C + '/tests/ai/*.h') + glob.glob(C + '/tests/writer/*.h'))
        if names and os.path.basename(f) not in names or not names and os.path.exists(o) and os.path.getmtime(o) > max(hs, os.path.getmtime(f)): continue
        print(os.path.basename(f), run([port.CL] + F + ['/Fo' + o, f], os.path.basename(f)), flush=True)
    if names: return
    s = open(ORA + '/cmp.cpp', encoding='utf-8').read().replace('k & 1 ? o.tol : 0', 'o.tol').replace('<= tol * std::max(std::fabs((double)u), std::fabs((double)v))', '<= tol * std::max({std::fabs((double)u), std::fabs((double)v), 1e-2})')
    p = O + '\\cmp.cpp'
    if not os.path.exists(p) or open(p, encoding='utf-8').read() != s:
        open(p, 'w', encoding='utf-8').write(s); run([port.CL, '/nologo', '/c', '/O2', '/GS-', '/EHs', '/std:c++20', '/w', '/bigobj', '/I' + ORA + '\\rt', '/I' + ORA, '/Fo' + O + '\\cmp_.obj', p], 'cmp')
    own = [x for x in glob.glob(O + '\\*.obj') if not os.path.basename(x).startswith(('cmp_', 't_'))]
    base = sorted(glob.glob(ORA + '\\obj\\g_[0-9]*.obj')) + [ORA + '\\obj\\b\\' + n + '.obj' for n in ('c_entry', 'c_ultra_x64', 'rt', 'world', 'uc', 'g_table', 'x87')] + [O + '\\cmp_.obj'] + own
    for exe, more in (('ora', [ORA + '\\obj\\b\\batch.obj']), ('test', T)):
        open(O + '/%s.rsp' % exe, 'w').write('\n'.join('"%s"' % x for x in base + more))
        run([tool('link.exe'), '/nologo', '/OUT:' + O + '\\%s.exe' % exe, '/BASE:0x70000000', '/DYNAMICBASE:NO', '/LARGEADDRESSAWARE', '/INCREMENTAL:NO', '/OPT:NOREF,NOICF', '@' + O + '\\%s.rsp' % exe, 'user32.lib', 'advapi32.lib', 'winmm.lib', 'dbghelp.lib', 'shell32.lib', 'ole32.lib', 'gdi32.lib'], 'link')
    print('linked', flush=True)

def cap():                                                                               # this process and its children
    class B(ctypes.Structure): _fields_ = [('t', ctypes.c_int64), ('job', ctypes.c_int64), ('flags', w.DWORD), ('lo', ctypes.c_size_t), ('hi', ctypes.c_size_t), ('n', w.DWORD), ('aff', ctypes.c_size_t), ('prio', w.DWORD), ('sched', w.DWORD)]
    class X(ctypes.Structure): _fields_ = [('b', B), ('io', ctypes.c_uint64 * 6), ('pm', ctypes.c_size_t), ('jm', ctypes.c_size_t), ('a', ctypes.c_size_t), ('c', ctypes.c_size_t)]
    k = ctypes.WinDLL('kernel32', use_last_error=True); k.CreateJobObjectW.restype = w.HANDLE; k.GetCurrentProcess.restype = w.HANDLE
    j = w.HANDLE(k.CreateJobObjectW(None, None)); x = X(); x.b.flags = 0x2 | 0x100 | 0x20; x.b.prio = 0x40; x.b.t = 150 * 10_000_000; x.pm = 1 << 30   # processor time, memory, priority
    assert k.SetInformationJobObject(j, 9, ctypes.byref(x), ctypes.sizeof(x)) and k.AssignProcessToJobObject(j, w.HANDLE(k.GetCurrentProcess())), ctypes.get_last_error()

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['stage']: cap(); sys.exit(subprocess.run([O + '\\test.exe'] + (a[1:] or ['all']), cwd=ORA).returncode)
    if a[:1] == ['sum']:                                                                     # the two result files together: one line per function without an equal result
        R = {}; N = {}; S = {}                                                               # random states / made-up battles, never one hiding the other
        for l in open(O + '/r1.tsv'): v, _, n, r = l.split('\t')[:4]; R[v] = r; N[v] = n
        for l in open(O + '/s1.txt'):
            m = re.match(r'(DIFF|equal|NOCASE)\s+([0-9A-F]{8}) ', l)
            if m: S[m[2]] = m[1] if S.get(m[2], 'equal') == 'equal' else S[m[2]]
        K = [(R[v], S.get(v, '-')) for v in N]; print(len(N), 'functions, random states / battles:', {'%s/%s' % k: K.count(k) for k in sorted(set(K))})
        print('\n'.join('%s %-26s %s / %s' % (v, N[v], R[v], S.get(v, '-')) for v in sorted(N) if (R[v], S.get(v, '-')) not in (('equal', 'equal'), ('equal', '-')))); sys.exit()
    if a[:1] != ['test']: build(a); sys.exit()
    cap(); s = open(ORA + '/orabatch.py', encoding='utf-8').read(); os.environ['ORA'] = O + '\\ora.exe'; a = a[1:]
    if not {'--va', '--list', '--module'} & set(a): a += ['--module', 'ai_rules']
    if '-j' not in a: a += ['-j', '2']
    if '--tol' not in a: a += ['--tol', '1e-5']
    if '--n' not in a: a += ['--n', '200']
    sys.argv = ['orabatch.py'] + a; __file__ = ORA + '/orabatch.py'; exec(compile(s, __file__, 'exec'))
