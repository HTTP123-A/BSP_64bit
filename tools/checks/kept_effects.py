# kept_effects.py - check: every effect that a script or our C++ asks for by name or number while a mission runs is in the list that is loaded with every
# mission (src/x64/clean/own/effects/kept_effects.h), is defined in effects.lua, and has its particle and sound files.
# Bug class (20/12, USN05, Burke torpedoes): Effect("BigBubbles") in a mission that loaded no submarine class. The game removes the table "Effects"
# after loading, so the lookup gave nothing and the effect starter read address 0Ch. pcall in the script cannot catch that.
# Callers read: scripts/global/*.lua and scripts/missions/**/*.lua (game data, not in git), src/x64/clean/own, src/game, src/shared.
#   python -B tools/checks/kept_effects.py [game dir]      exit 0 = all kept, 1 = a hole (listed with its callers), 2 = INFRA (no game data here: build farm)
#   python -B tools/checks/kept_effects.py --selftest      check the real tree and fourteen planted faults (used by player.py)
#   --green-layer=tools/sea/green_water adds the V5 rows and sheet to the game data for this check
#   --shell-layer=DIR adds the staged J2 autoload and particles to the game data for this check (zz_shell*_fx.lua: J2 impacts and trails, J6
#                     flak / splash rows zz_shellflak_fx.lua; particles/** of DIR, also particles/flaksplash/*.pes)
#   --overlay=DIR     the game seen through DIR (more than one: in order, the last on top): every autoload .lua of DIR replaces / adds to the
#                     game's by file name (as install_sub_fx.py view_of), its particles and sounds are added (the release overlay + a staged layer)
#   python -B tools/checks/kept_effects.py --list          every effect and who asks for it
#   python -B tools/checks/kept_effects.py --fix TABLES    take the borrows of kept_effects_borrows.tsv out of TABLES (assets/tables: classtables/...)
# Borrows (owner 12/12, F7 of docs/proposals/NEW_FEATURES_1222.md): a class table field that names an effect of a feature (kFeatureEffectFirst ..
# Last, kOlderFeatureEffects of kept_effects.h) or says it is only there to load an effect (a "preload" comment) is a borrow. The ones from before
# are listed in kept_effects_borrows.tsv with their fix; a new one fails. A feature's Effects row in the feature range must be kept.
import collections, ctypes, os, re, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
KEPT = 'src/x64/clean/own/effects/kept_effects.h'
PRELOAD = 'src/x64/clean/own/effects/scene_record_preload_effects.cpp'
BORROWS = 'tools/checks/kept_effects_borrows.tsv'
MARK = re.compile(r'preload|\bloads\b|never used by|not used by a released|^--\s*same,', re.I)
FIELD = re.compile(r'(?m)^[ \t]*\["(\w*Efx)"\][ \t]*=[ \t]*(\d+)[ \t]*,?[ \t]*(--[^\r\n]*)?(?=\r?$)')
ROW = re.compile(r'(?m)^(\w+Table\[\d+\])\s*=')
def read(p): return open(p, encoding='latin-1').read()

def game_dir(given=None):
    for g in [given] if given else [os.path.join(R, 'out', 'game'), 'C:/BSP/BSP_Source/out/game']:
        if os.path.isfile(g + '/scripts/datatables/autoload/effects.lua') and os.path.isfile(g + '/scripts/global/smartweapons.lua'): return g.replace('\\', '/')
    return None

def files(root, ends, skip=()):
    for d, dn, fs in os.walk(root):
        dn[:] = [x for x in dn if x not in skip]
        for f in sorted(fs):
            if f.lower().endswith(ends): yield os.path.join(d, f).replace('\\', '/')

def lua_code(t):
    """Lua text without comments, the lines kept; a "--" inside a string stays"""
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|--\[\[.*?\]\]|--[^\n]*', lambda m: m[0] if m[0][0] in '"\'' else '\n' * m[0].count('\n'), t, flags=re.S)
def cpp_code(t):
    return re.sub(r'"(?:\\.|[^"\\\n])*"|/\*.*?\*/|//[^\n]*', lambda m: m[0] if m[0][0] == '"' else '\n' * m[0].count('\n'), t, flags=re.S)

