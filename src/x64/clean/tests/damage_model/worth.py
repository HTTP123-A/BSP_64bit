"""worth.py - what each kind of shell is worth in hull points (slice 6, the AI's choice of shell): the same rule as damage_model.h
expectedHit / hullPoints / bestKind, written a second time on top of MOD/docs/proposals/scale_ranges/damage_sim.py (resolve, faces, effects).
  python -B worth.py --cases FILE    fixed rows for damage_model_test.cpp D16 / D17 (worth_cases.tsv)
  python -B worth.py --table DATA .. every main gun family of the data layers DATA (last wins) against ship classes: old choice, new choice, points"""
import collections, math, os, random, re, sys
SIM = r'C:/BSP/Battlestation Pacifics/MOD/docs/proposals/scale_ranges'
sys.path.insert(0, SIM); sys.dont_write_bytecode = True
import damage_sim as D

WATER_SHARE = 0.5                                                              # of a hit's water, what the pumps leave (the game's own estimate, unit_guns.cpp torpedoHitsToSink)
WATER_RATE, FIRE_RATE = 100.0, 40.0                                           # ShipGlobals WaterTickDamage, FireTickDamage: hull points a second
ANGLES = 3                                                                    # target broadside (0-30 degrees off its side), slanting, end on (60-90)


def faces_of(plates, beam, length, fall):
    """the faces a shell meets at that fall and their weights (as damage_sim.expected_factor)"""
    turret, barbette, conning = plates[5], plates[6], plates[7]; free = max(2.5, min(10.0, 0.05 * length))
    band = 2.0 + max(2.0, min(4.0, 0.5 * free)); height = 1.5 * free + 2.0
    side = length * height * math.cos(fall); top = length * beam * 0.8 * math.sin(fall); top = top / max(1e-9, side + top); side = 1 - top
    b = 0.15 if barbette > 0 else 0.0; t = 0.3 if turret > 0 else 0.0; tw = 0.25 if turret > 0 else 0.0; cw = 0.35 - tw if conning > 0 else 0.0
    hull = (free + 2) / height; belt = band / height; high = 1 - hull
    return (('Ends', top * .85 * .4 + side * hull * .4), ('Barbette', top * .85 * .6 * b), ('Deck', top * .85 * .6 * (1 - b)), ('Turret', top * .15 * t + side * high * tw),
            ('Superstructure', top * .15 * (1 - t) + side * high * (1 - tw - cw)), ('Belt', side * belt * .6), ('UpperSide', side * (hull - belt) * .6), ('Conning', side * high * cw))


def expected_hit(sh, plates, beam, length, v, fall, m=D.M):
    """-> per angle bin: mean factor, mean leak, mean fire; the mean of the bins' factors is damage_sim.expected_factor"""
    out = []
    for bin_ in range(ANGLES):
        got, weight = [0.0] * 3, 0.0
        for face, fw in faces_of(plates, beam, length, fall):
            if not fw > 0: continue
            comps = (('Steering', .15), ('None', .85)) if face == 'Ends' else (('Magazine', .18), ('Engine', .22), ('Fuel', .10), ('None', .50)) if face in ('Belt', 'UpperSide', 'Deck') else (('None', 1.0),)
            for comp, cw in comps:
                for a in (2 * bin_, 2 * bin_ + 1):
                    for r1 in range(3):
                        for r2 in range(3):
                            o, mult = D.resolve(sh, D.plate_of(plates, face), face, comp, v, fall, math.radians(7.5 + 15 * a), beam, plates[1], (1 + 2 * r1) / 6, (1 + 2 * r2) / 6, m)
                            _, leak, fire, _ = D.effects_of(o, face, comp, m); w = fw * cw / 18
                            for i, x in enumerate((mult, leak, fire)): got[i] += w * x
                            weight += w
        out.append([x / weight for x in got] if weight > 0 else [1.0, 1.0, 1.0])
    return out


def hull_points(hit, punch, armour, burning, m=D.M):
    factor, leak, fire = hit; low, high, water_s, fire_s, chance = punch; high = max(low, high)
    if armour <= low: mean, share = (low + high) / 2 - armour, 1.0
    elif armour >= high: mean = share = 0.0
    else: share = (high - armour) / (high - low); mean = share * (high - armour) / 2
    return mean * factor + share * min(1.0, chance * fire) * D.fire_to_add(burning, fire_s, m['fire_cap']) * FIRE_RATE + water_s * leak * WATER_RATE * WATER_SHARE


