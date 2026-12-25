"""Offline force inventory. Run with python -B tools/newmis/balance_report.py [--check]."""
import argparse
import csv
import hashlib
import re
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE.parent / 'airgroup'))
import lua_tables
import missions
import texts

GAME = Path('C:/BSP/BSP_Source/out/game')
OVERLAY = Path('D:/BSP_work/b2011/data_B2011/overlay')
SCENES = Path('universe/scenes/missions')
J, A = 'Japanese', 'Allied'
TYPES = dict(BattleShip='BB', Cruiser='CA/CL', Destroyer='DD', MotherShip='CV',
             TorpedoBoat='PT', Submarine='SS', Cargo='Cargo', LandingShip='LS')


def read(path):
    return path.read_bytes().decode('latin1').replace('\r', '')


def mounts(device):
    comment = device.get('Comment', '')
    n = re.search(r'\b([1-5])\s*[xX]\b', comment)
    if n:
        return int(n[1])
    name = device.get('Name', '').lower()
    for word, count in [('quint', 5), ('quad', 4), ('triple', 3), ('dual', 2), ('double', 2), ('twin', 2)]:
        if word in name:
            return count
    return 1


def bearings(platform):
    """Return the beams covered by at least one horizontal firing window."""
    arcs = []
    for window in platform.get('Windows', {}).values():
        angles = [re.fullmatch(r'DEG\((-?[\d.]+)\)', str(window.get(k)))
                  for k in ('MinHorzAngle', 'MaxHorzAngle')]
        if all(angles):
            arcs.append(tuple(float(a[1]) for a in angles))
    for beam in (-90, 90):
        if not arcs or any(lo <= angle <= hi for lo, hi in arcs for angle in (beam, beam + 360)):
            yield beam


def classes(resolve):
    def table(name):
        return read(resolve('scripts/datatables/' + name + '.lua'))

    enums = read(resolve('universe/library/global.enums'))
    vehicles = lua_tables.read_tables(table('autoload/vehicleclasses'), 'VehicleClass')
    devices = lua_tables.read_tables(table('classtables/arcade/deviceclasses'), 'ArcadeTable')
    swaps = re.findall(r'^B\((\d+),\s*1,\s*(\d+),\s*(\d+)\)', table('classtables/one_mode_devices'), re.M)
    overrides = {(int(d), int(old)): int(new) for d, old, new in swaps}
    shells = {}
    for key, body in re.findall(r'^M\((\d+),\s*\{([^}]+)', table('classtables/one_mode_shells'), re.M):
        fields = dict(re.findall(r'\["(\w+)"\]\s*=\s*([\d.]+)', body))
        shells[int(key)] = float(fields['CalibreMm']), float(fields['MassKg'])

    def stats(v):
        kind = v.get('Type', '?')
        guns = defaultdict(Counter)
        tubes = 0
        if kind in TYPES:
            for platform in v.get('Platforms', {}).values():
                for did in platform.get('Gun', {}).values():
                    d = devices.get(did, {})
                    if d.get('Function') == 'TORPEDO':
                        tubes += mounts(d)
                        continue
                    bullet = d.get('Bullet', {}).get(1, {}).get('Bullet')
                    shell = shells.get(overrides.get((did, bullet), bullet))
                    if shell:
                        mm, kg = shell
                        for beam in bearings(platform):
                            guns[mm][beam] += kg * mounts(d)
        salvo = max(guns[max(guns)].values()) if guns else 0
        return TYPES.get(kind, kind), v.get('Mass', 0), salvo, tubes

    result = {}
    for group in ('ShipClasses', 'PlaneClasses'):
        body = re.search(r'enum\s+' + group + r'\s*\{([^}]*)', enums)[1]
        for name, vid in re.findall(r'^\s*"?([\w -]+?)"?\s*=\s*(\d+)', body, re.M):
            if int(vid) in vehicles:
                result[name.lower()] = stats(vehicles[int(vid)])
    return result


