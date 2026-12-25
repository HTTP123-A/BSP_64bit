"""vehjp_layer.py - layer 37 of scale_release_stage (24.12, branch vehjp): the Japanese ground vehicles show in the island / landing missions. STAGED only.
Owner (24.12): "Cho xe Nhat hien trong cac man do bo" - the Tripo-upgraded stock vehicles (layer 28 stock_upgrade v3: Japanese truck, AA truck, Ka-Chi
amphibious tank, ambulance, Ho-Ki APC) must be seen in the missions where they belong.

Why the game never showed them (read from the clean game, 24.12):
  - 360 of the 365 Japanese truck / ambulance / Ka-Chi / Ho-Ki entities of the 263 stock scenes carry "Hidden = B true". A hidden entity is not built at load: it is
    a template the mission Lua may build later with GenerateObject(name) (luaFindHidden + luaGenerateObjects, commandhelpers.lua). No script of the game
    names any of them (no FindEntity / GenerateObject / luaFindHidden of "Japanese Truck|Ambulance|APC|Amphib ..."), so they never appear: dead editor content.
  - They are not broken: VehicleClass 472-478 are Type "LandVehicle" with no Platforms (no gun, no AI, no path), HP 30-60, a wreck; as LandFort entities they
    stand still. The same classes ARE shown by the stock game elsewhere: Jap_AAtruck visible in ijn_17_gaud / ijn_24_def_gaud / ijn_2_force / ijn_08 / usn_6_guad,
    US trucks / jeeps / ambulances visible in usn_5_midway, Japanese trucks / AA trucks moving in the LandConvoy entities of usn_16_endgame_at_kure.
  - Most likely reasons (not written anywhere): the stock models were 430-1150-triangle placeholders (models_1222/stock_upgrade README), the Iwo Jima scenes
    hold 38 of them each next to 1,200 other entities (a 2009 console budget), and the editor copies carry Party = Japanese: shown, they would be enemy targets,
    HUD markers and members of recon[JAPANESE] (luaGetShipsAround / luaCountUnits / luaGetVisibleEnemies) in missions whose objectives were tuned without them.
What this layer does (data only, no Lua, no C++), per scene - see MISSIONS:
  - shown vehicles have NO Party line (= Neutral, as the visible stock US vehicles of usn_5_midway and the AA trucks of ijn_17_gaud): scenery that can be
    destroyed by splash / bombs, never a target the AI chooses, never in an objective, never in the recon tables of a side. IJN-side missions stay as winnable.
  - USN18 Iwo Jima (prcp_13_iwojima): 10 of the 38 designer-placed hidden vehicles are unhidden at their own places (supply depot, airfield AA, the HQ
    house, the tent camp, two Ka-Chi at the beach); the 28 others (and the 15 tanks, the gun, the jeeps) stay hidden.
  - PRCP03 / IJN21 Tarawa (Betio, same island, same placement), JM08 / IJN24 Guadalcanal (Lunga airfield, built by the Japanese, July 1942; same layout), JM13 Wake (Japanese-held
    from Dec 1941): new LandFort vehicles found by `plan` (trucks + ambulance by the HQ, AA trucks by the airfield AA, Ka-Chi on the beach) and ONE LandConvoy
    (Ho-Ki, truck, Ho-Ki at 4 m/s) on a straight road-like run near the HQ: planned, flown, and OFF (see CONVOYS).  Ho-Ki stands static by the HQ.
  Counts: <= 10 static (+ 3 in a convoy when CONVOYS is on) per scene.
Placement (`plan`, numbers frozen in MISSIONS): on land (terrain >= 1.2 m; Ka-Chi 0.6-4 m with the sea within 60 m), flat (5 samples within 1.6 m), >= 13 m from
any entity (34 m from buildings / bunkers, 28 m from landing points and command buildings), 14 m from every path, 50 m from every runway strip (airfield
axis +-800 m), 11 m from each other. Terrain = wlib (MOD docs/proposals/scale_ranges/world) on the effective scene; Landscape-local coordinates are written.
Run after layer 36 dmgparts (any order after the scene writers world/forgot/landing/landing2/balance_ijn), or alone on a built stage:
  BSP_STAGE_OUT=<dir> python -B vehjp_layer.py [--check] [--plant]     (--revert undoes it on that stage)
  python -B vehjp_layer.py plan SCENE         print the planner's spots for a scene (writes nothing)
  python -B vehjp_layer.py tail SCENE         a Lua table VEH_POS of the scene's shown vehicles in world coordinates (camera tails of the flights)
Checks: V1 every edited scene = input + exactly the edits of MISSIONS; V2 classes / templates / enums (LandFortClasses, LandVehicleClasses); V3 placement
rules above (wlib); V4 no Party / Hidden line on a shown vehicle, counts; V5 no Lua names a vehicle this layer shows or adds; V6 files.tsv / before\\.
Plants: hidden_back, party_back, in_sea, on_runway, bad_class, extra_edit, lua_ref, on_slope (Iwo AA truck 03: 5 m slope), not_listed.
"""
import math, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game_clean_b207'
OUT = os.path.join(STAGE, 'overlay')
BEFORE = os.path.join(STAGE, 'before')
INPUT = os.path.join(STAGE, 'vehjp_input')
LAYER = 'vehjp'
TSV = 'vehjp_changes.tsv'
WLIB = os.environ.get('BSP_WLIB') or r'C:\BSP\Battlestation Pacifics\MOD\docs\proposals\scale_ranges\world'
MAX_STATIC, MAX_CONVOY = 10, 3

