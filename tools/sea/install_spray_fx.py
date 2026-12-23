# install_spray_fx.py - F2 bow spray (docs/proposals/sea_state_f2.md step 4): the effect row of its own, Effects[952] "SeaSprayBow", as a data overlay.
#   python -B tools/sea/install_spray_fx.py stage <empty dir>     the changed effects.lua into <dir>, the untouched original into <dir>/before/ (same
#                                                                 relative paths); nothing in the game or the assets is written
#   python -B tools/sea/install_spray_fx.py check <dir>           tools/checks/kept_effects.py --selftest with the staged effects.lua in place of the game's
#   [--game DIR]                                                  the game folder to read (default: the one kept_effects.py finds)
# The row is the feature's own (number in kFeatureEffectFirst .. Last of own/effects/kept_effects.h, a kKeptEffects line, no class field names it).
# Its particle files are the stock depth-charge splash (a file is data): splash_flat_main.pes (emitter 0.1 s, drops 1.4 s + 35 %, they rise and fall)
# and splash_flat_float.pes (foam on the water, 0.8 s). No sound, no water ring. own/ships/heel.cpp counts one alive for 2.5 s (sea_motion.h life).
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'checks'))
import kept_effects

NUMBER, NAME = 952, 'SeaSprayBow'
TABLE = os.path.join('scripts', 'datatables', 'autoload', 'effects.lua')
PARTICLES = ['splash_flat_main.pes', 'splash_flat_float.pes']
MARKER = 'Effects[%d] = ' % NUMBER
ROW = '\n'.join(['Effects[%d] = -- F2 bow spray of a ship in a head sea (tools/sea/install_spray_fx.py)' % NUMBER, '{'] +
                ['\t[%d] = { ["Autostart"] = true, ["Particle"] = "%s", ["Type"] = "Particle", },' % (i + 1, p) for i, p in enumerate(PARTICLES)] +
                ['\t["Comment"] = "F2 bow spray: own/ships/heel.cpp, [heel] spray=1",', '\t["Name"] = "%s",' % NAME, '\t["Type"] = "Effect",', '}'])

def game_of(argv):
    given = argv[argv.index('--game') + 1] if '--game' in argv else None
    game = kept_effects.game_dir(given)
    if not game: sys.exit('install_spray_fx: no game data (scripts/datatables/autoload/effects.lua) in %s' % (given or 'out/game or BSP_Source/out/game'))
    return game

def with_row(old):
    """effects.lua (bytes) with the row at its end; the line ends of the file are kept. Fails when another row has the number already"""
    s = old.decode('latin1')
    if MARKER in s:
        if ('["Name"] = "%s"' % NAME) in s.split(MARKER, 1)[1].split('\n}', 1)[0]: return None    # ours is there already
        sys.exit('install_spray_fx: effects.lua has another Effects[%d]: the number is taken, nothing staged' % NUMBER)
    nl = '\r\n' if '\r\n' in s else '\n'
    return (s.rstrip('\r\n') + nl + ROW.replace('\n', nl) + nl).encode('latin1')

def without_row(new):
    """effects.lua (bytes) as it was before our row: the game's file once a release installed it (with_row appends ROW at the end)"""
    s = new.decode('latin1')
    nl = '\r\n' if '\r\n' in s else '\n'
    tail = ROW.replace('\n', nl) + nl
    if not s.endswith(tail): return None
    return s[:-len(tail)].encode('latin1')


def stage(out, game):
    if os.path.exists(out) and os.listdir(out): sys.exit('install_spray_fx: %s is not empty: nothing staged' % out)
    for p in PARTICLES:
        if not os.path.isfile(os.path.join(game, 'particles', p)): sys.exit('install_spray_fx: the game has no particles/%s: nothing staged' % p)
    old = open(os.path.join(game, TABLE), 'rb').read()
    new = with_row(old)
    if new is None:                                                          # a release installed it already: stage the same file, before/ = the game's without it
        new, old = old, without_row(old)
        if old is None: sys.exit('install_spray_fx: the game has Effects[%d] %s, but not as the last row this tool writes: merge by hand' % (NUMBER, NAME))
        print('install_spray_fx: the game has Effects[%d] %s already (installed): staged as it is, before/ = the game\'s file without the row' % (NUMBER, NAME))
    for root, data in ((out, new), (os.path.join(out, 'before'), old)):
        path = os.path.join(root, TABLE)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, 'wb').write(data)
    print('install_spray_fx: staged %s (+ Effects[%d] %s, %d -> %d bytes) and before/%s from %s' % (TABLE, NUMBER, NAME, len(old), len(new), TABLE, game))
    return 0

def check(out, game):
    """kept_effects.py on the game, its Effects rows read from the staged effects.lua (and the other autoload files of the game)"""
    staged = os.path.join(out, TABLE)
    if not os.path.isfile(staged): sys.exit('install_spray_fx: no %s: stage first' % staged)
    d = kept_effects.load(game)
    real = kept_effects.read
    kept_effects.read = lambda p: real(staged) if os.path.normcase(os.path.abspath(p)) == os.path.normcase(os.path.abspath(os.path.join(game, TABLE))) else real(p)
    try: d['defs'] = kept_effects.definitions(game)
    finally: kept_effects.read = real
    row = d['defs'].get(NUMBER)
    bad, _ = kept_effects.judge(d)
    for b in bad: print('kept_effects (staged):', b)
    if not bad and not kept_effects.selftest(d): bad = ['selftest']           # its plants, on the staged rows
    print('install_spray_fx: Effects[%d] = %s; kept_effects with the staged table: %s' % (NUMBER, row, 'FAIL (%d)' % len(bad) if bad else 'all kept, defined and with their files'))
    return 1 if bad or not row or row[0] != NAME else 0

def main():
    a = [x for i, x in enumerate(sys.argv[1:]) if not x.startswith('--') and (i == 0 or sys.argv[i] != '--game')]
    if len(a) == 2 and a[0] in ('stage', 'check'):
        game = game_of(sys.argv)
        return stage(a[1], game) if a[0] == 'stage' else check(a[1], game)
    sys.exit('usage: install_spray_fx.py stage <empty dir> | check <dir> [--game DIR]')

if __name__ == '__main__':
    sys.exit(main())
