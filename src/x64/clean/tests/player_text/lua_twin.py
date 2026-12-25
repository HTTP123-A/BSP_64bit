# lua_twin.py - the Lua twin of player_text.h gives the same bytes, in the shipped Lua VM.   python -B src/x64/clean/tests/player_text/lua_twin.py [--plant]
# Windows, cl.exe (the host of tools/checks/lua_handles.py). Not in the check pool: it builds the whole Lua VM; run it when loctext_patch.FUNCTION changes.
import os, shutil, sys
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.abspath(HERE + '/../../../../..').replace('\\', '/')
sys.path[:0] = [REPO + '/tools/checks', REPO + '/tools/build', REPO + '/tools/loc']
import lua_handles as H, loctext_patch, toolchain
WORK = REPO + '/out/lua_twin'


def main():
    shutil.rmtree(WORK, ignore_errors=True); os.makedirs(WORK)
    open(WORK + '/pre.cpp', 'w').write('// pre_x64.h is forced in.\n')
    code, out = H.run([toolchain.tool('cl.exe')] + H.FLAGS + ['/Yc' + H.PRE, '/Fp' + WORK + '/pre.pch', '/Fo' + WORK + '/pre.o', WORK + '/pre.cpp'], WORK)
    if code: print('lua_twin: cannot build pre_x64.h\n' + out[-2500:]); return 1
    H.WORK = WORK
    for f in ('lua_host.cpp', 'lua_host.h'): shutil.copy(H.TEST + '/' + f, WORK)
    shutil.copy(HERE + '/lua_twin_test.cpp', WORK)
    fault = H.compile_one(H.CLEAN + '/own/crt/crt2008_math.c', WORK + '/crt.o', WORK) or H.compile_one(WORK + '/lua_twin_test.cpp', WORK + '/test.o', WORK, [WORK, H.CLEAN + '/own/script', REPO])
    if fault: print('lua_twin: ' + fault); return 1
    exe = WORK + '/lua_twin_test.exe'
    code, out = H.run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/HIGHENTROPYVA:NO', '/BASE:0x40000000', WORK + '/test.o', WORK + '/pre.o', WORK + '/crt.o'], WORK)
    if code: print('lua_twin: does not link\n' + out[-2500:]); return 1

    def run(name, function):
        open(WORK + '/' + name + '.lua', 'w', encoding='latin-1', newline='\n').write(function)
        return H.run([exe, WORK + '/' + name + '.lua'], WORK, 60)
    code, out = run('clean', loctext_patch.FUNCTION); print(out.strip()[-1500:])
    if code or 'lua_twin: ok' not in out: return 1
    if '--plant' in sys.argv:
        code, out = run('plant', loctext_patch.FUNCTION.replace('"|", "\\3"', '"|", "|"'))
        print('  plant bar_kept', 'caught' if code and 'other bytes' in out else 'NOT CAUGHT')
        if not code: return 1
    return 0


sys.exit(main())
