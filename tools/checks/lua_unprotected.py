# lua_unprotected.py - check (B20.9, 23.12): a Lua error outside every pcall names itself (message in the STOP line, script line in the log).
#   python -B tools/checks/lua_unprotected.py              builds src/x64/clean/tests/lua_handles/lua_unprotected_test.cpp on the shipped Lua, runs it
#   python -B tools/checks/lua_unprotected.py --selftest   and the plant: luaD_throw without lua64_unprotected (the B20.9 state) must FAIL
# Why: B20.9 stopped every flight at the main menu with "lua64: Lua error outside of a protected call" and no word of what failed (deviceclasses.lua
# indexed nil); finding it took a bisect. Now the message and the Lua call list are written first (own/lua64.cpp lua64_unprotected).
# Builds with the switches of lua_handles.py (needs cl.exe, Windows: memory at the addresses of the game).
import os, re, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lua_handles as H

WORK = H.R + '/out/lua_unprotected'
WANT_STOP = "Lua error outside of a protected call: deviceclasses.lua:3: attempt to index field '?' (a nil value)"
WANT_LOG = 'deviceclasses.lua:3'
PLANT = ('lua64/ldo.c', '    lua64_unprotected(L, errcode);', '')     # the B20.9 state: nothing said before the stop


def build_run(tag, plant=None):
    import toolchain
    d = '%s/%s' % (WORK, tag); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    for f in ('lua_host.cpp', 'lua_host.h', 'lua_unprotected_test.cpp'): shutil.copy(H.TEST + '/' + f, d)
    if plant:                                   # a copy of own/lua64.cpp + own/lua64/ beside the test: lua_host.cpp's #include "own/lua64.cpp" finds it first
        shutil.copytree(H.CLEAN + '/own/lua64', d + '/own/lua64')
        src = open(H.CLEAN + '/own/lua64.cpp', encoding='utf-8').read().replace('#include "../../d3d9/frame_audit.h"', '#include "%s/src/x64/d3d9/frame_audit.h"' % H.R)
        open(d + '/own/lua64.cpp', 'w', encoding='utf-8', newline='\n').write(src)
        f, old, new = plant; p = d + '/own/' + f; s = open(p, encoding='utf-8').read()
        if s.count(old) != 1: return 2, 'the plant fits %d places of %s: update the plant' % (s.count(old), f)
        open(p, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new))
    fault = H.compile_one(d + '/lua_unprotected_test.cpp', d + '/test.o', d, [d, H.CLEAN + '/own/script'])
    if fault: return 2, fault
    exe = d + '/lua_unprotected_test.exe'           # image below 4 GB, as the game: Lua keeps 4-byte pointers to its own texts (kname's "?")
    code, text = H.run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/HIGHENTROPYVA:NO', '/BASE:0x40000000', d + '/test.o', WORK + '/pre.o', WORK + '/crt.o'], d)
    if code: return 2, 'does not link\n' + text[-2500:]
    return H.run([exe], d, 60)


def verdict(code, out):
    """-> faults of one run of the test"""
    bad = []
    if code != 2: bad.append('the program did not stop through gstop (exit %d)' % code)
    if WANT_STOP not in out: bad.append('the STOP line does not carry the Lua message (want "%s")' % WANT_STOP)
    if not re.search(r'^log: lua64:\s+\d+: %s' % re.escape(WANT_LOG), out, re.M): bad.append('no call-list line "%s" in the log' % WANT_LOG)
    return bad


def main(a):
    if a not in ([], ['--selftest']): print(open(__file__, encoding='utf-8').read().split('import')[0]); return 2
    if os.name != 'nt': print('lua_unprotected: needs Windows'); return 2
    import toolchain
    os.makedirs(WORK, exist_ok=True)
    open(WORK + '/pre.cpp', 'w').write('// pre_x64.h is forced in.\n')
    code, out = H.run([toolchain.tool('cl.exe')] + H.FLAGS + ['/Yc' + H.PRE, '/Fp' + WORK + '/pre.pch', '/Fo' + WORK + '/pre.o', WORK + '/pre.cpp'], WORK)
    if code: print('lua_unprotected: cannot build pre_x64.h\n' + out[-2500:]); return 1
    H.WORK = WORK                                  # compile_one takes the precompiled header of this folder
    fault = H.compile_one(H.CLEAN + '/own/crt/crt2008_math.c', WORK + '/crt.o', WORK)
    if fault: print('lua_unprotected: ' + fault); return 1
    code, out = build_run('clean')
    bad = verdict(code, out)
    for l in out.splitlines():
        if 'lua64' in l: print('  ' + l)
    if bad: print('lua_unprotected: FAILED\n  ' + '\n  '.join(bad) + '\n' + out[-1500:]); return 1
    print('lua_unprotected: PASS (message in the STOP line, script line in the log)')
    if not a: return 0
    code, out = build_run('plant', PLANT)
    caught = code == 2 and bool(verdict(code, out))                  # it ran, stopped, and said nothing: what B20.9 did
    print('lua_unprotected plant (luaD_throw says nothing before the stop): %s' % ('caught' if caught else 'NOT CAUGHT (exit %d)\n%s' % (code, out[-1500:])))
    return 0 if caught else 1


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