def definitions(game, shell_layer=None, overlays=(), green_layer=None):
    """{number: (name, [particle files], [samples])} of effects.lua and the files loaded after it. efxPath as gamemode.lua sets it: the data have no
    particles/realistic/gunshot_8inch.pes ... (GameMode = 1 is not supported by the mod); the choice of arcade / realistic class tables does not change it"""
    out = {}; m = re.search(r'GameMode\s*=\s*(\d)', lua_code(read(game + '/gamemode.lua'))); efx = 'realistic/' if m and m[1] == '1' else 'arcade/'
    by = {p.rsplit('/', 1)[-1].lower(): p for p in files(game + '/scripts/datatables/autoload', ('.lua',))}
    for o in overlays: by.update({p.rsplit('/', 1)[-1].lower(): p for p in files(o + '/scripts/datatables/autoload', ('.lua',))})
    paths = [by[k] for k in sorted(by)]
    if shell_layer:                                                      # J2 impacts (zz_shellkind_fx.lua), shell trails (zz_shelltrail_fx.lua)
        paths += sorted(p for p in files(shell_layer + '/scripts/datatables/autoload', ('.lua',)) if re.search(r'zz_shell\w*_fx\.lua$', p))
    if green_layer:
        paths.append(green_layer + '/scripts/datatables/autoload/zz_green_water_fx.lua')
    for p in paths:
        t = lua_code(read(p))
        if not re.search(r'\bEffects\b', t): continue
        parts = re.split(r'(?m)^Effects\[(\d+)\]\s*=', t)
        for n, b in zip(parts[1::2], parts[2::2]):
            if int(n) in (1100, 1101) and int(n) in out: raise ValueError("Duplicate green water effect " + n)
            if 953 <= int(n) <= 956 and int(n) in out: raise ValueError('Duplicate shell effect ' + n)
            b = re.split(r'(?m)^\}', b)[0]
            short = re.match(r'\s*\w+\("([^"]+)",\s*"([^"]+\.pes)"', b)           # zz_engine_fx.lua: flame("NAME", "FILE.pes", ...)
            name = re.search(r'(?m)^(?:\t| {1,4})\["Name"\]\s*=\s*"([^"]+)"', b)
            pes = [short[2]] if short else [x for a, f in re.findall(r'\["Particle"\]\s*=\s*(efxPath\s*\.\.\s*)?"([^"]+)"', b) for x in [efx + f if a else f]]
            out[int(n)] = (short[1] if short else name[1] if name else None, pes, re.findall(r'\["Sample"\]\s*=\s*"([^"]+)"', b))
    return out

def lua_callers(texts, names):
    """{effect name: [places]}: literal arguments of Effect, literals given to a function that passes a parameter on to Effect,
    and any other text that is the name of an effect (tables of names, delayed calls)"""
    want = collections.defaultdict(list); passers = {}
    call = re.compile(r'(?<![\w.:"\'\[])Effect\s*[(,]\s*([^,)\n]+)')
    for p, t in texts.items():
        for m in call.finditer(t):
            a = m[1].strip(); place = '%s:%d' % (p, t.count('\n', 0, m.start()) + 1)
            q = re.fullmatch(r'["\']([^"\']*)["\']', a)
            if q: want[q[1]].append(place); continue
            f = list(re.finditer(r'\bfunction\s+([\w.:]+)\s*\(([^)]*)\)', t[:m.start()]))
            ps = [x.strip() for x in f[-1][2].split(',')] if f else []
            if a in ps: passers[f[-1][1]] = ps.index(a)
        for m in re.finditer(r'"([^"\n]{3,60})"', t):
            if m[1].lower() in names: want[m[1]].append('%s:%d' % (p, t.count('\n', 0, m.start()) + 1))
    for fn, k in passers.items():
        for p, t in texts.items():
            for m in re.finditer(r'(?<!function )\b%s\s*\(([^()\n]*)\)' % re.escape(fn), t):
                a = [x.strip() for x in m[1].split(',')]
                q = re.fullmatch(r'"([^"]*)"', a[k]) if k < len(a) else None
                if q: want[q[1]].append('%s:%d' % (p, t.count('\n', 0, m.start()) + 1))
    return want

