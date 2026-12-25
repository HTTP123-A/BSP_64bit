"""duel_river_plate.py - a small estimate of the River Plate gun battle, to choose the first numbers in "rules" of the two missions.

  python -B tests/duel_river_plate.py [STAGE] [--runs N] [--plant]     STAGE = data stage (default D:/BSP_work/b2011/data_B2011)
What is real: hull points, speeds, guns (count, reload, shell damage, range) from the stage's own tables. What is fitted: ONE hit law
p = A * (1000 / range)^K for every gun, so that a repeat of the two hidden flights of the old mission (WW2RPLT R3 and R5, 22.12, auto-play that
closes to 2500 m) gives the hull of Graf Spee seen on their pictures (HULL below). What is guessed: that both sides shoot by the same law, the
course of each ship (attack to a stand-off distance), no torpedoes, no repair, no smoke. So this says which side a rule favours, not who wins:
only a flight can prove the balance. Exit 1 when a side cannot win at all with the rules in the JSON files."""
import json, math, os, random, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE)
OUT_GAME = os.environ.get('BSP_CLEAN_GAME') or 'C:/BSP/BSP_Source/out/game_clean_b207'
# seconds: hull % of Graf Spee on the pictures of flights R5 / R3 (score line, one picture every 20 s); HMS Exeter was lost between 414 and 447 s in both
HULL = {280: (100, 100), 300: (98, 91), 320: (99, 90), 341: (94, 92), 361: (78, 91), 381: (73, 74), 401: (51, 70), 421: (27, 54), 441: (15, 29), 461: (6, 4)}
CLASS = {'GrafSpee': 870, 'Exeter': 21, 'Ajax': 263, 'Achilles': 263}


def rd(p): return open(p, encoding='latin-1').read()
def block(t, head):
    i = re.search(r'(?m)^\s*(?:ArcadeTable)?%s\s*=' % re.escape(head), t)
    if not i: return ''
    a = t.index('{', i.end()); d = 0
    for j in range(a, len(t)):
        d += (t[j] == '{') - (t[j] == '}')
        if d == 0: return t[a:j + 1]
def num(b, k, dflt=None):
    m = re.search(r'\["%s"\]\s*=\s*(-?[\d.]+)' % k, b); return float(m.group(1)) if m else dflt


def tables(stage):
    dt = os.path.join(stage, 'overlay', 'scripts', 'datatables')
    vc, dev = rd(dt + '/autoload/vehicleclasses.lua'), rd(dt + '/classtables/arcade/deviceclasses.lua')
    od, ob = rd(dt + '/classtables/one_mode_devices.lua'), rd(dt + '/classtables/one_mode_bullets.lua')
    bul = rd(OUT_GAME + '/scripts/datatables/classtables/arcade/bulletclasses.lua')
    swap = {int(a): int(c) for a, c in re.findall(r'(?m)^B\((\d+), 1, \d+, (\d+)\)', od)}
    def bullet(i):
        b = block(ob, 'T[%d]' % i) or block(bul, '[%d]' % i)
        s = {k: float(v) for k, v in re.findall(r'(?m)^S\(%d, "(\w+)", ([\d.]+)\)' % i, ob)}
        return {'range': s.get('Range') or num(b, 'Range'), 'dmg': ((s.get('DamageMin') or num(b, 'DamageMin')) + (s.get('DamageMax') or num(b, 'DamageMax'))) / 2}
    ships = {}
    for cid in sorted(set(CLASS.values())):
        b = block(vc, 'VehicleClass[%d]' % cid); guns = {}
        pl = b[b.index('["Platforms"]'):]
        for m in re.finditer(r'\["Gun"\]\s*=\s*\{\s*\[1\]\s*=\s*(\d+)', pl): guns[int(m.group(1))] = guns.get(int(m.group(1)), 0) + 1
        out = []
        for g, n in sorted(guns.items()):
            d = block(dev, '[%d]' % g); f = re.search(r'\["Function"\]\s*=\s*"(\w+)"', re.sub(r'--[^\n]*', '', d)); f = f.group(1) if f else ''
            if 'ARTILLERY' not in f: continue
            bid = swap.get(g) or int(num(d, 'Bullet')); bb = bullet(bid)
            barrels = BARRELS.get(g, 1)
            main = f in ('HEAVYARTILLERY', 'MEDIUMARTILLERY')
            out.append(dict(gun=g, mounts=n, share=1.0 if main else 0.5, barrels=barrels, reload=num(d, 'ReloadTime'), dmg=bb['dmg'], range=bb['range'], main=main))
        ships[cid] = dict(hp=num(b, 'HP'), speed=num(b, 'MaxSpeed'), guns=out)
    return ships
