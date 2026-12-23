"""Night searchlights and star shells: the Effects rows of own/fx/night_light.h (idea 3 of MOD docs/proposals/ideas_other_games_1222.md).

  python -B tools/scale_release_stage/nightlight_layer.py stage GAME OVERLAY OUT   write the layer into OUT (a separate folder)
  python -B tools/scale_release_stage/nightlight_layer.py check GAME OVERLAY [OUT] rows / files / kept list / C++ numbers (OUT: a staged layer)
  python -B tools/scale_release_stage/nightlight_layer.py plants GAME OVERLAY      the check must catch each planted fault

GAME = the base data (out/game: scripts/datatables/..., particles/...), OVERLAY = the release overlay (read first). OUT gets
  scripts/datatables/autoload/zz_nightlight_fx.lua   Effects[1140..1142] (1143..1149 kept free for this feature)
  particles/nightlight/*.pes                         own particle files (text from stock files; no stock row or file is changed)
  before/NOTHING_REPLACED.txt                        the layer adds files and replaces none
Rows (the contract of night_light.h: kBurstRow 1140, kSmokeRow 1141, kSmokeFarRow 1142):
  1140 StarShellBurst     the star shell bursting at ~380 m: the stock air burst particles (airburst_medium.pes as Effects[158]
                          ExplosionSmallPlane) and its crack, without the shake / slope rumble (high above the ships)
  1141 StarShellSmoke     one puff of the flare's smoke trail (the C++ starts one every 1.5 s at the falling flare near the camera): a short
                          one-shot emitter (Looping 0, a few grey-white sprites that grow and hang ~9 s); the trail is the row of puffs
  1142 StarShellSmokeFar  the same for far flares: fewer, bigger sprites, short LOD
The light of the flare and the searchlight beams are not effects: the renderer draws them (bsp_r4host_night.inl, OP_NIGHT_LIGHT).
Looping emitters are never used: an effect started at a place and left to the game must end by itself (checked).
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
KEPT = os.path.join(REPO, 'src/x64/clean/own/effects/kept_effects.h')
HEADER = os.path.join(REPO, 'src/x64/clean/own/fx/night_light.h')
FX = 'scripts/datatables/autoload/zz_nightlight_fx.lua'
PDIR = 'nightlight'
FIRST, LAST = 1140, 1149
ROWS = {1140: 'StarShellBurst', 1141: 'StarShellSmoke', 1142: 'StarShellSmokeFar'}
CXX = {'kBurstRow': 1140, 'kSmokeRow': 1141, 'kSmokeFarRow': 1142}
STOCK_BURST = 158                                  # ExplosionSmallPlane: airburst_medium.pes + crack + shake + rumble
SMOKE_BASE = 'object_small_smoke2.pes'             # sphere emitter, animated smoke sprite, Alpha shader


def find(roots, rel):
    for r in roots:
        p = os.path.join(r, rel)
        if os.path.exists(p): return p
    return None


def read(p): return open(p, 'rb').read().decode('latin1')


def stock_row(effects_text, n):
    m = re.search(r'(?ms)^Effects\[%d\]\s*=.*?^\}' % n, effects_text)
    if not m: raise SystemExit('INFRA: stock Effects[%d] not found' % n)
    return m[0]


def row_parts(text):
    return [(int(m[1]), m[2]) for m in re.finditer(r'(?ms)^\t\[(\d+)\]\s*=\s*\n\t\{\n(.*?)^\t\},?\n', text.replace('\r\n', '\n'))]


def smoke_pes(stock, far):
    """a one-shot puff from the stock small smoke: no loop, born per second (not per metre: the emitter stands still), bigger, longer, paler"""
    t = stock.replace('\r\n', '\n')
    t = re.sub(r'Param SoftParticle \d', 'Param SoftParticle 1', t)
    t = re.sub(r'Param Looping 1', 'Param Looping 0', t)
    t = re.sub(r'Param PartEmissionType PerMeter', 'Param PartEmissionType PerSec', t)
    t = re.sub(r'(Param ParticleEmission 0\.0000 Const )[\d.]+', r'\g<1>%.4f' % (15.0 if far else 30.0), t)
    t = re.sub(r'(Param LODOuterDistance 0\.0000 Const )[\d.]+', r'\g<1>%.4f' % (12000.0 if far else 3500.0), t)
    t = re.sub(r'(Param LODInnerDistance 0\.0000 Const )[\d.]+', r'\g<1>%.4f' % (10000.0 if far else 3000.0), t)
    t = re.sub(r'(Param LODFadeOut 0\.0000 Const )[\d.]+', r'\g<1>%.4f' % (12000.0 if far else 3000.0), t)   # the C++ picks near under 2500 m
    k = 7.0 if far else 4.0                         # sprite size: the stock puff is ~3-4 m, a flare's trail ~15-25 m wide
    t = re.sub(r'(Param Size [\d.]+ Hermite )(\d+ .*)', lambda m: m[1] + scale_hermite(m[2], k), t)
    t = re.sub(r'(Param MaxParticleSize )([\d.]+)', lambda m: m[1] + '%.4f' % (float(m[2]) * k), t)
    t = re.sub(r'(\t\t\tParam Lifetime [\d.]+ Const )([\d.]+)', lambda m: m[1] + '%.4f' % 9.0, t)   # particles hang ~9 s (6 puffs of a trail)
    for c, v in (('R', 0.86), ('G', 0.85), ('B', 0.83)): t = re.sub(r'(Param Color_%s 0\.0000 Const )[\d.]+' % c, r'\g<1>%.4f' % v, t)
    return t


def scale_hermite(rest, k):
    """Hermite n then n x 6 numbers (key, value, in, out tangents ...): values (2nd of each 6) times k"""
    f = rest.split()
    n = int(f[0]); vals = f[1:]
    for i in range(n): vals[i * 6 + 1] = '%.4f' % (float(vals[i * 6 + 1]) * k)
    return ' '.join([str(n)] + vals) + ' '


def fx_lua(effects_text):
    burst = [inner for _, inner in sorted(row_parts(stock_row(effects_text, STOCK_BURST)))
             if re.search(r'\["Type"\]\s*=\s*"(\w+)"', inner)[1] in ('Particle', 'Sound')]
    rows = {1140: (burst, 'star shell burst: stock air burst particles and crack of Effects[%d], no shake' % STOCK_BURST),
            1141: (['\t\t["Autostart"] = true,\n\t\t["Particle"] = "%s/starshell_smoke.pes",\n\t\t["Type"] = "Particle",\n' % PDIR], 'star shell flare smoke puff (near)'),
            1142: (['\t\t["Autostart"] = true,\n\t\t["Particle"] = "%s/starshell_smoke_far.pes",\n\t\t["Type"] = "Particle",\n' % PDIR], 'star shell flare smoke puff (far)')}
    out = ['-- Night star shells (own/fx/night_light.h rows 1140..1142; generated by tools/scale_release_stage/nightlight_layer.py).',
           '-- Kept by name (own/effects/kept_effects.h), named by no class field. 1143..1149 are kept free for this feature.', '']
    for n in sorted(rows):
        parts, comment = rows[n]
        out.append('Effects[%d] =\n{' % n)
        for i, inner in enumerate(parts, 1): out.append('\t[%d] =\n\t{\n%s\t},' % (i, inner))
        out.append('\t["Comment"] = "%s",\n\t["Name"] = "%s",\n\t["Type"] = "Effect",\n}\n' % (comment, ROWS[n]))
    return '\n'.join(out)


def build(game, overlay):
    roots = [overlay, game]
    eff = find(roots, 'scripts/datatables/autoload/effects.lua')
    sm = find([os.path.join(r, 'particles') for r in roots], SMOKE_BASE)
    if not eff or not sm: raise SystemExit('INFRA: effects.lua or particles/%s not found under %s' % (SMOKE_BASE, roots))
    effects_text = read(eff)
    stock = read(sm)
    return {'fx': fx_lua(effects_text), 'effects_text': effects_text,
            'files': {PDIR + '/starshell_smoke.pes': smoke_pes(stock, False), PDIR + '/starshell_smoke_far.pes': smoke_pes(stock, True)}}


def check(b, kept=None, header=None):
    bad = []
    fx = b['fx']; files = b['files']
    nums = [int(x) for x in re.findall(r'(?m)^Effects\[(\d+)\]', fx)]
    if sorted(nums) != sorted(ROWS): bad.append('rows %s, want %s' % (sorted(nums), sorted(ROWS)))
    for n in nums:
        if not FIRST <= n <= LAST: bad.append('Effects[%d] outside %d..%d' % (n, FIRST, LAST))
        if re.search(r'(?m)^Effects\[%d\]' % n, b['effects_text']): bad.append('Effects[%d] already in the stock effects.lua' % n)
    for n, name in ROWS.items():
        m = re.search(r'(?ms)^Effects\[%d\]\s*=.*?^\}' % n, fx)
        if not m: continue
        if '"Name"] = "%s"' % name not in m[0]: bad.append('Effects[%d]: name is not %s' % (n, name))
        if '"Shake"' in m[0] or '"SlopeRumble"' in m[0]: bad.append('Effects[%d]: shakes the ships (a burst 380 m up)' % n)
        for p in re.findall(r'\["Particle"\]\s*=\s*"([^"]+)"', m[0]):
            if '/' in p and p not in files: bad.append('Effects[%d]: particle %s missing' % (n, p))
    for f, t in files.items():
        if re.search(r'Param Looping 1', t): bad.append('particles/%s: a looping emitter (started and left to the game it never ends)' % f)
        if 'PerMeter' in t: bad.append('particles/%s: emission per metre (a standing emitter emits nothing)' % f)
        if 'Param SoftParticle 1' not in t: bad.append('particles/%s: SoftParticle is not 1' % f)
        if not re.search(r'Param LODOuterDistance 0\.0000 Const [1-9]', t): bad.append('particles/%s: no LODOuterDistance' % f)
    kept = open(KEPT, encoding='utf-8').read() if kept is None else kept
    for n, name in ROWS.items():
        if '{"%s",' % name not in kept: bad.append('kept_effects.h: %s (%d) not kept: the row is never loaded' % (name, n))
    m = re.search(r'kFeatureEffectFirst = (\d+), kFeatureEffectLast = (\d+)', kept)
    if not m or not (int(m[1]) <= FIRST and LAST <= int(m[2])): bad.append('kept_effects.h: feature range does not hold %d..%d' % (FIRST, LAST))
    header = open(HEADER, encoding='utf-8').read() if header is None else header
    for k, v in CXX.items():
        mm = re.search(r'constexpr int %s = (\d+)' % k, header)
        if not mm or int(mm[1]) != v: bad.append('night_light.h: %s is %s, the layer writes %d' % (k, mm[1] if mm else 'missing', v))
    return bad


def plants(game, overlay):
    b = build(game, overlay)
    base = check(b)
    if base: print('\n'.join(base)); raise SystemExit('nightlight plants: the clean layer fails')
    kept = open(KEPT, encoding='utf-8').read(); header = open(HEADER, encoding='utf-8').read()
    cases = [
        ('looping smoke', lambda b: b['files'].__setitem__(PDIR + '/starshell_smoke.pes', b['files'][PDIR + '/starshell_smoke.pes'].replace('Param Looping 0', 'Param Looping 1')), {}),
        ('row not kept', lambda b: None, {'kept': kept.replace('{"StarShellSmoke",', '{"StarShellSmokeX",')}),
        ('C++ row moved', lambda b: None, {'header': header.replace('kSmokeRow = 1141', 'kSmokeRow = 1143')}),
        ('shake kept', lambda b: b.__setitem__('fx', b['fx'].replace('["Type"] = "Sound",', '["Type"] = "Sound",\n\t},\n\t[9] =\n\t{\n\t\t["Type"] = "Shake",', 1)), {}),
        ('row outside the range', lambda b: b.__setitem__('fx', b['fx'].replace('Effects[1142]', 'Effects[1150]')), {}),
    ]
    caught = 0
    for name, edit, kw in cases:
        c = build(game, overlay); edit(c)
        r = check(c, **kw)
        print('plant %-22s %s' % (name, 'caught: ' + r[0] if r else 'NOT CAUGHT'))
        caught += bool(r)
    print('nightlight plants: %d/%d caught' % (caught, len(cases)))
    return caught == len(cases)


def stage(game, overlay, out):
    b = build(game, overlay)
    bad = check(b)
    if bad: print('\n'.join(bad)); raise SystemExit('nightlight stage: check FAIL')
    written = [(FX, b['fx'])] + [('particles/' + f, t) for f, t in b['files'].items()]
    for rel, text in written:
        p = os.path.join(out, rel); os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'wb').write(text.encode('latin1'))
    os.makedirs(os.path.join(out, 'before'), exist_ok=True)
    open(os.path.join(out, 'before', 'NOTHING_REPLACED.txt'), 'w').write('nightlight_layer.py adds %d files and replaces none\n' % len(written))
    print('nightlight stage: %d files into %s' % (len(written), out))


def main():
    a = sys.argv[1:]
    if len(a) < 3: raise SystemExit(__doc__)
    cmd, game, overlay = a[0], a[1], a[2]
    if cmd == 'stage': stage(game, overlay, a[3])
    elif cmd == 'check':
        b = build(game, overlay)
        if len(a) > 3:
            b['fx'] = read(os.path.join(a[3], FX))
            b['files'] = {f: read(os.path.join(a[3], 'particles', f)) for f in b['files']}
        bad = check(b)
        print('\n'.join(bad) if bad else 'nightlight check: %d rows, %d particle files, kept list and C++ rows agree' % (len(ROWS), len(b['files'])))
        sys.exit(1 if bad else 0)
    elif cmd == 'plants': sys.exit(0 if plants(game, overlay) else 1)
    else: raise SystemExit(__doc__)


if __name__ == '__main__':
    main()
