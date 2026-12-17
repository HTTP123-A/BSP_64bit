# aa_rates.py - AARATE_1217: every AA cannon of the arcade device table (the one gamemode.lua loads) at its real PRACTICAL rate of fire per barrel.
#   python -B tools/gun_sound/aa_rates.py table               read only: before/after per row (simulated with the game's own gun step), voice math
#   python -B tools/gun_sound/aa_rates.py readme <file.md>    writes the table with sources (tools/gun_sound/AA_RATES.md)
#   python -B tools/gun_sound/aa_rates.py stage <empty dir>   the changed deviceclasses.lua there (no game write)
#   python -B tools/gun_sound/aa_rates.py install | uninstall only when playing.py says 1: backup, append in place, both install logs
# How the game fires (src/x64/clean/own/weapons/gun.h, gun_fire.h; the exe does the same):
#   - one shot at most per gun per fixed step of 0.05 s (Gun step sends one FireOnce a step) -> a mount fires at most 20 shots/s;
#   - after a shot its barrel waits ReloadTime (a number, or {min, max} = uniform random each shot); every barrel waits BarrelDelayTime after any shot;
#   - timers run down by 0.05 s a step, so a wait lasts a whole number of steps; the magazine of the data only drives the tracer pattern: the game has
#     NO magazine/clip change pause. The practical rate (clip changes included) is therefore put into ReloadTime; {min, max} spreads the steps so the
#     average hits the rate (e.g. 115 rpm = 0.52 s, which no whole number of steps gives).
#   - barrels per mount = "fire #N" points of the mount's model (MOD\migrate\mmod\mmodtool.exe dump); BarrelDelayTime spaces them evenly.
# Damage, accuracy, ammunition, bullets, effects are not touched. Machine guns (.50/.30/7.7/13 mm), plane turrets, the CIWS (already at the 20 shots/s
# limit), the decoy launcher and the BBRTT test rows are left as they are.
import datetime, hashlib, os, random, re, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gun_sound as gs

TAG, MARKER = 'AARATE_1217', '-- AARATE_1217'
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_AARATE_20261217'
MMODTOOL = r'C:\BSP\Battlestation Pacifics\MOD\migrate\mmod\mmodtool.exe'
STEP = 0.05

