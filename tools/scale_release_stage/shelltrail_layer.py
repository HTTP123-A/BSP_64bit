"""Shell trails by kind and calibre ([shell_trails], own/weapons/shell_trails.h). Owner 22.12: "hieu ung duoi lua cua AP / HE / APHE / AP-BC / etc
no khac nhau nha do size dan, trong luong".

  python -B tools/scale_release_stage/shelltrail_layer.py stage GAME OVERLAY OUT   write the layer into OUT (a separate folder)
  python -B tools/scale_release_stage/shelltrail_layer.py check GAME OVERLAY       classify every bullet class, check rows / map / C++ / kept list
  python -B tools/scale_release_stage/shelltrail_layer.py plants GAME OVERLAY      the check must catch each planted fault
  python -B tools/scale_release_stage/shelltrail_layer.py table GAME OVERLAY       the class -> look table (tsv)
  python -B tools/scale_release_stage/shelltrail_layer.py picture OUT.png          every look drawn side by side (offline, PIL)

GAME = the base data (out/game: scripts/datatables/...), OVERLAY = the release overlay (BSP64/user) read first. OUT gets
  scripts/datatables/autoload/zz_shelltrail_fx.lua   Effects[957..1009] and aircraft ribbons [1160..1165], Type "Tracer" (990..1009 with the TravelEfx2 whoosh for own-ship rounds), no particle files
  scripts/datatables/autoload/zz_shelltrail_map.lua  ShellTrails[bullet id] = { Near, Far, Own, Life, Pool }  (not a class field: no borrow)
  before/NOTHING_REPLACED.txt                        the layer adds two files and replaces none
Run after shellkind_layer.py (J2); the order does not matter, the files are new.

Kinds: AP (solid / AP-BC without burster), APHE (APC / AP-BC with burster, "Psgr"), SAP (CPC / CPBC / common / "BE" / Spgr Bdz), HE (HC / AAC /
Spgr Kz). Historical basis of the looks: a base-fuzed AP / APHE shell has no room for a base tracer (the fuze sits in the base): no tracer, only
the glow of the hot base and a faint heat / smoke wake -> dim, near-white (AP) to yellow (APHE); SAP partly; nose-fuzed HE and AA common often
carried a base tracer -> bright red-orange, burning-composition smoke. Bigger and heavier rounds: wider and longer trails that fade slower
(they are slower at the end of a long arc and push more air); 20-40 mm AA tracers thin, short and bright (belts 1 in 3-5, aa_rules.h).
Calibre class = the larger of the class by calibre and the class by weight (a 4.5 in 25 kg shell draws like a 5 in).
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
HEADER = os.path.join(REPO, 'src/x64/clean/own/weapons/shell_trails.h')
KEPT = os.path.join(REPO, 'src/x64/clean/own/effects/kept_effects.h')
FX = 'scripts/datatables/autoload/zz_shelltrail_fx.lua'
MAP = 'scripts/datatables/autoload/zz_shelltrail_map.lua'

KINDS = ['AP', 'APHE', 'SAP', 'HE']
ALIASES = {'AP': 'AP', 'APBC': 'AP', 'AP-BC': 'AP', 'SOLID': 'AP',
           'APHE': 'APHE', 'APC': 'APHE', 'APCBC': 'APHE', 'PSGR': 'APHE',
           'SAP': 'SAP', 'CPC': 'SAP', 'CPBC': 'SAP', 'COMMON': 'SAP', 'BE': 'SAP', 'SAPBC': 'SAP',
           'HE': 'HE', 'HC': 'HE', 'AAC': 'HE', 'HEI': 'HE'}
CALS = ['S', 'M', 'L', 'H', 'X']                        # small <= 115 mm, medium <= 165, large <= 260, heavy <= 390, super above
CAL_MM = [115.0, 165.0, 260.0, 390.0]
CAL_KG = [22.0, 90.0, 280.0, 1000.0]                    # weight classes: 25 kg 4.5-5 in = M, 118 kg 8 in = L, 300+ kg 11 in = H, 1000+ kg 16 in = X
FIRST = 957

def calibre_class(mm, kg):
    by_mm = sum(mm > b for b in CAL_MM)
    by_kg = sum(kg >= b for b in CAL_KG) if kg else 0
    return max(by_mm, by_kg)

# ---- rows: number -> (name, look)
def near_row(k, c): return FIRST + k * 5 + c                                   # 957 .. 976
AA_ROWS = {'MG': 977, 'Light': 978, 'Medium': 979, 'Flak': 980}
def far_row(k, c): return 981 + k * 2 + (1 if c >= 2 else 0)                  # 981 .. 988
AA_FAR = 989
def own_row(k, c): return 990 + k * 5 + c                                # 990 .. 1009: near look + the whoosh of TravelEfx2
LAST = 1009
SAMPLE = {'small': 'planes.fev:planes/muzzle/muzzlesmalltracer/muzzle_small_tracer', 'big': 'planes.fev:planes/muzzle/muzzlebigtracer/muzzle_big_tracer'}
def sample_of(c): return 'big' if c >= 3 else 'small'                       # H / X: the big whoosh (stock 387), S / M / L the small one (405)

# per kind: head colour, tail colour, head alpha (brightness), smoke tint, smoke alpha offset
KIND_LOOK = {
    'AP':   ((255, 250, 235), (255, 235, 200), 150, (200, 200, 205), -6),
    'APHE': ((255, 215, 120), (255, 190, 90), 185, (210, 205, 195), 0),
    'SAP':  ((255, 160, 60), (255, 130, 40), 215, (215, 200, 185), 2),
    'HE':   ((255, 95, 45), (255, 70, 30), 255, (225, 205, 190), 8),
}
# per calibre class: head radius, width, segment life s, segments, min segment m, width speed, width speed end, smoke alpha, tail m, texture
CAL_LOOK = {
    'S': (0.35, 0.6, 1.0, 30, 12, 0.20, 0.10, 18, 4, 'cloud_snake.dds'),
    'M': (0.50, 0.9, 1.4, 40, 16, 0.30, 0.12, 24, 6, 'cloud_snake.dds'),
    'L': (0.80, 1.4, 2.0, 60, 22, 0.45, 0.18, 32, 9, 'cloud_snake_0000.dds'),
    'H': (1.10, 2.0, 2.8, 80, 28, 0.60, 0.24, 42, 12, 'cloud_snake_0000.dds'),
    'X': (1.40, 2.6, 3.4, 90, 32, 0.70, 0.30, 50, 14, 'cloud_snake_0000.dds'),
}

def rgba(c, a): return (c[0], c[1], c[2], max(0, min(255, int(a))))

def looks():
    """{number: (name, params)}; params = the Tracer fields"""
    out = {}
    for k, kind in enumerate(KINDS):
        head, tail, bright, smoke, dsmoke = KIND_LOOK[kind]
        for c, cal in enumerate(CALS):
            hr, w, life, segs, seglen, ws, wse, sa, tl, tex = CAL_LOOK[cal]
            out[near_row(k, c)] = ('ShellTrail_%s_%s' % (kind, cal), dict(
                HeadRadius=hr, Width=w, WidthSpeed=ws, WidthSpeedEnd=wse, MaxSegmentNum=segs, MinSegmentLength=seglen, SegmentLifeTime=life,
                UVTileLength=10 if c < 2 else 25, TextureName=tex, OuterColor=rgba(smoke, sa + dsmoke), ShowBullet=True,
                BulletHeadTexture='tr_glow_add.dds', BulletTailTexture='tr_bullet2.dds', TailLength=tl, BulletLifeTime=2, BulletFadeBegin=1.6,
                HeadColor=rgba(head, bright), TailColor=rgba(tail, bright * 0.6)))
            name, p = out[near_row(k, c)]
            out[own_row(k, c)] = (name.replace('ShellTrail_', 'ShellTrailOwn_'), dict(p, Sound=SAMPLE[sample_of(c)]))
        for big in (0, 1):
            out[far_row(k, 2 * big)] = ('ShellTrailFar_%s_%s' % (kind, 'LHX' if big else 'SM'), dict(
                HeadRadius=3.0 if big else 1.8, Width=3.0 if big else 1.6, WidthSpeed=0.0, WidthSpeedEnd=0.0, MaxSegmentNum=10 if big else 8,
                MinSegmentLength=140 if big else 100, SegmentLifeTime=1.2 if big else 0.8, UVTileLength=50, TextureName='cloud_snake.dds',
                OuterColor=rgba(head, 60), ShowBullet=True, BulletHeadTexture='tr_glow_add.dds', BulletTailTexture='tr_bullet2.dds',
                TailLength=20 if big else 12, BulletLifeTime=2, BulletFadeBegin=1.6, HeadColor=rgba(head, 255), TailColor=rgba(tail, 160)))
    aa = {  # name: head, head alpha, width, head radius, life, segments, min segment, smoke alpha, tail
        'MG': ((255, 70, 40), 255, 0.15, 0.18, 0.35, 20, 12, 6, 3),
        'Light': ((255, 110, 50), 255, 0.25, 0.28, 0.45, 24, 15, 8, 4),
        'Medium': ((255, 140, 60), 255, 0.40, 0.40, 0.60, 28, 18, 12, 6),
        'Flak': ((255, 150, 80), 170, 0.80, 0.55, 1.00, 30, 18, 26, 6),
    }
    for name, (head, a, w, hr, life, segs, seglen, sa, tl) in aa.items():
        out[AA_ROWS[name]] = ('ShellTrail_AA_%s' % name, dict(
            HeadRadius=hr, Width=w, WidthSpeed=0.1 if name == 'Flak' else 0.0, WidthSpeedEnd=0.05 if name == 'Flak' else 0.0, MaxSegmentNum=segs,
            MinSegmentLength=seglen, SegmentLifeTime=life, UVTileLength=10, TextureName='cloud_snake.dds', OuterColor=rgba((220, 205, 190), sa),
            ShowBullet=True, BulletHeadTexture='tr_glow_add.dds', BulletTailTexture='tr_bullet.dds', TailLength=tl, BulletLifeTime=2,
            BulletFadeBegin=1.6, HeadColor=rgba(head, a), TailColor=rgba(head, a * 0.6)))
    out[AA_FAR] = ('ShellTrailFar_AA', dict(
        HeadRadius=1.2, Width=1.2, WidthSpeed=0.0, WidthSpeedEnd=0.0, MaxSegmentNum=6, MinSegmentLength=60, SegmentLifeTime=0.4, UVTileLength=50,
        TextureName='cloud_snake.dds', OuterColor=rgba((255, 120, 50), 50), ShowBullet=True, BulletHeadTexture='tr_glow_add.dds',
        BulletTailTexture='tr_bullet.dds', TailLength=8, BulletLifeTime=2, BulletFadeBegin=1.6, HeadColor=rgba((255, 120, 50), 255),
        TailColor=rgba((255, 120, 50), 150)))
    return out

ORDER = ['Autostart', 'Type', 'HeadRadius', 'Width', 'WidthSpeed', 'WidthSpeedEnd', 'MaxSegmentNum', 'MinSegmentLength', 'SegmentLifeTime',
         'UVTileLength', 'TextureName', 'OuterColor', 'ShowBullet', 'BulletHeadTexture', 'BulletTailTexture', 'TailLength', 'BulletLifeTime',
         'BulletFadeBegin', 'HeadColor', 'TailColor']

def lua_value(v, indent):
    if isinstance(v, bool): return 'true' if v else 'false'
    if isinstance(v, str): return '"%s"' % v
    if isinstance(v, tuple): return '\n' + indent + '{\n' + ''.join('%s\t[%d] = %d,\n' % (indent, i + 1, x) for i, x in enumerate(v)) + indent + '}'
    if isinstance(v, float): return ('%.3f' % v).rstrip('0').rstrip('.') if v != int(v) else '%d' % v
    return '%d' % v

def air_rows():
    # Width, expansion, segment count, spacing, lifetime and opacity.
    specs = [
        ('ContrailDry', 1.6, 0.35, 31, 35, 5, 68),
        ('ContrailWet', 1.8, 0.55, 31, 35, 10, 115),
        ('ContrailFarDry', 3, 0.2, 12, 85, 5, 58),
        ('ContrailFarWet', 3, 0.4, 12, 85, 10, 95),
        ('WingVortex', 0.33, 0.3, 14, 3, 0.36, 92),
        ('WingMist', 4.5, 0, 4, 0.6, 0.045, 32),
    ]
    base = looks()[FIRST][1]
    return {n: (name, dict(base, Width=w, WidthSpeed=growth, WidthSpeedEnd=0,
                           MaxSegmentNum=count, MinSegmentLength=spacing, SegmentLifeTime=life,
                           OuterColor=rgba((248, 251, 255), alpha), ShowBullet=False))
            for n, (name, w, growth, count, spacing, life, alpha) in enumerate(specs, 1160)}

def fx_lua(rows):
    out = ['-- Shell trails by kind and calibre ([shell_trails], own/weapons/shell_trails.h; generated by tools/scale_release_stage/shelltrail_layer.py).',
           '-- Kept by name (own/effects/kept_effects.h), never named by a class field: the C++ picks the row for each tracer round.', '']
    for n in sorted(rows):
        name, p = rows[n]
        p = dict(p, Autostart=True, Type='Tracer')
        out.append('Effects[%d] =\n{' % n)
        part = 1
        if 'Sound' in p:                                                  # as the game's 387 / 405: the whoosh that follows the round
            out.append('\t[1] =\n\t{\n\t\t["Autostart"] = true,\n\t\t["Category"] = "3DEffect",\n\t\t["Persistent"] = true,\n'
                       '\t\t["Sample"] = "%s",\n\t\t["SoundType"] = "Air",\n\t\t["Type"] = "Sound",\n\t},' % p['Sound'])
            part = 2
        out.append('\t[%d] =\n\t{' % part)
        for k in ORDER:
            out.append('\t\t["%s"] = %s,' % (k, lua_value(p[k], '\t\t')))
        out.append('\t},\n\t["Name"] = "%s",\n\t["Type"] = "Tracer",\n}\n' % name)
    return '\n'.join(out)

# ---- the data: bullet classes, shells, effects
def read(path): return open(path, encoding='latin1').read()
def find(roots, rel):
    for r in roots:
        p = os.path.join(r, rel)
        if os.path.exists(p): return p
    return None

def field(b, k):
    m = re.search(r'(?m)^\t\["' + k + r'"\]\s*=\s*("?)([^",\n]*)', b)
    return m[2].strip() if m else None

def shell_of(text):
    m = re.search(r'\["Shell"\]\s*=\s*\{(.*?)\}', text, re.S)
    return shell_fields(m[1]) if m else None

def shell_fields(b):
    g = lambda k: (re.search(r'\["' + k + r'"\]\s*=\s*"?([^",\n]*)', b) or [None, None])[1]
    return dict(Kind=g('Kind'), CalibreMm=float(g('CalibreMm') or 0), MassKg=float(g('MassKg') or 0))

def bullet_blocks(text, head):
    parts = re.split(r'(?m)^' + head + r'\[(\d+)\]\s*=[^\n]*\n', text)
    out = {}
    for n, b in zip(parts[1::2], parts[2::2]):
        body = re.split(r'(?m)^\}', b)[0]
        out[int(n)] = dict(Type=field(body, 'Type'), Name=field(body, 'Name') or '', Comment=field(body, 'Comment') or '',
                           TravelEfx=field(body, 'TravelEfx'), TravelEfx2=field(body, 'TravelEfx2'), Range=field(body, 'Range'), V0=field(body, 'V0'), FlyTime=field(body, 'FlyTime'),
                           Shell=shell_of(body))
    return out

def effect_rows(roots):
    """{number: list of part Types} of effects.lua and the autoload files after it"""
    out = {}
    names = set()
    for r in reversed(roots):
        d = os.path.join(r, 'scripts/datatables/autoload')
        if os.path.isdir(d): names |= {f for f in os.listdir(d) if f.endswith('.lua')}
    for f in sorted(names):
        p = find(roots, 'scripts/datatables/autoload/' + f)
        t = read(p)
        parts = re.split(r'(?m)^Effects\[(\d+)\]\s*=', t)
        for n, b in zip(parts[1::2], parts[2::2]):
            b = re.split(r'(?m)^\}', b)[0]
            out[int(n)] = re.findall(r'\["Type"\]\s*=\s*"(\w+)"', b) + ['Sample:' + s for s in re.findall(r'\["Sample"\]\s*=\s*"([^"]+)"', b)]
    return out

def load(game, overlay):
    roots = [overlay, game]
    base = find(roots, 'scripts/datatables/classtables/arcade/bulletclasses.lua')
    if not base: raise SystemExit('INFRA: no classtables/arcade/bulletclasses.lua under %s' % roots)
    bullets = bullet_blocks(read(base), 'ArcadeTable')
    for rel in ('one_mode_bullets.lua', 'one_mode_shells.lua'):
        p = find(roots, 'scripts/datatables/classtables/' + rel)
        if not p: continue
        t = read(p)
        bullets.update(bullet_blocks(t, 'T'))
        for m in re.finditer(r'(?m)^S\((\d+), "(\w+)", ([\d.]+)\)', t):
            if int(m[1]) in bullets: bullets[int(m[1])][m[2]] = m[3]
        for m in re.finditer(r'(?ms)^M\((\d+), \{(.*?)^\}\)', t):
            if int(m[1]) in bullets: bullets[int(m[1])]['Shell'] = shell_fields(m[2])
    return bullets, effect_rows(roots)

# ---- the class -> look rule (the C++ reads only its result)
def aa_class(name):
    t = name.lower()
    if 'ciws' in t or 'phalanx' in t: return 'Light'
    m = re.search(r'(\d+(?:\.\d+)?)\s*mm', t)
    mm = float(m[1]) if m else (12.7 if ('.5' in t or 'cal' in t) else 0.0)
    if mm == 0.0: return 'Light'
    return 'MG' if mm < 19 else 'Light' if mm < 35 else 'Medium'

def life_of(b, seg_life):
    try:
        r, v = float(b.get('Range') or 0), float(b.get('V0') or 0)
    except ValueError:
        r = v = 0.0
    flight = 1.5 * r / v if r > 0 and v > 0 else float(b.get('FlyTime') or 4.0)
    return round(min(flight + seg_life, 45.0), 1)

def classify(i, b, effects, rows):
    """(entry or None, how): entry = dict(Near, Far, Life, Pool, Kind, Cal); how says why (also for the stock ones)"""
    ty, trail = b['Type'], b['TravelEfx']
    if ty not in ('Artillery', 'Flak', 'Bullet'): return None, 'not a gun round (%s)' % ty
    if not trail or trail == '0': return None, 'stock: the class has no trail'
    parts = effects.get(int(trail), [])
    note = ''
    if 'Particle' in parts or 'Tracer' not in parts:                  # a rocket motor keeps it; a gun shell with a muzzle puff as trail (117, 118) is a slip
        if not (ty == 'Artillery' and b.get('Shell')): return None, 'stock: trail %s is a rocket / motor effect %s' % (trail, parts)
        note = ' (its trail %s was a %s effect)' % (trail, '/'.join(x for x in parts if not x.startswith('Sample:')))
    if ty == 'Bullet':
        if not re.search(r'\bAA\b|CIWS', b['Name']): return None, 'stock: plane or vehicle gun'
        c = aa_class(b['Name'])
        return dict(Near=AA_ROWS[c], Far=AA_FAR, Own=AA_ROWS[c], Stock2=[], Life=life_of(b, rows[AA_ROWS[c]][1]['SegmentLifeTime']), Pool=1, Kind='AA', Cal=c), 'AA ' + c
    if ty == 'Flak':
        return dict(Near=AA_ROWS['Flak'], Far=AA_FAR, Own=AA_ROWS['Flak'], Stock2=[], Life=life_of(b, rows[AA_ROWS['Flak']][1]['SegmentLifeTime']), Pool=1, Kind='HE', Cal='Flak'), 'flak'
    s = b.get('Shell')
    if not s or not s.get('Kind'): return 'FALLBACK', 'artillery without Shell data'
    kind = ALIASES.get(s['Kind'].upper().replace(' ', ''))
    if not kind: return 'FALLBACK', 'unknown Shell.Kind %r' % s['Kind']
    if not (10 <= s['CalibreMm'] <= 600): return 'FALLBACK', 'Shell.CalibreMm %r out of range' % s['CalibreMm']
    k, c = KINDS.index(kind), calibre_class(s['CalibreMm'], s['MassKg'])
    near = near_row(k, c)
    stock2 = [x[7:] for x in effects.get(int(b.get('TravelEfx2') or 0), []) if x.startswith('Sample:')]
    own = own_row(k, c) if stock2 else near                         # the player's own rounds keep the whoosh of their TravelEfx2 (none: none)
    if stock2 and stock2[0] != SAMPLE[sample_of(c)]: note += ' (whoosh %s instead of %s)' % (sample_of(c), stock2[0].rsplit('/', 1)[-1])
    return dict(Near=near, Far=far_row(k, c), Own=own, Stock2=stock2, Life=life_of(b, rows[near][1]['SegmentLifeTime']), Pool=0, Kind=kind, Cal=CALS[c]), \
        '%s %.0f mm %.0f kg%s' % (s['Kind'], s['CalibreMm'], s['MassKg'], note)

def map_lua(entries):
    out = ['-- ShellTrails[bullet id] = { Near, Far, Own, Life, Pool }: the trail rows of a gun round (own/weapons/racks/launch.cpp readTrail).',
           '-- Generated by tools/scale_release_stage/shelltrail_layer.py; a bullet without a line keeps its class trail (TravelEfx).',
           'ShellTrails = ShellTrails or {}']
    for i in sorted(entries):
        e = entries[i]
        out.append('ShellTrails[%d] = { Near = %d, Far = %d, Own = %d, Life = %.1f, Pool = %d }  -- %s %s' % (i, e['Near'], e['Far'], e['Own'], e['Life'], e['Pool'], e['Kind'], e['Cal']))
    return '\n'.join(out) + '\n'

def build(game, overlay):
    bullets, effects = load(game, overlay)
    rows = looks()
    entries, table = {}, []
    for i, b in sorted(bullets.items()):
        e, how = classify(i, b, effects, rows)
        table.append((i, b, e, how))
        if isinstance(e, dict): entries[i] = e
    return rows, entries, table, bullets

# ---- checks (each returns a list of faults)
def parse_rows(text):
    """the rows as kept_effects.py reads them, plus a strict look at every field"""
    sys.path.insert(0, os.path.join(REPO, 'tools/checks'))
    out = {}
    parts = re.split(r'(?m)^Effects\[(\d+)\]\s*=', text)
    for n, b in zip(parts[1::2], parts[2::2]):
        body = re.split(r'(?m)^\}', b)[0]
        if body.count('{') != body.count('}') + 1: out[int(n)] = None; continue
        name = re.search(r'(?m)^\t\["Name"\]\s*=\s*"([^"]+)"', body)
        fields = dict(re.findall(r'\["(\w+)"\]\s*=\s*([^\n]*?),?$', body, re.M))
        out[int(n)] = (name[1] if name else None, fields)
    return out

def check(rows, entries, table, fx_text=None, map_text=None, header=None, kept=None):
    bad = []
    fx_text = fx_lua(rows) if fx_text is None else fx_text
    parsed = parse_rows(fx_text)
    want = set(range(FIRST, LAST + 1))
    if set(parsed) != want: bad.append('rows: %s missing, %s extra' % (sorted(want - set(parsed)), sorted(set(parsed) - want)))
    names = {}
    for n, p in sorted(parsed.items()):
        if p is None or not p[0]: bad.append('Effects[%d] does not parse' % n); continue
        name, f = p
        if name in names: bad.append('Effects[%d] name %s also row %d' % (n, name, names[name]))
        names[name] = n
        for k in ('Width', 'HeadRadius', 'SegmentLifeTime', 'MinSegmentLength', 'MaxSegmentNum'):
            try:
                v = float(f.get(k, 'x'))
                if v <= 0: raise ValueError
            except ValueError:
                bad.append('Effects[%d] %s: %s is not a positive number' % (n, name, k))
        if f.get('Type') != '"Tracer"': bad.append('Effects[%d] %s is not a Tracer' % (n, name))
        tex = f.get('TextureName', '').strip('"')
        if tex not in ('cloud_snake.dds', 'cloud_snake_0000.dds', 'cloud_snake_screw.dds'): bad.append('Effects[%d] texture %r is not one of the game' % (n, tex))
    for k in range(len(KINDS)):                                       # the whole grid: no kind / calibre pair without its own row
        for c in range(len(CALS)):
            n = near_row(k, c)
            if parsed.get(n) and parsed[n][0] != 'ShellTrail_%s_%s' % (KINDS[k], CALS[c]): bad.append('grid: %s %s has row %d %s' % (KINDS[k], CALS[c], n, parsed[n][0]))
    for i, b, e, how in table:
        if e == 'FALLBACK': bad.append('bullet %d (%s): no rule, would fall back: %s' % (i, b['Name'], how))
        elif isinstance(e, dict):
            if not (FIRST <= e['Near'] <= LAST and FIRST <= e['Far'] <= LAST): bad.append('bullet %d: rows %d/%d outside %d..%d' % (i, e['Near'], e['Far'], FIRST, LAST))
            if not (0 < e['Life'] <= 60): bad.append('bullet %d: life %.1f' % (i, e['Life']))
    for i, b, e, how in table:                                        # the player's own rounds keep the whoosh their TravelEfx2 had
        if not isinstance(e, dict): continue
        p = parsed.get(e.get('Own'))
        has = bool(p and p[1].get('Sample'))
        if e.get('Stock2') and not has: bad.append('bullet %d (%s): its TravelEfx2 whoosh is lost: own row %s has no Sound' % (i, b['Name'], e.get('Own')))
        if not e.get('Stock2') and has: bad.append('bullet %d: own row %s adds a whoosh the class never had' % (i, e.get('Own')))
    map_text = map_lua(entries) if map_text is None else map_text
    got = {int(m[1]): (int(m[2]), int(m[3]), int(m[4])) for m in re.finditer(r'(?m)^ShellTrails\[(\d+)\] = \{ Near = (\d+), Far = (\d+), Own = (\d+)', map_text)}
    if got != {i: (e['Near'], e['Far'], e['Own']) for i, e in entries.items()}: bad.append('map: zz_shelltrail_map.lua differs from the classes')
    header = read(HEADER) if header is None else header
    m = re.search(r'kFirstEffect = (\d+), kLastEffect = (\d+)', header)
    if not m or (int(m[1]), int(m[2])) != (FIRST, LAST): bad.append('C++: shell_trails.h rows %s, layer %d..%d' % (m and m.groups(), FIRST, LAST))
    kept = read(KEPT) if kept is None else kept
    listed = set(re.findall(r'(?m)^\s*\{"([^"]+)", "[^"]+"\},', kept))
    air = parse_rows(fx_lua(air_rows()))
    if set(air) != set(range(1160, 1166)) or set(air) & set(parsed):
        bad.append('aircraft rows missing or overlapping shell rows')
    for n, row in air.items():
        if not row or row[1].get('ShowBullet') != 'false' or row[0] not in listed:
            bad.append('aircraft ribbon %d is invalid or not kept' % n)
    for n, p in parsed.items():
        if p and p[0] and p[0] not in listed: bad.append('kept_effects.h: %s (%d) is not kept' % (p[0], n))
    f = re.search(r'kFeatureEffectFirst = (\d+), kFeatureEffectLast = (\d+)', kept)
    if not f or FIRST < int(f[1]) or LAST > int(f[2]): bad.append('rows %d..%d leave the feature range' % (FIRST, LAST))
    return bad

def plants(game, overlay):
    rows, entries, table, bullets = build(game, overlay)
    base = check(rows, entries, table)
    if base: print('\n'.join(base)); return False
    fx = fx_lua(rows)
    cases = [
        ('a kind / calibre pair without its row', dict(fx_text=re.sub(r'(?s)Effects\[963\] =.*?\n\}\n', '', fx)), 'missing'),
        ('a row that does not parse', dict(fx_text=fx.replace('Effects[970] =\n{\n', 'Effects[970] =\n{\n{\n', 1)), 'does not parse'),
        ('AP drawn with the HE row', dict(fx_text=fx.replace('"ShellTrail_AP_H"', '"ShellTrail_HE_H"', 1)), 'grid: AP H'),
        ('a zero width', dict(fx_text=fx.replace('["Width"] = 2.6,', '["Width"] = 0,', 1)), 'Width is not a positive'),
        ('a texture the game does not have', dict(fx_text=fx.replace('cloud_snake_0000.dds', 'shell_glow.dds', 1)), 'is not one of the game'),
        ('a map line that differs', dict(map_text=re.sub(r'Near = (\d+)', lambda m: 'Near = %d' % (int(m[1]) + 1), map_lua(entries), count=1)), 'map:'),
        ('C++ rows moved', dict(header=read(HEADER).replace('kLastEffect = 1009', 'kLastEffect = 1008')), 'C++:'),
        ('a near-player round loses its whoosh', dict(fx_text=re.sub(r'(?s)(Effects\[1005\] =\n\{\n)\t\[1\] =.*?\t\},\n\t\[2\]', r'\1\t[1]', fx, count=1)), 'whoosh is lost'),
        ('a row not kept', dict(kept=read(KEPT).replace('{"ShellTrail_SAP_L"', '{"ShellTrail_SAP_Lx"', 1)), 'is not kept'),
    ]
    ok = True
    for what, change, expect in cases:
        hit = any(expect in x for x in check(rows, entries, table, **change))
        ok &= hit
        print('plant: %-44s %s' % (what, 'caught' if hit else 'NOT CAUGHT'))
    # a class whose shell kind the rule does not know must not fall back silently
    b2 = dict(bullets); first = next(i for i, b in sorted(b2.items()) if b.get('Shell') and b['Type'] == 'Artillery')
    b2[first] = dict(b2[first], Shell=dict(b2[first]['Shell'], Kind='XAP'))
    _, effects = load(game, overlay)
    t2 = [(i, b, *classify(i, b, effects, rows)) for i, b in sorted(b2.items())]
    hit = any('would fall back' in x for x in check(rows, entries, t2)); ok &= hit
    print('plant: %-44s %s' % ('an unknown Shell.Kind', 'caught' if hit else 'NOT CAUGHT'))
    b3 = dict(bullets); b3[first] = dict(b3[first], Shell=None)
    t3 = [(i, b, *classify(i, b, effects, rows)) for i, b in sorted(b3.items())]
    hit = any('without Shell data' in x for x in check(rows, entries, t3)); ok &= hit
    print('plant: %-44s %s' % ('artillery without Shell data', 'caught' if hit else 'NOT CAUGHT'))
    return ok

def stage(game, overlay, out):
    if os.path.abspath(out) in (os.path.abspath(game), os.path.abspath(overlay)): raise SystemExit('use a separate overlay folder')
    rows, entries, table, _ = build(game, overlay)
    bad = check(rows, entries, table)
    if bad: print('\n'.join(bad)); raise SystemExit('shelltrail_layer: check failed, nothing written')
    for rel, text in ((FX, fx_lua({**rows, **air_rows()})), (MAP, map_lua(entries)),
                      ('before/NOTHING_REPLACED.txt', 'shelltrail_layer adds %s and %s; it replaces no file of the game or overlay.\n' % (FX, MAP))):
        p = os.path.join(out, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w', encoding='latin1', newline='\n').write(text)
    print('shelltrail_layer: %d rows, %d bullet classes mapped -> %s' % (len(rows) + len(air_rows()), len(entries), out))

def print_table(game, overlay):
    rows, entries, table, _ = build(game, overlay)
    print('id\ttype\tlook\tnear\tfar\tlife_s\twhy\tname')
    for i, b, e, how in table:
        if b['Type'] not in ('Artillery', 'Flak', 'Bullet'): continue
        if isinstance(e, dict): print('%d\t%s\t%s %s\t%s\t%s\t%.1f\t%s\t%s' % (i, b['Type'], e['Kind'], e['Cal'], rows[e['Near']][0], rows[e['Far']][0], e['Life'], how, b['Name']))
        else: print('%d\t%s\t-\t-\t-\t-\t%s\t%s' % (i, b['Type'], how, b['Name']))

def picture(path):
    """each row drawn as a strip on a night sea: smoke / heat wake (OuterColor, widening with WidthSpeed, fading over SegmentLifeTime), the
    tail (TailColor, TailLength) and the glowing head (HeadColor, HeadRadius). 1 px = 4 m along, width x4. A sketch of the numbers, not the
    game's renderer."""
    from PIL import Image, ImageDraw, ImageFilter, ImageChops
    rows = looks()
    left = [near_row(k, c) for k in range(4) for c in range(5)]
    right = [AA_ROWS[x] for x in ('MG', 'Light', 'Medium', 'Flak')] + [far_row(k, c) for k in range(4) for c in (0, 2)] + [AA_FAR]
    W, H, bg = 1560, 70 + 52 * max(len(left), len(right)), (14, 22, 36)
    base, glow = Image.new('RGB', (W, H), bg), Image.new('RGB', (W, H), (0, 0, 0))
    d, g = ImageDraw.Draw(base), ImageDraw.Draw(glow)
    d.text((10, 8), 'Shell trails: Effects rows of shelltrail_layer.py (left: AP / APHE / SAP / HE x S M L H X near; right: AA, flak, far LOD). '
           '1 px = 4 m along the way.', fill=(225, 225, 225))
    for col, order in enumerate((left, right)):
        for idx, n in enumerate(order):
            name, p = rows[n]
            y, xh = 52 + 52 * idx + 26, 40 + col * 780 + 700
            length = min(p['MaxSegmentNum'] * p['MinSegmentLength'] / 4.0, 640)
            sm, head, tail = p['OuterColor'], p['HeadColor'], p['TailColor']
            for s in range(120):
                f = s / 120.0
                x = xh - f * length
                w = max(0.6, (p['Width'] + p['WidthSpeed'] * p['SegmentLifeTime'] * f) * 2.0)
                a = sm[3] / 255.0 * (1 - f) ** 1.3
                d.ellipse([x - w, y - w, x + w, y + w], fill=tuple(int(bg[i] * (1 - a) + sm[i] * a) for i in range(3)))
            a = tail[3] / 255.0
            d.line([xh - p['TailLength'] * 3, y, xh, y], fill=tuple(int(bg[i] * (1 - a) + tail[i] * a) for i in range(3)), width=max(1, int(p['Width'] * 1.5)))
            r, a = max(1.5, p['HeadRadius'] * 3.0), head[3] / 255.0
            g.ellipse([xh - r * 3, y - r * 3, xh + r * 3, y + r * 3], fill=tuple(int(head[i] * a * 0.7) for i in range(3)))
            d.ellipse([xh - r, y - r, xh + r, y + r], fill=tuple(int(bg[i] * (1 - a) + head[i] * a) for i in range(3)))
            d.text((xh - 690, y - 22), '%d %s   width %.2f  head %.2f  fade %.1f s  %d x %d m' % (n, name, p['Width'], p['HeadRadius'], p['SegmentLifeTime'],
                   p['MaxSegmentNum'], p['MinSegmentLength']), fill=(190, 195, 205))
    ImageChops.add(base, glow.filter(ImageFilter.GaussianBlur(5))).save(path)
    print('picture:', path)

def main():
    a = sys.argv[1:]
    if not a: print(__doc__); return 2
    if a[0] == 'picture': picture(a[1]); return 0
    if a[0] == 'stage': stage(a[1], a[2], a[3]); return 0
    if a[0] == 'table': print_table(a[1], a[2]); return 0
    if a[0] == 'plants': return 0 if plants(a[1], a[2]) else 1
    if a[0] == 'check':
        rows, entries, table, _ = build(a[1], a[2])
        bad = check(rows, entries, table)
        stock = [(i, how) for i, b, e, how in table if e is None and b['Type'] in ('Artillery', 'Flak', 'Bullet')]
        print('shelltrail_layer: %d rows, %d classes mapped, %d gun classes keep their stock trail (named reasons, table lists them)' % (len(rows), len(entries), len(stock)))
        for x in bad: print('shelltrail_layer:', x)
        print('shelltrail_layer:', 'FAIL (%d)' % len(bad) if bad else 'OK')
        return 1 if bad else 0
    print(__doc__); return 2

if __name__ == '__main__':
    sys.exit(main())
