"""build_r4test.py BUILD_TREE OUT_DIR - r4test.exe (the renderer without the game: --shader-dump / the sweep) from THIS tree's renderer in about a minute.
Every full Windows build already makes one (<tree>/renderer/tests/r4test.exe, renderer/build.py): use that when this tree has been built. This script is for
a branch that has not: r4core.cpp and the four small units are compiled here (one cl.exe, idle priority), the ocean kernels and the fxc headers (obj/renderer/gen) are taken from BUILD_TREE = the tree folder of a finished
build with the same ocean sources and shaders (<worktree>/out/player/tree_*), which is only read. Env: BSP_ENV64 (env64.json of a build)."""
import glob, json, os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); X64 = os.path.normpath(os.path.join(HERE, '..', '..', 'src', 'x64'))


def main(a):
    if len(a) != 2:
        sys.exit(__doc__)
    tree, out = os.path.abspath(a[0]), os.path.abspath(a[1]); os.makedirs(out, exist_ok=True)
    obj = os.path.join(tree, 'obj', 'renderer'); s32 = os.path.join(os.path.dirname(tree), 'src32', 'src')
    ej = os.environ.get('BSP_ENV64') or next((p for p in (os.path.join(os.path.dirname(tree), '..', 'env64.json'), 'C:/BSP/BSP_Source/out/env64.json') if os.path.isfile(p)), None)
    if not ej or not os.path.isdir(obj) or not os.path.isdir(s32):
        sys.exit('build_r4test: no env64.json, %s or %s' % (obj, s32))
    env = json.load(open(ej)); P = env[next(k for k in env if k.upper() == 'PATH')].split(';')
    tool = lambda n: next(os.path.join(p, n) for p in P if os.path.exists(os.path.join(p, n)))

    def run(c):
        r = subprocess.run(c, env=env, cwd=X64, capture_output=True, creationflags=0x40 | 0x08000000)   # idle, no window
        t = (r.stdout + r.stderr).decode('mbcs', 'replace')
        if r.returncode:
            sys.exit('build_r4test FAILED: %s\n%s' % (os.path.basename(c[0]), t[-6000:]))
    oc = os.path.join(s32, 'modules', 'ocean', 'include'); core = os.path.join(out, 'r4core.obj')
    tg, th = os.path.join(X64, 'obj', 'temporal_test', 'gen'), os.path.join(X64, 'renderer', 'src', 'host_dx11', 'temporal', 'temporal.hlsl')   # this tree's own temporal shaders (tests/temporal_test.py makes them): the built tree may lack a new one
    tm = os.path.join(tg, 'temporal', 'g_tmpPsCameraMv.h'); own = ['/I' + tg] if os.path.isfile(tm) and os.path.getmtime(tm) >= os.path.getmtime(th) else []
    run([tool('cl.exe'), '/nologo', '/c', '/bigobj', 'renderer/r4core.cpp', '/Fo' + core, '/Z7', '/Brepro', '/O2', '/EHsc', '/W3', '/utf-8', '/MT', '/FI' + os.path.join(X64, 'renderer', 'r4session.h'),
         '/std:c++17', '/DBSP_R4_LIB', '/Irenderer/src', '/I' + s32, '/I' + oc] + own + ['/I' + os.path.join(obj, 'gen')])
    f = ['/Z7', '/Brepro', '/O2', '/EHsc', '/W3', '/utf-8', '/MT', '/Irenderer/src', '/I' + s32, '/I' + os.path.join(obj, 'gen')]; ses = '/FI' + os.path.join(X64, 'renderer', 'r4session.h')
    # the small ones from THIS tree too (25.12: the API structs of an older tree's r4test.obj / r4api_static.obj need not fit; rt_vk.obj became rt_dxr.obj)
    small = []
    for src, name, more in (('renderer/r4session.cpp', 'r4session', ['/std:c++20']), ('renderer/r4dll.cpp', 'r4api_static', ['/std:c++20', '/DR4_STATIC']), ('renderer/tests/r4test.cpp', 'r4test', ['/std:c++20']),
                            ('renderer/rt_vk/rt_dxr.cpp', 'rt_dxr', ['/std:c++17', ses, '/I' + os.path.join(obj, 'gen', 'rt')])):
        small.append(os.path.join(out, name + '.obj')); run([tool('cl.exe'), '/nologo', '/c', src, '/Fo' + small[-1]] + f + more)
    o = small + [os.path.join(obj, n + '.obj') for n in ('ocean_foam', 'ocean_host', 'ocean_scalar', 'ocean_sse2', 'ocean_avx2')]
    exe = os.path.join(out, 'r4test.exe')
    run([tool('link.exe'), '/nologo', '/OUT:' + exe, core] + o + ['delayimp.lib'] + ['/DELAYLOAD:' + x for x in ('d3d11.dll', 'D3DCOMPILER_47.dll', 'Cabinet.dll', 'pdh.dll')])
    print('built', exe)


if __name__ == '__main__':
    main(sys.argv[1:])
