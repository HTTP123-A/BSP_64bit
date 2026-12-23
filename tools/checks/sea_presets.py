"""sea_presets.py - the sea colour of every scene (job V3 / J3 of docs/proposals visual_realism_1222.md, 22.12).

The table src/x64/renderer/src/host_dx11/ocean_v5/sea_presets.tsv is built into the renderer (renderer/build.py -> sea_presets_src.h).
At mission start the game sends the scene path (OP_SEA_SCENE, clean/own/fx/ship_wake.cpp); the renderer picks the scene's row, and
with it the preset (body colour, absorption, crest light, shallow tint, shore foam) of PS_OceanV5 ([v] ocean_v5_region=1).

  python -B tools/checks/sea_presets.py                 check: every scene of the game data has a row, rows are well formed; the shader's
                                                        shallow tint has weight only over a bed 0 .. 20 m down (CS_ShoreCheck on WARP)
  python -B tools/checks/sea_presets.py --selftest      the same, then the plants: a scene row dropped, a broken preset, an unknown preset
                                                        name, the bed depth's sign flipped in the shader (tint over deep water / land)
  python -B tools/checks/sea_presets.py --draft         rows for scenes without one (region / time / weather guessed from the
                                                        scene file and missiontree.lua): review, then paste into the table
Data: BSP_DATA (default C:/BSP/BSP_Source/assets): universe/scenes/**/*.scn, src32/data/packages/*/universe/scenes, tables/missiontree.lua.
"""
import os, re, sys, tempfile
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TSV = os.path.join(REPO, 'src', 'x64', 'renderer', 'src', 'host_dx11', 'ocean_v5', 'sea_presets.tsv')
DATA = os.environ.get('BSP_DATA', 'C:/BSP/BSP_Source/assets')
PRESET_COLS = ('name', 'base', 'scatter', 'absorb', 'sss', 'shallow_near', 'shallow_deep', 'shallow_max', 'shore_foam')
TRIPLES = ('scatter', 'absorb', 'sss', 'shallow_near', 'shallow_deep')
MAX_PRESETS = 16


def key(path):
    """the renderer's key of a scene path (bsp_r4host.cpp seaKey): lower case, '/', after 'scenes/', without 'realistic/' and '.scn'"""
    p = path.replace('\\', '/').lower()
    i = p.rfind('scenes/')
    if i >= 0: p = p[i + 7:]
    if p.startswith('realistic/'): p = p[10:]
    return p[:-4] if p.endswith('.scn') else p


def scenes(data=DATA):
    out = {}
    for base in [os.path.join(data, 'universe', 'scenes')] + sorted(os.path.join(p, 'universe', 'scenes') for p in
                                                                     (os.path.join(data, 'src32', 'data', 'packages', d) for d in
                                                                      (os.listdir(os.path.join(data, 'src32', 'data', 'packages')) if os.path.isdir(os.path.join(data, 'src32', 'data', 'packages')) else []))):
        for r, _, fs in os.walk(base):
            for f in fs:
                if f.lower().endswith('.scn'): out[key(os.path.join(r, f))] = os.path.join(r, f)
    return out