# barrels per mount (the device's mesh: 28 cm triple, 15 cm single, 10.5 cm twin; York 8 in twin, Leander 6 in twin, 4 in twin)
BARRELS = {565: 3, 622: 1, 627: 2, 10: 2, 217: 2, 218: 2}


class Ship:
    def __init__(s, name, x, z, T): s.name, s.x, s.z, s.c = name, x, z, T[CLASS[name]]; s.hp = s.full = s.c['hp']; s.out = False
    def h(s): return s.hp / s.full
    def d(s, o): return math.hypot(s.x - o.x, s.z - o.z)
    def go(s, x, z, dt, k=0.9):
        d = math.hypot(x - s.x, z - s.z); v = s.c['speed'] * k * dt
        if d > 1: s.x += (x - s.x) / d * min(v, d); s.z += (z - s.z) / d * min(v, d)
    def keep(s, o, r, dt, k=0.9):                                 # to distance r of o (closer: away from it; there: across)
        d = s.d(o)
        if d > r * 1.05: s.go(o.x, o.z, dt, k)
        elif d < r * 0.95: s.go(2 * s.x - o.x, 2 * s.z - o.z, dt, k)
        else: s.go(s.x + (o.z - s.z), s.z - (o.x - s.x), dt, k)


def salvo(a, b, law, dt, rng, skill=1.0, main_only=False):
    """expected damage of a on b in dt, as whole hits; law = (A, K, G): G = what Graf Spee does more than the plain law (28 cm shells against
    cruiser armour, her torpedoes), fitted on the loss of the first cruiser"""
    A, K, G = law; r = max(a.d(b), 500.0); tot = 0
    for g in a.c['guns']:
        if r > g['range'] or (main_only and not g['main']): continue
        p = min(0.35, A * (1000.0 / r) ** K) * skill * (G if a.name == 'GrafSpee' else 1.0)
        n = g['mounts'] * g['share'] * g['barrels'] * dt / g['reload'] * p
        k = int(n) + (rng.random() < n - int(n)) if rng else n
        tot += k * g['dmg']
    return tot


def old_flight(T, law, rng=None):
    """flights R3 / R5: hull of Graf Spee by time, time of Exeter's loss"""
    S, E, A, C = Ship('GrafSpee', -3000, 9000, T), Ship('Exeter', 3000, -2500, T), Ship('Ajax', 9000, 2500, T), Ship('Achilles', 9423, 2654, T)
    out, lost, t, dt = {}, None, 0, 1.0
    while t < 480 and S.hp > 0:
        t += dt; al = [s for s in (E, A, C) if s.hp > 0]
        if not al: break
        for s in al:
            if t > 20: s.keep(S, 2500, dt)
        tg = E if E.hp > 0 and (t < 120 or int(t / 60) % 2 == 0) else min(al, key=S.d)
        if S.d(tg) > 2500: S.go(tg.x, tg.z, dt)
        d = sum(salvo(s, S, law, dt, rng) for s in al); tg.hp -= salvo(S, tg, law, dt, rng); S.hp -= d
        if E.hp <= 0 and lost is None: lost = t
        out[int(t)] = max(0, 100 * S.h())
    return out, lost


def fit(T):
    best = None
    for k10 in range(10, 61, 2):
        K = k10 / 10.0; lo, hi = 1e-4, 20.0
        for _ in range(24):                                      # A so that the hull at 401 s is the mean of the two flights
            A = math.sqrt(lo * hi); h, _ = old_flight(T, (A, K, 1.0))
            if h.get(401, 0) > sum(HULL[401]) / 2: lo = A
            else: hi = A
        h, lost = old_flight(T, (A, K, 1.0)); e = sum((h.get(t, 0) - (a + b) / 2) ** 2 for t, (a, b) in HULL.items())
        if best is None or e < best[0]: best = (e, A, K)
    _, A, K = best; lo, hi = 0.5, 30.0
    for _ in range(24):                                          # G so that the first cruiser is lost at 430 s (flights: between 414 and 447 s)
        G = math.sqrt(lo * hi); _, lost = old_flight(T, (A, K, G))
        if lost is None or lost > 430: lo = G
        else: hi = G
    h, lost = old_flight(T, (A, K, hi)); return A, K, hi, h, lost


