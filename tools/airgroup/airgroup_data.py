# airgroup_data.py - the data of the carrier air group presets (MOD docs/proposals/airgroup_presets_1222.md), read from the game's Lua tables:
#   every carrier class (VehicleClass Type "MotherShip") and its family of presets, every carrier-based plane class with its role, every
#   loadout (VehicleClass.Equipments[k] -> platform devices) with its kind, bomb weight and a readable name ("1 x Type 91 torpedo").
# Writes src/x64/clean/own/planes/airgroup_data.inc (rows only; the rules are in own/planes/airgroup.h).
#   python -B tools/airgroup/airgroup_data.py gen   [TABLES]           TABLES = the game's scripts/datatables (default assets\tables)
#   python -B tools/airgroup/airgroup_data.py check [TABLES] [--selftest]
#       check: the .inc is what gen would write now, and every carrier class of the game has a family (defaults for every carrier).
#       --selftest: plants (a carrier class without a family, a carrier row dropped from the .inc) must fail.
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import lua_tables as L
TABLES = r'C:\BSP\BSP_Source\assets\tables'
OUT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes', 'airgroup_data.inc')

# carrier class -> family of presets (airgroup.h kFamilies; history and sources in the design doc, section 2)
FAMILY_OF = {
    1: 'essex44',        # Lexington 1944 = Essex-class CV-16
    2: 'yorktown42',     # Hornet 1942
    3: 'uk',             # Hermes 1941
    24: 'cve',           # Bogue 1942
    50: 'akagi41', 967: 'akagi41',
    51: 'kaga',
    52: 'soryu', 53: 'soryu',
    57: 'ijn_cvl', 300: 'ijn_cvl', 965: 'ijn_cvl',   # Zuiho 1944, Ryujo 1944, Hosho
    256: 'essex44', 890: 'essex44',                  # Essex 1944, Yorktown 1944 (CV-10)
    257: 'shokaku42',
    266: 'uk', 962: 'uk',                            # Illustrious 1943, Malta 1945
    271: 'taiho', 812: 'taiho',                      # Taiho, Shinano
    291: 'unryu',                                    # Hakuryu 1942 (Unryu type)
    298: 'us_cvl',                                   # Independence 1945
    302: 'midway45',
    547: 'essex44', 886: 'essex44', 941: 'essex44',  # United States 1955, Louisiana, Lothringen (what-if: as Essex 1944)
    875: 'german', 954: 'german',                    # Graf Zeppelin, Weser
    957: 'us45',                                     # Enterprise 1945
}
ROLE = {'Fighter': 'kFighter', 'DiveBomber': 'kBomber', 'LevelBomber': 'kBomber', 'TorpedoBomber': 'kTorpedo',
        'SmallReconPlane': 'kOther', 'LargeReconPlane': 'kOther'}
