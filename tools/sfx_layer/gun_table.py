# gun_table.py - GUNSND_1224: which sound every weapon plays, against the weapon's REAL calibre (gun_calibres.tsv), and the data file that puts wrong ones right.
#   python -B tools/sfx_layer/gun_table.py table [root ...]   every weapon: calibre, event / tag, bank, source sample (TSV on stdout). root: data folders, the first one wins
#   python -B tools/sfx_layer/gun_table.py fixes [root ...]   only what changes: weapon, sound before, sound after
#   python -B tools/sfx_layer/gun_table.py make <out.lua> [root ...]   writes scripts\datatables\autoload\zz_weapon_sound.lua (runs last in the autoload folder)
# The tables are not parsed but RUN (the real Lua 5.0 of tools/missionkit), so clones, commented entries and later autoload files count as in the game.
# What a wrong gun gets: a copy of the Effects row it fires now (same flash, smoke and shake) with only the Sample changed.
import collections, json, os, re, subprocess, sys, tempfile
H = os.path.dirname(os.path.abspath(__file__))
VM = os.environ.get('BSP_LUA_VM', r'D:\BSP_work\missionkit\lua\lua_vm64.exe')
GAME = r'C:\BSP\BSP_Source\out\game'; DATA = r'D:\BSP_work\b2011\data_B2011\overlay'
CAL = os.path.join(H, 'gun_calibres.tsv'); LUA_REL = os.path.join('scripts', 'datatables', 'autoload', 'zz_weapon_sound.lua'); HERE_LUA = os.path.join(H, 'zz_weapon_sound.lua')
FIRST_ROW = 800   # Effects rows of this file: 800 ... (791 is the last of SFX_1223, 900 ... 903 engine flames, 950 ... fires and shells)
EV = 'planes.fev:planes/muzzle/'

