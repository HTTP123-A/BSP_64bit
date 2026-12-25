"""ciws_layer.py - layer "ciws" of scale_release_stage (25.12): the close-in weapons turn at their real speed, and the ship's HUD gets the place for their line.
STAGED only: no install. The fire control itself is C++ (src/x64/clean/own/weapons/aa/ciws_rules.h).
  zz_ciws.lua     device: turn / elevate in degrees a second. All had 3.5 rad/s = 200.
                  675 Phalanx: 100 / 86 (navweaps.com WNUS_Phalanx, Block 0 and 1). 684, 787, 788 (30 mm AK-630M, H/PJ-11): 70 / 50 (navweaps.com WNRussian_30mm-54_ak-630;
                  for the H/PJ-11 no figure was found: the same).
  gui_ship.lua    + ship_ciws_Text, above ship_info_plate: "CIWS AUTO 1550", written by own/menu/hud_readouts.cpp; empty on a ship without a CIWS.
Order: after hud_stage and shellkind_layer.py (they write gui_ship.lua too).
  python -B ciws_layer.py stage GAME OUT        GAME = the stage so far or the game; OUT gets the two files
  python -B ciws_layer.py check GAME [--plant]  C1 the devices of the table are CIWS (their bullet's name) and no CIWS is left out, C2 nobody else sets their speed later,
                                                C3 the widget is new and lies inside the frame of the plate below it, C4 the files are this table's. A plant for each."""
import os, re, sys
from pathlib import Path

LUA, GUI, TABLES = 'scripts/datatables/autoload/zz_ciws.lua', 'interface/gui_ship.lua', 'scripts/datatables/classtables/arcade/'
SPEEDS = {675: (100, 86), 684: (70, 50), 787: (70, 50), 788: (70, 50)}
SLOW_ALREADY = {569, 570}                                                    # the 40 mm test mounts of the exe's own data: their speed stays
WIDGET = '''
    GuiScreen["ship_ciws_Text"] = { -- ultra mod 2026-12-25 CIWS: text set by hud_readouts.cpp
        ["Pos"] = { 1.326841, 0.618000, -17.000000 },
        ["Size"] = { 0.160000, 0.026000 },
        ["Pivot"] = { 1.000000, 0.500000 },
        ["Color"] = { 1.000000, 0.980000, 0.920000, 1.000000 },
        ["geOrder"] = 13,
        ["Font"] = "Arial16",
        ["Align"] = "Right",
        ["VerticalAlign"] = "Center",
        ["DefaultShadow"] = 1,
    }
'''


def rd(p): return Path(p).read_bytes().decode('latin-1')
def lua():
    rows = ''.join('D(%d, %.4f, %.4f) -- %d / %d degrees a second\n' % (i, y * 3.14159265 / 180, p * 3.14159265 / 180, y, p) for i, (y, p) in sorted(SPEEDS.items()))
    return ('-- written by tools/scale_release_stage/ciws_layer.py: the real turning speeds of the close-in weapons (they had 200 degrees a second)\n'
            'local T = DeviceClass or ArcadeTable\n'
            'local function D(id, turn, elevate) if T and T[id] then T[id]["HorzRotSpeed"] = turn T[id]["VertRotSpeed"] = elevate end end\n' + rows)


def blocks(text): return {int(m[1]): m[2] for m in re.finditer(r'(?ms)^ArcadeTable\[(\d+)\] = [^\n]*\n\{(.*?)^\}', text)}
def ciws_devices(game):
    """every device whose bullet is a CIWS by its name, as own/weapons/aa/aa_rules.h isCiwsName"""
    name = lambda b: (re.search(r'(?m)^\t\["Name"\] = "([^"]*)"', b) or ('', ''))[1]
    guns = {i for i, b in blocks(rd(game / TABLES / 'bulletclasses.lua')).items() if re.search('CIWS|Phalanx|Goalkeeper|AK-630', name(b), re.I) and '"Bullet"' in b}
    return {i for i, b in blocks(rd(game / TABLES / 'deviceclasses.lua')).items() if any(int(x) in guns for x in re.findall(r'\["Bullet"\] = (\d+)', b))}