def cpp_callers(texts, names, defs, engine_texts):
    want = collections.defaultdict(list)
    units = collections.defaultdict(str)                                       # a generated unit = its _calls.h and its .cpp files
    for p, t in texts.items(): units[re.sub(r'(_calls\.h|_types\.h|_\d+\.cpp|\.\w+)$', '', p)] += t
    for p, t in texts.items():
        at = lambda m: '%s:%d' % (p, t.count('\n', 0, m.start()) + 1)
        for m in re.finditer(r'(?<!\w)Effect\(\s*(?:[^"()\n?]*\?\s*"([^"]+)"\s*:\s*)?"([^"]+)"', t):         # Effect("X", ..), Effect(hit ? "X" : "Y", ..)
            for x in (m[1], m[2]):
                if x: want[x].append(at(m))
        for m in re.finditer(r'PCall\w*\((?:c, )?"Effect",\s*\{c\.PushStr\("([^"]+)"\)', t): want[m[1]].append(at(m))
        for m in re.finditer(r'"([^"\n]{3,60})"', t):
            if m[1].lower() in names and 'Effect' in t: want[m[1]].append(at(m))
        number = [(m, int(m[1], 0)) for m in re.finditer(r'\bk\w*Effect\w*\s*=\s*(\d+)\s*;', t) if int(m[1]) > 99 or 'Bubble' in m[0]]
        number += [(m, int(m[1], 0)) for m in re.finditer(r'EffectHandle_Acquire\(&\w+,\s*(0x[0-9A-Fa-f]+|\d+)', t)]
        number += [(m, int(m[1], 0)) for m in re.finditer(r'units::effectByName, \w+, \w+, 1, RET_EAX, (0x[0-9A-Fa-f]+|\d+)\)', t)]
        number += [(m, int(k[1])) for m in re.finditer(r'EffectHandle_Acquire\(&\w+,\s*(k\w+)', t) for k in [re.search(r'\b%s = (\d+)' % m[1], t)] if k]
        for m in re.finditer(r'\bkFirstEffect = (\d+), kLastEffect = (\d+);', t):      # a block of rows the C++ picks from data (weapons/shell_trails.h); every row of it is asked
            # for, so a feature's reserved rows stay out of it (B20.9: fire_fx 1131-1139, night_light 1143-1149 had made 16 holes)
            number += [(m, n) for n in range(int(m[1]), int(m[2]) + 1)]
        for m, n in number: want[defs[n][0] if n in defs and defs[n][0] else 'number %d' % n].append(at(m))
        u = units[re.sub(r'(_calls\.h|_types\.h|_\d+\.cpp|\.\w+)$', '', p)]
        if 'AcquireByName' in u:
            for m in re.finditer(r'\btext::(\w+)', t):
                x = engine_texts.get(m[1])
                if x and x.lower() in names: want[x].append(at(m))
    return want