def tables(layers):
    """Bullets and ShellFamilies of the data as the game merges them (enough of Lua for these generated files)"""
    B, F = collections.defaultdict(dict), {}
    def body(i, text):
        for k in ('DamageMin', 'DamageMax', 'WaterDamage', 'FireDamage', 'FireChance', 'Range', 'CalibreMm', 'MassKg', 'PenMm0', 'FuseDelay', 'V0'):
            for x in re.finditer(r'(\t+| +)\["%s"\]\s*=\s*([-\d.]+)' % k, text): B[i]['ShellV0' if k == 'V0' and len(x[1]) > 1 else k] = float(x[2])
        for k in ('Kind', 'Gun', 'Comment'):
            x = re.search(r'\["%s"\] = "([^"]*)"' % k, text)
            if x: B[i][k] = x[1]
    for path in layers:
        t = open(path, encoding='latin-1').read()
        for x in re.finditer(r'(?ms)^(?:ArcadeTable|T|Bullets)\[(\d+)\] =[^\n{]*\s*\{.*?^\}', t): B[int(x[1])] = {}; body(int(x[1]), x[0])
        for x in re.finditer(r'(?m)\b[SB]\((\d+), "(\w+)", ([-\d.]+)\)', t): B[int(x[1])][x[2]] = float(x[3])
        for x in re.finditer(r'(?ms)^M\((\d+), \{(.*?)^\}\)', t): body(int(x[1]), x[2].replace('\t', '\t\t'))      # the Shell record of a bullet of the game
        for x in re.finditer(r'(?m)^ShellFamilies\[(\d+)\] = \{(.*)\}', t):
            F[int(x[1])] = {k: v.strip('"') for k, v in re.findall(r'\["(\w+)"\] = ("?\w+"?)', x[2])}
    return B, F


#          scheme of damage_armour_schemes.tsv, class armour in the game's table, the kind of target the AI sees
TARGETS = (('Iowa', 130, 'Heavy'), ('Colorado', 130, 'Heavy'), ('Yamato', 150, 'Heavy'), ('Nagato', 140, 'Heavy'), ('Kongo', 120, 'Heavy'), ('Essex', 90, 'Heavy'),
           ('Baltimore', 90, 'Cruiser'), ('Northampton', 90, 'Cruiser'), ('Takao', 90, 'Cruiser'), ('Cleveland', 80, 'Cruiser'), ('Fletcher', 60, 'Light'), ('Akatsuki', 60, 'Light'))


FLIGHT, HITS = {}, {}
def judge(B, fam, ship, armour, target, metres, angle=0, burning=0.0, m=D.M):
    """-> (historical, old choice, new choice, {kind: points}, {kind: direct part}); metres of history, angle: bin"""
    sc = D.SHIPS[ship]; kinds = [k for k in D.KINDS[1:] if k in fam]; old, new, direct = [0.0] * 5, [0.0] * 5, {}
    for k in kinds:
        b = B[int(fam[k])]; v0 = b.get('ShellV0') or b['V0']; km = max(500.0, round(metres / 1000.0) * 1000.0)
        sh = dict(kind=b['Kind'], cal=b['CalibreMm'], pen0=b['PenMm0'], fuse=b.get('FuseDelay', 0), v0=v0, mass=b['MassKg']); key = (sh['mass'], sh['cal'], v0, km)
        if key not in FLIGHT: FLIGHT[key] = D.at_range(sh['mass'], sh['cal'], v0, km)
        v, fall = FLIGHT[key]; key = tuple(sh.values()) + (ship, km)
        if key not in HITS: HITS[key] = expected_hit(sh, D.armour(sc), sc[5], sc[6], v, max(0.0, fall), m)
        hit = HITS[key]; i = D.KINDS.index(k); old[i] = sum(h[0] for h in hit) / ANGLES
        low, high = b.get('DamageMin', 0), b.get('DamageMax', 0)
        new[i] = hull_points(hit[angle], (low, high, b.get('WaterDamage', 0), b.get('FireDamage', 0), b.get('FireChance', 0) / 100), armour, burning, m)
        direct[k] = hull_points(hit[angle], (low, high, 0, 0, 0), armour, burning, m)
    hist = D.ai_choice(kinds, target, metres, B[int(fam[fam['Default']])]['Range'] / 0.31); h = D.KINDS.index(hist); margin = m['ai_margin_heavy'] if target == 'Heavy' else m['ai_margin']
    return hist, D.KINDS[D.best_kind(old, h, margin)], D.KINDS[D.best_kind(new, h, margin)], {k: new[D.KINDS.index(k)] for k in kinds}, direct


def table(layers):
    B, F = tables(layers); changed = total = 0; seen = set()
    for i, fam in sorted(F.items(), key=lambda x: -B[x[0]].get('CalibreMm', 0)):
        b = B[i]; same = tuple(tuple(sorted((k, str(v)) for k, v in B[int(n)].items() if k not in ('Comment', 'Gun'))) for k, n in fam.items() if k != 'Default')
        if b.get('CalibreMm', 0) < 100 or len([k for k in fam if k != 'Default']) < 2 or same in seen: continue
        seen.add(same)
        for ship, armour, target in TARGETS:
            for km in (8, 16, 24):
                if km * 310 > b['Range']: continue
                for angle in range(ANGLES):
                    hist, old, new, pts, direct = judge(B, fam, ship, armour, target, km * 1000.0, angle)
                    total += 1; changed += old != new
                    print('%5d %3.0f mm %-26s %-11s %2d km %-5s habit %-4s old %-4s new %-4s %s %s' % (i, b['CalibreMm'], b.get('Gun', '?')[:26], ship, km, ('side', 'slant', 'end')[angle], hist, old, new,
                          '*' if old != new else ' ', '  '.join('%s %.0f (%.0f)' % (k, x, direct[k]) for k, x in pts.items())))
    print('%d of %d choices changed' % (changed, total))