NW = 'https://navweaps.com/Weapons/'
# gun: (practical rpm per barrel used, cyclic rpm, practical as the source says, source)
GUNS = {
    'type96':  (115, '200-260 (220 std)', '110-120 effective; 15-round magazine', NW + 'WNJAP_25mm-60_mg.php'),
    'oerlikon': (285, '450', '250-320; 60-round drum', NW + 'WNUS_2cm-70_mk234.php'),
    'flak30':  (120, '280', '120; 20-round magazine', NW + 'WNGER_20mm-65_c30.php'),
    'flak38':  (220, '420-480', '220 (Wikipedia: 180); 20-round magazine', NW + 'WNGER_20mm-65_c30.php'),
    'bofors':  (90, '120 (140-160 horizontal)', '80-90; 4-round clips', NW + 'WNUS_4cm-56_mk12.php'),
    'pompom':  (115, '115 auto gear (96-98 controlled)', '96-115', NW + 'WNBR_2pounder_m8.php'),
    'us11':    (100, '150', 'about 100', NW + 'WNUS_1-1-75_mk1.php'),
    'skc30':   (30, '(semi-automatic, hand loaded)', '30', 'https://en.wikipedia.org/wiki/3.7_cm_SK_C/30'),
    'flak43':  (180, '250', '180 (army Flak 43; naval M42: 60)', 'https://en.wikipedia.org/wiki/3.7_cm_Flak_43'),
    'breda37': (60, '60/90/120 selectable', '~60 (6-round clips loaded in turn; no practical figure given)', NW + 'WNIT_37mm-54_m1932.php'),
    'breda20': (120, '240', '120', NW + 'WNIT_20mm-65.php'),
    'type98':  (120, '300', '120', 'https://en.wikipedia.org/wiki/Type_98_20_mm_AA_machine_cannon'),
    '70k':     (150, '160-180', '150', NW + 'WNRussian_37mm-67_70-K.php'),
    '2m3':     (285, '450-480', '270-300; 65-round belt', NW + 'WNRussian_25mm-79_2m-3.php'),
    'sm20':    (135, '135-160 per barrel (540-640 mount)', 'no practical figure: lower cyclic used', 'https://www.weaponsystems.net/system/1254-45mm%20SM-20-ZIF'),
    'zif75':   (100, '-', '100', NW + 'WNRussian_57mm-78_zif-31.php'),
    'fr57':    (120, '130', '120-130', 'https://en.wikipedia.org/wiki/Bofors_57_mm_Naval_Automatic_Gun_L/60'),
    'gerat58': (120, '120-150 (planned gun)', 'lower cyclic used', NW + 'WNGER_55_Gerat58.php'),
    'mk103':   (250, '400', '250; belt', NW + 'WNGER_30mm-53_m103.php'),
    'mk38':    (180, '180', 'up to 180 (semi, burst, auto)', 'https://en.wikipedia.org/wiki/Mark_38_25_mm_machine_gun_system'),
    'typhoon': (200, '200', '200', 'https://www.navy.gov.au/weapon/typhoon'),
}
# device: (gun, why) - the gun is the one of the mount's MODEL (mesh), where name and model differ
ROWS = {
    36: ('type96', 'JP land triple'), 45: ('type96', '"25(13)mm" single: 25 mm bullet and Type 96 model'), 46: ('type96', 'single'), 47: ('type96', 'triple'),
    48: ('type96', 'triple turret'), 132: ('type96', 'JP patrol boat triple'), 254: ('type96', 'Yamato triple'), 277: ('type96', 'land twin'),
    278: ('type96', 'land "single" (model has 2 barrels)'), 282: ('type96', 'quad turret'), 289: ('type96', '"25mm AA turret" (40mm_turret model, 40 mm bullet kept)'),
    320: ('type96', 'shielded triple'), 323: ('type96', 'shielded single'), 324: ('type96', 'shielded twin'), 502: ('type96', 'single (model 2 barrels)'),
    518: ('type96', 'shielded quad'),
    39: ('oerlikon', 'Elco PT'), 40: ('oerlikon', 'single'), 286: ('oerlikon', 'twin'),
    242: ('flak30', '2 cm Flak 30 model'), 243: ('flak38', 'Flakvierling 38 model'), 578: ('flak38', 'name Flak 30, model 20mmFlak38M2'),
    605: ('flak38', 'name Flak 30, model 20mmFlak38'), 606: ('flak38', 'Flakvierling'), 628: ('flak38', 'name Flak 30, model 20mmFlak38'),
    327: ('flak38', '20mm KMS single'), 372: ('flak38', '20mm GER quad'), 629: ('flak38', 'kms/20mm quad'),
    42: ('bofors', 'US twin'), 226: ('bofors', 'RN twin'), 264: ('bofors', 'US quad'), 271: ('bofors', 'IJN Bofors'), 301: ('bofors', 'RN single'),
    302: ('bofors', 'RN twin'), 303: ('bofors', 'STAAG twin'), 365: ('bofors', 'Swedish single'), 405: ('bofors', 'RN Mk I single'),
    406: ('bofors', 'RN sextuple'), 576: ('bofors', '4 cm Flak 28'), 657: ('bofors', '4 cm Flak 28'),
    228: ('pompom', 'Hood octuple'), 411: ('pompom', 'RN pom-pom quad'),
    41: ('us11', '28 mm (1.1") quad'),
    245: ('skc30', 'twin'), 630: ('skc30', 'twin'), 400: ('skc30', 'Graf Zeppelin twin (SK C/30 twins)'), 328: ('skc30', '37mm KMS twin'), 373: ('skc30', '37mm KMS twin'),
    638: ('flak43', 'model 20mmFlakM43U = 3.7 cm Flak M43U'),
    307: ('breda37', 'Breda 37'), 414: ('breda37', 'RM single'), 507: ('breda37', 'Breda 37 quad'), 633: ('breda37', 'Breda 37/54 twin'),
    315: ('breda20', '20mm RM'), 635: ('breda20', 'Breda 20 twin'),
    386: ('type98', 'JP 20 mm single'), 391: ('type98', 'JP 20 mm quad'),
    379: ('70k', '37mm USSR'), 402: ('70k', '37mm (Irian)'),
    366: ('2m3', '25mm USSR'), 611: ('2m3', '25mm 4M-120 quad'),
    610: ('sm20', 'model 45mmSM20 (named Bofors)'), 360: ('zif75', '57mm USSR'),
    357: ('fr57', '57mm French'), 642: ('fr57', '57mm French'),
    377: ('gerat58', '5.5 cm Gerät 58 twin'), 567: ('gerat58', '5.5 cm Gerät 58 single'),
    534: ('mk103', '3 cm Flak M44 quad model'), 535: ('mk103', 'twin'), 655: ('mk103', 'quad'), 656: ('mk103', 'twin'),
    785: ('mk38', 'Burke Mk 38'), 783: ('typhoon', "Sa'ar 5 Typhoon"),
}
LEFT = {675: 'Phalanx: 3,000-4,500 rpm real, game limit 20 shots/s (1,200 rpm) already reached', 684: '30 mm CIWS: AK-630 4,000-5,000 rpm real, at the 20/s limit',
        787: 'AK-630M: at the 20/s limit', 788: 'H/PJ-11: ~10,000 rpm real, at the 20/s limit', 381: '"20mm USSR": no model in the game data, gun unknown',
        569: 'BBRTT test row', 570: 'BBRTT test row', 697: 'decoy launcher (script)'}

