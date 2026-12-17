# run.py - builds and runs the offline test of the AAM lock (own/weapons/missiles/aam_lock.h, the logic aam_lock.cpp runs on the HUD of the plane).
#   python -B src/x64/clean/tests/aam_lock/run.py      no game, no install
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
def main():
    out = os.path.join(C, 'obj', 't', 'aam_lock'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'aam_lock_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'aam_lock_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip()); return r.returncode
if __name__ == '__main__':
    sys.exit(main())
