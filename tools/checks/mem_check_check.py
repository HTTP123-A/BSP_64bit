# mem_check_check.py - check (memguard 23.12): the checked-memory build (player.py --checked) names every planted bad access by its function, and the
# access still faults after the line (the check never skips or repairs it); a good run says nothing; a plain build has no trace of the check.
#   python -B tools/checks/mem_check_check.py [--bench]     builds src/x64/clean/tests/mem_check/mem_check_test.cpp plain and checked (cl, Windows only)
#   --bench: also the slowdown of a translated-style loop (m32 / mf over 4 MB of guest memory), checked / plain
# Exit 1 = a fault.
import os, re, shutil, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
X64 = R + '/src/x64'; CLEAN = X64 + '/clean'; WORK = R + '/out/mem_check'
sys.path.insert(0, R + '/tools/build'); sys.path.insert(0, R + '/tools/native64')
import mem_check
FAULT = 0xC0000005
# case: (kind, rw, bytes, address or None, function that must be named as the code place, faults after)
PLANTS = {'null_m32': ('null', 'write', 4, 0x10, 'plantNullM32', True), 'null_field': ('null', 'read', 4, 0x8, 'plantNullField', True),
          'null_strcmp': ('null', 'read', 1, 0x0, 'plantNullStrcmp', True), 'null_memcpy': ('null', 'write', 16, 0x20, 'plantNullMemcpy', True),
          'wild_write': ('wild', 'write', 4, None, 'plantWildWrite', True), 'freed_write': ('freed', 'write', 4, 0x28000040, 'plantFreedWrite', True)}


def build(checked):
    import toolchain
    d = WORK + ('/checked' if checked else '/plain'); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    env = dict(os.environ); env.update(toolchain.env()); cl, link = toolchain.tool('cl.exe'), toolchain.tool('link.exe')
    if checked: os.makedirs(d + '/watch'); shutil.copy(R + '/' + mem_check.RUNTIME, d + '/' + mem_check.STAGED)   # the run time where player.py stages it
    units = [CLEAN + '/tests/mem_check/mem_check_test.cpp'] + ([mem_check.STAGED] if checked else [])
    objects = []
    for u in units:
        o = d + '/' + os.path.basename(u)[:-4] + '.obj'; objects.append(o)
        cmd = [cl, '/nologo', '/c', '/O2', '/GS-', '/EHs', '/std:c++20', '/fp:precise', '/w', '/I' + X64, '/Fo' + o, u]
        if checked: cmd[1:1] = mem_check.flags(u)
        r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
        if r.returncode: return None, u + ' does not compile\n' + (r.stdout + r.stderr)[-2500:]
    if checked:
        r = subprocess.run([toolchain.tool('lib.exe'), '/nologo', '/OUT:' + d + '/' + mem_check.LIBRARY, objects.pop()], env=env, cwd=d, capture_output=True, text=True, errors='replace')
        if r.returncode: return None, 'no library\n' + r.stdout + r.stderr
        objects += mem_check.link_flags(d)
    # as the game is linked: a fixed low address, so that the program's own data lies below 4 GB, too
    r = subprocess.run([link, '/nologo', '/OUT:' + d + '/t.exe', '/MAP:' + d + '/t.map', '/INCREMENTAL:NO', '/BASE:0x3F0000', '/FIXED', '/DYNAMICBASE:NO'] + objects,
                       env=env, cwd=d, capture_output=True, text=True, errors='replace')
    return (d + '/t.exe', '') if not r.returncode else (None, 'does not link\n' + (r.stdout + r.stderr)[-2500:])


def run(exe, *what):
    log = os.path.dirname(exe) + '/memcheck.log'
    if os.path.exists(log): os.remove(log)
    r = subprocess.run([exe] + list(what), capture_output=True, text=True, errors='replace', timeout=120, creationflags=0x08000000)
    rows = mem_check.read(log, exe[:-4] + '.map') if os.path.exists(log) else []
    return r.returncode & 0xFFFFFFFF, r.stdout + r.stderr, rows


def main():
    if os.name != 'nt': print('mem_check_check: cl only; not here'); return 0
    bad = []
    if mem_check.flags('x.asm') or any('/fsanitize=kernel-address' in mem_check.flags(p) for p in (mem_check.STAGED, 'C:/t/' + mem_check.STAGED)):
        bad.append('flags: assembler and the run time itself must not be checked')
    plain, why = build(False)
    if not plain: print(why); return 1
    if b'__asan' in open(plain[:-4] + '.map', 'rb').read() or run(plain, 'good')[0] != 0: bad.append('a build without the check holds something of it, or its good run fails')
    exe, why = build(True)
    if not exe: print(why); return 1
    code, out, rows = run(exe, 'good')
    if code or rows: bad.append('clean run: exit %X, %s, lines %s' % (code, out.strip()[-200:], rows[:3]))
    else: print('mem_check good run         quiet: guest memory through m32 / mf, a struct, strcpy / memcpy / strlen / strcmp: no line, exit 0')
    for case, (kind, rw, n, at, fn, faults) in PLANTS.items():
        code, out, rows = run(exe, case)
        hit = [r for r in rows if r[0] == kind and r[1] == rw and r[2] == n and (at is None or r[3] == at) and r[4].endswith(fn) and r[5].endswith('main')]   # the place and its caller
        pcode, _, _ = run(plain, case)
        if not hit: bad.append('plant %s MISSED: lines %s' % (case, rows[:3])); continue
        if faults and code != FAULT: bad.append('plant %s: named, but the access did not fault after it (exit %X): the check must not skip it' % (case, code))
        if pcode != code: bad.append('plant %s: exit %X checked, %X plain: the check changed what happens' % (case, code, pcode))
        h = hit[0]
        print('mem_check plant %-11s caught: %s %s %d bytes at %08X in %s (caller %s), then exit %X as the plain build' % (case, h[0], h[1], h[2], h[3], h[4], h[5], code))
    if '--bench' in sys.argv:
        t = {}
        for name, e in (('plain', plain), ('checked', exe)):
            ms = []
            for _ in range(3):
                c, o, _ = run(e, 'bench', '40')
                m = re.search(r'([0-9.]+) ms', o); ms.append(float(m[1]) if m else float('nan'))
            t[name] = min(ms)
        print('mem_check bench: translated-style loop (m32 / mf, 4 MB x 40): plain %.1f ms, checked %.1f ms, x%.2f' % (t['plain'], t['checked'], t['checked'] / t['plain']))
    print('\n'.join(bad) or 'MEM CHECK: PASS (%d plants named and still faulting, good run quiet, plain build clean)' % len(PLANTS))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