# carrier-capable = the class's CarrierBased flag, corrected by history (owner 22.12: a carrier offers only carrier types; airfields offer all):
# LAND_ONLY: CarrierBased = true in the tables but the type never served from a carrier deck (land fighters/bombers of the mod packs)
LAND_ONLY = {
    907: 'Ki-44 Tojo: IJA land fighter', 1907: 'Ki-44 (US copy)', 910: 'Ki-45 Nick: IJA twin-engine', 1910: 'Ki-45 (US copy)',
    922: 'Ki-102 Randy: IJA twin-engine', 1922: 'Ki-102 (US copy)', 341: 'Ki-83: IJA prototype', 908: 'Wirraway: RAAF land trainer/fighter',
    911: 'Boomerang: RAAF land fighter', 909: 'Beaufighter: RAF/RAAF land strike', 912: 'A-20G Havoc: USAAF land attack', 923: 'Mosquito: RAF land',
    924: 'P-61 Black Widow: USAAF night fighter', 925: 'A-26B Invader: USAAF land attack', 926: 'PBJ-1H: USMC from land fields',
    1006: 'PBJ-1H (AGM-109 copy)', 927: 'La-9: VVS land', 928: 'Yak-9: VVS land', 929: 'IL-10: VVS land', 930: 'Tu-2: VVS land', 931: 'IL-4: VVS land',
    887: 'Su-25: land attack jet', 1004: 'Su-25 (Kh-55 copy)',
    324: 'J5N Tenrai: land interceptor', 329: 'J6K Jinpu: land interceptor project', 183: 'Kikka: land jet', 949: 'XP-72: USAAF prototype',
    878: 'Fw 190 A-5/U14: Luftwaffe land torpedo fighter',
}
# what-if types (owner 23.12: a land-only type never gets a carrier slot; a what-if type that by its design could fly from a carrier keeps them):
#   carrier: A8M Rikufu (312; Mitsubishi's design for the 20-Shi CARRIER fighter spec of 1945, IJN short designation A = carrier fighter, successor of
#            A7M Reppu), N1K2 Shiden-Kai (326; the line had hooked carrier versions built: N1K3-A Shiden Kai 2, 2 built, N1K4-A, 1 built, 1945),
#            A7M Reppu (322; IJN carrier fighter, prototypes 1944-45)
#   land:    J2M Raiden (151; CarrierBased false already: land interceptor, the game's own text says so), J6K Jinpu (329; J = land fighter,
#            18-Shi Otsu interceptor project, no carrier version), Kikka (183; land special attack jet, folding wings for cave dispersal, no hook),
#            J5N Tenrai (324; land interceptor). The data layer carrierfix_layer.py (scale_release_stage) moves these off every carrier hangar/slot.
# CARRIER_EXTRA: CarrierBased = false in the tables but carrier types (F-14 Tomcat: US Navy carrier fighter)
CARRIER_EXTRA = {1025: 'F-14 Tomcat: USN carrier fighter'}
def carrier_capable(n, c): return (c.get('CarrierBased') is True or n in CARRIER_EXTRA) and n not in LAND_ONLY
# kamikaze types (VehicleClass Type "Kamikaze", 24.12 linux_finish / owner): judged by their BASE airframe, not by their own CarrierBased flag.
# The IJN special attack units flew the A6M, D3A and D4Y (carrier types) from decks or land; the IJA's Ki-43 Oscar / Ki-84 Frank flew from land only.
# A kamikaze class without a base here (Ohka, Funryu, the missiles of the same Type) is never carrier stock.
KAMIKAZE_BASE = {45: 150, 203: 150,   # KamikazeZero (_light) -> A6M Zero
                 46: 158, 204: 158,   # KamikazeVal (_light) -> D3A Val
                 103: 159,            # KamikazeJudy -> D4Y Judy
                 100: 154}            # KamikazeOscar -> Ki-43 Oscar (IJA, land)
def kamikaze_carrier_capable(n, vc):
    b = KAMIKAZE_BASE.get(n); return b is not None and b in vc and carrier_capable(b, vc[b])
# torpedo devices by name: the game calls them "weak"/"strong"; the real weapons
TORPEDO_NAME = {'Torpedo platform US weak': 'Mk 13 torpedo', 'Torpedo platform US strong': 'Mk 13 torpedo (late)',
                'Torpedo platform Japan weak': 'Type 91 torpedo', 'Torpedo platform Japan strong': 'Type 91 Mod 7 torpedo',
                'Torpedo platform UK': 'Mk XII torpedo', 'Torpedo platform Fido': 'Mk 24 Fido torpedo'}
RANK = {'kTorpedoW': 4, 'kBombW': 3, 'kRocketW': 2, 'kDepthW': 2, 'kMissileW': 1}

def short(text):
    text = (text or '').strip()
    text = re.split(r'\s*[,(]\s*(?:copy|Kantai|[0-9]{4}-)', text)[0]
    return text.replace('"', '').strip()[:24]

def weapon(comment):
    """(kind, kg, name) of a platform device from its Comment"""
    c = comment or ''
    lo = c.lower()
    if 'torpedo' in lo: return 'kTorpedoW', 0, TORPEDO_NAME.get(c, 'torpedo')
    if lo.startswith('dc ') or 'depth' in lo: return 'kDepthW', 0, 'depth charge'
    if 'rocket' in lo:
        if 'tiny tim' in lo: return 'kRocketW', 0, 'Tiny Tim rocket'
        m = re.search(r"(\d+)''", c)
        return 'kRocketW', 0, ('%sin HVAR rocket' % m.group(1)) if m else 'rocket'
    if 'bomb' in lo:
        m = re.search(r'(\d+)\s*(lbs?|kg)', c)
        if not m: return 'kBombW', 250, 'bomb'
        n, unit = int(m.group(1)), m.group(2)
        kg = n if unit == 'kg' else int(round(n * 0.4536))
        he = ' HE' if ' HE' in c else ''
        return 'kBombW', kg, ('%d kg%s bomb' % (n, he)) if unit == 'kg' else ('%d lb bomb' % n)
    return 'kMissileW', 0, short(c) or 'weapon'