def muzzles(mesh):
    p = os.path.join(gs.GAME, mesh.replace('/', os.sep))
    if not mesh or not os.path.exists(p) or not os.path.exists(MMODTOOL): return None
    out = subprocess.run([MMODTOOL, 'dump', p], capture_output=True, text=True, errors='replace').stdout
    return len(set(re.findall(r'Identifier\s+fire #(\d+)', out))) or None

def simulate(n, rt, bd, seconds=240.0, seed=7):
    """shots per second per barrel with the game's gun step (gun.h step / fireIfReady / gun_fire.h fire), trigger held"""
    rnd = random.Random(seed)
    lo, hi = rt if isinstance(rt, tuple) else (rt, rt)
    left, pause, barrel, shots, t = [0.0] * n, 0.0, 0, 0, 0.0
    while t < seconds:
        pause -= STEP
        left = [x - STEP if x >= 0.0 else x for x in left]
        if pause <= 0.0 and any(x <= 0.0 for x in left):
            b = next(((barrel + i) % n for i in range(n) if left[(barrel + i) % n] <= 0.0), barrel)
            left[b] = rnd.uniform(lo, hi); pause = bd; barrel = (b + 1) % n; shots += 1
        t += STEP
    return shots / seconds / n

def solve(n, rpm):
    """{min, max} ReloadTime and BarrelDelayTime whose simulated rate per barrel is the target (barrels evenly spaced)"""
    target = rpm / 60.0
    if n * target > 1.0 / STEP: return None
    best = None
    start = max(STEP, 1.0 / target - STEP / 2)
    for k in range(-30, 31):
        mean = start + 0.005 * k
        if mean <= 0: continue
        rt = (round(mean * 0.8, 3), round(mean * 1.2, 3))
        bd = round(max(0.0, mean / n * 0.8 - STEP), 3) if n > 1 else 0.0
        r = simulate(n, rt, bd)
        err = abs(r - target) / target
        if best is None or err < best[0]: best = (err, rt, bd, r)
    return best

