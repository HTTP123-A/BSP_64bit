# run.py - builds and runs the offline test of the flame of a shot (own/weapons/muzzle_flame.h, used by gun_fire.h spawnShot).
#   python -B src/x64/clean/tests/muzzle_flame/run.py [path of bsp_hybrid.exe]      no game, no install
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
GUI = os.path.join(REPO, 'vendor', 'bsp_src', 'src', 'modules', 'gui')
def main():
    out = os.path.join(C, 'obj', 't', 'muzzle_flame'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'muzzle_flame_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/external:anglebrackets', '/external:W0', '/external:I' + GUI]
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'muzzle_flame_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    game = sys.argv[1] if len(sys.argv) > 1 else os.environ.get('BSP_GAME_EXE', os.path.join(REPO, 'assets', 'ref', 'bsp_hybrid.exe'))
    if not os.path.exists(game): game = r'C:\BSP\BSP_Source\assets\ref\bsp_hybrid.exe'
    r = subprocess.run([exe, game], capture_output=True, text=True); print(r.stdout.strip()); return r.returncode
if __name__ == '__main__':
    sys.exit(main())
