# run.py - builds and runs dispersion_test.cpp ([realism] range dispersion, own/weapons/dispersion.h). No game, no install.
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
def main():
    out = os.path.join(C, 'obj', 't', 'realism'); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'dispersion_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/EHsc', '/std:c++20', '/fp:precise', '/I' + os.path.join(C, ''), '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'dispersion_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    return r.returncode
if __name__ == '__main__':
    sys.exit(main())