# ---------------------------------------------------------------- the sounds: which real calibres (mm, both ends included) each may be used for, and its group.
# Groups are compared inside themselves by the loudness ladder (tools/checks/gun_sound_ladder.py)
def _s(group, lo, hi, sample, modern=False): return dict(group=group, lo=lo, hi=hi, sample=sample, modern=modern)
SOUNDS = collections.OrderedDict([
    # aircraft guns and hand-held / turret machine guns (loops)
    ('muzzle_us_general_plane', _s('plane', 5, 13.2, EV + 'muzzleusgeneralplane/muzzle_us_general_plane')),      # dive / torpedo bombers' .30 and .50
    ('muzzle_jp_general_plane', _s('plane', 5, 13.2, EV + 'muzzlejpgeneralplane/muzzle_jp_general_plane')),
    ('muzzle_us_fighter_50cal', _s('plane', 12.7, 13.2, EV + 'muzzleusfighter50cal/muzzle_us_fighter_50cal')),
    ('muzzle_jp_fighter', _s('plane', 20, 23, EV + 'muzzlejpfighter/muzzle_jp_fighter')),                        # 20 mm + machine guns together (Zero, Ki-61)
    ('muzzle_us_20mm', _s('plane', 20, 25, EV + 'muzzleus20mm/muzzle_us_20mm')),
    ('muzzle_us_20mm~m61', _s('plane', 20, 20, EV + 'muzzleus20mm/muzzle_us_20mm~m61', True)),
    ('muzzle_jp_30mm', _s('plane', 30, 75, EV + 'muzzlejp30mm/muzzle_jp_30mm')),                                 # 30 mm and the bigger plane cannon
    ('muzzle_jp_30mm~gsh30', _s('plane', 30, 30, EV + 'muzzlejp30mm/muzzle_jp_30mm~gsh30', True)),
    ('muzzle_jp_gunner', _s('mg', 5, 13.2, EV + 'muzzlejpgunner/muzzle_jp_gunner')),
    ('muzzle_light_fightergun', _s('mg', 5, 13.2, EV + 'muzzlelightfightergun/muzzle_light_fightergun')),
    ('muzzle_heavy_fightergun', _s('mg', 12.7, 13.2, EV + 'muzzleheavyfightergun/muzzle_heavy_fightergun')),
    # ship and land AA
    ('muzzle_50calaa~m2', _s('gun', 12.7, 13.2, EV + 'muzzle50calAA/muzzle_50calAA~m2')),
    ('muzzle_50calaa', _s('gun', 20, 30, EV + 'muzzle50calAA/muzzle_50calAA')),
    ('muzzle_50calaa~t96', _s('gun', 20, 30, EV + 'muzzle50calAA/muzzle_50calAA~t96')),
    ('muzzle_50calaa~mk38', _s('gun', 20, 30, EV + 'muzzle50calAA/muzzle_50calAA~mk38', True)),
    ('muzzle_oerlikon', _s('gun', 20, 28, EV + 'muzzleoerlikon/muzzle_oerlikon')),
    ('muzzle_oerlikon~ciws', _s('gun', 20, 20, EV + 'muzzleoerlikon/muzzle_oerlikon~ciws', True)),
    ('muzzle_oerlikon~30mm', _s('gun', 30, 30, EV + 'muzzleoerlikon/muzzle_oerlikon~30mm')),
    ('muzzle_oerlikon~ak630', _s('gun', 30, 30, EV + 'muzzleoerlikon/muzzle_oerlikon~ak630', True)),
    ('muzzle_bofors', _s('gun', 37, 57, EV + 'muzzlebofors/muzzle_bofors')),
    # guns
    ('muzzle_5_inch~3in50', _s('gun', 65, 90, EV + 'muzzle5inch/muzzle_5_inch~3in50')),
    ('muzzle_5_inch', _s('gun', 100, 130, EV + 'muzzle5inch/muzzle_5_inch')),
    ('muzzle_8_inch~6in', _s('gun', 133, 155, EV + 'muzzle8inch/muzzle_8_inch~6in')),
    ('muzzle_8_inch', _s('gun', 180, 240, EV + 'muzzle8inch/muzzle_8_inch')),
    ('muzzle_14_inch~12in', _s('gun', 254, 330, EV + 'muzzle14inch/muzzle_14_inch~12in')),
    ('muzzle_14_inch', _s('gun', 331, 390, EV + 'muzzle14inch/muzzle_14_inch')),
    ('muzzle_14_inch~16in', _s('gun', 400, 431, EV + 'muzzle14inch/muzzle_14_inch~16in')),
    ('muzzle_jamato', _s('gun', 450, 512, EV + 'muzzlejamato/muzzle_jamato')),
    ('muzzle_jamato~1600', _s('gun', 500, 1600, EV + 'muzzlejamato/muzzle_jamato~1600')),
    # not guns
    ('muzzle_bombardment', _s('rocket', 0, 0, EV + 'muzzlebombardment/muzzle_bombardment')),
    ('muzzle_rocket_start', _s('rocket', 0, 0, EV + 'muzzlerocketstart/muzzle_rocket_start')),
    ('muzzle_rocket_start~bgm109', _s('rocket', 0, 0, EV + 'muzzlerocketstart/muzzle_rocket_start~bgm109', True)),
    ('muzzle_depthchargerelease', _s('mortar', 0, 0, EV + 'muzzledepthchargerelease/muzzle_depthchargerelease')),
])
# rows whose own Sample changes: the direct banks. The exe plays a direct .fsb flat (2D: no distance, no direction, +11.4 dB in our mixer, first wave only);
# the events of the same guns go through the distance curves, the voice pool and the trims like every other gun
ROW_SAMPLES = {6: ('sound/muzzle/muzzle_6_inch.fsb', 'muzzle_8_inch'), 501: ('sound/muzzle/muzzle_5_inch2.fsb', 'muzzle_5_inch'), 502: ('sound/muzzle/muzzle_12_inch.fsb', 'muzzle_14_inch~12in'),
               503: ('sound/muzzle/muzzle_nagato.fsb', 'muzzle_14_inch~16in'), 504: ('sound/muzzle/muzzle_140mm.fsb', 'muzzle_8_inch~6in'), 704: ('sound/muzzle/muzzle_1600.fsb', 'muzzle_jamato~1600'),
               # ship mounts on the aircraft gun events, which end at 500 m: the ship event (1000 m)
               748: (EV + 'muzzleus20mm/muzzle_us_20mm', 'muzzle_oerlikon'), 750: (EV + 'muzzleus20mm/muzzle_us_20mm~ciws', 'muzzle_oerlikon~ciws'),
               751: (EV + 'muzzlejp30mm/muzzle_jp_30mm~ak630', 'muzzle_oerlikon~ak630'), 754: (EV + 'muzzlejp30mm/muzzle_jp_30mm', 'muzzle_oerlikon~30mm')}