def check(game, text=None, widget=WIDGET, later=(), speeds=None):
    speeds = speeds or SPEEDS; bad = []; have = ciws_devices(game)
    bad += ['C1 device %d is no CIWS' % i for i in sorted(set(speeds) - have)] + ['C1 device %d is a CIWS and has no real speed here' % i for i in sorted(have - set(speeds) - SLOW_ALREADY)]
    files = [(p.name, rd(p)) for p in sorted((game / 'scripts/datatables/autoload').glob('*.lua')) if p.name.lower() > 'zz_ciws.lua' and p.stat().st_size < 1 << 20] + list(later)
    for f, t in files:
        if 'RotSpeed' in t and any(re.search(r'\b%d\b' % i, t) for i in speeds): bad.append('C2 %s sets a turning speed after this file' % f)
    gui = rd(game / GUI).replace(WIDGET, ''); plate = re.search(r'"ship_info_plate_M_Icon"\].*?"Pos"\] = \{ ([\d.]+), ([\d.]+).*?"Size"\] = \{ ([\d.]+), ([\d.]+)', gui, re.S)
    if 'ship_ciws_Text' in gui: bad.append('C3 %s has a ship_ciws_Text of somebody else' % GUI)
    if not plate: bad.append('C3 no ship_info_plate in %s: run this layer after hud_stage' % GUI)
    else:
        x, y, w, h = map(float, plate.groups()); px, py = map(float, re.search(r'"Pos"\] = \{ ([\d.]+), ([\d.]+)', widget).groups()); th = float(re.search(r'"Size"\] = \{ [\d.]+, ([\d.]+)', widget)[1])
        if py + th / 2 > y - h / 2: bad.append('C3 the text lies on the plate below it')
        if px > x + w + 0.0145: bad.append('C3 the text runs out of the frame on the right')
    if text is not None and text != lua(): bad.append('C4 %s is not the table of this layer' % LUA)
    return bad


def plants(game):
    yield 'a wrong device', check(game, speeds={**SPEEDS, 14: (70, 50)}), 'C1 device 14 is no'
    yield 'a CIWS forgotten', check(game, speeds={k: v for k, v in SPEEDS.items() if k != 787}), 'C1 device 787 is a CIWS'
    yield 'set later', check(game, later=[('zz_later.lua', 'T[675]["HorzRotSpeed"] = 3.5')]), 'C2 zz_later'
    yield 'text on the plate', check(game, widget=WIDGET.replace('0.618000', '0.645000')), 'C3 the text lies'
    yield 'changed by hand', check(game, text=lua().replace('1.7453', '3.5000')), 'C4'


def stage(game, out):
    if game.resolve() == out.resolve(): raise SystemExit('ciws_layer: use a separate overlay directory')
    gui = (game / GUI).read_bytes()
    if b'ship_ciws_Text' in gui: raise SystemExit('ciws_layer: %s already has the widget' % GUI)
    for rel, data in ((LUA, lua().encode('latin-1')), (GUI, gui + WIDGET.encode('latin-1'))):
        p = out / rel; p.parent.mkdir(parents=True, exist_ok=True); p.write_bytes(data); print('written', rel)


def main(a):
    plant = '--plant' in a; a = [x for x in a if x != '--plant']
    if len(a) == 3 and a[0] == 'stage': stage(Path(a[1]), Path(a[2])); a = ['check', a[1]]
    if len(a) != 2 or a[0] != 'check': raise SystemExit(__doc__)
    game = Path(a[1]); own = game / LUA; bad = check(game, rd(own) if own.exists() else None); missed = 0
    for b in bad: print('ciws_layer:', b)
    if plant:
        for name, got, want in plants(game): hit = any(g.startswith(want) for g in got); missed += not hit; print('plant ciws %s: %s' % (name, 'caught' if hit else 'NOT CAUGHT'))
    print('ciws layer: %s (%d devices)' % ('FAIL' if bad or missed else 'PASS', len(SPEEDS))); return int(bool(bad or missed))


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
