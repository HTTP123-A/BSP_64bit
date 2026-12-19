# test_utf8_widen.py - builds and runs src/x64/tests/text/utf8_widen_test.cpp (own/text/utf8_widen.h: UTF-8 text decoded, single-byte text unchanged).
# player.py's names step runs it, so a break of the decode fails the build.
#   python -B tools/checks/test_utf8_widen.py      exit 0 = all cases right, 1 = a case failed or the test did not build
import os, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'build'))
import toolchain
SRC = os.path.join(ROOT, 'src', 'x64', 'tests', 'text', 'utf8_widen_test.cpp')

def main():
    with tempfile.TemporaryDirectory() as tmp:
        exe = os.path.join(tmp, 'utf8_widen_test.exe')
        cl = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++17', '/EHsc', '/W3', '/Fo' + tmp + '\\', '/Fe' + exe, SRC],
                            capture_output=True, text=True, env=toolchain.env(), cwd=tmp)
        if cl.returncode:
            print((cl.stdout + cl.stderr)[-1500:]); print('test_utf8_widen: does not build'); return 1
        run = subprocess.run([exe], capture_output=True, text=True)
        print(run.stdout.strip())
        return 1 if run.returncode else 0

if __name__ == '__main__':
    sys.exit(main())
