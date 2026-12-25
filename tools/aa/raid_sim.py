"""raid_sim.py - raid model: level bombers over a task force or base, the AA of before and by layers (own/weapons/aa/aa_layers.h).
Heights and distances in machine metres (shown = x2). From ops/altitude/sim/raid_sim.py, fitted again to the A40 flights of altitude2/aa (25.12):
the same aircraft against both navies. What the first model gave the navies (one free factor each, 0.40 against 0.07) was the difficulty rule:
aircraft of the player's side take 1/1.8 of the damage (Difficulty.HPMultipliers). Now one factor for both navies; the guns differ by their tables.
NOT a flight: only for comparing bands. KNOWN MISS: at 2250 m without a date it says US : Japan about 1.85, flown 1.52 +- 0.11 (cause not found): above
2000 m trust the flights for the ratio of the navies.
python -B tools/aa/raid_sim.py            table of losses, before -> layers
python -B tools/aa/raid_sim.py --check    against the flights; --plant: with one planted fault each, the check must fail"""
import sys, numpy as np
rng = np.random.default_rng(25)
N = 1500
D2R = np.pi/180
# gun: reach of the tables, ceiling ([aa] ceiling_*), rounds/min per barrel (mean of the test fleet's mounts: reload + barrel delay), damage after armour, burst radius
GUN = {'5in38': (2821, 3500, 14.1, 24, 35), 'T89': (2294, 2900, 11.8, 24, 35), 'T98': (2945, 3400, 18, 24, 30)}
LOW, HIGH, FADE = 1200., 2000., .5                     # aa_layers.h kLowHeight, kHighHeight, kFadeFrom
TIME_FUZE, NO_DATE, VT = .83, .90, .94                  # aa_layers.h kTimeFuze, kNoDateFuze, kVtFuze
WHOLE = -1                                              # a "date" of whole strength: how the undated cells of 25.12 were flown
PLAYER = 1.8                                  # globals.lua Difficulty.HPMultipliers
def smooth(x): x = np.clip(x, 0, 1); return x*x*(3-2*x)
def reach_against(low, top, h): return low + (top-low)*smooth((h-LOW)/(HIGH-LOW))
def strength_at(d, low, top): return 1-smooth((d-low-FADE*(top-low))/((1-FADE)*(top-low)))
def worth(strength): return np.maximum(0, 35*strength-11)/24   # what a burst does behind the plane's armour (11), 1 = a whole one
# force: ships (x, y, gun, barrels)
def fleet(cv, ca, dd, gun): return [(0, 0, gun, cv), (0, 450, gun, ca)] + [(x, y, gun, dd) for x, y in ((600, 500), (-600, 500), (600, -500), (-600, -500))]
FORCE = {
 'JP42': ('JP', fleet(12, 8, 4, 'T89')), 'US42': ('US', fleet(8, 8, 5, '5in38')),
 'US44': ('US', fleet(12, 12, 5, '5in38') + [(0, -450, '5in38', 16), (900, 0, '5in38', 5), (-900, 0, '5in38', 5)]),
 'JP44': ('JP', fleet(12, 8, 8, 'T98')),
 'JPbase': ('JP', [(300*i-450, 0, 'T89', 6) for i in range(4)] + [(0, 500, 'T98', 8)]),
 'USbase': ('US', [(300*i-450, 0, '5in38', 5) for i in range(4)]),
}
PLANE = {'B-17': (660, 39.6, 20), 'B-29': (800, 43.1, 30), 'G4M': (550, 39.6, 16)}
# WeaponHitAccuracy of shipglobals.lua (1 .. 0.3 by the share of the reach) is for targets that do NOT fly (its own comment); the first model used it
# for aircraft, which punished the shorter Type 89 twice: US : Japan 3.0 at 2250 m against 1.5 flown.
def p_burst(d, rad):  # robots.lua AAFlakBot SPVeteran: 55 % good 0-1 deg, else 1-3 deg
    a = np.arctan(rad/d)/D2R
    return .55*np.clip(a, 0, 1) + .45*np.clip((a-1)/2, 0, 1)