def read(tsv=TSV):
    presets, rows, bad = {}, {}, []
    for i, l in enumerate(open(tsv, encoding='utf-8').read().split('\n'), 1):
        if not l.strip() or l.startswith('#'): continue
        c = l.rstrip('\r').split('\t')
        if c[0] == 'preset':
            if len(c) < 1 + len(PRESET_COLS): bad.append('line %d: preset row with %d columns, needs %d' % (i, len(c), 1 + len(PRESET_COLS))); continue
            p = dict(zip(PRESET_COLS, c[1:]))
            try:
                for t in TRIPLES:
                    v = [float(x) for x in p[t].split()]
                    if len(v) != 3 or not all(0.0 <= x <= 2.0 for x in v): raise ValueError('%s: 3 numbers 0..2' % t)
                if int(p['base']) not in (1, 2, 3): raise ValueError('base 1..3')
                if not 0.0 <= float(p['shallow_max']) <= 1.0 or not 0.0 <= float(p['shore_foam']) <= 1.0: raise ValueError('shallow_max / shore_foam 0..1')
            except ValueError as e: bad.append('line %d: preset %s: %s' % (i, p['name'], e)); continue
            if p['name'] in presets: bad.append('line %d: preset %s twice' % (i, p['name']))
            presets[p['name']] = p
        elif c[0] == 'scene':
            if len(c) < 7: bad.append('line %d: scene row with %d columns, needs 7 (scene, missions, region, time, weather, preset)' % (i, len(c))); continue
            if c[1] in rows: bad.append('line %d: scene %s twice' % (i, c[1]))
            rows[c[1]] = dict(scene=c[1], missions=c[2], region=c[3], time=c[4], weather=c[5], preset=c[6], line=i)
        else: bad.append('line %d: unknown row kind %r' % (i, c[0]))
    if len(presets) > MAX_PRESETS: bad.append('%d presets, the renderer keeps %d' % (len(presets), MAX_PRESETS))
    for r in rows.values():
        if r['preset'] not in presets: bad.append('line %d: scene %s names preset %s, not in the table' % (r['line'], r['scene'], r['preset']))
        if r['time'] not in ('day', 'dawn', 'dusk', 'night'): bad.append('line %d: time %r' % (r['line'], r['time']))
        if r['weather'] not in ('clear', 'overcast', 'rain', 'storm'): bad.append('line %d: weather %r' % (r['line'], r['weather']))
    if '*' not in rows: bad.append('no default row (scene *): a scene the table does not know would keep no preset')
    return presets, rows, bad


HLSL = os.path.join(REPO, 'src', 'x64', 'renderer', 'src', 'host_dx11', 'ocean_v5', 'ocean_v5_game.hlsl')
SHORE_CPP = os.path.join(REPO, 'tools', 'checks', 'sea_shore', 'shore_test.cpp')
SHORE_EXE = os.path.join(REPO, 'out', 'sea_shore', 'shore_test.exe')


def shore_exe():
    """tools/checks/sea_shore/shore_test.cpp built with the MSVC of out/prebuilt/env64.txt (kept while newer than its source)"""
    import subprocess
    if os.path.exists(SHORE_EXE) and os.path.getmtime(SHORE_EXE) > os.path.getmtime(SHORE_CPP): return SHORE_EXE
    env = dict(l.rstrip('\n').split('=', 1) for l in open(os.path.join(REPO, 'out', 'prebuilt', 'env64.txt'), errors='replace') if '=' in l)
    os.makedirs(os.path.dirname(SHORE_EXE), exist_ok=True)
    import shutil
    cl = shutil.which('cl.exe', path=next((v for k, v in env.items() if k.upper() == 'PATH'), ''))
    if not cl: raise RuntimeError('no cl.exe on the PATH of out/prebuilt/env64.txt')
    r = subprocess.run([cl, '/nologo', '/EHsc', '/O1', SHORE_CPP, '/Fe' + SHORE_EXE, '/Fo' + os.path.dirname(SHORE_EXE) + '\\'], env=env, capture_output=True, text=True,
                       errors='replace', creationflags=0x08000000 | 0x40)
    if r.returncode: raise RuntimeError('shore_test.cpp does not build: ' + (r.stdout + r.stderr)[-600:])
    return SHORE_EXE


