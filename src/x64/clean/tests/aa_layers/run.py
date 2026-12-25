# run.py - builds and runs the offline test of heavy AA by layers (own/weapons/aa/aa_layers.h, aa_layers_shots.h). No game, no install.
#   python -B src/x64/clean/tests/aa_layers/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/aa_layers/run.py --plant    the test, then every plant must fail
import ctypes, os, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['low', 'jump', 'edge', 'shell', 'number', 'list', 'stale', 'everybody', 'year', 'early', 'left']
# the places that run the rules: each must still be there
SITES = [('src/x64/clean/own/weapons/shells.h', ['if (aa_layers::ceilingOf(cls) > cls->range) shellStep(tickPart, {}, seconds);']),
         ('src/x64/clean/own/weapons/gun.h', ['aa_layers::reachOf(shot, positionOf(target).y)']),
         ('src/x64/clean/own/weapons/gunners.h', ['aim.distance < aa_layers::reachOf(shell, aim.point.y)']),
         ('src/x64/clean/own/weapons/shells.h', ['shot.age > aa_layers::lifeOf(cls, positionOf(body).y)', 'shell->shot.age > aa_layers::lifeOf(cls, positionOf(shell).y)', 'aa_layers::strengthOf(cls, shell->shot.age, place->y)']),
         ('src/x64/clean/own/weapons/racks/launch.cpp', ['aa_layers::remember(classAt, aa_layers::ceilingOfBullet(aa_layers::ceilings(), id), id == aa_layers::kVtBullet)']),
         ('src/x64/clean/own/ai/craft_guns.h', ['    askLayer(unit, category, target);\n', 'list.ask(unit, category, ']),
         ('src/x64/clean/own/weapons/aa/aa_layers.cpp', ['listing() = now;', 'c.eax = eax, c.ecx = ecx, c.edx = edx;', 'known().fuze.store(fuzeOfDay(date)', 'listing().lower();', 'const std::lock_guard<std::mutex> hold(lock);']),
         ('src/x64/clean/replace.cpp', ['    aa_layers_install();\n']), ('src/x64/clean/linux/boot/rows.mk', ['BOOT_EXTRA+=own/weapons/aa/aa_layers.cpp']),
         ('src/x64/clean/modules.json', ['"aa_layers": {"own": "weapons/aa/aa_layers.cpp"']), ('config/game/bsp_ultra.ini', ['ceiling_5in38=3500'])]
def lost(read): return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in read(f)]
def main():
    out = os.path.join(C, 'obj', 't', 'aa_layers'); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'aa_layers_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'aa_layers_test.cpp')], env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    text = {f: open(os.path.join(REPO, f), encoding='utf-8', newline='').read().replace('\r\n', '\n') for f, _ in SITES}
    if lost(text.get): print('FAIL sites:\n  ' + '\n  '.join(lost(text.get))); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = [p for p in PLANTS if subprocess.run([exe, p], capture_output=True).returncode != 1]
    missed += [w for f, want in SITES for w in want if not lost(lambda x: text[x].replace(w, '') if x == f else text[x])]
    print('FAIL: plants not caught: %s' % missed if missed else 'aa_layers: %d plants caught' % (len(PLANTS) + sum(len(w) for _, w in SITES)))
    return 1 if missed else 0
if __name__ == '__main__': sys.exit(main())
