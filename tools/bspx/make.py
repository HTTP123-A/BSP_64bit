"""make.py - builds dist/bspx.pyz (zipapp, Windows and Ubuntu) and, only if PyInstaller is already installed, dist/bspx.exe.
Downloads nothing.   py -3 -B tools/bspx/make.py [--no-exe]"""
import os
import shutil
import subprocess
import sys
import zipapp

HERE = os.path.dirname(os.path.abspath(__file__))
DIST = os.path.join(HERE, 'dist')


def main():
    os.makedirs(DIST, exist_ok=True)
    stage = os.path.join(DIST, '_stage')
    shutil.rmtree(stage, ignore_errors=True)
    shutil.copytree(os.path.join(HERE, 'bspx'), os.path.join(stage, 'bspx'), ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
    with open(os.path.join(stage, '__main__.py'), 'w', encoding='utf-8', newline='\n') as h:   # keeps the exit code (zipapp's main= drops it)
        h.write('import sys\nsys.dont_write_bytecode = True\nfrom bspx.cli import main\nsys.exit(main())\n')
    target = os.path.join(DIST, 'bspx.pyz')
    zipapp.create_archive(stage, target, interpreter='/usr/bin/env python3', compressed=True)
    shutil.rmtree(stage, ignore_errors=True)
    print('made', target)
    if '--no-exe' in sys.argv:
        return 0
    try:
        import PyInstaller  # noqa: F401
    except ImportError:
        print('PyInstaller is not installed: no bspx.exe; on Windows use bspx.cmd (runs dist/bspx.pyz with py -3)')
        return 0
    r = subprocess.run([sys.executable, '-m', 'PyInstaller', '--onefile', '--console', '--name', 'bspx', '--distpath', DIST,
                        '--workpath', os.path.join(DIST, '_build'), '--specpath', os.path.join(DIST, '_build'),
                        os.path.join(HERE, 'bspx.py')], creationflags=0x08000000 if os.name == 'nt' else 0)
    print('bspx.exe', 'made' if r.returncode == 0 else 'failed (%d)' % r.returncode)
    return r.returncode


if __name__ == '__main__':
    sys.exit(main())