@dataclass
class Force:
    ships: Counter = field(default_factory=Counter)
    planes: Counter = field(default_factory=Counter)
    names: Counter = field(default_factory=Counter)
    waves: set = field(default_factory=set)
    mass: float = 0
    kg: float = 0
    tubes: int = 0
    support: int = 0

    def ship(self, stats, name):
        kind, mass, kg, tubes = stats
        self.ships[kind if kind in TYPES.values() else '?'] += 1
        self.names[re.sub(r'^(USS|HMS|HMAS|HMNZS|HNLMS|IJN|Admiral) ', '', name)] += 1
        self.mass += mass
        self.kg += kg
        self.tubes += tubes

    def score(self):
        return self.ships.total() - self.ships['Cargo'] + self.mass / 5000 + self.kg / 500 + self.tubes / 8 + self.planes.total() / 6


ENTITY = re.compile(r'^[ \t]*entity\s+"([^"]*)"\s*\((\w+)\)', re.M)
ENUM = re.compile(r'^\s*(\w+)\s*=\s*E\s+(\w+)\s*:\s*"?([^";\n]+)', re.M)
STOCK = re.compile(r'"(?:PlaneStock|Slot) \d+"\s*\{([^}]*)\}')
SPAWN = re.compile(r'\b(?:GenerateObject|Unhide|luaUnhide\w*)\s*\(\s*(?:luaFindHidden\(\s*)?"([^"]+)"')
SHOW = re.compile(r'\bSetHidden\(\s*luaFindHidden\(\s*"([^"]+)"\s*\)\s*,\s*false')
HELD = re.compile(r'table\.insert\(\s*([\w.]+)\s*,\s*luaFindHidden\(\s*"([^"]+)"')
LOOP = re.compile(r'\bin\s+i?pairs\(\s*([\w.]+)\s*\)')
SPAWN_LOOP = re.compile(r'\bGenerateObject\(\s*(?:\w+\.Name|([\w.]+)\[\s*\w+\s*\]\.Name)')
SUPPORT = re.compile(r'\b(?:support|reinforcements?|relief)\b', re.I)
UNKNOWN = ('?', 0, 0, 0)


def scene(data, script, db):
    forces = {J: Force(), A: Force()}
    waves = defaultdict(set)
    held = defaultdict(set)
    for table, name in HELD.findall(script):
        held[table].add(name)
    for i, block in enumerate(re.split(r'(?m)^\s*(?:local\s+)?function\s+', script)):
        for name in SPAWN.findall(block) + SHOW.findall(block):
            waves[name].add(i)
        # a table of hidden units, spawned by name in a loop: for .. in pairs(T) do GenerateObject(unit.Name), or GenerateObject(T[n].Name)
        spawned = SPAWN_LOOP.findall(block)
        for table in {t for t in spawned if t} | (set(LOOP.findall(block)) if '' in spawned else set()):
            for name in held.get(table, ()):
                waves[name].add(i)
    parts = ENTITY.split(data)
    for name, kind, body in zip(parts[1::3], parts[2::3], parts[3::3]):
        if kind not in ('DestroyerGen', 'MotherShipGen', 'SubmarineGen', 'TBoatGen',
                        'LandingShipGen', 'PlaneSquadronGen', 'AirField', 'LandFort'):
            continue
        props = {key: val.strip() for key, _, val in ENUM.findall(STOCK.sub('', body))}
        side = props.get('Party', J if props.get('Race') == 'Japan' else A)
        if side not in forces:
            continue
        f = forces[side]
        if re.search(r'\bHidden\s*=\s*B\s*true', body):
            f.waves.update(waves[name])
            continue
        cls = props.get('Type', '').lower()
        stats = db.get(cls, UNKNOWN)
        if kind == 'PlaneSquadronGen':
            count = props.get('WingCount', '1')
            role = stats[0] if stats != UNKNOWN else props.get('SubType', '?')
            f.planes[role] += int(count) if count.isdigit() else 1
        elif kind == 'LandFort':
            if re.search('coastal|artillery|battery', cls):
                f.support += 1
        elif kind != 'AirField':
            gui = re.search(r'GuiName\s*=\s*S\s*"([^"]+)"', body)
            f.ship(stats, gui[1] if gui else name)
            if SUPPORT.search(name.replace('_', ' ')):
                f.support += 1
        for stock in STOCK.findall(body):
            slot = {k: v.strip() for k, _, v in ENUM.findall(stock)}
            count = slot.get('Count', '')
            if count.isdigit() and int(count):
                f.planes[db.get(slot.get('Type', '').lower(), UNKNOWN)[0]] += int(count)
    return forces