def rn(T, law, R, rng, stand):
    """Royal Navy side: the player closes to `stand`, breaks a ship off below 25 %. -> (result, hull of the ships, time)"""
    S, E, A, C = Ship('GrafSpee', 900, 100, T), Ship('Exeter', 6500, -3400, T), Ship('Ajax', 7500, -3100, T), Ship('Achilles', 7100, -3300, T)
    t, dt, opened, run, lost_t = 150, 1.0, False, None, 0
    port = (-17000, 6000)
    while t < R['mission_limit_s']:
        t += dt; al = [s for s in (E, A, C) if s.hp > 0]
        if len(al) < 2: return 'lost ships', S, (E, A, C), t
        if S.hp <= 0: return 'sunk', S, (E, A, C), t
        near = min(al, key=S.d); r = S.d(near)
        if r <= R['fire_open_range'] or t > R['fire_open_latest']: opened = True
        for s in al: s.keep(S, 7000 if s.h() < 0.25 else stand, dt)
        if run is None and S.h() <= R['break_off_hull']: run = t
        if run is None:
            if t >= R['break_off_latest_s']: return 'time', S, (E, A, C), t
            tg = near
            if E.hp > 0 and int(t / R['target_shift_s']) % 2 == 0 and (E.h() > R['exeter_spare_hull'] or near is E): tg = E
            if r < R['spee_band'][0]: S.go(2 * S.x - near.x, 2 * S.z - near.z, dt)
            elif r > R['spee_band'][1]: S.go(tg.x, tg.z, dt)
            else: S.go(S.x + (tg.z - S.z), S.z - (tg.x - S.x), dt)
        else:
            S.go(port[0], port[1], dt, 1.0); tg = near
            if math.hypot(S.x - port[0], S.z - port[1]) < R['home_range']: return 'port', S, (E, A, C), t
            lost_t = lost_t + dt if r > R['contact_range'] else 0
            if lost_t > R['contact_lost_s']: return 'contact', S, (E, A, C), t
        if opened:
            d = sum(salvo(s, S, law, dt, rng, R['own']) for s in al)
            if run is None or r < R['answer_range']: tg.hp -= salvo(S, tg, law, dt, rng, R['foe'])
            S.hp -= d
            if run is not None and t - run < R['break_off_cover_s']: S.hp = max(S.hp, R['break_off_floor'] * S.full)
    return 'limit', S, (E, A, C), t


def spee(T, law, R, rng, stand):
    """Graf Spee side: the player goes for Exeter at `stand`, then fights the light cruisers there, then runs north"""
    S, E, A, C = Ship('GrafSpee', -1400, 3600, T), Ship('Exeter', 6500, -3400, T), Ship('Ajax', 7500, -3100, T), Ship('Achilles', 7100, -3300, T)
    t, dt, t2, away, torp = 150, 1.0, 150, False, None
    sea = (-2000, 17000)
    while t < R['mission_limit_s']:
        t += dt; al = [s for s in (E, A, C) if s.hp > 0]
        if S.hp <= 0: return 'lost', S, (E, A, C), t
        lights = [s for s in (A, C) if s.hp > 0]
        if E.hp <= 0 or E.h() <= R['exeter_out_hull']: E.out = True
        if not lights and E.hp <= 0: return 'all sunk', S, (E, A, C), t
        mean = sum(s.h() for s in lights) / len(lights) if lights else 0
        if not away and E.out and (mean <= R['lights_break_hull'] or t - t2 >= R['lights_break_latest_s']): away = True
        if E.hp > 0: E.go(0, -19500, dt) if E.out else E.keep(S, R['exeter_band'][1], dt)
        for s in lights:
            if away: s.keep(S, R['shadow_range'], dt)
            elif R['torpedo_run_after_s'] <= t - t2 < R['torpedo_run_after_s'] + R['torpedo_run_s']: s.keep(S, R['torpedo_run_range'], dt)
            else: s.keep(S, R['lights_band'][1], dt)
        tg = E if not E.out else (min(lights, key=S.d) if lights else None)
        if away: S.go(sea[0], sea[1], dt, 1.0)
        elif tg: S.keep(tg, stand, dt)
        if away and math.hypot(S.x - sea[0], S.z - sea[1]) < R['sea_range']: return 'sea', S, (E, A, C), t
        d = (0 if E.out else salvo(E, S, law, dt, rng, R['foe'])) + (0 if away else sum(salvo(s, S, law, dt, rng, R['foe']) for s in lights))
        if tg and not away: tg.hp -= salvo(S, tg, law, dt, rng, R['own'])
        S.hp -= d
    return 'time', S, (E, A, C), t


