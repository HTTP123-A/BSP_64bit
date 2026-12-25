"""hoses_judge.py GUEST64.LOG [--shrink] | --plant   - judges a flight of [crew] fire_teams by the log of deck_crew.cpp.
PASS: a hose was laid on a cruiser, a battleship and a carrier (ships of the class table); every class on the scene got all its posts; each hose
starts at the hydrant the table says, within reach (25 m / 12 m, far 32 m / 30 m); never more than 12 hoses at once; no missing Effects row;
the fire shrinks under the water ([crew] fire_shrink, "deck_crew: fire:" lines): a fire with flames gets down to half its size, none stays at full size
through WET_S seconds of water, none grows while the water is on it. --shrink: this last clause alone (a flight with other ships)."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); T = os.path.join(HERE, '../../../src/x64/clean/own/ships/fire_team_classes.h')


def table():
    t = open(T, encoding='utf-8').read()
    st = {int(m[1]): [tuple(float(v) for v in re.findall(r'(-?\d+\.\d+)f', l)[:3]) for l in m[2].split('\n')] for m in re.finditer(r'kStations(\d+)\[\] = \{\n(.*?)\n\};', t, re.S)}
    return {int(m[1]): (m[2], st[int(m[1])]) for m in re.finditer(r'^    \{(\d+), "[^"]+", Hull::k(\w+),', t, re.M)}

WET_S, SMALL, SHRUNK = 25.0, 0.5, 0.9                       # a poor stream (half as fast) is at 0.7 after WET_S


def shrink(log):
    bad, fires, small = [], {}, 0
    for m in re.finditer(r'deck_crew: fire: ship (\w+) fire (\d+) under (\d+) streams: share ([\d.]+) -> ([\d.]+) after (\d+) s, (\d+) flames', log):
        fires.setdefault((m[1], int(m[2])), []).append((int(m[3]), float(m[4]), float(m[5]), float(m[6]), int(m[7])))
    if not any(l[0] for v in fires.values() for l in v): return ['the fire does not shrink: no fire under water in the log'], 0, 0
    for (ship, key), v in sorted(fires.items()):
        wet = [l for l in v if l[0] > 0]
        if any(b > a + 0.005 for s, a, b, t, n in wet): bad.append('ship %s fire %d grows under the water' % (ship, key))
        for s, a, b, t, n in wet:
            if t >= WET_S and b > SHRUNK * a and b > 0.35 and n > 0: bad.append('the fire does not shrink: ship %s fire %d is at %.2f after %.0f s under %d streams' % (ship, key, b, t, s)); break
        small += any(b <= SMALL and n > 0 for s, a, b, t, n in wet)
    if not small: bad.append('the fire does not shrink: no fire with flames got down to %.2f' % SMALL)
    return bad, len(fires), small


def judge(log, tab):
    bad, kinds = [], {}
    for m in re.finditer(r'deck_crew: fire teams: class \w+ \(VehicleClass (\d+), ([^)]+)\) gets (\d+) of (\d+)', log):
        if m[3] != m[4]: bad.append('VehicleClass %s %s: %s of %s posts' % (m[1], m[2], m[3], m[4]))
    for m in re.finditer(r'deck_crew: hose: VehicleClass (\d+) ship (\w+) hose \d+ from hydrant (\d+) \((\S+), (\S+), (\S+)\), (\S+) m from fire .*?stream (\S+) m \(lob (\S+) m\), ends (\S+) m from it( \(far\))?', log):
        c, k = int(m[1]), int(m[3])
        if c not in tab: bad.append('hose on VehicleClass %d, not in the table' % c); continue
        kinds.setdefault({'DD': 'destroyer', 'BB': 'battleship', 'CV': 'carrier'}.get(tab[c][0], 'cruiser'), set()).add(m[2])
        if k >= len(tab[c][1]) or max(abs(float(m[4 + i]) - tab[c][1][k][i]) for i in range(3)) > 0.11: bad.append('VehicleClass %d: hydrant %d is not where the table has it' % (c, k))
        if float(m[7]) > (32.1 if m[11] else 25.1) or float(m[8]) > (30.1 if m[11] else 12.1): bad.append('VehicleClass %d hydrant %d: hose out of reach (%s m, %s m)' % (c, k, m[7], m[8]))
    for k in ('cruiser', 'battleship', 'carrier'):
        if k not in kinds: bad.append('no hose on a ' + k)
    most = [int(x) for x in re.findall(r'fire teams: \d+ hoses now \(most (\d+)\)', log)]
    if not most: bad.append('no report line of deck_crew')
    elif max(most) > 12: bad.append('%d hoses at once' % max(most))
    if re.search(r'deck_crew: fire teams: Effects\[\d+\] is not loaded', log): bad.append('a hose Effects row is not loaded')
    bad += shrink(log)[0]
    return bad, {k: len(v) for k, v in kinds.items()}, max(most or [0])


def plants(tab):
    hose = lambda c, k=3, dx=0.0, far='', d=9.0: 'deck_crew: hose: VehicleClass %d ship 0A0000%02X hose 0 from hydrant %d (%.1f, %.1f, %.1f), %.1f m from fire 0 (0.0, 5.0, 1.0): run 6.0 m, stream 4.0 m (lob 0.2 m), ends 1.0 m from it%s, 1 on this fire' % (
        (c, c % 256, k) + (tab[c][1][k][0] + dx,) + tab[c][1][k][1:] + (d, far))
    posts = lambda n: 'deck_crew: fire teams: class 0B000000 (VehicleClass 15, us/iowa) gets %d of 48 hose team posts (12 hoses x 2 ships x 2 men), 24 hydrants' % n
    rep = lambda n: 'fire teams: 3 hoses now (most %d), 9 hoses / 40 strips started, 1 far, most 30 effects at once' % n
    fire = lambda b, t, k=0, n=1, a=1.0, fl=1: 'deck_crew: fire: ship 0A000013 fire %d under %d streams: share %.2f -> %.2f after %.0f s, %d flames' % (k, n, a, b, t, fl)
    wet = [fire(1.0, 0), fire(0.88, 5), fire(0.42, 25), fire(0.3, 30), fire(0.35, 5, n=0, a=0.3)]
    hoses = [posts(48), hose(19), hose(15), hose(256, far=' (far)', d=30.0), rep(12)]
    good = hoses + wet
    cases = [('good log', good, None), ('no carrier', good[:3] + good[4:], 'no hose on a carrier'), ('posts short', [posts(40)] + good[1:], '40 of 48'), ('hydrant elsewhere', good + [hose(15, dx=2.0)], 'not where'),
             ('out of reach', good + [hose(15, d=28.0)], 'out of reach'), ('13 hoses', hoses[:4] + [rep(13)] + wet, '13 hoses at once'), ('empty log', [], 'no report line'),
             ('row missing', good + ['deck_crew: fire teams: Effects[1170] is not loaded in this mission'], 'not loaded'),
             ('fire stays 1.00', hoses + [fire(1.0, t) for t in (0, 5, 15, 30, 60)], 'fire 0 is at 1.00 after 30 s'), ('no fire lines', hoses, 'no fire under water'),
             ('one stays, one ok', good + [fire(1.0, t, k=2) for t in (0, 30)], 'fire 2 is at 1.00'), ('shrinks too little', hoses + [fire(1.0, 0), fire(0.85, 10)], 'got down to'),
             ('no flames there', hoses + [fire(b, t, fl=0) for b, t in ((1.0, 0), (0.3, 30))], 'no fire with flames'), ('grows under water', good + [fire(1.0, 0, k=3), fire(1.2, 10, k=3)], 'fire 3 grows'),
             ('poor stream', good + [fire(1.0, 0, k=4), fire(0.7, 25, k=4)], None)]
    ok = True
    for name, lines, want in cases:
        bad = judge('\n'.join(lines), tab)[0]; hit = (not bad) if want is None else any(want in b for b in bad); ok &= hit
        print('hoses_judge: %-18s -> %s' % (name, ('PASS' if want is None else 'caught') if hit else 'WRONG: %s' % bad))
    return ok


if __name__ == '__main__':
    tab = table()
    if sys.argv[1] == '--plant': sys.exit(0 if plants(tab) else 1)
    log = open(sys.argv[1], encoding='latin1').read()
    if '--shrink' in sys.argv[2:]:
        bad, n, small = shrink(log); print('\n'.join(bad)); print('SHRINK %s: %d fires, %d of them down to %.2f or less under water' % ('FAIL' if bad else 'PASS', n, small, SMALL)); sys.exit(1 if bad else 0)
    bad, kinds, most = judge(log, tab)
    print('\n'.join(bad)); print('HOSES %s: ships with hoses %s, most %d at once' % ('FAIL' if bad else 'PASS', kinds, most)); sys.exit(1 if bad else 0)