TEMPLATE = {'Jap_truck': 'Japanese Truck', 'Jap_AAtruck': 'Japanese AA truck', 'Jap_ambulance': 'Japanese Ambulance',
            'Jap_apc': 'Japanese APC', 'Jap_amphibtank': 'Japanese Amphib'}
LABEL = {'Jap_truck': 'Jap truck', 'Jap_AAtruck': 'Jap AA truck', 'Jap_ambulance': 'Jap ambulance', 'Jap_apc': 'Ho-Ki APC', 'Jap_amphibtank': 'Ka-Chi amphib'}

# ---- the missions (frozen output of `plan`; Landscape-local x, y, z, heading deg) --------------------------------------------------------------------------
IWO = {'id': 'USN18', 'side': 'US', 'why': 'Iwo Jima, Feb 1945: the 109th Division motor pool (designer places)',
       'unhide': ['Japanese Truck 12', 'Japanese Truck 13', 'Japanese Truck 14', 'Japanese AA truck 01', 'Japanese AA truck 04', 'Japanese Ambulance 01',
                  'Japanese APC 03', 'Japanese APC 04', 'Japanese Amphib 03', 'Japanese Amphib 05'],
       'add': [], 'convoy': None}
TARAWA_ADD = []          # filled from PLANNED below
MISSIONS = {
    'universe/scenes/missions/COTP-USN/PRCPUS/prcp_13_iwojima.scn': IWO,
}
# anchors of the planner: (anchor entity, class, kind land|beach)
PLAN_SPEC = {
    'tarawa': [('HQ', 'Jap_truck', 'land'), ('HQ', 'Jap_truck', 'land'), ('HQ', 'Jap_ambulance', 'land'), ('AA 5', 'Jap_AAtruck', 'land'),
               ('AA 6', 'Jap_AAtruck', 'land'), ('Coastal Red 3 1', 'Jap_amphibtank', 'beach'), ('Coastal Red 2 6', 'Jap_amphibtank', 'beach'),
               ('HQ', 'Jap_apc', 'land')],
    'guadalcanal': [('Headquarter 01', 'Jap_truck', 'land'), ('Headquarter 01', 'Jap_truck', 'land'), ('Headquarter 01', 'Jap_ambulance', 'land'),
                    ('MainHangar, Large, 07 01', 'Jap_truck', 'land'), ('MainHangar, Large, 07 01', 'Jap_AAtruck', 'land'),
                    ('Japanese AA truck 07', 'Jap_amphibtank', 'beach'), ('Headquarter 01', 'Jap_apc', 'land')],
    'wake': [('Comp - Command Post 3', 'Jap_truck', 'land'), ('Comp - Command Post 3', 'Jap_truck', 'land'), ('Comp - Command Post 3', 'Jap_ambulance', 'land'),
             ('Heavy AA 01', 'Jap_AAtruck', 'land'), ('Heavy AA 06', 'Jap_AAtruck', 'land'), ('Siege - Coastal Gun, US 03', 'Jap_amphibtank', 'beach'),
             ('Comp - Command Post 3', 'Jap_apc', 'land')],
}
PLAN_SCENE = {'tarawa': 'universe/scenes/missions/COTP-USN/PRCPUS/prcp_07_tarawa.scn',
              'guadalcanal': 'universe/scenes/missions/COTP-IJN/PRCPIJN/prcpijn_08_defend_guadalcanal.scn',
              'wake': 'universe/scenes/missions/COTP-IJN/ijn_16_ambushed_at_wake_island.scn'}
CONVOY_ANCHOR = {'tarawa': 'HQ', 'guadalcanal': 'Headquarter 01', 'wake': 'Comp - Command Post 3'}
# CONVOYS (24.12 flights): the planned LandConvoy runs were flown on Linux and are OFF. PRCP03: the Ho-Ki column drove its 300 m run; JM13: a vehicle
# blew up ~60 m along (the run crosses a palm grove), a wreck lay at the end; IJN21: the column was not on its run at all. Moving vehicles that blow up
# or vanish are worse than none: static only until a convoy run is checked against the trees / obstacles of the terrain (bushes_pc / trees_pc .dat).
CONVOYS = False
from vehjp_planned import PLANNED                                    # noqa: E402  (written by `plan --write`: site -> {'add': [...], 'convoy': ...})
for site, scenes in (('tarawa', [('PRCP03', 'US', 'universe/scenes/missions/COTP-USN/PRCPUS/prcp_07_tarawa.scn'),
                                 ('IJN21', 'IJN', 'universe/scenes/missions/ijn/ijn_21_tarawa.scn')]),
                     ('guadalcanal', [('JM08', 'IJN', 'universe/scenes/missions/COTP-IJN/PRCPIJN/prcpijn_08_defend_guadalcanal.scn'),
                                      ('IJN24', 'IJN', 'universe/scenes/missions/ijn/ijn_24_def_gaud.scn')]),   # same Lunga layout, Landscape 01, same terrain
                     ('wake', [('JM13', 'IJN', 'universe/scenes/missions/COTP-IJN/ijn_16_ambushed_at_wake_island.scn')])):
    if site not in PLANNED: continue
    for mid, side, rel in scenes:
        MISSIONS[rel] = {'id': mid, 'side': side, 'why': PLANNED[site]['why'], 'unhide': [], 'add': PLANNED[site]['add'],
                         'convoy': PLANNED[site]['convoy'] if CONVOYS else None}


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    if os.path.exists(p): os.remove(p)                              # a stage may be a tree of hard links of a frozen one: never write through a link
    open(p, 'wb').write(t.encode('latin-1'))


