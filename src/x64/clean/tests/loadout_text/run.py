# run.py - builds and runs the offline test of the line of a weapon set (own/planes/loadout_text.h) over every set of every plane class. No game.
#   python3 -B src/x64/clean/tests/loadout_text/run.py [--plant] [--sets FILE]
# FILE = what "tools/loadout/loadout_lines.py dump FILE" writes (default: written here from assets/tables). g++ when it is there, else cl of the tree.
# --plant: a fault put into a copy of the header must make the test fail.
import os, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
HEADER = os.path.join('own', 'planes', 'loadout_text.h')
PLANTS = {'a rocket against planes said to be for ships': ('.find(" AA") != std::string::npos ? "planes"', '.find(" AA") != std::string::npos ? "ships, ground"'),
          'pylons not added up': ('same->rounds += p.rounds', 'same->rounds = p.rounds'),
          'the order of the Lua table kept': ('std::sort(parts.begin(), parts.end()', 'if (false) std::sort(parts.begin(), parts.end()'),
          'a weapon left out without "..."': ('kFormats[all > n][form]', 'kFormats[0][form]'),
          'a use named for the wrong weapon': ('3 + (p1.use == p2.use) + 2 * (p2.use == p3.use)', '3 + 2 * (p1.use == p2.use) + (p2.use == p3.use)'),
          'names of the missiles not used': ('m.vehicle == w.vehicle', 'false'),
          'an empty use': ('"capture bases" : ', '"" : '),
          'letters smaller than the least': ('scale < kLeastScale && shown > 1}', 'false}')}
def build(out, first):
    src = os.path.join(HERE, 'loadout_text_test.cpp'); exe = os.path.join(out, 'loadout_text_test.exe')
    if shutil.which('g++'): cmd, env = ['g++', '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', '-I' + first, '-I' + C, src, '-o', exe], None
    else:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/I' + first, '/I' + C, '/Fo' + out + os.sep, '/Fe' + exe, src], toolchain.env()
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); sys.exit('loadout_text: does not compile')
    return exe
def main():
    with tempfile.TemporaryDirectory() as out:
        sets = sys.argv[sys.argv.index('--sets') + 1] if '--sets' in sys.argv else os.path.join(out, 'sets.txt')
        if '--sets' not in sys.argv and subprocess.run([sys.executable, '-B', os.path.join(REPO, 'tools', 'loadout', 'loadout_lines.py'), 'dump', sets]).returncode: return 1
        r = subprocess.run([build(out, C), sets], capture_output=True, text=True); print(r.stdout.strip())
        if r.returncode or '--plant' not in sys.argv: return r.returncode
        text, missed = open(os.path.join(C, HEADER), encoding='utf-8').read(), 0
        for name, (a, b) in PLANTS.items():
            if text.count(a) != 1: print('plant %-46s -> its place is gone from loadout_text.h' % name); missed += 1; continue
            copy = os.path.join(out, 'plant'); os.makedirs(os.path.join(copy, 'own', 'planes'), exist_ok=True)
            open(os.path.join(copy, HEADER), 'w', encoding='utf-8').write(text.replace(a, b).replace('#include "../', '#include "own/').replace('"loadout_kind.h"', '"own/planes/loadout_kind.h"')
                                                                          .replace('"loadout_weapons.inc"', '"own/planes/loadout_weapons.inc"'))
            r = subprocess.run([build(out, copy), sets], capture_output=True, text=True)
            print('plant %-46s -> %s' % (name, 'caught: ' + r.stdout.split('\n')[0] if r.returncode else 'NOT CAUGHT')); missed += not r.returncode
        return 1 if missed else 0
if __name__ == '__main__': sys.exit(main())
