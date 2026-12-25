# l4_stage.py OUT.lst - the files the Linux d3d9 facade build (build_l4.sh) needs, as paths under src/: the include closure of d3d9/*.cpp, the test,
# r4null, renderer/linux and (for the in-process renderer) renderer/ + the host sources. Run from src/x64 after `python -B clean/port.py overlay`
# (clean/gen_src is generated, not in git).
import os, re, sys, glob
S = os.path.abspath('..'); X = os.path.join(S, 'x64')
INC = [S, os.path.join(S, 'shared')] + [os.path.join(X, d) for d in ('clean', 'clean/gen_src/modules/render_core', 'clean/gen_src', 'renderer/linux', 'renderer/src', 'renderer/src/host_dx11', '.')] + [os.path.join(S, 'shared'), S, os.path.join(X, 'clean/gen_src/modules/ocean/include')]
rx = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
def closure(files):
    todo = [os.path.abspath(f) for f in files]; seen = set()
    while todo:
        f = todo.pop()
        if f in seen or not os.path.isfile(f): continue
        seen.add(f)
        for n in rx.findall(open(f, encoding='utf-8', errors='replace').read()):
            for d in [os.path.dirname(f)] + INC:
                p = os.path.normpath(os.path.join(d, n))
                if os.path.isfile(p): todo.append(p); break
    return seen
roots = glob.glob('d3d9/*.cpp') + glob.glob('d3d9/linux/*') + glob.glob('tests/d3d9/linux/*') + ['tests/d3d9/pic_dump.cpp'] + glob.glob('renderer/linux/*.*') + ['clean/linux/r4null.cpp', 'clean/own/exe/addresses.h', 'clean/linux/r4null_expected.txt',
        'renderer/r4core.cpp', 'renderer/r4dll.cpp', 'renderer/linux/r4api_linux.cpp', 'clean/linux/native_player/gpu_pick.h', 'clean/linux/native_player/render_vulkan.cpp', 'renderer/r4session.cpp', 'renderer/linux/wrl/client.h', 'renderer/rt_vk/rt_vk.cpp', 'renderer/rt_vk/rt_shade.comp'] + glob.glob('renderer/src/host_dx11/**/*.*', recursive=True) + glob.glob('renderer/src/shared/*.*') \
        + glob.glob('clean/gen_src/modules/ocean/**/*.*', recursive=True)
files = closure(roots) | {os.path.abspath(r) for r in roots if os.path.isfile(r)}
with open(sys.argv[1], 'w', newline='\n') as o:
    for f in sorted(files): o.write(os.path.relpath(f, S).replace('\\', '/') + '\n')
print('l4_stage: %d files' % len(files))
