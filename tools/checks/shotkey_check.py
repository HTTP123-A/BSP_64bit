# shotkey_check.py - check (branch shotkey, 23.12): the screenshot key's file side builds and behaves, offline, on any machine with a C++ compiler.
#   python -B tools/checks/shotkey_check.py          keys_patch.py check (row + consumer wiring + its plants) and tools/checks/shotkey_check.cpp
# shotkey_check.cpp compiles renderer/src/host_dx11/shot_file.h + shot_toast.h alone (MSVC cl from out/prebuilt/env64.txt on Windows, g++ / clang++ elsewhere) and
# plants a failing write (a folder that is a file, an encoder that fails, a half written file): the answer is false + one reason, no stub, no exception.
import os, shutil, subprocess, sys, tempfile
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
def compile_cmd(src, exe, env):
    if os.name == 'nt':
        return ['cl', '/nologo', '/std:c++17', '/EHsc', '/utf-8', '/Fo' + os.path.dirname(exe) + '\\', '/Fe' + exe, src, 'shell32.lib', 'ole32.lib'], env
    return [os.environ.get('CXX', 'g++'), '-std=c++17', '-o', exe, src], env
def env64():
    e = dict(os.environ); p = os.path.join(R, 'out', 'prebuilt', 'env64.txt')
    if os.name == 'nt' and os.path.exists(p):
        for l in open(p, encoding='utf-8', errors='replace'):
            if '=' in l: k, v = l.rstrip('\r\n').split('=', 1); e[k] = v
    return e
def main():
    k = subprocess.run([sys.executable, '-B', os.path.join(R, 'tools', 'keys', 'keys_patch.py'), 'check', '--selftest'], capture_output=True, text=True)
    print(k.stdout.strip() or k.stderr.strip())
    if k.returncode: return 1
    work = tempfile.mkdtemp(prefix='shotkey_', dir=os.environ.get('TMP') or None)
    exe = os.path.join(work, 'shotkey_check' + ('.exe' if os.name == 'nt' else ''))
    cmd, env = compile_cmd(os.path.join(R, 'tools', 'checks', 'shotkey_check.cpp'), exe, env64())
    cmd[0] = shutil.which(cmd[0], path=env.get('PATH')) or cmd[0]   # Popen looks in this process's PATH, not env's
    b = subprocess.run(cmd, capture_output=True, text=True, env=env, cwd=work)
    if b.returncode: print('shotkey_check: compile FAIL\n' + (b.stdout + b.stderr)[-3000:]); return 1
    r = subprocess.run([exe, os.path.join(work, 'run')], capture_output=True, text=True)
    shutil.rmtree(work, ignore_errors=True); print(r.stdout.strip()); print('shotkey_check: %s' % ('FAIL (%d)' % r.returncode if r.returncode else 'ok'))
    return 1 if r.returncode else 0
if __name__ == '__main__': sys.exit(main())