# aircraft whose table guns are stand-ins (clones of the P-80), or whose first guns do not say it (Fw-190): the real gun, mm and sound
REAL_PLANES = {1024: ('F-15: M61 20 mm', 20, 'muzzle_us_20mm~m61'), 1025: ('F-14: M61 20 mm', 20, 'muzzle_us_20mm~m61'), 1027: ('F-16: M61 20 mm', 20, 'muzzle_us_20mm~m61'),
               878: ('Fw-190 A-5/U14: 4 x 20 mm', 20, 'muzzle_us_20mm'), 1028: ('Su-30MK2: GSh-30-1 30 mm', 30, 'muzzle_jp_30mm~gsh30'), 887: ('Su-25: GSh-30-2 30 mm', 30, 'muzzle_jp_30mm~gsh30'), 1004: ('Su-25: GSh-30-2 30 mm', 30, 'muzzle_jp_30mm~gsh30')}
# weapons left as they are although the calibre column does not fit the sound: (why). The check reads the same list
ALLOW = {130: 'Bogue 5"/51 and Hermes 5.5" share the device: the 5" sound is right for one, 13 mm off for the other', 805: '20 cm coast gun model that fires a 36 cm shell: keeps the 14" sound',
         226: 'twin RN mount: 40 mm in aa_rates.py, 20 mm by its texture', 570: 'test mount (BBRTT) that fires as a CIWS', 569: 'test mount (BBRTT)', 21: 'the 4.7" AA rocket device stands on Akagi in place of her 12 cm guns',
         517: 'joke gun'}
ALLOW_KINDS = {'director': 'aiming mounts fire the shell of the secondary battery', 'none': 'no fire effect'}

def short(sample): return re.split(r'[\\/]', sample)[-1].lower()
def calibres():
    out = {}
    for l in open(CAL, encoding='utf-8'):
        k = l.rstrip('\n').split('\t')
        if l.startswith('#') or k[0] == 'device': continue
        out[int(k[0])] = dict(mm=float(k[1]), kind=k[2], gun=k[3], source=k[4], confidence=k[5])
    return out

