# run.py - builds and runs the tests of shared/limits.h, each with the default value and with a raised one. No game, no install.
#   python -B src/x64/clean/tests/limits/run.py            all;  run.py mesh_streams   one
# A test = TEST_test.cpp + the module sources it lists in TESTS below, compiled with the flags of the modules (port.py) and -D<macro>=<value>.
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
TESTS = {                                                                   # name: (sources besides the test, macro, values)
    'mesh_streams': (['own/shared/mesh_streams.cpp'], 'BSP_MAX_VERTEX_STREAMS', [6, 16]),
    'effect_null_kind': (['own/shared/mission_end.cpp'], 'BSP_NO_SWITCH', [1]),                           # no limit: live_effects.cpp is part of the test (its starters are not exported)
    'effect_list_guards': (['own/shared/mission_end.cpp'], 'BSP_NO_SWITCH', [1]),                         # the guards that 3ae1f3254 took out (changes/effects_clean.tsv): stopPart, partNamed
    'network_limits': (['own/native64/twin.cpp'], 'BSP_NO_SWITCH', [1]),        # 77CA60 asks units::RoleState (the test includes role_state.cpp; its twin needs the table)
    'gunnery_candidates': ([], 'BSP_NO_SWITCH', [1]),                         # a unit that sees more targets than the 80 places of the exe
    'curve_guards': (['own/effects/particle_text.cpp', 'own/effects/curve_pool.cpp'], 'BSP_NO_SWITCH', [1]),   # lines of a particle file that the exe cannot take
    'frame_job_pool': ([], 'BSP_NO_SWITCH', [1]),                             # more jobs in a frame than the 10,000 places of the game's pool (24.12, IJN06)
}
HIGH = {'curve_guards'}                                                    # tests that run the effects owner (own/effects/curve_pool.cpp): its memory must lie above 4 GB
FLAGS = ['/nologo', '/c', '/O2', '/GS-', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/FI' + C + r'\pre_x64.h', '/DBSP_LIFT_PLAIN_COUNTER=1', '/DDCALL_ENABLE=0',
         '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS', '/I' + C, '/I' + REPO, '/I' + REPO + '/src/game/core/app_core/include']
def run(name):
    sources, macro, values = TESTS[name]; failed = 0
    for value in values:
        out = os.path.join(C, 'obj', 't', 'limits_%s_%d' % (name, value)); os.makedirs(out, exist_ok=True); objects = []
        for s in [os.path.join(HERE, name + '_test.cpp')] + [os.path.join(C, x) for x in sources]:
            o = os.path.join(out, os.path.basename(s)[:-4] + '.obj'); objects.append(o)
            r = subprocess.run([toolchain.tool('cl.exe')] + FLAGS + ['/D%s=%d' % (macro, value), '/Fo' + o, s], env=toolchain.env(), capture_output=True)
            if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return 1
        exe = os.path.join(out, name + '_test.exe')
        place = ['/DYNAMICBASE', '/HIGHENTROPYVA'] if name in HIGH else ['/BASE:0x02000000', '/FIXED', '/DYNAMICBASE:NO']   # HIGH: the program and its heap lie above 4 GB, as the 64-bit owners of own/shared/handles.h need
        r = subprocess.run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, *place, '/INCREMENTAL:NO', *objects], env=toolchain.env(), capture_output=True)
        if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return 1
        r = subprocess.run([exe], capture_output=True, text=True); print((r.stdout.strip().splitlines() or ['%s: crashed, exit code %08X' % (name, r.returncode & 0xFFFFFFFF)])[-1]); failed += r.returncode != 0
        if r.returncode: print(r.stdout[-2000:])
    return failed
if __name__ == '__main__':
    sys.exit(sum(run(n) for n in (sys.argv[1:] or TESTS)))