def find(rel, bases=None):
    """the overlay's file, else the game's (case-insensitive)"""
    for base in bases or (OUT, GAME):
        cur = base
        for part in rel.replace('\\', '/').split('/'):
            if not os.path.isdir(cur): cur = None; break
            hit = [x for x in os.listdir(cur) if x.lower() == part.lower()]
            if not hit: cur = None; break
            cur = os.path.join(cur, hit[0])
        if cur and os.path.isfile(cur): return cur
    return None


# ---- scene text edits -------------------------------------------------------------------------------------------------------------------------------------
def frame(x, y, z, heading):
    h = math.radians(heading); fx, fz = math.sin(h), math.cos(h); rx, rz = fz, -fx
    return 'localframe ' + ' '.join('%.4f' % a for a in (rx, 0, rz, 0, 0, 1, 0, 0, fx, 0, fz, 0, x, y, z, 1)) + ' ;'


def fort_text(name, cls, x, y, z, heading):
    return ('  entity "%s" (LandFort) {\r\n    %s\r\n    template "Landforts\\Vehicles\\%s" ;\r\n\r\n    properties (Common, LandFort)  {\r\n'
            '      "MultiType" {\r\n      }\r\n      Race = E Races : Japan  ;\r\n      RepairZoneArea = RPath "" ;\r\n      Type = E LandFortClasses : %s  ;\r\n'
            '      __SnapToTerrain = B true ;\r\n    }\r\n  }\r\n') % (name, frame(x, y, z, heading), TEMPLATE[cls], cls)


def convoy_text(land, cv):
    """the Path + the LandConvoy (both children of the Landscape, as usn_16_endgame_at_kure); points relative to the path's frame"""
    (x0, y0, z0) = cv['points'][0]
    pts = ''.join('        "Point%02d" {\r\n          Pos = V3 %.4f %.4f %.4f ;\r\n        }\r\n' % (i, x - x0, y - y0, z - z0) for i, (x, y, z) in enumerate(cv['points']))
    path = ('  entity "%s" (Path) {\r\n    %s\r\n    template "Path" ;\r\n\r\n    properties (Common, Path, MultiEntity)  {\r\n      "MultiType" {\r\n      }\r\n'
            '      Party = E Party : Neutral  ;\r\n      "PathPoints" {\r\n%s      }\r\n    }\r\n  }\r\n') % (cv['path'], frame(x0, y0, z0, 0), pts)
    types = ''
    for k in range(4):
        rows = [i for i, c in enumerate(cv['classes']) if c == (sorted(set(cv['classes']), key=cv['classes'].index) + [None] * 4)[k]] if k < len(set(cv['classes'])) else []
        if rows:
            c = cv['classes'][rows[0]]
            types += '      "Type%d" {\r\n%s        Type = E LandVehicleClasses : %s  ;\r\n      }\r\n' % (k + 1, ''.join('        Position%d = I %d ;\r\n' % (j + 1, r) for j, r in enumerate(rows)), c)
        else:
            types += '      "Type%d" {\r\n      }\r\n' % (k + 1)
    conv = ('  entity "%s" (LandConvoy) {\r\n    %s\r\n    template "Entities\\LandConvoy" ;\r\n\r\n    properties (Common, LandConvoy, MultiEntity)  {\r\n'
            '      Crew = E CrewXPLevels : Rookie  ;\r\n      "MultiType" {\r\n      }\r\n      Path = R "%s\\%s" ;\r\n      Race = E Races : Japan  ;\r\n'
            '      RowGap = F %.4f ;\r\n      Rows = I %d ;\r\n      Speed = F %.4f ;\r\n%s    }\r\n  }\r\n') % (
        cv['name'], frame(x0, y0, z0, cv['heading']), land, cv['path'], cv['gap'], len(cv['classes']), cv['speed'], types)
    return path + conv


def landscape_block(text):
    m = re.search(r'^entity "([^"]*)" \(Landscape\) \{', text, re.M)
    if not m: return None, None
    e = re.search(r'^\}', text[m.end():], re.M)
    return m.group(1), m.end() + e.start()


def entity_span(text, name):
    m = re.search(r'^  entity "%s" \(\w+\) \{.*?^  \}\r?\n' % re.escape(name), text, re.S | re.M)
    return (m.start(), m.end()) if m else None


