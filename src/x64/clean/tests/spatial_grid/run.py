# run.py - builds and runs the offline test of the spatial grid's cell size (game_world gw_world.h: grid_follow_border, cell_coord, grid_rebin;
# 22.12, B20.51 smoke IJN12 STOP: a unit at 47 km wrote a cell list outside the exe's 150 x 150 x 400 m grid), then every plant must FAIL.
#   python -B src/x64/clean/tests/spatial_grid/run.py      no game, no install
import os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
GW = os.path.join(REPO, 'src', 'game', 'world', 'game_world')
ARGCHK = os.path.join(REPO, 'src', 'game', 'core', 'argchk', 'bsp_argchk.h')
# fault -> (text in gw_world.h, planted text)
PLANTS = {
    'the cell stays 400 m on every map': ('    return need > kGridCell ? need : kGridCell;\n}', '    return need > kGridCell ? kGridCell : kGridCell;\n}'),
    'the border is never read': ('    if (bx == g_grid.borderX && by == g_grid.borderY) return;', '    return;'),
    'cells too small for the border': ('b * 1.1f / static_cast<float>(kGridCells)', 'b * 0.5f / static_cast<float>(kGridCells)'),
    'no clamp at the edge': ('    return c < 0 ? 0u : static_cast<u32>(kGridCells - 1);', '    return static_cast<u32>(c);'),
    'nodes of the old size stay in their cells': ('    grid_rebin(e);\n}', '}'),
    'the rebin walks only the first record of a cell': ('r && guard < 100000; r = e.r32(r + 4), ++guard)', 'r && guard < 1; r = e.r32(r + 4), ++guard)'),
    'stock maps leave the exe numbers': ('        const float q = p / 400.0f;', '        const float q = p / 399.0f;'),
}
def stage(name, world):
    """game_world laid out as the build sees it: include/gw_env.h, src/gw_world.h, ../../argchk/bsp_argchk.h next to it"""
    d = os.path.join(C, 'obj', 't', 'spatial_grid', name)
    for sub in ('w/game_world/include', 'w/game_world/src', 'w/argchk'): os.makedirs(os.path.join(d, sub), exist_ok=True)
    shutil.copy(os.path.join(GW, 'include', 'gw_env.h'), os.path.join(d, 'w/game_world/include'))
    shutil.copy(ARGCHK, os.path.join(d, 'w/argchk'))
    open(os.path.join(d, 'w/game_world/src/gw_world.h'), 'w', encoding='utf-8', newline='').write(world)
    exe = os.path.join(d, 'spatial_grid_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/wd4100', '/wd4189', '/wd4244', '/wd4505']
    inc = ['/I' + os.path.join(d, 'w/game_world/src'), '/I' + os.path.join(d, 'w/game_world/include'), '/I' + C]
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + inc + ['/Fo' + d + '\\', '/Fe' + exe, os.path.join(HERE, 'spatial_grid_test.cpp')], env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return None
    return exe
def main():
    text = open(os.path.join(GW, 'src', 'gw_world.h'), encoding='utf-8', newline='').read()
    exe = stage('real', text)
    if not exe: return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: return r.returncode
    missed = []
    for i, (fault, (good, planted)) in enumerate(PLANTS.items()):
        g = good.replace('\n', '\r\n') if '\r\n' in text else good; p = planted.replace('\n', '\r\n') if '\r\n' in text else planted
        assert text.count(g) == 1, 'plant %r: its text is not in gw_world.h once' % fault
        pexe = stage('plant%d' % i, text.replace(g, p))
        if not pexe: return 1
        if subprocess.run([pexe], capture_output=True, text=True).returncode == 0: missed.append(fault)
    if missed: print('FAIL: plants not caught: ' + '; '.join(missed)); return 1
    print('spatial_grid: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__': sys.exit(main())