# Explicit roster passages in the English backgrounds. Keep these independent
# of missions.MISSIONS so edits to the designated list cannot change expectations.
ROSTERS = {
    'USN06': ('', 'South Dakota,Washington'),
    'WW2SAVO': ('Chokai,Aoba,Kako,Kinugasa,Furutaka,Tenryu,Yubari,Yunagi', ''),
    'WW2RPLT': ('Graf Spee', 'Exeter,Ajax,Achilles'),
    'WW2RPLS': ('Graf Spee', 'Exeter'),
    'PW02': ('', 'Juneau,Jamaica,Black Swan'),
    'WW2DMST': ('Bismarck,Prinz Eugen', 'Hood,Prince of Wales,Norfolk,Suffolk'),
    'PW04': ('', 'Mansfield,De Haven,Lyman K. Swenson,Collett,Gurke,Henderson,Toledo,Rochester,Jamaica,Kenya'),
    'WW2CESP': ('Aoba,Furutaka,Kinugasa', 'San Francisco,Salt Lake City,Boise,Helena'),
    'WW2JAVA': ('Nachi,Haguro,Jintsu,Naka', 'De Ruyter,Java,Exeter,Houston,Perth'),
    'WW2KMDR': ('Nachi,Maya,Tama,Abukuma,Asaka Maru,Sakito Maru', 'Salt Lake City,Richmond,Bailey,Coghlan,Dale,Monaghan'),
}
COUNTS = {
    'USN10': [(A, 'BB', 'us battleships', 0)],
    'WW2TASS': [(J, 'DD', 'destroyers', 0), (A, 'CA/CL', 'cruisers', 0), (A, 'DD', 'destroyers', 1)],
    'WW2JAVA': [(J, 'Cargo', 'transports', 0), (A, 'DD', 'destroyers', 0)],
    'WW2CESP': [(A, 'DD', 'destroyers', 0), (J, 'CA/CL', 'heavy cruisers', 0), (J, 'DD', 'destroyers', 1)],
    'WW2KMDR': [(J, 'DD', 'destroyers', 0)],
    'PW04': [(A, 'DD', 'destroyers', 0)],
    'PW02': [(J, 'PT', 'torpedo boats', 0), (J, 'PT', 'gunboats', 0)],
    'WW2RPLS': [(A, 'CA/CL', 'cruisers', 0)],
}
NUMBERS = 'zero one two three four five six seven eight nine ten eleven twelve'.split()
# Only sides whose entire force is enumerated, including unnamed escorts.
TOTALS = {
    'WW2SAVO': (8, None), 'WW2RPLT': (1, 3), 'WW2RPLS': (1, 3),
    'WW2DMST': (2, 4), 'WW2TASS': (8, 11), 'WW2CESP': (5, 9),
    'WW2JAVA': (None, 14), 'WW2KMDR': (10, 6), 'PW02': (None, 3), 'PW04': (None, 10),
}


def discrepancies(mid, forces, brief):
    brief = brief.split('##')[0]
    for side, expected in zip((J, A), TOTALS.get(mid, ())):
        actual = forces[side].ships.total()
        if expected is not None and expected != actual:
            yield f'{side} hulls {actual} vs {expected}'
    for side, names in zip((J, A), ROSTERS.get(mid, ('', ''))):
        for name in filter(None, names.split(',')):
            if name not in brief:
                yield f'review brief for {name}'
            elif forces[side].names[name] != 1:
                yield f'{side} {name} ×{forces[side].names[name]}'
    for side, kind, noun, index in COUNTS.get(mid, []):
        matches = re.findall(r'\b(\d+|' + '|'.join(NUMBERS) + r') ' + noun + r'\b', brief.lower())
        if index >= len(matches):
            yield 'review ' + noun
            continue
        word = matches[index]
        expected = int(word) if word.isdigit() else NUMBERS.index(word)
        actual = forces[side].ships[kind]
        if mid == 'PW02':
            actual = sum(n for k, n in forces[side].names.items() if noun[:-1] in k.lower())
        if expected != actual:
            yield f'{side} {noun} {actual} vs {expected}'


def counts(c):
    return ' '.join(f'{key}×{n}' for key, n in sorted(c.items())) or '–'