# ---------------------------------------------------------------- the tables, run
_LUA = r'''
local function exists(p) local f = io.open(p, "rb") if f then f:close() return true end return false end
local function find(p) p = string.gsub(p, "\\", "/") local rel = string.gsub(string.lower(p), "^scripts/", "scripts/")
  for i = 1, table.getn(DIRS) do local q = DIRS[i] .. "/" .. rel if exists(q) then return q end end end
function DoFile(p) local q = find(p) if not q then return end
  local f, e = loadfile(q) if not f then io.stderr:write("LOAD " .. tostring(e) .. "\n") return end
  local ok, er = pcall(f) if not ok then io.stderr:write("RUN " .. q .. ": " .. tostring(er) .. "\n") end end
function Platform(a) return a end function DEG(x) return x * 3.14159265358979 / 180 end Effects = {}
setmetatable(getfenv(0), {__index = function(t, k) if type(k) == "string" and string.find(k, "^[A-Z][A-Z0-9_]+$") then return function(x) return x end end end})
for i = 1, table.getn(FILES) do DoFile(FILES[i]) end
local out = io.open(OUTF, "wb")
local function q(s) s = string.gsub(tostring(s), "[%c\\\"]", " ") return '"' .. string.gsub(s, "[\128-\255]", "?") .. '"' end
local function ser(t, d) if type(t) == "table" then if d > 6 then return '"..."' end local r = {} for k, v in pairs(t) do table.insert(r, q(k) .. ":" .. ser(v, d + 1)) end return "{" .. table.concat(r, ",") .. "}"
  elseif type(t) == "number" then if t ~= t or t > 1e300 or t < -1e300 then return "null" end return string.format("%.9g", t) elseif type(t) == "boolean" then return tostring(t) else return q(t) end end
local KEEP = {DeviceClass = {"Function", "Name", "Comment", "Bullet"}, VehicleClass = {"Name", "Comment", "SoundEfx", "Platforms"}}
local function pick(v, f) if not f or type(v) ~= "table" then return v end local r = {} for i = 1, table.getn(f) do r[f[i]] = v[f[i]] end return r end
for n in pairs({DeviceClass = 1, Effects = 1, VehicleClass = 1}) do for k, v in pairs(rawget(getfenv(0), n) or {}) do out:write(n, "\t", tostring(k), "\t", ser(pick(v, KEEP[n]), 0), "\n") end end
out:close()
'''
def load(roots=(DATA, GAME), extra=None):
    """{'DeviceClass': {id: {...}}, 'Effects': ..., 'VehicleClass': ...} as the game has them after the autoload folder. extra: a Lua file run last (in place of the folder's own zz_weapon_sound.lua)"""
    names = {}
    for r in roots:
        d = os.path.join(r, 'scripts', 'datatables', 'autoload')
        for f in (os.listdir(d) if os.path.isdir(d) else ()):
            if f.lower().endswith('.lua'): names.setdefault(f.lower(), 1)
    keep = ('bulletclasses.lua', 'deviceclasses.lua', 'effects.lua', 'vehicleclasses.lua')
    files = ['scripts/datatables/globals.lua'] + ['scripts/datatables/autoload/' + n for n in sorted(names) if n in keep or n.startswith('zz_')]
    if extra is not None: files = [f for f in files if not f.endswith('/zz_weapon_sound.lua')]
    dirs = [r.replace('\\', '/') for r in roots]
    with tempfile.TemporaryDirectory(prefix='guntab_') as t:
        t = t.replace('\\', '/')
        if extra:
            os.makedirs(t + '/scripts'); open(t + '/scripts/extra.lua', 'wb').write(open(extra, 'rb').read()); files.append('scripts/extra.lua'); dirs.append(t)
        L = lambda v: '{' + ', '.join('"%s"' % x for x in v) + '}'
        open(t + '/run.lua', 'w').write('DIRS = %s FILES = %s OUTF = "%s/o.tsv"\n' % (L(dirs), L(files), t) + _LUA)
        r = subprocess.run([VM, t + '/run.lua'], capture_output=True, text=True, errors='replace', timeout=120)
        err = [l for l in (r.stderr + r.stdout).splitlines() if l.startswith(('LOAD', 'RUN'))]
        bad = [l for l in err if any(k in l.lower() for k in ('extra.lua', 'effects.lua', 'deviceclasses.lua', 'vehicleclasses.lua', 'zz_weapon_sound'))]
        if bad or not os.path.exists(t + '/o.tsv'): raise SystemExit('gun_table: the tables do not run:\n  ' + '\n  '.join(bad or [r.stderr[-800:]]))
        T = collections.defaultdict(dict)
        for l in open(t + '/o.tsv', encoding='latin1'):
            n, k, v = l.rstrip('\n').split('\t', 2)
            if re.fullmatch(r'\d+', k): T[n][int(k)] = json.loads(v)
    for n, least in (('DeviceClass', 400), ('Effects', 300), ('VehicleClass', 500)):
        if len(T[n]) < least: raise SystemExit('gun_table: only %d %s rows, the tables did not load' % (len(T[n]), n))
    return T