def edit(text, mis):
    """(new text, rows): rows = (kind, entity, class, x, y, z, heading)"""
    rows = []
    for name in mis['unhide']:
        sp = entity_span(text, name)
        if not sp: sys.exit('vehjp_layer: no entity "%s"' % name)
        blk = text[sp[0]:sp[1]]
        new = re.sub(r'^      Hidden = B true ;\r?\n', '', blk, flags=re.M)
        new = re.sub(r'^      Party = E Party : \w+\s*;\r?\n', '', new, flags=re.M)
        if new == blk or 'Hidden = B true' in new: sys.exit('vehjp_layer: "%s" is not a hidden entity' % name)
        cls = re.search(r'LandFortClasses : (\w+)', new).group(1)
        f = [float(v) for v in re.search(r'localframe ([^;]*);', new).group(1).split()]
        rows.append(('unhide', name, cls, f[12], f[13], f[14], math.degrees(math.atan2(f[8], f[10]))))
        text = text[:sp[0]] + new + text[sp[1]:]
    land, at = landscape_block(text)
    add = ''
    for name, cls, x, y, z, hd in mis['add']:
        add += fort_text(name, cls, x, y, z, hd); rows.append(('add', name, cls, x, y, z, hd))
    cv = mis['convoy']
    if cv:
        add += convoy_text(land, cv)
        x, y, z = cv['points'][0]; rows.append(('convoy', cv['name'], '+'.join(cv['classes']), x, y, z, cv['heading']))
    if add: text = text[:at] + add + text[at:]
    return text, rows


# ---- planner (wlib terrain + scipy) -----------------------------------------------------------------------------------------------------------------------
BIG = re.compile(r'hangar|building|barrack|barakk|house|storage|raktar|tower|torony|command|headq|^hq|bunker|pit_jp_4|oil|watertank|warehouse|church|hut'
                 r'|depot|fuel|lakobarakk|civ-|kishangar', re.I)