def digest(*texts_):
    """identity of a mission as flown: its scene and script, whatever their line ends"""
    return hashlib.sha256('\0'.join(t.replace('\r', '') for t in texts_).encode('latin1')).hexdigest()[:16]


def proofs(path):
    """{scene: row} of docs/balance_flights.tsv, written by tools/balance/prove.py from hidden auto-play flights"""
    if not path.is_file():
        return {}
    with path.open(encoding='utf-8') as file:
        return {r['scene'].lower(): r for r in csv.DictReader(file, delimiter='\t')}


def proven(proof, now):
    """The flights speak for this very scene and script, there are at least 3, and the player's side won 2 of 3."""
    return bool(proof) and proof['digest'] == now and int(proof['flights']) >= 3 and int(proof['wins']) * 3 >= int(proof['flights']) * 2


def menu_scenes(text):
    """scene ids the mission tree can start (comments do not count)"""
    text = re.sub(r'--\[\[.*?\]\]|--[^\n]*', '', text, flags=re.S)
    return {re.sub(r'^.*scenes/missions/', '', p.replace('\\', '/').lower())
            for p in re.findall(r'\["sceneFile"\]\s*=\s*(?:\w+\s*\.\.\s*)?"([^"]+)\.scn"', text)}


def row(label, side, forces, mid=None, brief=None, menu=True, proof=None, now=None):
    own = forces.get(side, forces[J])
    enemy = forces[A if side != A else J]
    ratio = enemy.score() / own.score() if own.score() else (float('inf') if enemy.score() else None)
    flags, notes = [], []
    # Identical ships at 3:2 can divide to 1.5000000000000002.
    if side == J and ratio and round(ratio, 12) > 1.5 and not (own.waves or own.support):
        if not menu:
            notes.append('off menu')
        elif proven(proof, now):
            notes.append(f"won {proof['wins']}/{proof['flights']} flights")
        else:
            flags.append('BALANCE' + (' (flights of another version)' if proof and proof['digest'] != now
                                      else f" (won {proof['wins']}/{proof['flights']} flights)" if proof else ''))
    if mid:
        flags.extend('OOB ' + s for s in discrepancies(mid, forces, brief or texts.MENU[mid]['background']))
    cells = [label, side or '?', '–' if ratio is None else f'{ratio:.2f}', ', '.join(flags + notes)]
    for f in (forces[J], forces[A]):
        cells.extend([counts(f.ships), f'{f.mass:.0f}', f'{f.kg:.0f}', str(f.tubes),
                      counts(f.planes), str(len(f.waves)), str(f.support)])
    return '| ' + ' | '.join(cells) + ' |', bool(flags)


def source_digest(m):
    return digest(repr(sorted(m['units'], key=lambda u: u['name'])), read(HERE / 'lua' / (key_name(m) + '.lua')))


def key_name(m):
    return m['script'].rsplit('/', 1)[-1]