def collect(tables):
    vtext = L.read_file(os.path.join(tables, 'autoload', 'vehicleclasses.lua'))
    vc = L.read_tables(vtext, 'VehicleClass')
    header = {int(m.group(1)): m.group(2) for m in re.finditer(r'^VehicleClass\[(\d+)\]\s*=\s*--([^\n]*)', vtext, re.M)}   # the line's comment names a copied class better
    dc = L.read_tables(L.read_file(os.path.join(tables, 'classtables', 'arcade', 'deviceclasses.lua')), 'ArcadeTable')
    carriers, planes, loadouts = [], [], []
    for n in sorted(vc):
        c = vc[n]
        kind = c.get('Type')
        if kind == 'MotherShip':
            carriers.append((n, FAMILY_OF.get(n), short(c.get('Comment')) or 'carrier %d' % n))
        if kind in ROLE:
            name = short(header.get(n)) if (c.get('Comment') or '').startswith('*') and header.get(n) else short(c.get('Comment'))
            planes.append((n, ROLE[kind], name or str(n), int(c.get('DefaultEquipment') or 0), carrier_capable(n, c)))
            if not carrier_capable(n, c): continue
            for k, devices in sorted((c.get('Equipments') or {}).items(), key=lambda kv: str(kv[0])):
                if not isinstance(k, int) or not isinstance(devices, dict): continue
                parts = {}
                for _, d in sorted(devices.items(), key=lambda kv: str(kv[0])):
                    if not isinstance(d, dict): continue
                    w = weapon(dc.get(d.get('Platform'), {}).get('Comment'))
                    parts[w] = parts.get(w, 0) + int(d.get('Ammo') or 1)
                if not parts: continue
                main = max(parts, key=lambda w: (RANK.get(w[0], 1), w[1] * parts[w]))
                label = ' + '.join('%d x %s' % (cnt, w[2]) for w, cnt in sorted(parts.items(), key=lambda kv: (kv[0] != main, kv[0][2])))
                kg = sum(w[1] * cnt for w, cnt in parts.items() if w[0] == 'kBombW')
                loadouts.append((n, k, main[0], kg, label[:40]))
    loadouts.sort(key=lambda r: (r[0], r[1]))
    return carriers, planes, loadouts

def render(carriers, planes, loadouts):
    q = lambda s: '"%s"' % s.replace('\\', '/').replace('"', "'")
    out = ['// airgroup_data.inc - WRITTEN BY tools/airgroup/airgroup_data.py gen from the game\'s Lua tables; do not edit by hand.',
           '// Carrier classes (Type MotherShip) and their preset family; plane classes, their role and carrier-capable flag (CarrierBased corrected by',
           '// LAND_ONLY / CARRIER_EXTRA in airgroup_data.py); loadouts (Equipments) of the carrier-capable ones.',
           '#ifdef AIRGROUP_CARRIER']
    out += ['AIRGROUP_CARRIER(%d, %s, %s)' % (n, q(f or ''), q(name)) for n, f, name in carriers]
    out += ['#endif', '#ifdef AIRGROUP_PLANE']
    out += ['AIRGROUP_PLANE(%d, %s, %s, %d, %s)' % (p[0], p[1], q(p[2]), p[3], 'true' if p[4] else 'false') for p in planes]
    out += ['#endif', '#ifdef AIRGROUP_LOADOUT']
    out += ['AIRGROUP_LOADOUT(%d, %d, %s, %d, %s)' % (n, k, kind, kg, q(label)) for n, k, kind, kg, label in loadouts]
    out += ['#endif', '']
    return '\r\n'.join(out)

def problems(carriers, text):
    wrong = ['carrier class %d (%s) has no preset family in FAMILY_OF' % (n, name) for n, f, name in carriers if not f]
    for n, f, name in carriers:
        if 'AIRGROUP_CARRIER(%d, "%s"' % (n, f or '') not in text: wrong.append('airgroup_data.inc: no row for carrier class %d (%s)' % (n, name))
    return wrong