class Site:
    def __init__(self, text, path='scene'):
        sys.path.insert(0, WLIB)
        import numpy as np, wlib
        from scipy.spatial import cKDTree
        self.np, self.wlib = np, wlib
        self.sc = wlib.parse_scene(path, text); self.W = wlib.World(self.sc)
        self.land = [e for e in self.sc['ents'] if e.kind == 'Landscape'][0]
        self.T = self.land.world[3, :3]
        obs, runway = [], []
        for e in self.sc['ents']:
            if e.parent != self.land.i or e.world is None: continue
            if e.kind == 'Path':
                if e.name.startswith('VJ '): continue
                pts = [np.array([x, y, z, 1.0]) @ e.world for x, y, z, _ in e.points]
                for a, b in zip(pts, pts[1:]):
                    n = max(1, int(np.hypot(b[0] - a[0], b[2] - a[2]) // 8))
                    for k in range(n + 1):
                        q = a + (b - a) * k / n; obs.append((q[0], q[2], 14.0))
                continue
            if wlib.val(e, 'Hidden') is True or e.name.startswith('VJ ') or e.kind == 'LandConvoy': continue
            cls = (wlib.val(e, 'Type') or '')
            if e.kind == 'AirField':
                f = e.world[2, [0, 2]]; f = f / np.hypot(*f); x, z = e.pos
                runway.append((x, z, f[0], f[1]))
                for k in range(-800, 801, 25): obs.append((x + f[0] * k, z + f[1] * k, 50.0))
                continue
            r = 34.0 if BIG.search(cls + ' ' + (e.template or '')) else 28.0 if e.kind in ('LandingPoint', 'CommandBuilding') else 13.0
            x, z = e.pos; obs.append((x, z, r))
        self.obs = np.array(obs); self.tree = cKDTree(self.obs[:, :2]); self.runway = runway
        self.ents = {e.name: e for e in self.sc['ents']}

    def blocked(self, x, z, own=()):
        for i in self.tree.query_ball_point([x, z], 50.0):
            if math.hypot(self.obs[i, 0] - x, self.obs[i, 1] - z) < self.obs[i, 2]: return True
        return any(math.hypot(px - x, pz - z) < 11 for px, pz in own)

    def spot_ok(self, x, z, beach=False, own=()):
        np = self.np
        h = self.W.height([x, x + 7, x - 7, x, x], [z, z, z, z + 7, z - 7])
        if beach:
            if not (0.6 <= h[0] <= 4.0) or h.min() < 0.3: return False
            a = np.linspace(0, 2 * math.pi, 16, endpoint=False)
            if self.W.height(x + 60 * np.sin(a), z + 60 * np.cos(a)).min() > 0.0: return False
        elif h.min() < 1.2: return False
        if h.max() - h.min() > 1.6: return False
        return not self.blocked(x, z, own)

    def find(self, ax, az, beach, own, start):
        for r in range(20, 260, 5):
            for k in range(24):
                a = math.radians(start + k * 15); x, z = ax + r * math.sin(a), az + r * math.cos(a)
                if self.spot_ok(x, z, beach, own): return x, z
        return None

    def path_ok(self, x0, z0, x1, z1, own=()):
        np = self.np; n = int(math.hypot(x1 - x0, z1 - z0) // 10)
        xs, zs = np.linspace(x0, x1, n + 1), np.linspace(z0, z1, n + 1)
        h = self.W.height(xs, zs)
        if h.min() < 1.2 or np.abs(np.diff(h)).max() > 2.5: return False
        for x, z in zip(xs, zs):
            for i in self.tree.query_ball_point([x, z], 50.0):
                if math.hypot(self.obs[i, 0] - x, self.obs[i, 1] - z) < min(self.obs[i, 2], 16.0): return False
            if any(math.hypot(px - x, pz - z) < 12 for px, pz in own): return False
        return True

    def find_path(self, ax, az, own, length=300):
        for r in range(40, 400, 20):
            for k in range(24):
                a = math.radians(k * 15); x0, z0 = ax + r * math.sin(a), az + r * math.cos(a)
                if self.blocked(x0, z0): continue
                for j in range(24):
                    b = math.radians(j * 15); x1, z1 = x0 + length * math.sin(b), z0 + length * math.cos(b)
                    if self.path_ok(x0, z0, x1, z1, own): return float(x0), float(z0), float(x1), float(z1), j * 15
        return None

    def local(self, x, z):
        y = float(self.W.height([x], [z])[0])
        return round(float(x - self.T[0]), 1), round(float(max(y, 0.5) - self.T[1]), 2), round(float(z - self.T[2]), 1)


def plan(site):
    rel = PLAN_SCENE[site]; p = find(rel); S = Site(rd(p), p)
    own, add = [], []
    count = {}
    for i, (anchor, cls, kind) in enumerate(PLAN_SPEC[site]):
        e = S.ents[anchor]; ax, az = e.pos
        s = S.find(float(ax), float(az), kind == 'beach', own, 37 * i)
        if not s: sys.exit('vehjp plan %s: no spot near %s for %s' % (site, anchor, cls))
        own.append(s)
        count[cls] = count.get(cls, 0) + 1
        hd = round((math.degrees(math.atan2(ax - s[0], az - s[1])) + 90) % 360)     # side-on to the anchor (parked along it)
        add.append(('VJ %s %02d' % (TEMPLATE[cls], count[cls]), cls) + S.local(*s) + (hd,))
    e = S.ents[CONVOY_ANCHOR[site]]; ax, az = e.pos
    q = S.find_path(ax, az, own)
    if not q: sys.exit('vehjp plan %s: no convoy run near %s' % (site, CONVOY_ANCHOR[site]))
    x0, z0, x1, z1, hd = q
    pts = [S.local(x0 + (x1 - x0) * k / 6, z0 + (z1 - z0) * k / 6) for k in range(7)]
    cv = {'name': 'VJ Convoy 01', 'path': 'VJ Convoy Path 01', 'points': pts, 'heading': hd, 'speed': 4.0, 'gap': 16.0,
          'classes': ['Jap_apc', 'Jap_truck', 'Jap_apc']}
    return {'add': add, 'convoy': cv}


WHY = {'tarawa': 'Betio, Tarawa, Nov 1943: the Special Naval Landing Force base (HQ, airfield, Red beaches)',
       'guadalcanal': 'Lunga airfield, Guadalcanal, Aug 1942: built by the Japanese (their trucks were captured there by the Marines)',
       'wake': 'Wake Island, Japanese-held from Dec 1941: the garrison at the command post and airfield'}


def write_planned(sites):
    import pprint
    out = {}
    for s in sites:
        out[s] = plan(s); out[s]['why'] = WHY[s]
        print('planned', s, len(out[s]['add']), 'static + convoy', out[s]['convoy']['points'][0], '->', out[s]['convoy']['points'][-1])
    with open(os.path.join(HERE, 'vehjp_planned.py'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('"""vehjp_planned.py - frozen output of `vehjp_layer.py plan --write` (Landscape-local x, y, z, heading). Do not edit by hand: re-plan."""\n')
        f.write('PLANNED = ' + pprint.pformat(out, width=150, sort_dicts=True) + '\n')


# ---- apply / revert ---------------------------------------------------------------------------------------------------------------------------------------
def read_tsv():
    ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')


def apply():
    ft, lines = read_tsv(); rows = {l.split('\t')[0].lower(): l for l in lines[1:]}
    if any(LAYER in l.split('\t')[1].split('+') for l in lines[1:]): sys.exit('vehjp_layer: the overlay already has this layer (--revert first)')
    table = []
    for rel, mis in sorted(MISSIONS.items()):
        p = find(rel)
        if not p: sys.exit('vehjp_layer: no scene %s' % rel)
        t = rd(p); new, ch = edit(t, mis)
        if os.path.normcase(os.path.abspath(p)).startswith(os.path.normcase(os.path.abspath(OUT)) + os.sep):
            rel = os.path.relpath(p, OUT).replace('\\', '/'); f = rows[rel.lower()].split('\t')
            rows[rel.lower()] = '%s\t%s+%s\t%s' % (f[0], f[1], LAYER, f[2])
        else:
            rel = os.path.relpath(p, GAME).replace('\\', '/')
            b = os.path.join(BEFORE, rel); os.makedirs(os.path.dirname(b), exist_ok=True); shutil.copy2(p, b)
            rows[rel.lower()] = '%s\t%s\tTrue' % (rel, LAYER)
        wr(os.path.join(INPUT, rel), t); wr(os.path.join(OUT, rel), new)
        table += [(rel, mis['id'], mis['side']) + r + (mis['why'],) for r in ch]
    os.remove(ft); open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join([lines[0]] + list(rows.values())) + '\n')
    with open(os.path.join(STAGE, TSV), 'w', encoding='utf-8') as f:
        f.write('scene\tmission\tside\tkind\tentity\tclass\tx\ty\tz\theading\twhy\n')
        for r in table: f.write('\t'.join(('%.1f' % x if isinstance(x, float) else str(x)) for x in r) + '\n')
    print('layer 37 vehjp: %d vehicles / convoys in %d scenes (%s)' % (len(table), len(MISSIONS), TSV))


def revert():
    ft, lines = read_tsv(); keep = [lines[0]]
    for l in lines[1:]:
        f = l.split('\t'); parts = f[1].split('+')
        if LAYER not in parts: keep.append(l); continue
        if parts == [LAYER]:
            for d in (OUT, BEFORE):
                q = os.path.join(d, f[0])
                if os.path.exists(q): os.remove(q)
            continue
        os.remove(os.path.join(OUT, f[0])); shutil.copy2(os.path.join(INPUT, f[0]), os.path.join(OUT, f[0])); keep.append('\t'.join([f[0], '+'.join(x for x in parts if x != LAYER)] + f[2:]))
    os.remove(ft); open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n')
    shutil.rmtree(INPUT, ignore_errors=True)
    if os.path.exists(os.path.join(STAGE, TSV)): os.remove(os.path.join(STAGE, TSV))
    print('layer 37 vehjp reverted')


# ---- checks -----------------------------------------------------------------------------------------------------------------------------------------------
def enums():
    t = rd(find('universe/library/global.enums'))
    out = {}
    for en in ('LandFortClasses', 'LandVehicleClasses'):
        m = re.search(r'enum %s\s*\{(.*?)\}' % en, t, re.S); out[en] = set(re.findall(r'([\w-]+)\s*=\s*\d+', m.group(1)))
    return out


def load():
    o = {'files.tsv': read_tsv()[1], 'scenes': {}, 'input': {}, 'lua': {}, 'missions': {k: dict(v) for k, v in MISSIONS.items()}}
    for rel in MISSIONS:
        o['scenes'][rel] = rd(os.path.join(OUT, rel)) if os.path.exists(os.path.join(OUT, rel)) else None
        q = os.path.join(INPUT, rel); o['input'][rel] = rd(q) if os.path.exists(q) else None
        m = re.search(r'StageScript = S "([^"]*)"', o['scenes'][rel] or '')
        if m:
            lp = find('scripts/missions/' + m.group(1).replace('\\\\', '/').replace('\\', '/') + '.lua')
            if lp: o['lua'][rel] = rd(lp)
    return o


def shown(text):
    """every vehicle this layer shows in a scene text: (name, class, block, x, z (local))"""
    out = []
    for m in re.finditer(r'^  entity "([^"]*)" \((LandFort|LandConvoy)\) \{(.*?)^  \}', text, re.S | re.M):
        b = m.group(3)
        if not (m.group(1).startswith('VJ ') or 'Landforts\\Vehicles\\Japanese' in b): continue
        if 'Hidden = B true' in b and not m.group(1).startswith('VJ '): continue
        f = [float(v) for v in re.search(r'localframe ([^;]*);', b).group(1).split()]
        cls = re.findall(r'(?:LandFortClasses|LandVehicleClasses) : (\w+)', b)
        out.append((m.group(1), m.group(2), cls, b, f[12], f[14]))
    return out


def checks(o, terrain=True):
    bad = []; en = enums()
    for rel, mis in o['missions'].items():
        out, inp = o['scenes'].get(rel), o['input'].get(rel)
        if out is None or inp is None: bad.append('V1 %s: scene or its input copy missing' % rel); continue
        exp, _ = edit(inp, mis)
        if exp != out: bad.append('V1 %s: the overlay scene is not input + the edits of MISSIONS' % rel)
        vs = shown(out)
        names = {v[0] for v in vs}
        for n in mis['unhide'] + [a[0] for a in mis['add']] + ([mis['convoy']['name']] if mis['convoy'] else []):
            if n not in names: bad.append('V4 %s: "%s" is not shown' % (rel, n))
        stat = [v for v in vs if v[1] == 'LandFort']
        if len(stat) - sum(1 for v in shown(inp) if v[1] == 'LandFort') > MAX_STATIC: bad.append('V4 %s: %d new static vehicles (max %d)' % (rel, len(stat), MAX_STATIC))
        for name, kind, cls, b, x, z in vs:
            if name not in mis['unhide'] and not name.startswith('VJ '): continue
            if re.search(r'^\s*Party = E Party : (?!Neutral)', b, re.M): bad.append('V4 %s: "%s" has a Party (must be neutral scenery)' % (rel, name))
            if 'Hidden = B true' in b: bad.append('V4 %s: "%s" is hidden' % (rel, name))
            for c in cls:
                if c not in TEMPLATE: bad.append('V2 %s: "%s" class %s is not one of the upgraded Japanese vehicles' % (rel, name, c))
                if c not in en['LandFortClasses' if kind == 'LandFort' else 'LandVehicleClasses']: bad.append('V2 %s: "%s" class %s is no enum' % (rel, name, c))
            if kind == 'LandFort':
                tm = re.search(r'template "Landforts\\Vehicles\\([^"]*)"', b)
                if not tm or not cls or TEMPLATE.get(cls[0]) != tm.group(1): bad.append('V2 %s: "%s" template does not match its class' % (rel, name))
            elif len(cls) > MAX_CONVOY: bad.append('V4 %s: convoy "%s" has %d types' % (rel, name, len(cls)))
        if terrain and mis['unhide']:                                    # designer places: on land and flat (a LandFort stands upright: on a slope a wheel floats)
            S = Site(inp, rel)
            for name, kind, cls, b, x, z in vs:
                if name not in mis['unhide']: continue
                wx, wz = x + S.T[0], z + S.T[2]; h = S.W.height([wx, wx + 7, wx - 7, wx, wx], [wz, wz, wz, wz + 7, wz - 7])
                if h.min() < 0.6 or h.max() - h.min() > 1.6: bad.append('V3 %s: "%s" stands on a slope or in the sea (%.1f..%.1f m)' % (rel, name, h.min(), h.max()))
        if terrain and (mis['add'] or mis['convoy']):
            S = Site(inp, rel); own = []
            for name, cls, x, y, z, hd in mis['add']:
                wx, wz = x + S.T[0], z + S.T[2]
                if not S.spot_ok(wx, wz, cls == 'Jap_amphibtank', own): bad.append('V3 %s: "%s" at %.0f %.0f breaks the placement rules' % (rel, name, x, z))
                own.append((wx, wz))
            for name, kind, cls, b, x, z in vs:                         # a moved / planted entity: compare with the table
                row = [a for a in mis['add'] if a[0] == name]
                if row and (abs(row[0][2] - x) > 0.05 or abs(row[0][4] - z) > 0.05): bad.append('V3 %s: "%s" stands at %.0f %.0f, not at its planned place' % (rel, name, x, z))
                if row and not S.spot_ok(x + S.T[0], z + S.T[2], row[0][1] == 'Jap_amphibtank', [p for p in own if math.hypot(p[0] - x - S.T[0], p[1] - z - S.T[2]) > 1]):
                    bad.append('V3 %s: "%s" at %.0f %.0f breaks the placement rules' % (rel, name, x, z))
            cv = mis['convoy']
            if cv:
                p = cv['points']
                if not S.path_ok(p[0][0] + S.T[0], p[0][2] + S.T[2], p[-1][0] + S.T[0], p[-1][2] + S.T[2], own): bad.append('V3 %s: the convoy run leaves the land or crosses something' % rel)
        lua = o['lua'].get(rel, '')
        for n in names:
            if (n in mis['unhide'] or n.startswith('VJ ')) and re.search(r'"%s"' % re.escape(n), lua): bad.append('V5 %s: the mission Lua names "%s"' % (rel, n))
    rows = {l.split('\t')[0].lower(): l.split('\t') for l in o['files.tsv'][1:]}
    for rel in o['missions']:
        f = rows.get(rel.lower())
        if not f or LAYER not in f[1].split('+'): bad.append('V6 files.tsv: %s not listed for %s' % (rel, LAYER))
        elif f[2] == 'True' and not find(f[0], (BEFORE,)) and not find(f[0], (GAME,)): bad.append('V6 before\\%s missing' % f[0])
    return bad


def _first(o, key='add'):
    for rel, m in o['missions'].items():
        if m[key]: return rel, m
def _hidden_back(o):
    rel = 'universe/scenes/missions/COTP-USN/PRCPUS/prcp_13_iwojima.scn'; t = o['scenes'][rel]; sp = entity_span(t, 'Japanese Truck 12')
    o['scenes'][rel] = t[:sp[0]] + t[sp[0]:sp[1]].replace('properties (Common, LandFort)  {\r\n', 'properties (Common, LandFort)  {\r\n      Hidden = B true ;\r\n', 1) + t[sp[1]:]
def _party_back(o):
    rel, m = _first(o); t = o['scenes'][rel]; sp = entity_span(t, m['add'][0][0])
    o['scenes'][rel] = t[:sp[0]] + t[sp[0]:sp[1]].replace('Race = E Races : Japan  ;', 'Party = E Party : Japanese  ;\r\n      Race = E Races : Japan  ;', 1) + t[sp[1]:]
def _move(o, dx, dz):
    rel, m = _first(o); a = list(m['add'][0]); a[2] += dx; a[4] += dz
    o['missions'][rel] = dict(m, add=[tuple(a)] + m['add'][1:]); o['scenes'][rel] = edit(o['input'][rel], o['missions'][rel])[0]
def _in_sea(o):
    rel, m = _first(o); S = Site(o['input'][rel], rel); a = m['add'][0]
    for r in range(100, 3000, 50):
        if S.W.height([a[2] + S.T[0] + r], [a[4] + S.T[2]])[0] < -1: _move(o, r, 0); return
def _on_runway(o):
    rel, m = _first(o); S = Site(o['input'][rel], rel)
    if S.runway: x, z, fx, fz = S.runway[0]; a = m['add'][0]; _move(o, x - S.T[0] - a[2], z - S.T[2] - a[4])
def _bad_class(o):
    rel, m = _first(o); o['scenes'][rel] = o['scenes'][rel].replace('LandFortClasses : Jap_truck', 'LandFortClasses : Jap_tank', 1)
def _extra(o):
    rel, m = _first(o); o['scenes'][rel] = o['scenes'][rel].replace('Hidden = B true ;\r\n', '', 1)
def _lua_ref(o):
    rel, m = _first(o); o['lua'][rel] = o['lua'].get(rel, '') + '\nGenerateObject("%s")\n' % m['add'][0][0]
def _slope(o):
    rel = 'universe/scenes/missions/COTP-USN/PRCPUS/prcp_13_iwojima.scn'; m = o['missions'][rel]
    o['missions'][rel] = dict(m, unhide=[n if n != 'Japanese AA truck 04' else 'Japanese AA truck 03' for n in m['unhide']])
    o['scenes'][rel] = edit(o['input'][rel], o['missions'][rel])[0]
def _unlisted(o): o['files.tsv'] = [l.replace('+' + LAYER, '').replace('\t' + LAYER + '\t', '\tworld\t') for l in o['files.tsv']]
PLANTS = {'hidden_back': _hidden_back, 'party_back': _party_back, 'in_sea': _in_sea, 'on_runway': _on_runway, 'bad_class': _bad_class,
          'extra_edit': _extra, 'lua_ref': _lua_ref, 'on_slope': _slope, 'not_listed': _unlisted}


def run_checks(plant):
    base = load(); bad = checks(base)
    for b in bad: print('FAIL', b)
    if bad: return 1
    n = sum(len(m['unhide']) + len(m['add']) + (len(m['convoy']['classes']) if m['convoy'] else 0) for m in MISSIONS.values())
    print('layer 37 vehjp checks: V1 = input + edits, V2 classes / templates / enums, V3 placement (wlib), V4 neutral + shown + counts, V5 no Lua names them, '
          'V6 files.tsv / before: PASS (%d scenes, %d vehicles)' % (len(MISSIONS), n))
    if plant:
        missed = []
        for nm, f in PLANTS.items():
            o = {k: (dict(v) if isinstance(v, dict) else list(v) if isinstance(v, list) else v) for k, v in base.items()}
            o['missions'] = {k: dict(v) for k, v in base['missions'].items()}
            f(o)
            if not checks(o, terrain=nm in ('in_sea', 'on_runway', 'on_slope')): missed.append(nm)
        print('layer 37 plants: %d of %d caught%s' % (len(PLANTS) - len(missed), len(PLANTS), (' MISSED ' + ', '.join(missed)) if missed else ''))
        if missed: return 1
    return 0


def tail(rel):
    """VEH_POS (world x, y, z, forward x, z) of every vehicle the layer shows in the scene; the convoy as its path start + end"""
    t = rd(os.path.join(OUT, rel) if os.path.exists(os.path.join(OUT, rel)) else find(rel)); S = Site(t, rel); mis = MISSIONS[rel]; out = []
    for name, kind, cls, b, x, z in shown(t):
        if kind != 'LandFort' or not (name in mis['unhide'] or name.startswith('VJ ')): continue
        f = [float(v) for v in re.search(r'localframe ([^;]*);', b).group(1).split()]
        wx, wz = x + S.T[0], z + S.T[2]; wy = float(S.W.height([wx], [wz])[0])
        out.append('{ "%s %s", %.1f, %.1f, %.1f, %.4f, %.4f }' % (LABEL[cls[0]], name, wx, wy, wz, f[0], f[2]))
    cv = mis['convoy']
    if cv:                                                           # first (the convoy drives once, 300 m at 4 m/s): followed by the camera, two entries
        (x0, y0, z0), (x1, y1, z1) = cv['points'][0], cv['points'][-1]; L = math.hypot(x1 - x0, z1 - z0)
        wx, wz = x0 + S.T[0], z0 + S.T[2]
        out = ['{ "Ho-Ki convoy %s (moving, %d)", %.1f, %.1f, %.1f, %.4f, %.4f, %.1f, %.1f }' % (cv['name'], k, wx, float(S.W.height([wx], [wz])[0]), wz,
               (x1 - x0) / L, (z1 - z0) / L, cv['speed'], L) for k in (1, 2)] + out
    return 'VEH_POS = {\n  ' + ',\n  '.join(out) + ' }\n'


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['plan']:
        if '--write' in a: write_planned([s for s in ('tarawa', 'guadalcanal', 'wake') if s in a or len(a) == 2]); sys.exit(0)
        import pprint; pprint.pprint(plan(a[1]), width=150); sys.exit(0)
    if a[:1] == ['tail']: sys.stdout.write(tail(a[1])); sys.exit(0)
    if '--revert' in a: revert(); sys.exit(0)
    if '--check' not in a: apply()
    sys.exit(run_checks('--plant' in a))