def shader(hlsl=HLSL):
    """the depth rule of the sea shader: CS_ShoreCheck on WARP (the PS's own functions), and the PS takes its bed depth from v5BedDepth"""
    import subprocess
    bad = []
    src = open(hlsl, encoding='utf-8').read()
    if src.count('float below = v5BedDepth(Pb);') != 1: bad.append('PS_OceanV5 does not take the bed depth from v5BedDepth (the rule the check runs)')
    if src.count('v5ShallowW(below)') < 1: bad.append('PS_OceanV5 does not weight the shallow tint by v5ShallowW')
    r = subprocess.run([shore_exe(), hlsl], capture_output=True, text=True, errors='replace', creationflags=0x08000000 | 0x40)
    if r.returncode: bad.append('CS_ShoreCheck on WARP: ' + ' | '.join(l.strip() for l in r.stdout.strip().split('\n') if not l.startswith('  bed'))[-500:])
    return bad, r.stdout


def check(tsv=TSV, data=DATA):
    presets, rows, bad = read(tsv)
    have = scenes(data)
    if not have: bad.append('no scene files under %s' % data)
    for k in sorted(have):
        if k not in rows: bad.append('scene %s (%s) has no row' % (k, have[k]))
    return len(have), len(presets), bad


# ---- draft: a first guess of region / time / weather; the table is the reviewed result
REGIONS = (('north', r'aleutian|kiska|attu|dutch harbou?r|kuril|komandorski'),
           ('home', r'home islands|tokyo|\bkure\b|okinawa|ten-?go|kyushu|honshu|yokosuka|inland sea|yamato'),
           ('tropical', r'solomon|guadal|savo|tulagi|esperance|coral|moresby|fiji|samoa|tarawa|gilbert|mariana|saipan|guam|philippin|luzon|leyte|'
                        r'samar|surigao|palawan|ormoc|java|borneo|balikpapan|lombok|ceylon|andaman|adaman|malaya|force z|singapore|bismarck|rabaul|'
                        r'guinea|truk|marshall|santa cruz|kolombangara|vella|augusta|panama|sho-?go|tassafaronga|indian ocean|engano|sibuyan|san jose|'
                        r'indochina|south pacific|sydney'),
           ('open', r'midway|wake island|hawaii|havaii|pearl|iwo ?jima|\bmi\b'))


def missions(data=DATA):
    t = open(os.path.join(data, 'tables', 'missiontree.lua'), encoding='latin1').read()
    out = {}
    for m in re.finditer(r'\["id"\]\s*=\s*"([^"]+)"(.*?)\["sceneFile"\]\s*=\s*sceneFilePath\s*\.\.\s*"([^"]+)"', t, re.S):
        name = re.search(r'\["name"\]\s*=\s*"([^"]*)"', m[2]); help_ = re.search(r'\["helpline"\]\s*=\s*"([^"]*)"', m[2]); back = re.search(r'\["background"\]\s*=\s*"([^"]*)"', m[2])
        out.setdefault(key('missions/' + m[3]), []).append((m[1], ' '.join(x[1] for x in (name, help_, back) if x)))
    return out


def guess(k, path, info):
    t = open(path, encoding='latin1').read()
    g = lambda n: (re.search(r'\b' + n + r'\s*=\s*\w\s*"?([^";]*)"?\s*;', t) or [None, ''])[1].strip()
    sun, rain, storm, wave = g('Sun'), g('IsRain') == 'true', g('ThunderStorm') != '', float(g('WaveHeight') or 0)
    fog = re.search(r'"FogColor" \{\s*B = F ([\d.]+) ;\s*G = F ([\d.]+) ;\s*L = F [\d.]+ ;\s*R = F ([\d.]+)', t)
    dark = fog is not None and max(float(x) for x in fog.groups()) < 0.16          # no sun object and a near-black fog: a night scene
    time_ = 'day' if sun == 'SunDayTime' or (not sun and not dark) else 'dawn' if sun == 'SunRise' else 'night'
    weather = 'storm' if storm or (rain and wave >= 250) else 'rain' if rain else 'overcast' if not sun and not dark else 'clear'
    texts = [k.replace('_', ' ')] + [x[1][:160] for x in info] + [x[1][160:600] for x in info]   # the path first, then name + helpline, then the background
    region = next((r for tx in texts for r, words in REGIONS if re.search(words, tx.lower())), 'open?')
    reg = region.rstrip('?')
    preset = ('storm_cold' if reg == 'north' else 'storm_warm') if weather == 'storm' else {'north': 'north', 'home': 'home_waters', 'open': 'open_ocean', 'tropical': 'tropical'}[reg]
    return '\t'.join(('scene', k, ','.join(x[0] for x in info) or '-', region, time_, weather, preset))