# the numbers of the first plan (newmis_atlantic, 24.12): Exeter stands off at 8 km, the light cruisers at 6.5 km: she is worn down without a chance (--plant)
FIRST = {'exeter_band': [6500, 8000], 'lights_band': [5400, 6500], 'exeter_out_hull': 0.45, 'lights_break_hull': 0.55, 'lights_break_latest_s': 720, 'torpedo_run_range': 3800, 'torpedo_run_s': 100}


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]; st = a[0] if a and os.path.isdir(a[0]) else 'D:/BSP_work/b2011/data_B2011'
    runs = int(sys.argv[sys.argv.index('--runs') + 1]) if '--runs' in sys.argv else 60
    T = tables(st)
    for i, s in T.items():
        print('class %d: hull %.0f, %.1f m/s | %s' % (i, s['hp'], s['speed'], '; '.join('%d x%d%s %.0f dmg / %.0f s, %.0f m' % (g['mounts'], g['barrels'], '' if g['main'] else ' (half bear)', g['dmg'], g['reload'], g['range']) for g in s['guns'])))
    A, K, G, h, lost = fit(T); law = (A, K, G)
    print('hit law p = %.4f x (1000 / m)^%.1f, Graf Spee x %.1f: %s' % (A, K, G, '  '.join('%d m %.2f%%' % (r, 100 * min(0.35, A * (1000.0 / r) ** K)) for r in (2500, 4000, 6000, 9000))))
    print('old flights, hull %% at s: %s | Exeter lost at %s s (flights: 414-447)' % ('  '.join('%d: %.0f (%d/%d)' % (t, h.get(t, 0), x, y) for t, (x, y) in HULL.items()), lost and int(lost)))
    rc = 0
    # skill: the player's ships one step better than the enemy on normal, two on easy, one worse on hard (the scripts' SetSkillLevel); share guessed
    SK = {0: (1.25, 0.6), 1: (1.0, 0.85), 2: (0.85, 1.0)}
    for name, f, stands, good in (('ww2_river_plate', rn, (2500, 3500, 4500), ('sunk', 'port')), ('ww2_river_plate_spee', spee, (2500, 3500, 4500), ('sea', 'all sunk'))):
        R0 = json.load(open(os.path.join(KIT, 'missions', name + '.json'), encoding='utf-8'))['rules']; tot = 0
        if '--plant' in sys.argv and f is spee: R0 = dict(R0, **FIRST)
        for diff, (own, foe) in SK.items():
            R = {k: (v[diff] if isinstance(v, dict) else v) for k, v in ((k, {int(i): y for i, y in v.items()} if isinstance(v, dict) and set(v) <= {'0', '1', '2'} else v) for k, v in R0.items()) if k != 'fields'}
            R.update(own=own, foe=foe)
            for stand in stands:
                res, hs, ts, ho = {}, [], [], []
                for i in range(runs):
                    r, S, O, t = f(T, law, R, random.Random(i), stand); res[r] = res.get(r, 0) + 1; hs.append(max(0, S.h())); ts.append(t); ho.append([max(0, o.h()) for o in O])
                w = sum(res.get(g, 0) for g in good) / runs; tot += w
                print('%-21s diff %d, player at %d m: win %3.0f%%  %s | Graf Spee %.0f%%, Exeter / Ajax / Achilles %s | %.0f s' % (name, diff, stand, 100 * w, res, 100 * sum(hs) / runs,
                      ' '.join('%.0f%%' % (100 * sum(x[i] for x in ho) / runs) for i in range(3)), sum(ts) / runs))
        if tot == 0: print('FAIL %s: no win at all' % name); rc = 1
    print('Estimate only: one hit law fitted on two flights, no torpedoes, no repair. A flight has to prove it.')
    return rc


if __name__ == '__main__': sys.exit(main())
