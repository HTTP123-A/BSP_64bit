# run.py - the helper threads of clean/jobs.cpp (jobs.h) on this system: the same bytes with 0 and N helpers. Windows (cl) and Linux (g++), one file for both.
#   python -B src/x64/clean/tests/jobs/run.py [--plant]      exit 0 = all hold. About two minutes.
# 1. jobs_test (every index once, nested, two threads, a helper that hangs), contact_jobs_test, sprite_bounds_test, sprite_jobs_test: the users of the pool,
#    each with its own plants.  2. Linux: jobs_test under -fsanitize=thread (no data race), late_fault_test (a helper left behind that reads memory the
#    game gave back).  3. the Linux boot links jobs.cpp and nothing else defines jobs:: there (until 24.12 a stand-in without helpers was linked: every
#    user of the pool ran on one thread).  --plant: a pool that copies the piece before it is written down whole (tsan), no guard in the signal handler.
import os, re, signal, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); X = os.path.dirname(C); REPO = os.path.dirname(os.path.dirname(X))
WIN = os.name == 'nt'; OUT = os.path.join(C, 'obj', 't', 'jobs'); os.makedirs(OUT, exist_ok=True)
G = ['g++', '-std=c++20', '-w', '-ffp-contract=off', '-fno-strict-aliasing', '-pthread', '-include', C + '/linux/native/compat_gcc.h', '-I' + C + '/linux/native/inc', '-I' + C, '-DSetErrorMode(x)=((void)0)']
def cc(name, sources, extra=()):
    exe = os.path.join(OUT, name + ('.exe' if WIN else ''))
    if WIN:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/EHsc', '/std:c++20', '/fp:precise', '/I' + C, '/Fo' + OUT + '\\', '/Fe' + exe] + sources, env=toolchain.env(), capture_output=True, cwd=OUT)
    else: r = subprocess.run(G + ['-O2', *extra, '-o', exe] + sources, capture_output=True)
    if r.returncode: sys.exit('JOBS FAIL: %s does not compile\n%s' % (name, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]))
    return exe
def run(cmd, sec=300):
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=sec); return r.returncode, r.stdout + r.stderr
def tsan(exe): return run(['setarch', '-R', exe, '5', '1', '100'])         # -R: gcc 11's sanitizer does not know the kernel's wider address randomization
def late_fault(name, seh):
    F = ['-std=c++20', '-O2', '-w', '-pthread', '-fnon-call-exceptions', '-no-pie', '-include', C + '/linux/native/compat_gcc.h', '-I' + C + '/linux/boot/inc', '-I' + C + '/linux/boot', '-I' + X]
    exe = os.path.join(OUT, name); r = subprocess.run(['g++'] + F + ['-o', exe, HERE + '/late_fault_test.cpp', seh], capture_output=True)
    if r.returncode: sys.exit('JOBS FAIL: %s does not compile\n%s' % (name, r.stderr.decode('utf-8', 'replace')[-3000:]))
    return exe
def main():
    bad = []; T = os.path.dirname(HERE); pool = C + '/jobs.cpp'
    for name, args in (('jobs_test', ['6', '0']), ('jobs_test', ['6', '1']), ('jobs_test', ['0']), ('contact_jobs_test', ['5']), ('sprite_bounds_test', ['5']), ('sprite_jobs_test', ['5'])):
        if name == 'jobs_test' and args == ['0']: continue                 # no helpers: open() says no by its rule, the test's late helper part needs one
        rc, out = run([cc(name, [T + '/' + name + '.cpp', pool]), *args]); print('%-20s %s: %s' % (name, ' '.join(args), out.strip().splitlines()[-1] if out.strip() else rc))
        if rc: bad.append('%s %s\n%s' % (name, args, out[-1500:]))
    mk = open(C + '/linux/boot/boot.mk').read(); defs = [f for f in os.listdir(C + '/linux/boot') if f.endswith('.cpp') and re.search(r'^namespace jobs\b', open(C + '/linux/boot/' + f, encoding='latin1').read(), re.M)]
    if not re.search(r'^IMP_O\?=(?:.*\\\n)*.*\bo/boot_jobs\.o', mk, re.M) or 'o/boot_jobs.o: clean/jobs.cpp' not in mk or defs: bad.append('the Linux boot does not link clean/jobs.cpp (boot.mk IMP_O; stand-ins: %s)' % defs)
    if not WIN:
        rc, out = tsan(cc('jobs_tsan', [T + '/jobs_test.cpp', pool], ['-g', '-fsanitize=thread'])); print('thread sanitizer: %s' % ('no race' if not rc else 'RACE'))
        if rc or 'ThreadSanitizer' in out: bad.append('tsan\n' + out[-3000:])
        seh = C + '/linux/boot/seh_linux.cpp'; exe = late_fault('late_fault_test', seh); rc, out = run([exe]); print(out.strip())
        if rc: bad.append('late_fault_test rc %d' % rc)
        if run([exe, 'early'])[0] != -signal.SIGSEGV: bad.append('a fault of work that is not late did not end the process')
        if '--plant' in sys.argv:
            text = open(pool, newline='').read(); a, b = 'if (!all_left(WAIT_MS)) { g_busy.store(false, std::memory_order_release); return false; }', '    g_next.store(0);'
            assert text.count(a) == 1 and text.count(b) == 1
            p = os.path.join(OUT, 'jobs_planted.cpp'); open(p, 'w', newline='').write(text.replace(b, '').replace(a, 'g_next.store(0);').replace('#include "', '#include "%s/' % C))
            rc, out = tsan(cc('jobs_tsan_planted', [T + '/jobs_test.cpp', p], ['-g', '-fsanitize=thread']))
            print('plant (a piece open before it is written): %s' % ('CAUGHT' if rc or 'data race' in out else 'MISSED'))
            if not (rc or 'data race' in out): bad.append('the tsan plant was missed')
            p = os.path.join(OUT, 'seh_planted.cpp'); text = open(seh, newline='').read(); assert text.count('late_fault::take();') == 1
            open(p, 'w', newline='').write(re.sub(r'#include "([^"]+)"', lambda m: '#include "%s"' % os.path.normpath(C + '/linux/boot/' + m[1]), text.replace('late_fault::take();', '')))
            rc, out = run([late_fault('late_fault_planted', p)]); print('plant (no guard in the signal handler): %s' % ('CAUGHT' if rc else 'MISSED'))
            if not rc: bad.append('the late fault plant was missed')
    print('JOBS OK' if not bad else 'JOBS FAIL\n' + '\n'.join(bad)); return bool(bad)
sys.exit(main())