def row_samples(T, row):
    r = T['Effects'].get(row)
    return [x['Sample'] for _, x in sorted(r.items()) if isinstance(x, dict) and x.get('Type') == 'Sound' and isinstance(x.get('Sample'), str)] if isinstance(r, dict) else []
def shots(T):
    """every device slot that fires an effect: (device, slot, field, Effects row)"""
    for d, v in sorted(T['DeviceClass'].items()):
        b = v.get('Bullet') if isinstance(v, dict) else None
        for k, e in sorted(b.items()) if isinstance(b, dict) else ():
            for f in ('FireEfx', 'ContFireEfx'):
                if isinstance(e, dict) and isinstance(e.get(f), (int, float)): yield d, int(k), f, int(e[f])
def plane_guns(T, v, cal):
    """real calibres of the fixed guns of a VehicleClass"""
    out = collections.Counter()
    for p in (v.get('Platforms') or {}).values() if isinstance(v.get('Platforms'), dict) else ():
        if not isinstance(p, dict): continue
        g = p.get('DefaultGun') or p.get('Gun'); g = [x for _, x in sorted(g.items())][:1] if isinstance(g, dict) else [g]
        for x in g:
            d = T['DeviceClass'].get(int(x)) if isinstance(x, (int, float)) else None
            if isinstance(d, dict) and d.get('Function') == 'PLANEGUN' and int(x) in cal: out[cal[int(x)]['mm']] += 1
    return out
def planes(T):
    for n, v in sorted(T['VehicleClass'].items()):
        s = v.get('SoundEfx') if isinstance(v, dict) else None; r = s.get('ContFireEfx') if isinstance(s, dict) else None
        if isinstance(r, (int, float)): yield n, v, int(r)

# ---------------------------------------------------------------- the rule
def fits(name, mm): s = SOUNDS.get(name); return bool(s) and s['lo'] - 1e-6 <= mm <= s['hi'] + 1e-6
def wanted(mm, kind, field):
    """the sound a wrong gun gets"""
    if kind == 'hedgehog': return 'muzzle_depthchargerelease'
    if kind in ('rocket', 'missile'): return 'muzzle_bombardment'
    if field == 'ContFireEfx': return 'muzzle_jp_gunner' if mm <= 13.2 else 'muzzle_us_20mm' if mm < 30 else 'muzzle_jp_30mm'
    for hi, n in ((13.2, 'muzzle_50calaa~m2'), (30, 'muzzle_50calaa'), (57, 'muzzle_bofors'), (90, 'muzzle_5_inch~3in50'), (130, 'muzzle_5_inch'), (155, 'muzzle_8_inch~6in'), (240, 'muzzle_8_inch'),
                  (330, 'muzzle_14_inch~12in'), (390, 'muzzle_14_inch'), (431, 'muzzle_14_inch~16in')):
        if mm <= hi: return n
    return 'muzzle_jamato'
def device_fault(d, c, field, samples):
    """None = right, else what is wrong with the sound of this slot"""
    if d in ALLOW or c['kind'] in ALLOW_KINDS or not samples: return None
    names = [short(s) for s in samples]; unknown = [n for n in names if n not in SOUNDS]
    if unknown: return 'plays %s' % ', '.join(unknown)
    if c['kind'] in ('rocket', 'missile', 'hedgehog'):
        n = [n for n in names if SOUNDS[n]['group'] not in ('rocket', 'mortar')]; return 'a %s plays %s' % (c['kind'], n[0]) if n else None
    n = [n for n in names if not fits(n, c['mm'])]; return '%g mm plays %s' % (c['mm'], n[0]) if n else None