def rows():
    arc = open(os.path.join(gs.GAME, gs.ARCADE_REL), encoding='latin-1').read()
    if MARKER in arc and os.path.exists(os.path.join(BACKUP, gs.ARCADE_REL)):   # installed: "before" = the table before this change
        arc = open(os.path.join(BACKUP, gs.ARCADE_REL), encoding='latin-1').read()
    D, O = gs.blocks(arc, 'ArcadeTable'), gs.overrides(arc, 'ArcadeTable')
    out = []
    for dev, (gun, why) in sorted(ROWS.items()):
        b = D[dev]
        m = re.search(r'Platform\(\s*"([^"]+)"', b) or re.search(r'\["Mesh"\]\s*=\s*"([^"]+)"', b)
        mesh = m.group(1) if m else ''
        n = muzzles(mesh)
        hint = re.search(r'quad|4X|octuple|6x|triple|twin|double|dual', gs.field(b, 'Name') + ' ' + gs.field(b, 'Comment') + ' ' + why, re.I)
        n_used = n if n else ({'quad': 4, '4x': 4, 'octuple': 8, '6x': 6, 'triple': 3}.get(hint.group(0).lower(), 2) if hint else 1)
        bl = dict(gs.bullets(b)).get(1, {})
        for (od, of), ov in O.items():
            if od == dev: bl[of] = ov
        raw_rt, raw_bd = bl.get('ReloadTime'), bl.get('BarrelDelayTime', 0)
        for key in ('ReloadTime', 'BarrelDelayTime'):                      # a Lua call such as RPM_RT(800,0.5): the whole expression
            m2 = re.search(r'\["%s"\]\s*=\s*(RPM_\w+\([^)]*\))' % key, b)
            if m2 and (dev, key) not in O:
                if key == 'ReloadTime': raw_rt = m2.group(1)
                else: raw_bd = m2.group(1)
        env = {'RPM_RT': lambda rpm, k: k / (rpm / 60.0), 'RPM_DT': lambda rpm: 1 / (rpm / 60.0)}
        def ev(v):
            if isinstance(v, (int, float, tuple)): return v
            v = str(v)
            try: return float(v)
            except ValueError: return eval(v, {}, env)
        rt0, bd0 = ev(raw_rt), ev(raw_bd)
        before = simulate(n_used, rt0, bd0) * 60
        rpm = GUNS[gun][0]
        sol = solve(n_used, rpm)
        out.append(dict(dev=dev, gun=gun, why=why, name=gs.field(b, 'Name'), mesh=mesh, n=n, n_used=n_used, rt0=raw_rt, bd0=raw_bd, before=before,
                        rpm=rpm, rt=sol[1], bd=sol[2], after=sol[3] * 60, fire='FireEfx' if 'FireEfx' in bl else 'ContFireEfx'))
    return out

def lines(rs):
    return '\n'.join('ArcadeTable[%d]["Bullet"][1]["ReloadTime"] = {%g, %g}   %s %s %d rpm/barrel\nArcadeTable[%d]["Bullet"][1]["BarrelDelayTime"] = %g   %s'
                     % (r['dev'], r['rt'][0], r['rt'][1], MARKER, r['gun'], r['rpm'], r['dev'], r['bd'], MARKER) for r in rs)

def table(rs):
    print('%-4s %-9s %-30s %2s %-16s %7s -> %-15s %6s %6s' % ('dev', 'gun', 'name', 'n', 'was (RT, BD)', 'rpm/brl', 'now (RT, BD)', 'rpm', 'target'))
    for r in rs:
        print('%-4d %-9s %-30s %2s %-16s %7.0f -> %-15s %6.0f %6d' % (r['dev'], r['gun'], r['name'][:30], r['n'] if r['n'] else '%d?' % r['n_used'],
              '%s, %s' % (r['rt0'], r['bd0']), r['before'], '{%g,%g}, %g' % (r['rt'][0], r['rt'][1], r['bd']), r['after'], r['rpm']))
    print('\nleft as they are:'); [print('  %d %s' % kv) for kv in sorted(LEFT.items())]
    # voice math of the one-shot rows (FireEfx): shots/s of a mount x the longest wave of its event
    _, _, crows = gs.check(quiet=True)                                     # the sound each row plays now (event, one-shot or loop, longest wave)
    snd = {c[0]: c for c in crows}
    print('\nsound copies one mount keeps playing (loops: 1; one-shots: shots/s x longest wave; an event holds 30 or 10), before -> after rate:')
    for r in rs:
        c = snd.get(r['dev'])
        if c is None: continue
        n, fld, ev, sec = r['n_used'], c[2], c[5], c[9]
        f = (lambda rpm: 1.0) if fld == 'ContFireEfx' else (lambda rpm: rpm / 60 * n * sec)
        print('  %-4d %-9s %-11s %-22s %5.1f -> %5.1f' % (r['dev'], r['gun'], fld, ev, f(r['before']), f(r['after'])))