def load(game, shell_layer=None, overlays=(), green_layer=None):
    d = {}
    d['defs'] = definitions(game, shell_layer, overlays, green_layer)
    d['have'] = {p[len(game) + 1:].lower() for s in ('particles', 'sound') for p in files(game + '/' + s, ('',))}
    for o in overlays: d['have'].update(p[len(o) + 1:].lower() for s in ('particles', 'sound') for p in files(o + '/' + s, ('',)))
    if green_layer:
        d['have'].update(p[len(green_layer) + 1:].lower() for p in files(green_layer + '/particles', ('.pes',)))
    if shell_layer:
        d['have'].update(p[len(shell_layer) + 1:].lower() for p in files(shell_layer + '/particles', ('.pes',)))
    d['lua'] = {p[len(game) + 1:]: lua_code(read(p)) for s in ('global', 'missions') for p in files(game + '/scripts/' + s, ('.lua',))}
    skip = ('tests', '_retired', 'exe')
    d['cpp'] = {p[len(R) + 1:]: cpp_code(read(p)) for s in ('src/x64/clean/own', 'src/game', 'src/shared') for p in files(os.path.join(R, s), ('.cpp', '.h', '.inc'), skip)
                if not p.endswith('kept_effects.h')}
    d['cpp'] = {p: t for p, t in d['cpp'].items() if 'ffect' in t}
    st = read(os.path.join(R, 'src/x64/patches/image/stubs.cpp')); d['stubs'] = cpp_code(st)
    d['texts'] = dict(re.findall(r'constexpr uint32_t (\w+) = 0x[0-9A-F]+;\s*//.*?text "([^"]*)"', read(os.path.join(R, 'src/x64/clean/own/exe/addresses.h'))))
    d['kept'] = read(os.path.join(R, KEPT)); d['preload'] = cpp_code(read(os.path.join(R, PRELOAD)))
    tables = game + '/scripts/datatables'
    d['tables'] = {p[len(tables) + 1:]: read(p) for p in files(tables + '/classtables', ('.lua',))}
    d['borrows known'] = known_borrows()
    return d

def known_borrows():
    """{(table, row, field): (number, fix)} of kept_effects_borrows.tsv"""
    out = {}
    for l in read(os.path.join(R, BORROWS)).splitlines():
        if l.strip() and not l.startswith('#'):
            f = l.split('\t'); out[(f[0], f[1], f[2])] = (int(f[3]), f[4])
    return out

def feature_ids(kept):
    m = re.search(r'kFeatureEffectFirst = (\d+), kFeatureEffectLast = (\d+)', kept); o = re.search(r'kOlderFeatureEffects\[\] = \{([^}]*)\}', kept)
    first, last = (int(m[1]), int(m[2])) if m else (0, -1)
    return first, last, set(range(first, last + 1)) | {int(x) for x in re.findall(r'\d+', o[1])} if o else set()

def borrows(tables, ids):
    """[(table, row, field, number, line text)]: class fields that name a feature's effect or carry a preload comment"""
    out = []
    for p, t in sorted(tables.items()):
        rows = [(m.start(), m[1]) for m in ROW.finditer(t)]
        for m in FIELD.finditer(t):
            n = int(m[2])
            if n in ids or (m[3] and MARK.search(m[3])):
                row = ([r for s, r in rows if s < m.start()] or ['?'])[-1]
                out.append((p.replace('\\', '/'), row, m[1], n, m[0].strip()))
    return out