def plane_fault(n, guns, samples):
    names = [short(s) for s in samples]; unknown = [x for x in names if x not in SOUNDS]
    if unknown: return 'plays %s' % ', '.join(unknown)
    if n in REAL_PLANES: return None if names == [REAL_PLANES[n][2]] else '%s plays %s' % (REAL_PLANES[n][0], names[0])
    if guns and not any(fits(x, mm) for x in names for mm in guns): return 'guns of %s mm play %s' % ('/'.join('%g' % m for m in sorted(guns)), names[0])
def plane_row(guns):
    """the rows 35-40 are pure sounds: the right one for these guns (the calibre with most barrels, the bigger one on a tie)"""
    mm = max(guns, key=lambda m: (guns[m], m)); return 35 if mm < 12 else 36 if mm < 20 else 39 if mm < 30 else 40
def plan(T):
    """-> (new rows {id: (source row, sound)}, device lines [(d, slot, field, had, new row, why)], plane lines [(n, had, new row, why)])"""
    cal = calibres(); now = {r: [SOUNDS[n]['sample']] if row_samples(T, r) == [o] else row_samples(T, r) for r, (o, n) in ROW_SAMPLES.items()}
    get = lambda r: now.get(r) or row_samples(T, r); dev, pl, pairs = [], [], set()
    for d, k, f, r in shots(T):
        if d not in cal or not get(r) and cal[d]['kind'] == 'none': continue
        why = device_fault(d, cal[d], f, get(r))
        if why: w = wanted(cal[d]['mm'], cal[d]['kind'], f); dev.append((d, k, f, r, w, why)); pairs.add((r, w))
    for n, v, r in planes(T):
        g = plane_guns(T, v, cal); why = plane_fault(n, g, get(r))
        if why and n in REAL_PLANES: 
            w = REAL_PLANES[n][2]; base = 40 if '30mm' in w else 39; pl.append((n, r, w if '~' in w else base, why))
            if '~' in w: pairs.add((base, w))
        elif why: pl.append((n, r, plane_row(g), why))
    rows = {FIRST_ROW + i: p for i, p in enumerate(sorted(pairs))}; ids = {p: i for i, p in rows.items()}
    taken = [i for i in rows if i in T['Effects']]
    if taken: raise SystemExit('gun_table: Effects rows %s are taken' % taken)
    dev = [(d, k, f, r, ids[r, w], why) for d, k, f, r, w, why in dev]; pl = [(n, r, w if isinstance(w, int) else next(i for (_, s), i in ids.items() if s == w), why) for n, r, w, why in pl]
    return rows, dev, pl
def lua(T):
    rows, dev, pl = plan(T); o = ['-- zz_weapon_sound.lua - GUNSND_1224: every gun plays the sound of its own calibre. Generated by tools/sfx_layer/gun_table.py make, do not edit.',
        '-- Runs last in the autoload folder. New rows are copies of the row the weapon fired before (same flash, smoke, shake) with only the Sample changed; "event~tag" is a bank of the',
        '-- sound layer (without the layer: the plain event). Every line is guarded: a missing entry is left alone.',
        'local function sound(r, s) for _, e in pairs(r) do if type(e) == "table" and e.Type == "Sound" then e.Sample = s end end end',
        'local function S(id, had, s) local r = Effects and Effects[id] if r then for _, e in pairs(r) do if type(e) == "table" and e.Sample == had then e.Sample = s end end end end',
        'local function copy(t) local c = {} for k, v in pairs(t) do if type(v) == "table" then c[k] = copy(v) else c[k] = v end end return c end',
        'local function R(id, from, s, name) if Effects and Effects[from] and not Effects[id] then local r = copy(Effects[from]) sound(r, s) r.Name = name Effects[id] = r end end',
        'local function D(id, slot, field, had, row) local d = DeviceClass and DeviceClass[id] local b = d and d.Bullet and d.Bullet[slot] if b and b[field] == had and Effects and Effects[row] then b[field] = row end end',
        'local function V(id, had, row) local v = VehicleClass and VehicleClass[id] local s = v and v.SoundEfx if s and s.ContFireEfx == had and Effects and Effects[row] then s.ContFireEfx = row end end', '']
    for r, (old, n) in sorted(ROW_SAMPLES.items()): o.append('S(%d, "%s", "%s")' % (r, old, SOUNDS[n]['sample']))
    for i, (src, n) in sorted(rows.items()): o.append('R(%d, %d, "%s", "MuzzleSound%d")' % (i, src, SOUNDS[n]['sample'], i))
    cal = calibres(); done = {}
    for d, k, f, r, new, why in dev: o.append('D(%d, %d, "%s", %d, %d)   -- %s: %s' % (d, k, f, r, new, cal[d]['gun'].encode('ascii', 'replace').decode()[:70], why))
    for n, r, new, why in pl: o.append('V(%d, %d, %d)   -- %s: %s' % (n, r, new, str(T['VehicleClass'][n].get('Name'))[:40], why))
    return '\n'.join(o) + '\n'