def selftest():
    fails = []
    with tempfile.TemporaryDirectory() as d:
        src = open(TSV, encoding='utf-8').read()
        n, _, bad = check()
        bad += shader()[0]
        if bad: fails.append('the real table / shader fails: ' + '; '.join(bad[:3]))
        first = next(l for l in src.split('\n') if l.startswith('scene\tmissions/'))
        p = os.path.join(d, 'a.tsv'); open(p, 'w', encoding='utf-8').write(src.replace(first + '\n', ''))
        _, _, bad = check(p)
        if not any('has no row' in b for b in bad): fails.append('plant "a scene row dropped" (%s) not caught' % first.split('\t')[1])
        pre = next(l for l in src.split('\n') if l.startswith('preset\t'))
        open(p, 'w', encoding='utf-8').write(src.replace(pre, pre.replace('\t', '\tx', 3).rsplit('\t', 1)[0]))
        _, _, bad = check(p)
        if not bad: fails.append('plant "broken preset row" not caught')
        open(p, 'w', encoding='utf-8').write(src.replace('\ttropical\n', '\ttropicl\n', 1))
        _, _, bad = check(p)
        if not any('not in the table' in b for b in bad): fails.append('plant "unknown preset name" not caught')
        assert key('universe/Scenes/realistic/missions/IJN/ijn_7_germans.scn') == 'missions/ijn/ijn_7_germans' == key('UNIVERSE\\SCENES\\missions\\ijn\\ijn_7_germans.scn')
        hl = open(HLSL, encoding='utf-8').read()
        h = os.path.join(d, 'ocean_v5_game.hlsl')
        for name, a, b in (('bed depth sign flipped', 'float v5BedDepth(float3 Pb) { return -Pb.y; }', 'float v5BedDepth(float3 Pb) { return Pb.y; }'),
                           ('no 20 m limit', '(1.0 - smoothstep(6.0, V5_SHALLOW_MAX, below))', '1.0'),
                           ('PS bypasses the rule', 'float below = v5BedDepth(Pb);', 'float below = Pb.y;')):
            assert hl.count(a) == 1, name
            for f in os.listdir(os.path.dirname(HLSL)):
                if f.endswith('.hlsli'): open(os.path.join(d, f), 'w', encoding='utf-8').write(open(os.path.join(os.path.dirname(HLSL), f), encoding='utf-8').read())
            open(h, 'w', encoding='utf-8').write(hl.replace(a, b))
            if not shader(h)[0]: fails.append('plant "%s" not caught' % name)
    print('sea_presets selftest:', 'ok (%d scenes; plants: scene dropped, broken preset, unknown preset name, bed depth sign flipped, no 20 m limit, PS bypasses the rule: caught)' % n if not fails else 'FAIL')
    for f in fails: print('  ' + f)
    return 1 if fails else 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    if '--draft' in sys.argv:
        have, info = scenes(), missions()
        rows = read()[1] if os.path.exists(TSV) else {}
        for k in sorted(have):
            if k not in rows: print(guess(k, have[k], info.get(k, [])))
        sys.exit(0)
    n, np_, bad = check()
    sb, out = shader(); bad += sb
    print(out.rstrip())
    print('sea_presets: %s (%d scenes, %d presets; shallow tint only over a bed 0 .. 20 m down)' % ('ok' if not bad else 'FAIL', n, np_))
    for b in bad: print('  ' + b)
    sys.exit(1 if bad else 0)