def judge(d):
    """(list of holes, {effect: callers})"""
    bad = []; defs = d['defs']; by = {}
    for n, name, particle in [(1100, 'GreenWaterBow', 'green_water_bow.pes'), (1101, 'GreenWaterSpray', 'green_water_spray.pes')]:   # tools/sea/green_water_layer.py
        if defs.get(n) != (name, [particle], []):
            bad.append('Effects[%d] needs %s and %s' % (n, name, particle))
    for n, kind in enumerate(('AP', 'APHE', 'SAP', 'HE'), 953):
        if defs.get(n) != ('ShellHit' + kind, ['shell_hit_' + kind.lower() + '.pes'], []):
            bad.append('Effects[%d] needs its own %s impact row and particle' % (n, kind))
    for n, (name, _, _) in sorted(defs.items()):
        if name: by.setdefault(name.lower(), n)
    kept = re.findall(r'(?m)^\s*\{"([^"]+)", "[^"]+"\},', d['kept'])
    none = re.search(r'kNoSuchEffects\[\] = \{([^}]*)\}', d['kept']); none = {x.lower() for x in re.findall(r'"([^"]+)"', none[1])} if none else set()
    low = {k.lower() for k in kept}
    if 'callers' not in d: d['callers'] = [lua_callers(d['lua'], by), cpp_callers(d['cpp'], by, defs, d['texts'])]     # read once, the plants add to them
    want = collections.defaultdict(list)
    for part in d['callers'] + [lua_callers(d.get('more lua', {}), by), cpp_callers(d.get('more cpp', {}), by, defs, d['texts'])]:
        for k, v in part.items(): want[k] += v
    for n in re.findall(r'mov ecx, (\d{3})\b', d['stubs']):
        if int(n) in defs and defs[int(n)][0]: want[defs[int(n)][0]].append('src/x64/patches/image/stubs.cpp')
    for n in re.findall(r'"([^"\n]{3,60})"', d['stubs']):
        if n.lower() in by: want[n].append('src/x64/patches/image/stubs.cpp')
    asked = collections.defaultdict(list); spelled = {}
    for k, v in want.items(): asked[k.lower()] += v; spelled.setdefault(k.lower(), k)
    for k in sorted(asked):
        who = '; '.join(sorted(set(asked[k]))[:3])
        if k in none:
            if k in by: bad.append('"%s" is in kNoSuchEffects but effects.lua has it now: move it to kKeptEffects' % spelled[k])
        elif k not in by: bad.append('"%s" is not in effects.lua (no such effect), asked by %s' % (spelled[k], who))
        elif k not in low: bad.append('"%s" (%d) is asked for but not kept, by %s: add it to %s' % (spelled[k], by[k], who, KEPT))
    base = {f.rsplit('/', 1)[-1] for f in d['have']}
    def there(f):                                                              # sounds are found by their file name; "planes.fev:EVENT" = an event of that project
        f = f.replace('\\', '/').lower(); return f in d['have'] or not f.startswith('particles/') and f.split(':')[0].rsplit('/', 1)[-1] in base
    for k in kept:
        if k.lower() not in by: bad.append('kept "%s" is not in effects.lua' % k); continue
        if k.lower() not in asked: bad.append('kept "%s": nobody asks for it any more, take it out' % k)
        name, pes, snd = defs[by[k.lower()]]
        bad += ['kept "%s": file %s is missing' % (k, f) for f in ['particles/' + x for x in pes] + snd if not there(f)]
    if len(low) != len(kept): bad.append('an effect is in the list twice')
    if not re.search(r'for \(const effects::KeptEffect& \w+ : effects::kKeptEffects\)', d['preload']): bad.append('%s does not load kKeptEffects' % PRELOAD)
    first, last, ids = feature_ids(d['kept'])
    if not ids: bad.append('%s has no kFeatureEffectFirst / kOlderFeatureEffects' % KEPT)
    for n, (name, _, _) in sorted(defs.items()):
        if first <= n <= last and (not name or name.lower() not in low): bad.append('Effects[%d] "%s" is in the feature range but not kept: add it to %s' % (n, name, KEPT))
    bad += block_owners(d, first, last)
    known = d['borrows known']; found = borrows(d['tables'], ids); d['borrows'] = found
    for p, row, field, n, line in found:
        if (p, row, field) not in known or known[(p, row, field)][0] != n:
            bad.append('borrow: %s %s %s = %d ("%s"): a feature owns its effect (kept_effects.h, numbers %d..%d), no class field loads it' % (p, row, field, n, line[:90], first, last))
    return bad, asked