def readme(rs, path):
    out = ['# AA guns: practical rate of fire per barrel (AARATE_1217)', '',
           'Arcade device table (the one `gamemode.lua` loads). The game fires at most one shot per gun per 0.05 s step (20 shots/s a mount) and has no clip-change pause, '
           'so the practical rate (clip and magazine changes included) is put into `ReloadTime` as `{min, max}` (random each shot, the average gives the rate). '
           'Barrels = fire points of the mount\'s model; `BarrelDelayTime` spaces them. Rates below are simulated with the game\'s own step (`aa_rates.py table`). '
           'Damage, accuracy and bullets are unchanged.', '',
           '## Sources', '', '| gun | used rpm/barrel | cyclic | practical (source) | source |', '|---|---|---|---|---|']
    for g, (rpm, cyc, prac, src) in GUNS.items():
        out.append('| %s | %d | %s | %s | %s |' % (g, rpm, cyc, prac, src))
    out += ['', '## Rows', '', '| device | gun | name (model note) | barrels | before rpm/barrel | after rpm/barrel |', '|---|---|---|---|---|---|']
    for r in rs:
        out.append('| %d | %s | %s (%s) | %s | %.0f | %.0f |' % (r['dev'], r['gun'], r['name'], r['why'], r['n'] or '%d (model missing)' % r['n_used'], r['before'], r['after']))
    out += ['', '## Left as they are', ''] + ['- %d: %s' % kv for kv in sorted(LEFT.items())] + \
           ['- machine guns (.50, .30, 7.7, 13 mm), plane turrets: not part of this change', '']
    open(path, 'w', encoding='utf-8').write('\n'.join(out))
    print('wrote', path)

def planned():
    old = open(os.path.join(gs.GAME, gs.ARCADE_REL), 'rb').read()
    if MARKER in old.decode('latin1'): return old, None, None
    rs = rows()
    s = old.decode('latin1'); nl = '\r\n' if '\r\n' in s else '\n'
    return old, (s.rstrip('\r\n') + nl + lines(rs).replace('\n', nl) + nl).encode('latin1'), rs

def install():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    old, new, rs = planned()
    if new is None: return gs.log(['%s %s: already installed, not written' % (stamp, TAG)])
    eff = open(os.path.join(gs.GAME, gs.EFFECTS_REL), encoding='latin-1').read()
    problems, _, _ = gs.check(eff, new.decode('latin1'), quiet=True)
    if problems: sys.exit('%s: %d problems, nothing written: %s' % (TAG, len(problems), problems[:5]))
    dst, b = os.path.join(gs.GAME, gs.ARCADE_REL), os.path.join(BACKUP, gs.ARCADE_REL)
    os.makedirs(os.path.dirname(b), exist_ok=True)
    if not os.path.exists(b): shutil.copy2(dst, b)
    gs.write_in_place(dst, new)
    gs.log(['%s %s (CHUA THU): %s: ReloadTime/BarrelDelayTime of %d AA cannon rows -> practical rate per barrel (table tools/gun_sound/AA_RATES.md). %s -> %s. Backup %s. Undo: tools/gun_sound/aa_rates.py uninstall.'
            % (stamp, TAG, gs.ARCADE_REL, len(rs), hashlib.md5(old).hexdigest().upper(), hashlib.md5(new).hexdigest().upper(), b)])

def uninstall():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    b, dst = os.path.join(BACKUP, gs.ARCADE_REL), os.path.join(gs.GAME, gs.ARCADE_REL)
    if not os.path.exists(b): return gs.log(['%s %s uninstall: no backup, left as it is' % (stamp, TAG)])
    gs.write_in_place(dst, open(b, 'rb').read())
    gs.log(['%s %s uninstall: %s back from %s' % (stamp, TAG, gs.ARCADE_REL, b)])

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'table': return table(rows())
    if what == 'readme' and len(sys.argv) == 3: return readme(rows(), sys.argv[2])
    if what == 'stage' and len(sys.argv) == 3:
        old, new, _ = planned(); p = os.path.join(sys.argv[2], gs.ARCADE_REL); os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'wb').write(new or old); return print('staged', p, '(already installed)' if new is None else '')
    if what in ('install', 'uninstall'):
        if not gs.closed(): sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG)
        return install() if what == 'install' else uninstall()
    sys.exit('usage: aa_rates.py table | readme <file> | stage <dir> | install | uninstall')

if __name__ == '__main__':
    main()
