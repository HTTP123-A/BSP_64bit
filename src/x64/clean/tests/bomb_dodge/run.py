# run.py - builds and runs the offline test of bomb spread (own/weapons/bomb_spread.h) and of ships that dodge bombs (own/ai/bomb_dodge.h). No game.
#   python -B src/x64/clean/tests/bomb_dodge/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/bomb_dodge/run.py --plant    the test, then every plant must fail
import ctypes, os, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
PLANTS = ['low', 'dive', 'ring', 'push', 'blind', 'far', 'stands', 'into', 'shore', 'swing', 'neighbour', 'nododge']
# the places that run the rules: each must still be there
SITES = [('src/x64/clean/own/ai/bomb_dodge.cpp', ['bomb_spread::isLevelDrop(', 'planes::isKind(plane, kinds::kDiveBomber)', 'skill == kElite;', '!byHand && isStaged(plane)', 'drop.driftX += push.x;', 'dot(torpedo, torpedo) <= 1e-4f', 'if (dodges) navigation->escape = torpedo;',
                                                  '!mayAvoidTorpedoes(navigation)', 'return isBusyWithPlanes(ship) ?', 'navigation->isSteeredByPlayer', 'navigation->isNearShore', 'bomb_drop::install()', 'exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass']),
         ('src/x64/clean/own/weapons/bomb_drop.cpp', ['id != kNuclearBomb;', 'push = Vec3{drop.driftX, push.y, drop.driftZ};', 'state.push = push;', 'exe::fn::rack::fireMessage']),
         ('src/x64/clean/replace.cpp', ['    bomb_dodge_install();\n']), ('src/x64/clean/linux/boot/rows.mk', ['BOOT_EXTRA+=own/ai/bomb_dodge.cpp own/weapons/bomb_drop.cpp']),
         ('src/x64/clean/linux/boot/rows_weak.cpp', ['void bomb_dodge_install() {}']), ('src/x64/clean/modules.json', ['"bomb_dodge": {"own": "ai/bomb_dodge.cpp"', '"bomb_drop": {"own": "weapons/bomb_drop.cpp"']), ('config/game/bsp_ultra.ini', ['[bomb_dodge]'])]
def lost(read): return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in read(f)]
def build(out, exe):
    source = os.path.join(HERE, 'bomb_dodge_test.cpp')
    if os.name != 'nt': return subprocess.run(['g++', '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', '-o', exe, source], capture_output=True)
    sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
    return subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, source], env=toolchain.env(), capture_output=True)
def main():
    out = os.path.join(C, 'obj', 't', 'bomb_dodge'); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'bomb_dodge_test.exe')
    r = build(out, exe)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); return 1
    text = {f: open(os.path.join(REPO, f), encoding='utf-8', newline='').read().replace('\r\n', '\n') for f, _ in SITES}
    if lost(text.get): print('FAIL sites:\n  ' + '\n  '.join(lost(text.get))); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = [p for p in PLANTS if subprocess.run([exe, p], capture_output=True).returncode != 1]
    missed += [w for f, want in SITES for w in want if not lost(lambda x: text[x].replace(w, '') if x == f else text[x])]
    print('FAIL: plants not caught: %s' % missed if missed else 'bomb_dodge: %d plants caught' % (len(PLANTS) + sum(len(w) for _, w in SITES)))
    return 1 if missed else 0
if __name__ == '__main__': sys.exit(main())