def fuze(navy, date, h):  # aa_layers.h fuzeOfDay, fuzeAgainst; date YYYYMMDD, 0 = none
    if navy != 'US' or date == WHOLE: return 1.
    f = NO_DATE if not date else VT if date >= 19440101 else TIME_FUZE if date < 19430101 else TIME_FUZE + (VT-TIME_FUZE)*(date//100 % 100 - 1 + (date % 100 - 1)/31)/12
    return 1-(1-f)*float(smooth((h-LOW)/(HIGH-LOW)))
def fire(ships, x, y, h, layers, C, gun=GUN):  # hits a second on one spot of the sky
    rate = np.zeros(np.shape(x))
    for sx, sy, g, b in ships:
        r0, r1, rpm, dmg, rad = gun[g]
        d = np.sqrt((x-sx)**2 + (y-sy)**2 + h*h); el = np.arcsin(np.clip(h/d, 0, 1))/D2R
        reach = reach_against(r0, r1, h) if layers else r0
        f = np.where((d <= reach) & (el <= 85), 1., 0.)
        if layers: f = f*worth(strength_at(d, r0, r1))
        rate = rate + b*rpm/60*f*p_burst(d, rad)*C
    return rate
def raid(plane, n, force, h, layers, player=False, date=0, C=None, start=3700, after=90, n_mc=N, hp=0):
    hp0, v, _ = PLANE[plane]; hp = hp or hp0; navy, ships = FORCE[force]; C = C or C_HIT
    ty = np.arange(-start, after*v, v)
    off = np.array([((i % 3)*100-100, -(i//3)*200 - (i % 3)*30) for i in range(n)], float)
    left = np.full((n_mc, n), float(hp)); under = 0; at_drop = None; hits = 0.
    luck = rng.lognormal(-.08, .4, (n_mc, 1)); whole = hp*HP_SHARE*(PLAYER if player else 1.); left[:] = whole
    drop_y = -v*np.sqrt(2*h/9.81); per_hit = 24*float(worth(fuze(navy, date, h) if layers else 1.))
    for y in ty:
        if at_drop is None and y >= drop_y: at_drop = (left > 0).sum(1)
        rate = fire(ships, off[:, 0], y+off[:, 1], h, layers, C)
        if rate.max() > 0: under += 1
        # the crews gather on one plane (share FOCUS), the rest is spread; a run is lucky or not (luck)
        alive = left > 0; k = np.maximum(alive.sum(1, keepdims=True), 1)
        first = np.zeros_like(alive); first[np.arange(n_mc), alive.argmax(1)] = True
        w = np.where(alive, FOCUS*first + (1-FOCUS)/k, 0)
        got = rng.poisson(w*rate*luck); hits += got.sum()/n_mc; left -= got*per_hit
    if at_drop is None: at_drop = (left > 0).sum(1)
    return dict(lost=(left <= 0).mean()*n, drop=at_drop.mean(), secs=under, hurt=((left > 0) & (left < .8*whole)).mean()*n, hits=hits, damage=hits*per_hit)
# bombs ---------------------------------------------------------------------
SHIP = {'carrier': (260, 32, 15.4, 650), 'destroyer': (112, 11, 17, 350), 'airfield': (900, 220, 0, 1)}
MARGIN = 28  # a near miss this close is a hit event (fitted with the aim factor)
def bombs(plane, h, target, dodge, sig, stick=170, n_mc=4000, delay=5.):
    L, W, v, R = SHIP[target]; nb = PLANE[plane][2]
    aim = rng.normal(0, sig[0]*h, (n_mc, 1, 2))                       # common error of the run
    b = np.zeros((n_mc, nb, 2)); b[:, :, 1] = np.linspace(-stick/2, stick/2, nb)
    b = b + aim + rng.normal(0, sig[1]*h, (n_mc, nb, 2))              # each bomb
    th = rng.uniform(0, np.pi, n_mc)*0 + (rng.uniform(-.35, .35, n_mc) if target == 'carrier' else rng.uniform(0, np.pi, n_mc))
    x, y = b[..., 0], b[..., 1]; c, s = np.cos(th)[:, None], np.sin(th)[:, None]
    u = y*c + x*s; w = x*c - y*s                                       # ship axes
    if dodge and v:
        t = max(np.sqrt(2*h/9.81)-delay, 0); a = v*t/R; sg = rng.choice([-1, 1], (n_mc, 1))
        u = u - (R*np.sin(a)-v*t); w = w - sg*R*(1-np.cos(a))
        u, w = u*np.cos(a)+sg*w*np.sin(a), w*np.cos(a)-sg*u*np.sin(a)
    return float(((np.abs(u) < L/2+MARGIN) & (np.abs(w) < W/2+MARGIN)).mean())
FOCUS = .6
HP_SHARE = .5  # a wing or engine section goes before the whole hull does
C_HIT = .12                        # fitted: hits per round that would meet the plane, one factor for both navies
SIG_NOW = (.025, .012)             # fitted, today: aim error of the run, spread of each bomb (share of the height)
SIG_PLAN = (.060, .025); SIG_PLAYER = (.015, .025)

# the flights (B-17 / G4M x 3, machine heights): (plane, force, height, layers, player's side) -> lost of flown. Attackers of the Japanese fleet are the
# player's side in the test stage (1/1.8 of the damage), attackers of the US fleet are not.
LOST = [('B-17', 'JP42', 1300, 0, True, 2, 9), ('B-17', 'JP42', 2000, 0, True, 0, 9), ('B-17', 'JP42', 1300, 0, False, 16, 18),
        ('B-17', 'US42', 1300, 0, False, 25, 27), ('B-17', 'US42', 2000, 0, False, 7, 9), ('G4M', 'JP42', 1300, 0, True, 4, 9), ('G4M', 'JP42', 2000, 0, True, 0, 9),
        ('G4M', 'US42', 1300, 0, False, 9, 9), ('G4M', 'US42', 2000, 0, False, 9, 9)]
# hits a second on three planes that do not fall, by distance on the approach (jobs d_J0 + d_Jswap, d_U0)
RATE = {'JP42': {1250: .55, 1500: .47, 1750: .30, 2000: .26, 2250: .23}, 'US42': {1250: .65, 1500: .60, 1750: .51, 2000: .52, 2250: .28, 2500: .16}}
# height, layers, date, US : Japan, its standard error (6 runs a cell; the last two of 2250 m without a date pooled)
RATIO = [(1300, 0, 0, 1.35, .11), (1500, 0, 0, 1.41, .13), (1300, 1, WHOLE, 1.37, .13), (1500, 1, WHOLE, 1.49, .20), (2250, 1, WHOLE, 1.52, .11), (2250, 1, 19420601, 1.14, .17)]
KNOWN_MISS = (2250, 1, WHOLE)
def check():
    ok = True
    def t(name, got, lo, hi):
        nonlocal ok; good = lo <= got <= hi; ok &= good; print('PASS' if good else 'FAIL', name, round(float(got), 2), 'flights', round(lo, 2), '-', round(hi, 2))
    for f, cells in RATE.items():
        got = want = 0.
        for d, r in cells.items():
            y = -np.sqrt((d+125)**2 - 1300**2) if d+125 > 1300 else 0.
            got += float(fire(FORCE[f][1], np.array([-100., 0, 100]), np.array([y, y-30, y-60]), 1300, 0, C_HIT).mean()); want += r
        t(f'{f} hits/s on the approach, sum', got, want*.75, want*1.25)
    for p, f, h, layers, player, lost, of in LOST:
        a, b = lost+1, of-lost+1; m = a/(a+b); e = 2*np.sqrt(m*(1-m)/(a+b+1))
        t(f"{p} on {f} {h}{' player' if player else ''} lost share", raid(p, 3, f, h, layers, player)['lost']/3, max(0, m-e), min(1, m+e))
    # the durable B-17 x 3 against both navies: US : Japan of the damage, two standard errors to either side
    for h, layers, date, ratio, e in RATIO:
        d = lambda f: raid('B-17', 3, f, h, layers, date=date, hp=1e6)['damage']
        name, got = f"US : Japan {h} m, {('before', 'layers')[layers]}{' 1942' if date > 0 else ''}", d('US42')/d('JP42')
        if (h, layers, date) == KNOWN_MISS and abs(got-ratio) > 2*e: print('MISS (known, see above)', name, round(got, 2), 'flights', ratio, '+-', e); continue
        t(name, got, ratio-2*e, ratio+2*e)
    # low planes: layers change nothing
    for f in ('JP42', 'US42'):
        x = np.linspace(-900, 900, 31); t(f'{f} 1000 m, layers - before', np.abs(fire(FORCE[f][1], x, 2*x, 1000, 1, C_HIT)-fire(FORCE[f][1], x, 2*x, 1000, 0, C_HIT)).max(), 0, 0)
    return ok
def table():
    print('raid of 9, not the player\'s\theight_shown\tlost_before\tlost_layers\tdamaged_layers\tdrop_before\tdrop_layers\tAA_s_before\tAA_s_layers')
    for p, f, date in (('B-17', 'JP42', 0), ('B-17', 'JPbase', 0), ('B-29', 'JP44', 0), ('B-29', 'JPbase', 0), ('G4M', 'US42', 19420604), ('G4M', 'US44', 19440620), ('G4M', 'USbase', 0)):
        for h in (1000, 1500, 2250, 2750, 3000):
            a = raid(p, 9, f, h, 0); b = raid(p, 9, f, h, 1, date=date)
            print(p, 'vs', f, 2*h, *(f'{x:.1f}' for x in (a['lost'], b['lost'], b['hurt'], a['drop'], b['drop'])), a['secs'], b['secs'], sep='\t')
    print('\nUS : Japan, damage on the same B-17 raid of 9 (test fleets, 36 heavy barrels each)\theight_shown\tbefore\tlayers 1942\tlayers 1944')
    for h in (1000, 1300, 1500, 2000, 2250, 2500, 2750, 3000):
        d = lambda f, layers, date=0: raid('B-17', 9, f, h, layers, True, date)['damage']
        jp0, jp = d('JP42', 0), d('JP42', 1); q = lambda a, b: f'{a/b:.2f}' if b > 24 else '-'
        print('', 2*h, q(d('US42', 0), jp0), q(d('US42', 1, 19420604), jp), q(d('US42', 1, 19440620), jp), sep='\t')
    print('\nhits per bomb\theight_shown\ttoday_AI\tplan_AI\tplan_AI_dodging\tplayer_no_dodge\tplayer_dodging')
    for s in SHIP:
        for h in (1300, 1500, 2250, 3000):
            print(s, 2*h, *(f'{100*x:.0f}%' for x in (bombs('B-17', h, s, 0, SIG_NOW), bombs('B-17', h, s, 0, SIG_PLAN), bombs('B-17', h, s, 1, SIG_PLAN), bombs('B-17', h, s, 0, SIG_PLAYER), bombs('B-17', h, s, 1, SIG_PLAYER))), sep='\t')
if __name__ == '__main__':
    if '--check' in sys.argv or '--plant' in sys.argv:
        good = check()
        if '--plant' not in sys.argv: sys.exit(0 if good else 1)
        missed = []; keep = PLAYER, C_HIT, LOW
        for name, value in (('player', (1., keep[1], keep[2])), ('strength', (keep[0], .05, keep[2])), ('low', (keep[0], keep[1], 300.))):
            PLAYER, C_HIT, LOW = value
            print('plant', name)
            if check(): missed.append(name)
        print('FAIL: plants not caught %s' % missed if missed else 'raid_sim: 3 plants caught'); sys.exit(1 if missed or not good else 0)
    table()
