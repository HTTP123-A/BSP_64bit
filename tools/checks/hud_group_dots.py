# hud_group_dots.py - check: HUD weapon-group dots (the gunstate icons above the crosshair) = real weapons of the group, for modded ships.
# The exe draws one dot per MainPlatform platform whose gun category belongs to the group (stock: main guns and torpedo tubes only; small AA
# guns are not MainPlatform). A missile launcher marked MainPlatform adds a dot to a stock group (Harpoon = TORPEDO, Tomahawk = LIGHTARTILLERY,
# SM-2 = FLAK) although the player fires it from the missile groups 5/6/G/X; the Burke showed 2 gun / 3 torpedo / 2 AA dots (owner 18/12).
# Rule: a platform whose gun fires a DummyKamikazePlane (missile) is not MainPlatform. Ships in CHECKED must pass; the rest are listed as notes.
#   python -B tools/checks/hud_group_dots.py [game dir]     exit 0 = CHECKED ships clean, 1 = findings
import os, re, sys
GAME = r'C:\BSP\BSP_Source\out\game'
CHECKED = {969: 'Arleigh Burke'}
CAT = {'LIGHTARTILLERYFLAK': 'gun+AA', 'LIGHTARTILLERY': 'gun', 'MEDIUMARTILLERY': 'gun', 'HEAVYARTILLERY': 'gun', 'FLAK': 'AA', 'AAMACHINEGUN': 'AA',
       'TORPEDO': 'torpedo', 'DEPTHCHARGE': 'depthcharge', 'DEPTHCHARGELAUNCHER': 'depthcharge'}

def tables(path):
    t = open(path, encoding='latin-1').read()
    return {int(m.group(1)): m.group(0) for m in re.finditer(r'^ArcadeTable\[(\d+)\] =[^\n]*\n\{.*?^\}', t, re.S | re.M)}

def run(game):
    base = os.path.join(game, 'scripts', 'datatables')
    dev = tables(os.path.join(base, 'classtables', 'arcade', 'deviceclasses.lua'))
    bul = tables(os.path.join(base, 'classtables', 'arcade', 'bulletclasses.lua'))
    msl_bullets = {n for n, b in bul.items() if '"DummyKamikazePlane"' in b}
    msl_dev = {n for n, b in dev.items() if any(int(x) in msl_bullets for x in re.findall(r'\["Bullet"\] = (\d+),', b))}
    vc = open(os.path.join(base, 'autoload', 'vehicleclasses.lua'), encoding='latin-1').read()
    bad, notes = [], []
    for m in re.finditer(r'^VehicleClass\[(\d+)\][^\n]*\n', vc, re.M):
        vid = int(m.group(1)); s = m.start(); e = vc.find('\nVehicleClass[', s + 10); blk = vc[s:e if e > 0 else len(vc)]
        dots = {}
        for p in re.finditer(r'\t\t\[(\d+)\] =\s*\n\t\t\{\s*\n((?:(?!\n\t\t\}).)*?)\n\t\t\}', blk, re.S):
            g = re.search(r'\["Gun"\] =\s*\{\s*\[1\] = (\d+)', p.group(2))
            if not g or 'MainPlatform' not in p.group(2):
                continue
            d = int(g.group(1)); fn = re.search(r'\["Function"\] = "(\w+)"', dev.get(d, ''))
            if d in msl_dev:
                (bad if vid in CHECKED else notes).append('VC %d platform %s: missile device %d is MainPlatform -> extra dot in a %s group' % (vid, p.group(1), d, CAT.get(fn and fn.group(1), '?')))
    return bad, notes

if __name__ == '__main__':
    game = sys.argv[1] if len(sys.argv) > 1 else GAME
    bad, notes = run(game)
    for b in bad:
        print('FAIL', b)
    print('hud_group_dots: %d finding(s) on %s; %d note(s) on other ships (not checked yet)' % (len(bad), ','.join(CHECKED.values()), len(notes)))
    sys.exit(1 if bad else 0)