def scan(tables, game):
    """missions that put land planes on a carrier (scenes: MotherShipGen entities' PlaneStock; mission Lua: PlaneStock tables of a
    MotherShip class): the scripted exceptions the game keeps (airgroup.cpp logs them in play). Lines: file, carrier, plane class x count"""
    vc = L.read_tables(L.read_file(os.path.join(tables, 'autoload', 'vehicleclasses.lua')), 'VehicleClass')
    land = {n for n, c in vc.items() if c.get('Type') in ROLE and not carrier_capable(n, c)}
    carriers = {n for n, c in vc.items() if c.get('Type') == 'MotherShip'}
    enums = L.read_file(os.path.join(game, 'universe', 'library', 'global.enums'))
    m = re.search(r'enum PlaneClasses\s*\{(.*?)\}', enums, re.S)
    ids = {k: int(v) for k, v in re.findall(r'(\w+)\s*=\s*(\d+)', m.group(1))}
    rows = []
    root = os.path.join(game, 'universe', 'scenes')
    for d, _, files in os.walk(root):
        for f in sorted(files):
            if not f.endswith('.scn'): continue
            text = L.read_file(os.path.join(d, f))
            for e in re.finditer(r'^entity "([^"]*)" \((\w+)\) \{(.*?)^\}', text, re.S | re.M):
                if 'MotherShip' not in e.group(2): continue
                for s in re.finditer(r'"PlaneStock \d+" \{(.*?)\}', e.group(3), re.S):
                    cnt = re.search(r'Count = E PlaneCount :\s*"?\s*(\d+)', s.group(1)); ty = re.search(r'Type = E PlaneClasses : (\w+)', s.group(1))
                    if cnt and ty and int(cnt.group(1)) > 0 and ids.get(ty.group(1)) in land:
                        rows.append('%s\t%s\t%s (%d) x %s' % (os.path.relpath(os.path.join(d, f), game), e.group(1), ty.group(1), ids[ty.group(1)], cnt.group(1)))
    mroot = os.path.join(game, 'scripts', 'missions')
    for d, _, files in os.walk(mroot):
        for f in sorted(files):
            if not f.endswith('.lua'): continue
            text = L.read_file(os.path.join(d, f))
            for u in re.finditer(r'\["Type"\] = (\d+),(.{0,600}?)\["PlaneStock 1"\](.{0,2000}?)\n\t\t\},', text, re.S):
                if int(u.group(1)) not in carriers: continue
                for s in re.finditer(r'\["Type"\] = (\d+),\s*\["Count"\] = (\d+)', u.group(3)):
                    if int(s.group(1)) in land and int(s.group(2)) > 0:
                        rows.append('%s\tcarrier class %s\tclass %s x %s' % (os.path.relpath(os.path.join(d, f), game), u.group(1), s.group(1), s.group(2)))
    return rows

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not args or args[0] not in ('gen', 'check', 'scan'): print('usage: airgroup_data.py gen|check [TABLES] [--selftest] | scan [TABLES] [GAME]'); return 2
    if args[0] == 'scan':
        rows = scan(args[1] if len(args) > 1 else TABLES, args[2] if len(args) > 2 else r'C:\BSP\BSP_Source\out\game')
        out = os.path.join(REPO, 'out', 'airgroup_land_on_carrier.txt'); os.makedirs(os.path.dirname(out), exist_ok=True)
        open(out, 'w', encoding='utf-8').write('\n'.join(rows) + '\n')
        print('\n'.join(rows)); print('airgroup_data scan: %d land-plane stock rows on carriers -> %s' % (len(rows), out)); return 0
    tables = args[1] if len(args) > 1 else TABLES
    carriers, planes, loadouts = collect(tables)
    text = render(carriers, planes, loadouts)
    if args[0] == 'gen':
        open(OUT, 'wb').write(text.encode('latin-1'))
        print('airgroup_data: %d carriers, %d planes, %d loadouts -> %s' % (len(carriers), len(planes), len(loadouts), OUT)); return 0
    have = open(OUT, 'rb').read().decode('latin-1') if os.path.exists(OUT) else ''
    wrong = problems(carriers, have)
    if have != text: wrong.append('airgroup_data.inc is not what gen writes from %s now (run gen)' % tables)
    if wrong: print('FAIL airgroup_data:\n  ' + '\n  '.join(wrong)); return 1
    if '--selftest' in sys.argv:
        first = carriers[0][0]
        if not problems([(n, None if n == first else f, name) for n, f, name in carriers], have): print('FAIL: plant "carrier without family" not caught'); return 1
        row = next(l for l in have.split('\r\n') if l.startswith('AIRGROUP_CARRIER('))
        if not problems(carriers, have.replace(row + '\r\n', '')): print('FAIL: plant "carrier row dropped" not caught'); return 1
        print('airgroup_data: 2 plants caught')
    print('airgroup_data: %d carriers with defaults, %d planes, %d loadouts' % (len(carriers), len(planes), len(loadouts))); return 0

if __name__ == '__main__':
    sys.exit(main())