ROWNUM = re.compile(r'\bk\w*(?:Row|Effect)\w*\s*=\s*(\d{3,4})\b|\benum\s+Row\b[^{;]*\{\s*\w+\s*=\s*(\d{3,4})\b')
def block_owners(d, first, last):
    """B20.9: kEffectBlocks of kept_effects.h. Blocks do not overlap; every feature row number C++ names lies in a block owned by its file"""
    out = []; blocks = [(int(a), int(b), o) for a, b, o in re.findall(r'\{(\d+), (\d+), "([^"]+)"\}', (re.search(r'kEffectBlocks\[\] = \{(.*?)\n\};', d['kept'], re.S) or [None, ''])[1])]
    if not blocks: return ['%s has no kEffectBlocks' % KEPT]
    for i, (a, b, o) in enumerate(sorted(blocks)):
        if a > b: out.append('kEffectBlocks: %d..%d (%s) is empty' % (a, b, o))
        for a2, b2, o2 in sorted(blocks)[i + 1:]:
            if a2 <= b: out.append('kEffectBlocks: %d..%d (%s) overlaps %d..%d (%s)' % (a, b, o, a2, b2, o2))
    for p, t in sorted(list(d['cpp'].items()) + list(d.get('more cpp', {}).items())):
        rel = p.replace('\\', '/').split('src/x64/clean/own/')[-1]
        if rel.endswith('effects/kept_effects.h') or '/tests/' in p: continue
        for m in ROWNUM.finditer(t):
            n = int(m[1] or m[2])
            if not first <= n <= last: continue
            own = [o for a, b, o in blocks if a <= n <= b]
            if not own: out.append('Effects[%d] (%s) is in no block of kEffectBlocks: give the feature a block in %s' % (n, p, KEPT))
            elif not rel.startswith(own[0]): out.append('Effects[%d] (%s) is in the block of %s (reserved rows included): take a row of a block of your own' % (n, p, own[0]))
    return out

def fix(root):
    """apply kept_effects_borrows.tsv to the class tables under root: 'drop' takes the line out, a number puts that effect in its place"""
    known = known_borrows(); done = 0
    for p in sorted({k[0] for k in known}):
        path = os.path.join(root, p)
        if not os.path.isfile(path): print('fix: no %s' % path); continue
        t = open(path, encoding='latin-1', newline='').read(); rows = [(m.start(), m[1]) for m in ROW.finditer(t)]; cut = []   # line ends kept
        for m in FIELD.finditer(t):
            row = ([r for s, r in rows if s < m.start()] or ['?'])[-1]; k = known.get((p, row, m[1]))
            if k and k[0] == int(m[2]): cut.append((m, k[1]))
        for m, how in reversed(cut):
            a, b = m.span()
            if how == 'drop': t = t[:a] + t[b + len(re.match(r'\r?\n?', t[b:])[0]):]
            else: t = t[:a] + re.sub(r'= \d+.*$', '= %d,' % int(how), m[0]) + t[b:]
            done += 1
        open(path, 'w', encoding='latin-1', newline='').write(t)
    print('fix: %d borrowed fields of %d listed taken out under %s; then empty %s (header line only)' % (done, len(known), root, BORROWS)); return 0