def cases(path):
    """rows for damage_model_test.cpp: hits = the grid by angle, points = hull points, choice = the pick of a real gun against a real ship"""
    shells = D.load_shells(); rnd = random.Random(25); m = D.M
    picks = [D.shell(shells, g, k) for g, k in (('46 cm', 'APHE'), ('16 in/50', 'APHE'), ('8 in/55', 'APHE'), ('8 in/55', 'SAP'), ('5 in/38', 'HE'), ('3 in/50', 'HE'))]
    head = lambda sh: '%s\t%g\t%g\t%g\t%g' % (sh['kind'], sh['cal'], sh['pen0'], sh['fuse'], sh['v0'])
    with open(path, 'w', newline='\n') as f:
        for i in range(60):
            sh = rnd.choice(picks); sc = D.SHIPS[rnd.choice(sorted(D.SHIPS))]; v, fall = round(rnd.uniform(.4, 1), 6), round(rnd.uniform(0, 1), 6)
            got = expected_hit(sh, D.armour(sc), sc[5], sc[6], v, fall)
            f.write('hits\t%s\t%s\t%g\t%g\t%.6f\t%.6f\t%s\n' % (head(sh), ','.join('%g' % x for x in D.armour(sc)), sc[5], sc[6], v, fall, ','.join('%.7f' % x for b in got for x in b)))
        for i in range(200):
            hit = [round(rnd.uniform(.1, 2.6), 4), round(rnd.uniform(.25, 1.25), 4), round(rnd.uniform(.3, 1.2), 4)]; low = rnd.choice((0, 80, 99, 132, 210, 300)); high = low + rnd.choice((-5, 0, 6, 20, 150))
            punch = (low, high, rnd.choice((0, 1, 5)), rnd.choice((0, 5)), rnd.choice((0, .09, .35, 1.5))); armour, burning = rnd.choice((0, 60, 90, 130, 140, 250)), rnd.choice((0, 0, 4, 11, 14, 60))
            f.write('points\t%s\t%s\t%g\t%g\t%.6f\n' % (','.join('%g' % x for x in hit), ','.join('%g' % x for x in punch), armour, burning, hull_points(hit, punch, armour, burning)))
        # the flown duel (engine 5000 m = 16 km of history): Takao's gun against Baltimore, broadside and end on, burning or not; DamageMin / Max of layer jpguns
        guns = {'JP8': (('20.3 cm/50 No. 2, 55', {'APHE': (210, 230, 1, 5, .20), 'HE': (115, 128, 1, 5, .29)}),), 'US8': (('8 in/55', {'APHE': (200, 220, 5, 5, .14), 'SAP': (160, 176, 5, 5, .18), 'HE': (110, 121, 5, 5, .23)}),),
                'JP41': (('41 cm/45 3rd', {'APHE': (260, 280, 5, 0, 0), 'HE': (143, 154, 5, 5, .09)}),)}
        for gun, ((name, kinds),) in guns.items():
            for ship, armour, target in (('Baltimore', 90, 'Cruiser'), ('Takao', 90, 'Cruiser'), ('Colorado', 130, 'Heavy'), ('Akatsuki', 60, 'Light')):
                for angle in range(ANGLES):
                    for burning in (0, 15):
                        sc = D.SHIPS[ship]; worth = [0.0] * 5; parts = []
                        for k, punch in kinds.items():
                            sh = D.shell(shells, name, k); v, fall = D.at_range(sh['mass'], sh['cal'], sh['v0'], 16000.0); v, fall = round(v, 6), round(max(0.0, fall), 6)
                            worth[D.KINDS.index(k)] = hull_points(expected_hit(sh, D.armour(sc), sc[5], sc[6], v, fall)[angle], punch, armour, burning)
                            parts.append('%s,%s,%.6f,%.6f' % (head(sh).replace('\t', ','), ','.join('%g' % x for x in punch), v, fall))
                        hist = D.KINDS.index(D.ai_choice(list(kinds), target, 0.0, 1.0)); best = D.best_kind(worth, hist, m['ai_margin_heavy'] if target == 'Heavy' else m['ai_margin'])
                        f.write('choice\t%s>%s\t%s\t%g\t%g\t%g\t%d\t%g\t%d\t%d\t%d\t%s\n' % (gun, ship, ','.join('%g' % x for x in D.armour(sc)), sc[5], sc[6], armour, angle, burning, target == 'Heavy', hist, best, '\t'.join(parts)))


if __name__ == '__main__':
    if '--table' in sys.argv: table(sys.argv[sys.argv.index('--table') + 1:])
    if '--cases' in sys.argv: cases(sys.argv[sys.argv.index('--cases') + 1])
