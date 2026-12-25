# run.py - the symbol of every weapon set of every plane class of the game, chosen by the real own/planes/loadout_symbol.h (loadout_symbol_test.cpp), is
# that of its main strike weapon; the places that show one still ask it. No game, no install. The pictures: tools/loadout_icons/icons_stage.py --check.
#   python -B src/x64/clean/tests/loadout_symbol/run.py [GAME] [--plant]      --plant: the game's own rule (first platform) and a place that took it back must fail
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
for d in ('build', 'loadout_icons'): sys.path.insert(0, os.path.join(REPO, 'tools', d))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
import icons_stage as I
SHOT = {'Bomb': 9, 'Torpedo': 10, 'Depthcharge': 11, 'Dummykamikazeplane': 13, 'Dummytarget': 14, 'Paratrooper': 15, 'Rocket': 18, 'Missile': 20}   # ShotClass+8 of the game's makers
MENU, PLANES = 'src/x64/clean/own/generated_menu/', 'src/x64/clean/own/generated_planes/'
SITES = {MENU + 'xmenu614600e_01.cpp': 2, MENU + 'xmenu665f30f_01.cpp': 2, MENU + 'xmenu66b6c0c_01.cpp': 8, MENU + 'xmenu674b80f_01.cpp': 2, MENU + 'xmenu675c40f_01.cpp': 12, PLANES + 'xplanes666dc0f_01.cpp': 2}
CHOSEN, LAUNCH = 'src/game/ui/gui/support_rings/chosen_entry.h', 'src/x64/clean/own/weapons/racks/launch.cpp'

def build(planted):
    out = os.path.join(C, 'obj', 't', 'loadout_symbol'); os.makedirs(out, exist_ok=True)
    src, exe = os.path.join(HERE, 'loadout_symbol_test.cpp'), os.path.join(out, 'loadout_symbol_test%s.exe' % ('_plant' if planted else ''))
    if os.name == 'nt':
        import toolchain
        cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/D_CRT_SECURE_NO_WARNINGS'] + ['/DLOADOUT_SYMBOL_PLANTED'] * planted + ['/Fo' + out + '\\', '/Fe' + exe, src], toolchain.env()
    else: cmd, env = [os.environ.get('CXX', 'g++'), '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror'] + ['-DLOADOUT_SYMBOL_PLANTED'] * planted + ['-o', exe, src], None
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: sys.exit((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
    return exe
def wrong(exe, sets):
    text = ''.join('%s %d %s\n' % (n, len(ps), ' '.join('%d %d %d' % (p, k, v) for p, k, v, _ in ps)) for n, ps in sets)
    r = subprocess.run([exe], input=text, capture_output=True, text=True); got = dict(l.split() for l in r.stdout.splitlines())
    bad = [] if r.returncode == 0 else ['the test ended with %d' % r.returncode]
    for n, ps in sets:
        want = min((I.ORDER.index(o), i) for i, (_, _, _, o) in enumerate(ps))[1]                          # strongest kind, of equal ones the first
        if got.get(n) != str(ps[want][0]): bad.append('%s: picture of platform %s, wanted %d (%s)' % (n, got.get(n), ps[want][0], ps[want][3]))
    return bad
def places(read):
    bad = []
    for f, n in SITES.items():
        t = read(f)
        if t.count('::menu::setSymbol(') != n: bad.append('%s: %d places ask for the symbol, %d expected' % (f, t.count('::menu::setSymbol('), n))
        if re.search(r'rack::loadoutOf|class_loadout_record\(', t): bad.append('%s: reads the set itself' % f)
    if 'planes_loadout::symbolShot(addressOf(game::classLoadoutRecord(c, loadout))' not in read(CHOSEN): bad.append(CHOSEN + ': loadoutPicture lost the rule')
    if 'planes_loadout::missilePictures(id)' not in read(LAUNCH): bad.append(LAUNCH + ': a missile lost its pictures')
    return bad
def main():
    data, r, sets = I.Data(args[0] if args else I.GAME), I.rule(), []
    for n, name, k, platforms in data.sets():
        row = []
        for p in platforms:
            b = data.bullet(p)
            if b is None: continue
            kind = (b.get('Type') or '').capitalize(); row.append((p, SHOT[kind], b.get('KamikazePlaneClass') or 0 if kind in I.MISSILE_TYPES else 0, I.weapon(b, r)[1]))
        if row: sets.append(('%d/%s' % (n, k), row))
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read()
    bad = wrong(build(False), sets) + places(read)
    for b in bad: print('FAIL', b)
    print('loadout_symbol: %d sets (%d with several kinds), %d places: %s' % (len(sets), sum(len({o for *_, o in ps}) > 1 for _, ps in sets), sum(SITES.values()) + 2, 'PASS' if not bad else '%d faults' % len(bad)))
    if bad or '--plant' not in sys.argv: return 1 if bad else 0
    old = wrong(build(True), sets); back = places(lambda f: read(f).replace('::menu::setSymbol(ecx, eax)', 'exe::class_loadout_record(ecx, eax)', 1))
    print('plant first platform: %s' % ('caught (%d): %s' % (len(old), old[0]) if old else 'MISSED')); print('plant a place reads the set itself: %s' % ('caught (%d): %s' % (len(back), back[0]) if back else 'MISSED'))
    return 0 if old and back else 1
if __name__ == '__main__': sys.exit(main())
