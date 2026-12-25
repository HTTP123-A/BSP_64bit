"""test_scene.py - facts of real missions, read by hand from the scene files, that the reader once had wrong. Each is asked twice: with the reader as it is (must hold) and
with the part that makes it right switched off (must fail: the test would see it).   python -B tests/test_scene.py     exit 0 = PASS, 2 = no game data"""
import contextlib, math, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import mklib as M
import mk_check as K, mk_ranges as R, mk_scene as S


@contextlib.contextmanager
def off(where, name, value):
    keep = getattr(where, name); setattr(where, name, value)
    try: yield
    finally: setattr(where, name, keep)


def model(m): return S.model(S.load(m), pictures=False)
def says(m, kind, word): return any(word in f['vi'] for f in K.run(S.load(m), kinds=[kind]))
def near_born(m):
    """metres from the player's start to the nearest enemy ship the script brings in the first two minutes"""
    s = S.load(m); mine = [(u['x'], u['z']) for u in K.ships(s) if u['side'] == s.player and K.shown(u)]
    return min([math.hypot(x - a, z - b) for t, n, side, x, z, c in K.born_of(s, K.play(s)) if K.foe(s, side) and t < 120 for a, b in mine] or [0])


def fresh(m):
    for p in (M.CACHE / 'play').glob('*%s.json' % m): p.unlink()


FACTS = [
    ('JM05: the 4 Wildcats of the scene file (GenerateInGame = false) are never made', lambda: not any(u['n'].startswith('F4F Wildcat') for u in model('JM05')['units']), lambda: off(S, 'never_made', lambda s: None)),
    ('JM05: RadiosStationCoastal Gun, US 01 is there and reaches 6045 m', lambda: any(b['n'] == 'RadiosStationCoastal Gun, US 01' and b['r'].get('gun') == 6045 for b in model('JM05')['bases']), lambda: off(S, 'lost_forts', lambda s: None)),
    ('JM05: Troop Transport 02 draws 10.2 m and stands over 6.7 m', lambda: says('JM05', 'land', 'Japan Troop Transport 02'), lambda: off(K, 'draught', lambda s, u: (M.draft(u.get('length')), False))),
    ('JM06: the order to follow PTPatrolPath02 stands inside a comment', lambda: not says('JM06', 'path', 'PTPatrolPath02'), lambda: off(M, 'lua_strip', lambda t: t.replace('--', '  '))),
    ('IJN18: the way back from the last to the first point of NCPath crosses land', lambda: says('IJN18', 'path', 'NCPath'), lambda: off(K, 'CIRCLE', 'no such word')),
    ('USN11: the menu names its scene with ".scn " at the end', lambda: S.find_id('USN11').lower().endswith('_2nd_battle'), lambda: off(M, 'mission_tree', S.PLAIN_TREE)),
    ('CHG02: luaSpawn(.., 10000, 15000, ..) brings its ships 10 km off, not 500 m', lambda: (fresh('chg_2_java'), near_born('CHG02'))[1] > 8000, lambda: off(K, 'SPY', K.SPY.replace('PutTo(e,', 'type(e,'))),
    ('JM02: a dialogue no line starts (dlg15) is no missing text', lambda: not says('JM02', 'text', 'dlg15'), lambda: off(K, 'DIALOGUE', K.re.compile('no such text'))),
]


def main():
    if hasattr(sys.stdout, 'reconfigure'): sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    if not S.names(): print('test_scene: no game data (BSP_GAME, MK_STAGE)'); return 2
    bad = 0
    for text, ask, without in FACTS:
        holds = bool(ask())
        try:
            with without(): seen = not ask()
        except (Exception, SystemExit) as x: seen = True
        if 'CHG02' in text: fresh('chg_2_java')
        bad += not (holds and seen); print('  %-4s %s%s' % ('ok' if holds and seen else 'FAIL', text, '' if holds and seen else ' (holds: %s, seen when switched off: %s)' % (holds, seen)), flush=True)
    print('test_scene: %s' % ('FAIL, %d' % bad if bad else 'PASS, %d facts' % len(FACTS))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