def rows(game, overlays, proof_file=None):
    """overlays: the first that has a file wins, the game is the last"""
    def resolve(rel):
        return next((o / rel for o in overlays if (o / rel).is_file()), game / rel)

    proof = proofs(proof_file or ROOT / 'docs/balance_flights.tsv')
    menu = menu_scenes(read(resolve('scripts/datatables/missiontree.lua')))

    db = classes(resolve)
    with (ROOT / 'docs/missions/catalogue.tsv').open(encoding='utf-8-sig') as file:
        catalog = {r['scene_id'].lower(): r for r in csv.DictReader(file, delimiter='\t')}
    with (ROOT / 'data/loc/strings_en.tsv').open(encoding='utf-8-sig') as file:
        briefs = {r['id'].lower(): r['en'] for r in csv.DictReader(file, delimiter='\t')
                  if r['id'].endswith('_background')}
    new = {m['script'].lower(): m for m in missions.MISSIONS}
    paths = {}
    for root in (game, *reversed(overlays)):
        for p in (root / SCENES).rglob('*.scn'):
            paths[p.relative_to(root / SCENES).with_suffix('').as_posix().lower()] = p
    if not paths:
        raise SystemExit('No mission scenes found')
    for key, path in sorted(paths.items()):
        info = catalog.get(key, {})
        lua = resolve(info.get('script') or f'scripts/missions/{key}.lua')
        script = re.sub(r'--\[\[.*?\]\]|--[^\n]*', '', read(lua), flags=re.S) if lua.is_file() else ''
        party = re.search(r'SetParty\(\s*this\s*,\s*PARTY_(JAPANESE|ALLIED)', script)
        side = party[1].title() if party else info.get('player', '')
        if key in new:
            side = new[key]['side'].title()
        if not side and 'ijn' in key.split('/')[0]:
            side = J
        if not side and 'usn' in key.split('/')[0]:
            side = A
        mid = new.get(key, {}).get('id', info.get('id', ''))
        brief = briefs.get(f'fe.mtree_{mid.lower()}_background')
        if key not in new and (not brief or mid not in ROSTERS.keys() | COUNTS.keys()):
            mid = None
        data = read(path)
        now = digest(data, read(lua) if lua.is_file() else '')
        yield row(key, side, scene(data, script, db), mid, brief, key in menu, proof.get(key), now)
    for key, m in sorted(new.items()):
        forces = {J: Force(), A: Force()}
        for unit in m['units']:
            if not unit.get('hidden'):
                forces[unit['party']].ship(db.get(unit['cls'].lower(), UNKNOWN), unit['gui'])
                if unit.get('support') or SUPPORT.search(unit['name'].replace('_', ' ')):
                    forces[unit['party']].support += 1
        for fort in m.get('forts', []):
            forces[fort['party']].support += 1
        p = proof.get('source/' + key)
        yield row('source/' + key, m['side'].title(), forces, m['id'], proof=p, now=source_digest(m))


INTRO = """# Mission balance

Overlay paths replace matching game scenes. Source rows use the current newmis definitions.
The ratio is enemy score divided by player score (Allied / Japanese for unknown players).
Score = non-cargo hulls + class mass / 5000 + broadside kg / 500 + tubes / 8 + aircraft / 6.
This screening estimate cannot predict victory. BALANCE means Japanese player, ratio above 1.5 and no detected wave or support.
Instead of BALANCE: 'off menu' = the mission tree cannot start this scene; 'won n/m flights' = hidden auto-play flights of exactly this
scene and script (docs/balance_flights.tsv, tools/balance/prove.py), at least 3 with 2 of 3 won. An edited mission loses its proof.
Preserve the historical roster first. Consider support units if testing confirms excessive difficulty.

Each side lists visible hulls by VehicleClass type, Mass as displacement proxy, estimated largest-calibre salvo,
torpedo tubes, squadron aircraft and finite stocks by role, waves and support (coastal batteries or explicitly labelled ships).
Salvos use one_mode shell mass and the heavier beam of the largest calibre, assuming unrestricted fire for missing angles. Barrel and tube counts
use device labels, defaulting to one. Missing data contributes zero. ? marks unresolved types.
Waves count distinct Lua functions spawning named hidden units. Tables of hidden units spawned in a loop count; other dynamic references and repeated calls are unresolved.
OOB checks cover selected roster passages in newmis English backgrounds and the catalogue-linked USN06 and USN10 battleship claims.
Counts show deployed vs brief. Historical names take precedence over substitute models. Other briefs are unverified.
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--game', type=Path, default=GAME)
    parser.add_argument('--overlay', type=Path, action='append', help='may be given several times, the first that has a file wins')
    parser.add_argument('--check', action='store_true', help='report only and exit 1 on any flag')
    args = parser.parse_args()
    headers = ['Mission', 'Player', 'Ratio', 'Flags']
    for side in ('J', 'A'):
        headers.extend(side + ' ' + h for h in ('ships', 't', 'kg', 'TT', 'air', 'waves', 'support'))
    results = list(rows(args.game, args.overlay or [OVERLAY]))
    report = '\n'.join([INTRO, '| ' + ' | '.join(headers) + ' |', '|' + '---|' * len(headers),
                        *(line for line, _ in results)]) + '\n'
    if not args.check:
        (ROOT / 'docs/balance_report.md').write_text(report, encoding='utf-8', newline='\n')
    sys.stdout.buffer.write(report.encode('utf-8'))
    return int(args.check and any(flag for _, flag in results))


if __name__ == '__main__':
    sys.exit(main())
