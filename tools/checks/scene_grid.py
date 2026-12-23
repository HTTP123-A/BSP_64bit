"""scene_grid.py - every unit of every mission scene lies inside the spatial grid its scene's border gives (22.12, B20.51 smoke IJN12 STOP).

The game's grid has 150 x 150 cell lists around 0; gw_world.h (grid_cell_for) makes a cell 400 m, or border * 1.1 / 150 rounded up to 100 m
when the border (Map BorderSizeX / BorderSizeY, full widths) needs more. A unit placed beyond +-75 cells would be put in an edge cell (counted,
"spatial grid: point ... outside the grid" in guest64.log): a scene must not do that, its border must hold its units.

  python -B tools/checks/scene_grid.py DATA_DIR [DATA_DIR ...]   (later folders override earlier ones, as the data overlay does)
  python -B tools/checks/scene_grid.py --selftest                  the rule's numbers equal gw_world.h; plants: unit beyond, border left out"""
import math, os, re, sys, tempfile
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORLD = os.path.join(REPO, 'src', 'game', 'world', 'game_world', 'src', 'gw_world.h')
CELLS, CELL, MARGIN = 150, 400.0, 1.1
NUM = r'(-?[0-9.]+(?:e[-+]?\d+)?)'


def cell_for(bx, by):
    b = max(bx, by)
    if not (b > 0) or b > 1e7: return CELL
    return max(CELL, math.ceil(b * MARGIN / CELLS / 100.0) * 100.0)


def scene(text):
    """(borderX, borderY, [(x, z, line)]) of one .scn: the Map border and the place of every top-level entity (localframe at indent 2)"""
    bx = re.search(r'BorderSizeX\s*=\s*F\s*' + NUM, text); by = re.search(r'BorderSizeY\s*=\s*F\s*' + NUM, text)
    units = []
    for i, l in enumerate(text.split('\n'), 1):
        if l.startswith('  localframe ') and not l.startswith('   '):
            v = l.split()[1:17]
            try:
                if len(v) >= 16: units.append((float(v[12]), float(v[14]), i))
            except ValueError: pass                               # a number the game reads its own way ('11409..5389' in a stock scene): not ours to judge
    return float(bx[1]) if bx else 0.0, float(by[1]) if by else 0.0, units


def check(folders):
    files = {}
    for d in folders:
        s = os.path.join(d, 'universe', 'scenes')
        for r, _, fs in os.walk(s):
            for f in fs:
                if f.lower().endswith('.scn'): p = os.path.join(r, f); files[os.path.relpath(p, d).replace('\\', '/').lower()] = p
    bad = []
    for rel, p in sorted(files.items()):
        bx, by, units = scene(open(p, encoding='latin1').read())
        half = cell_for(bx, by) * CELLS / 2
        out = [(x, z, i) for x, z, i in units if abs(x) >= half or abs(z) >= half]
        if out:
            x, z, i = max(out, key=lambda u: max(abs(u[0]), abs(u[1])))
            bad.append('%s: %d units outside the grid +-%.0f m of border %.0f x %.0f (farthest %.0f, %.0f at line %d)' % (rel, len(out), half, bx, by, x, z, i))
    return len(files), bad


def selftest():
    w = open(WORLD, encoding='utf-8').read()
    for need in ('constexpr i32 kGridCells = %d;' % CELLS, 'constexpr float kGridCell = 400.0f;', 'b * 1.1f / static_cast<float>(kGridCells) / 100.0f) * 100.0f'):
        if need not in w: print('FAIL: gw_world.h lost "%s" (this check must use the game\'s rule)' % need); return 1
    assert cell_for(12000, 21000) == 400 and cell_for(80000, 99000) == 800 and cell_for(200000, 200000) == 1500 and cell_for(0, 0) == 400
    t = tempfile.mkdtemp(); d = os.path.join(t, 'universe', 'scenes', 'missions'); os.makedirs(d)
    unit = lambda x, z: '  localframe 1 0 0 0 0 1 0 0 0 0 1 0 %s -20 %s 1 ;\n    localframe 1 0 0 0 0 1 0 0 0 0 1 0 900000 0 0 1 ;\n' % (x, z)
    mapb = lambda bx, by: '    "Map" {\n      BorderSizeX = F %s ;\n      BorderSizeY = F %s ;\n    }\n' % (bx, by)
    open(os.path.join(d, 'a.scn'), 'w').write(mapb('80000.0000', '99000.0000') + unit('-31482.5437', '-47542.3714'))   # IJN12 of the scale layer: fits
    n, bad = check([t])
    if bad or n != 1: print('FAIL selftest: a good scene was refused: %s' % bad); return 1
    plants = {'unit beyond the grid': mapb('80000', '99000') + unit('10000', '-61000'),
              'border left out (stock grid +-30 km)': unit('-31482.5', '-47542.3'),
              'border too small for its units': mapb('12000', '21000') + unit('0', '31000')}
    for name, text in plants.items():
        open(os.path.join(d, 'a.scn'), 'w').write(text)
        if not check([t])[1]: print('FAIL selftest: plant not caught: ' + name); return 1
    print('scene_grid selftest: rule equals gw_world.h, %d plants caught' % len(plants)); return 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    if len(sys.argv) < 2: print(__doc__); sys.exit(2)
    n, bad = check(sys.argv[1:])
    print('scene_grid: %d scenes, %s' % (n, 'every unit inside its grid' if not bad else '%d with units outside:\n  ' % len(bad) + '\n  '.join(bad)))
    sys.exit(1 if bad else 0)