def rows_out(T, meta=None):
    """the full table: one line per weapon"""
    cal = calibres(); out = []
    def src(n):
        if '~' not in n and meta is not None and n + '.fsb' not in meta: return 'game wave'
        m = (meta or {}).get(n + '.fsb'); return m['plan']['what'] if m else '?'
    for d, k, f, r in shots(T):
        v = T['DeviceClass'][d]; c = cal.get(d, dict(mm=0, kind=str(v.get('Function')).lower(), gun=str(v.get('Comment'))))
        for s in row_samples(T, r): out.append(('device %d/%d' % (d, k), '%g' % c['mm'], c['kind'], c['gun'], r, short(s), src(short(s)), device_fault(d, c, f, [s]) or ('allowed: ' + ALLOW[d] if d in ALLOW else '') if d in cal else ''))
    for n, v, r in planes(T):
        g = plane_guns(T, v, cal); mm = REAL_PLANES[n][0] if n in REAL_PLANES else ' + '.join('%dx%g' % (c, m) for m, c in sorted(g.items()))
        for s in row_samples(T, r): out.append(('plane %d' % n, mm, 'plane guns', str(v.get('Name')), r, short(s), src(short(s)), plane_fault(n, g, [s]) or ''))
    return out
def main():
    a = sys.argv[1:] or ['fixes']; roots = lambda k: tuple(a[k:]) + (GAME,) if len(a) > k else (DATA, GAME)
    if a[0] == 'make':
        T = load(roots(2), extra=''); s = lua(T); open(a[1], 'w', newline='\n').write(s); print('%s: %d lines' % (a[1], s.count('\n')))
    elif a[0] == 'fixes':
        T = load(roots(1), extra=''); rows, dev, pl = plan(T)
        for i, p in sorted(rows.items()): print('row', i, p)
        for x in dev: print('device', *x)
        for x in pl: print('plane', x[0], T['VehicleClass'][x[0]].get('Name'), *x[1:])
        print('%d rows, %d device slots, %d planes' % (len(rows), len(dev), len(pl)))
    elif a[0] == 'table':
        import sfx_layer; plan_ = {sfx_layer.name_of(p) + '.fsb': dict(plan=p) for p in sfx_layer.PLAN}; old = {}
        for x in rows_out(load(roots(1), extra=''), plan_): old.setdefault((x[0]), []).append(x[5])
        print('# %s' % '\t'.join(('weapon', 'mm', 'kind', 'real gun', 'Effects row', 'sound (event ~ tag = bank ~ tag of the layer)', 'source of the wave', 'sound before', 'note')))
        for x in rows_out(load(roots(1), extra=HERE_LUA), plan_): b = [n for n in old.get(x[0], []) if n != x[5]]; print('\t'.join(map(str, x[:7] + (b[0] if b and x[5] not in old[x[0]] else '=', x[7]))))
    else: sys.exit('usage: gun_table.py table|fixes|make')
if __name__ == '__main__': main()
