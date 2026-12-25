"""wraps.py ORA (in builds/BUILD): the "src" modules of clean/modules.json for the judge (25.12). Their C++ is not in clean/own: it is src/game/*/<name>_game32.cpp with a table of rows, and the
game's build writes a wrap over it that registers the rows (port.py wrap_text; the Linux host does the same, linux/wraps_gen.py). The judge never compiled them, so about 950 C++ rows of the game
(unit_entity, vfs_asset, mission_rules, game_world, camera_input, world_geo, scene_data, platform_core, b8, app_core, audio_port, scene_lod) were in no sweep, and no line said so: 007AFE80 stopped B20.13.
Writes clean/wrap/<name>.cpp, o/<object>.flags (the include folders of the module) and wrap_srcs.txt (added to srcs.txt by build_judge.sh). Modules without a table (rows by an Install() of the DLL) stay out."""
import json, os, re, shutil, subprocess, sys
sys.dont_write_bytecode = True
M = json.load(open('clean/modules.json', encoding='utf-8'))
skip = {l.split('\t')[0].strip() for l in open('clean/linux/left_out.txt', encoding='utf-8') if l.strip() and l[0] != '#'}
names = [n for n, m in M.items() if isinstance(m, dict) and 'src' in m and m.get('tables') and not m.get('install') and not m.get('instrument') and 'wrap/%s.cpp' % n not in skip]
every = sorted({i for m in M.values() if isinstance(m, dict) for i in m.get('inc', [])})
shutil.copy('clean/linux/linux_sim.mk', 'linux_sim.mk')
open('linux_sources.txt', 'w').write(''.join('wrap/%s.cpp\n' % n for n in names))
r = subprocess.run([sys.executable, '-B', 'clean/linux/wraps_gen.py', sys.argv[1]], capture_output=True, text=True, env=dict(os.environ, BSP_SRC='/unused'))
open('wraps.log', 'w').write(r.stdout + r.stderr)
# only for these units (fs_shims.h is in every object of the judge: a line there compiles all 6,400 again): the exe's words are 4 bytes, g++'s long is 8
open('clean/wrap/judge_wraps.h', 'w').write('#pragma once\n#include <intrin.h>\ninline long _InterlockedExchangeAdd(volatile long* p, long v) { return __sync_fetch_and_add(reinterpret_cast<volatile int*>(p), static_cast<int>(v)); }\n'
    '#ifndef ORA_DS_allocate\n#define ORA_DS_allocate(s) __attribute__((section(s ",\\"ax\\",@progbits#"), used))   // the x87 code bytes of motion_kernel.h, as clean/linux/native/compat_gcc.h\n#endif\n')
open('clean/wrap/judge_extra.h', 'w').write('#pragma once\n#define strncpy_s host_strncpy_s   // fs_shims.h has one, the windows.h of the Linux host brings its own\n')
# the words port.py flags() gives every module of the game. Without X64_PORT 47 places in these units are the 32-bit DLL's: they write the shell of a camera, not its 64-bit owner (42F800)
PORT = '-DX64_PORT=1 -DBSP_LIFT_PLAIN_COUNTER=1 -DDCALL_ENABLE=0 '
units = []
def unit(path, inc):
    if path in units or not os.path.isfile(path): return
    units.append(path)
    open('o/' + re.sub('/', '_', path[len('clean/'):-4]) + '.flags', 'w').write('-include clean/wrap/judge_wraps.h ' + PORT + ' '.join('-Iclean/gen_src/' + x for x in inc) + (' -include clean/wrap/judge_extra.h -Iclean/linux/native/inc' if '/gen_src/' in path else '') + (' -mavx2 -mfma' if 'avx2' in path else ''))
for n in names:
    unit('clean/wrap/%s.cpp' % n, M[n]['inc'])
    for x in M[n].get('extra', []):
        if 'gen_src/' + x not in skip: unit('clean/gen_src/' + x, every)
open('wrap_srcs.txt', 'w').write(''.join(u + '\n' for u in units))
print('wraps: %d of %d table modules, %d units%s' % (sum(u.startswith('clean/wrap/') for u in units), len(names), len(units), '' if not r.returncode else ' (wraps_gen failed, see wraps.log)'))