def selftest(d):
    plants = [
        ('AP uses the HE particle', {'defs': {**d['defs'], 953: ('ShellHitAP', ['shell_hit_he.pes'], [])}}, 'Effects[953] needs its own AP'),
        ('BigBubbles not in the list', {'kept': re.sub(r'(?m)^\s*\{"BigBubbles".*\n', '', d['kept'])}, '"BigBubbles" (63) is asked for but not kept'),
        ('a script asks for a new effect', {'more lua': {'plant.lua': 'pcall(Effect, "NewName", p)\n'}}, '"NewName" is not in effects.lua'),
        ('a script asks for an existing effect that is not listed', {'more lua': {'plant.lua': 'Effect("SubEmergeWater", p)\n'}}, '"SubEmergeWater" (392) is asked for but not kept'),
        ('C++ asks for one that is not listed', {'more cpp': {'plant.cpp': 'h.Effect("SubEmergeWater", p);\n'}}, '"SubEmergeWater" (392) is asked for but not kept'),
        ('a particle file is gone', {'have': d['have'] - {'particles/prop_bubbles.pes'}}, 'kept "BigBubbles": file particles/prop_bubbles.pes is missing'),
        ('the preload does not use the list', {'preload': ''}, 'does not load kKeptEffects'),
        ('a class field names a feature effect (716)', {'tables': dict(d['tables'], **{'plant.lua': 'PlantTable[1] =\n{\n\t["ExplWaterEfx"] = 716,\n}\n'})}, 'borrow: plant.lua PlantTable[1] ExplWaterEfx = 716'),
        ('a class field is a preload in disguise', {'tables': dict(d['tables'], **{'plant.lua': 'PlantTable[2] =\n{\n\t["TimeOutEfx"] = 63,\t-- preloads BigBubbles\n}\n'})}, 'borrow: plant.lua PlantTable[2] TimeOutEfx = 63'),
        ('a feature row 960 that is not kept', {'defs': {**d['defs'], 960: ('PlantFeatureFx', [], [])}}, 'Effects[960] "PlantFeatureFx" is in the feature range but not kept'),
        ('a C++ row range that holds reserved rows (1143)', {'more cpp': {'plant.h': 'constexpr int kFirstEffect = 1140, kLastEffect = 1143;\n'}}, '"number 1143" is not in effects.lua'),
        ('a feature takes another feature\'s reserved row (1131)', {'more cpp': {'src/x64/clean/own/ships/plant_team.h': 'constexpr int kHoseRow = 1131;\n'}}, 'Effects[1131] (src/x64/clean/own/ships/plant_team.h) is in the block of fx/fire_fx'),
        ('a row in no block (1110)', {'more cpp': {'src/x64/clean/own/fx/plant_fx.h': 'constexpr int kPlantRow = 1110;\n'}}, 'Effects[1110] (src/x64/clean/own/fx/plant_fx.h) is in no block'),
        ('a flak_splash row 1061 that is not kept', {'defs': {**d['defs'], 1061: ('PlantFlakSplash', ['flaksplash/plant.pes'], [])}}, 'Effects[1061] "PlantFlakSplash" is in the feature range but not kept')]
    original = set(judge(d)[0])
    ok = True
    for what, change, expect in plants:
        hit = any(expect in b for b in set(judge(dict(d, **change))[0]) - original); ok &= hit
        print('plant: %-58s %s' % (what, 'caught' if hit else 'NOT CAUGHT'))
    return ok

def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    if '--fix' in sys.argv: return fix(a[0]) if a else print('--fix TABLES: the folder with classtables/ (assets/tables)') or 2
    game = game_dir(a[0] if a else None)
    if not game: print('INFRA: no game data (effects.lua, smartweapons.lua) here: nothing compared'); return 2
    layer = next((x.split('=', 1)[1].replace('\\', '/').rstrip('/') for x in sys.argv if x.startswith('--shell-layer=')), None)
    overlays = [x.split('=', 1)[1].replace('\\', '/').rstrip('/') for x in sys.argv if x.startswith('--overlay=')]
    green = next((x.split('=', 1)[1].replace('\\', '/').rstrip('/') for x in sys.argv if x.startswith('--green-layer=')), None)
    d = load(game, layer, overlays, green); bad, asked = judge(d)
    if '--list' in sys.argv:
        for k in sorted(asked): print('%-34s %3d places: %s' % (k, len(asked[k]), '; '.join(sorted(set(asked[k]))[:4])))
    for b in bad: print('kept_effects:', b)
    if '--selftest' in sys.argv and not selftest(d): bad.append('selftest')
    left = d.get('borrows', []); gone = len(d['borrows known']) - sum((p, r_, f) in d['borrows known'] for p, r_, f, _, _ in left)
    print('kept_effects: %d borrowed class fields from before still in the tables (%s --fix), %d of the list already gone' % (len(left), BORROWS, gone))
    print('kept_effects: %d effects asked for in %d scripts and %d C++ files, %s' % (len(asked), len(d['lua']), len(d['cpp']), 'FAIL (%d)' % len(bad) if bad else 'all kept, defined and with their files'))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
