# hud_group_dots.py - check: the weapon-group dots of the HUD (the icons around the crosshair) of every ship = the real guns of the group.
# What the exe does (0x547A20 HudWeaponGroup_LayoutSightsForKind, read from the code; owner photos 20/12 burke_gun_two_dots / burke_torpedo_three_dots,
# 23/12 iboat_6dots):
#   it draws ONE icon for EVERY gun of the matching kind of every unit of the screen (there is no "state dot" of the group, no ammunition count). The kind
#   comes from the device Function, only for Single_Turning_Gun devices (IsKindOf 36):
#     group 2 (AA)        kind 5: FLAK, LIGHTARTILLERYFLAK            group 3 (guns)    kind 2: LIGHT/MEDIUM/HEAVYARTILLERY, LIGHTARTILLERYFLAK
#     group 4 (torpedoes) kind 7: TORPEDO                             group 5 (depth)   kind 9: DEPTHCHARGELAUNCHER
#   An icon sits on the UPPER arc when its platform is MainPlatform ([platform+0x0E]: the Lua platform reader own/generated_script/h960230_01.cpp reads
#   PilotFires +0C, UseBayDoor +0D, MainPlatform +0E), on the LOWER arc otherwise. Its picture is the gun's state (dead, broken, cannot aim, turning,
#   ready, reloading = interface/gui_cross_gunstate.lua GunState_Icon states).
# Two kinds of devices of the mod sit in a stock group by their Function although they are no gun of it:
#   - the missile launchers (Harpoon = TORPEDO, Tomahawk = LIGHTARTILLERY, SM-2 = FLAK): the missile code and the AI find them there, the player fires
#     them from the missile groups 6 / 7. The Burke showed 2 gun icons for 1 gun and 3 torpedo icons for 2 tubes (HUD-DOTS 20/12).
#   - the script parts (GUNDOTS 23/12): copies of device 698 with its Function LIGHTARTILLERY: the torpedo tube doors of SUBDOORS (29/11) and the missile
#     hatches, Single_Turning_Guns so that GunForceFireWithAngle can swing them, and the Iowa 1984 launcher decorations. The Type B I-111 (VC 93) showed
#     its one 14 cm gun on the upper arc and its 6 bow tube doors (platforms 30..35, devices 730..735) on the lower arc; the Gato 1 + 10.
# Root fix, in the C++: weapon_groups.h leavesStockGroups(gun) = missile launcher (missileGroupOf != 0), script part (DeviceClass Name in kScriptParts) or CIWS (isAutomaticGun);
# gunMatches (Unit_HasWeaponGroup), missileAccepts (the aim message 954210) and both bodies of 0x547A20 (the weapon module weapon_more4.h, the one that
# runs; the generated twin own/lanec_scene/xscene428d30_01.cpp, the one the fault-sim judge compares) ask it, so an icon is drawn exactly for the guns the
# group owns, and the player's crosshair / trigger no longer reach a door.
# This check:
#   (1) source: every body, the helper and its rule hold the exclusion;
#   (2) data (game + optional overlay): per ship and HUD group the upper/lower icons as the exe drew them and as the C++ does; FAILS on
#       M1 a launcher of a missile class weapon_groups.h does not list            S1 a device firing the scripts' harmless bullet that is neither a script
#       part nor a known script weapon (a new copy of 698: decide)             S2 a SmartTubeDoor slot (smartweapons.lua) whose device is no script part
#       S3 a tube door on a platform SmartTubeDoor does not move (a device id taken over: SUBDOORS gave the free ids 700..769 to the doors; the KK Ishikari
#          VC 274 names 709 on AA platforms 30..33, but inside a --[[ ]] comment: Lua long comments are dropped before parsing)
#       A1 an AA / machine-gun weapon in the artillery group                    P1 two platforms of one group on the same slot of the model (needs models/)
#       H1 a submarine whose gun icons differ from its historical deck guns (SUB_GUNS)   and the owner-photo anchors (ANCHORS).
#   python -B tools/checks/hud_group_dots.py [game dir] [--overlay DIR] [--slots] [-v]   exit 0 = ok, 1 = findings, 2 = INFRA (no game data)
#     --slots: P1 on the models too (about 1 min: 283 models; off in the build's check pool, the selftest plants it either way)
#   python -B tools/checks/hud_group_dots.py --selftest    plants: every exclusion removed in turn -> FAIL; each data rule on a synthetic ship -> FAIL
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
SRC = {'live': 'src/game/weapons/weapon/src/weapon_more4.h', 'twin': 'src/x64/clean/own/lanec_scene/xscene428d30_01.cpp',
       'groups_h': 'src/x64/clean/own/weapons/parts/weapon_groups.h', 'groups_cpp': 'src/x64/clean/own/weapons/parts/weapon_groups.cpp'}
GAMES = [os.path.join(R, 'out', 'game'), r'C:\BSP\BSP_Source\out\game']
HUD = {'AA': {'FLAK', 'LIGHTARTILLERYFLAK'}, 'gun': {'LIGHTARTILLERY', 'MEDIUMARTILLERY', 'HEAVYARTILLERY', 'LIGHTARTILLERYFLAK'},
       'torpedo': {'TORPEDO'}, 'depthcharge': {'DEPTHCHARGELAUNCHER'}}        # exe 0x547A20 kinds 5 / 2 / 7 / 9 (5459E0, 5459B0, Function 7, Function 9)
GROUP_FUNCTIONS = set().union(*HUD.values()) | {'AAMACHINEGUN', 'DEPTHCHARGE'}    # any Function that puts a gun in a player group (954210 / 9542B0)
ARTILLERY_ONLY = {'LIGHTARTILLERY', 'MEDIUMARTILLERY', 'HEAVYARTILLERY'}       # the gun group without the dual-purpose LIGHTARTILLERYFLAK
PILOTED_BOMBS = {156, 370}                                                    # Ohka, Funryu: DummyKamikazePlanes that stay bombs (weapon_groups.h), carried by BOMBPLATFORM devices
SCRIPT_WEAPONS = {'Cruise missiles', 'Decoys'}                                # devices 696 / 697: harmless bullet, but a click of their group fires them by script: they stay
MOVED_PARTS = {'Torpedo door', 'Missile hatch'}                               # script parts a script swings; the other names of kScriptParts are static decorations
TUBE_DOORS = {'Torpedo door'}                                                 # swung by SmartTubeDoor only (a missile hatch: by the SmartSub launch, the old Typhoon of B20.7)
# (vehicle, group): ((C++ up, low), (exe up, low)) = owner photos (20/12 Burke 969 / Kirov 978, 23/12 Type B I-111)
ANCHORS = {(969, 'gun'): ((1, 0), (1, 1)), (969, 'torpedo'): ((2, 0), (2, 1)), (978, 'gun'): ((2, 0), (2, 1)), (93, 'gun'): ((1, 0), (1, 6))}
# H1: gun icons (upper + lower) of every submarine class = its deck guns (a twin mount = one icon). Sources: Conway's All the World's Fighting Ships 1922-46,
# Jentschura / Jung / Mickel (IJN), Friedman (US submarines), Roessler (U-boat). The missile boats' one icon is device 696, their script weapon of the gun group.
SUB_GUNS = {4: (0, 'Kaiten: none'), 8: (1, 'I-400: one 14 cm/40 11th Year Type'), 30: (1, 'Gato: one 3"/50, later 4"/50 or 5"/25'), 31: (1, 'Cachalot: one 3"/50'),
            41: (1, 'US fleet boat: one deck gun'), 81: (1, 'Type B kaiten carrier: one 14 cm/40'), 83: (0, 'Type A midget: none'), 91: (1, 'IJN boat: one 14 cm/40'),
            93: (1, 'Type B1 (I-15 class): one 14 cm/40'), 193: (1, 'Type VII: one 8.8 cm SK C/35'), 260: (1, 'IJN boat: one deck gun'), 345: (1, 'US fleet boat: one deck gun'),
            814: (1, 'Type B without seaplane: one 14 cm/40'), 841: (1, 'Surcouf: one twin 203 mm/50 turret'), 885: (0, 'Type XXI: no deck gun'),
            974: (1, 'Typhoon: no gun; the cruise-missile gun 696'), 986: (1, 'Akula: no gun; the cruise-missile gun 696'), 987: (1, 'Kilo: no gun; the cruise-missile gun 696'),
            996: (0, 'decoy: none')}

def read(p): return open(p, encoding='latin-1').read()
def nolong(t): return re.sub(r'--\[(=*)\[.*?\]\1\]', '', t, flags=re.S)        # Lua --[[ ]] comments (a platform / device switched off)
def nocomment(t): return re.sub(r'//[^\n]*', '', t)

def tables(text):
    return {int(m.group(1)): m.group(0) for m in re.finditer(r'^ArcadeTable\[(\d+)\] =[^\n]*\n\{.*?^\}', text, re.S | re.M)}

def field(block, key):
    m = re.search(r'\n\t\["%s"\] = "?([^",\n]*?)"?,?\s*\n' % key, block); return m.group(1) if m else ''

def devices(texts):
    """{id: {'Type', 'Function', 'Name', 'bullets': [ids]}} from deviceclasses.lua and the files done after it (copy(ArcadeTable[m]) rows, .Name / .Function)"""
    dev = {}
    for text in texts:
        for n, b in tables(text).items():
            dev[n] = {'Type': field(b, 'Type'), 'Function': field(b, 'Function'), 'Name': field(b, 'Name'), 'bullets': [int(x) for x in re.findall(r'\["Bullet"\] = (\d+),', b)]}
        for m in re.finditer(r'^\s*ArcadeTable\[(\d+)\] = copy\(ArcadeTable\[(\d+)\]\)', text, re.M):
            if int(m.group(2)) in dev: dev[int(m.group(1))] = dict(dev[int(m.group(2))])
        for m in re.finditer(r'^\s*ArcadeTable\[(\d+)\]\.(Name|Function|Type) = "([^"]*)"', text, re.M):
            if int(m.group(1)) in dev: dev[int(m.group(1))][m.group(2)] = m.group(3)
    return dev

def bullets(text):
    out = {}
    for n, b in tables(text).items():
        k = re.search(r'\["KamikazePlaneClass"\] = (\d+)', b)
        dmax, dmin = re.search(r'\n\t\["DamageMax"\] = ([\d.]+)', b), re.search(r'\n\t\["DamageMin"\] = ([\d.]+)', b)
        out[n] = {'Type': field(b, 'Type'), 'missile': int(k.group(1)) if k and '"DummyKamikazePlane"' in b else None,
                  'harmless': bool(dmax and dmin and float(dmax.group(1)) == 0 and float(dmin.group(1)) == 0)}
    return out

def vehicles(text):
    """[(vid, name, type, model, [(platform, main, [device ids])])]"""
    out = []
    for m in re.finditer(r'^VehicleClass\[(\d+)\][^\n]*\n', text, re.M):
        s = m.start(); e = text.find('\nVehicleClass[', s + 10); blk = text[s:e if e > 0 else len(text)]
        c = re.search(r'\["Comment"\] = "([^"]*)"', blk); t = re.search(r'\n\t\["Type"\] = "(\w+)"', blk); mo = re.search(r'"(models/[^"]+\.mmod)"', blk, re.I)
        plats = []
        for p in re.finditer(r'\t\t\[(\d+)\] =[^\n]*\n\t\t\{\s*\n((?:(?!\n\t\t\}).)*?)\n\t\t\}', blk, re.S):
            g = re.search(r'\["Gun"\] =\s*\{([^}]*)\}', p.group(2))
            if g: plats.append((int(p.group(1)), bool(re.search(r'\["MainPlatform"\]\s*=\s*true', p.group(2))), [int(x) for x in re.findall(r'\[\d+\]\s*=\s*(\d+)', g.group(1))]))
        out.append((int(m.group(1)), c.group(1) if c else '', t.group(1) if t else '', mo.group(1) if mo else None, plats))
    return out

def tube_doors(smart_text):
    """smartweapons.lua SmartTubeDoor: {vehicle: set of platforms the script swings}"""
    m = re.search(r'^SmartTubeDoor = \{(.*?)^\}', smart_text, re.S | re.M)
    if not m: return None
    return {int(v): set(range(int(f), int(f) + int(n))) for v, f, n in re.findall(r'\[(\d+)\] = \{ \["first"\] = (\d+), \["count"\] = (\d+)', m.group(1))}

def listed(groups_h):
    """the missile classes weapon_groups.h puts in group 6 / 7 (missileGroupOfClass)"""
    out = set()
    for name in ('kAntiShipMissiles', 'kSamMissiles'):
        m = re.search(name + r'\[\]\s*=\s*\{([^}]*)\}', groups_h)
        if not m: return None
        out |= {int(x) for x in re.findall(r'\d+', m.group(1))}
    return out

def script_parts(groups_h):
    m = re.search(r'kScriptParts\[\]\s*=\s*\{([^}]*)\}', nocomment(groups_h)); return set(re.findall(r'"([^"]*)"', m.group(1))) if m else None

def model(dev, bul, vcs, lst, parts, doors, slots=None):
    """-> (findings, rows): rows = [(vid, name, {group: (exe_up, exe_low, cpp_up, cpp_low)}, notes)] for every vehicle with an excluded gun or a finding.
    slots: {model path: {platform: (x, y, z)}} or None (P1 skipped)"""
    bad, rows = [], []
    used = {}
    for vid, name, vtype, mpath, plats in vcs:
        for pl, _, ds in plats:
            for d in ds: used.setdefault(d, set()).add(vid)
    for d in sorted(used):                                                                    # S1: every copy of the scripts' harmless gun is decided
        x = dev.get(d)
        if not x or x['Function'] not in GROUP_FUNCTIONS: continue
        if any(bul.get(b, {}).get('harmless') for b in x['bullets'][:1]) and x['Name'] not in parts and x['Name'] not in SCRIPT_WEAPONS:
            bad.append('S1 device %d "%s" (%s, units %s) fires the scripts\' harmless bullet but is neither a script part (weapon_groups.h kScriptParts) nor a known '
                       'script weapon (%s): it counts as a gun of its group - add its name to one of the two' % (d, x['Name'], x['Function'], sorted(used[d])[:6], sorted(SCRIPT_WEAPONS)))
    for vid, name, vtype, mpath, plats in vcs:
        cnt = {g: [0, 0, 0, 0] for g in HUD}; excl = False; where = {g: {} for g in HUD}
        byplat = {pl: ds for pl, _, ds in plats}
        for pl in sorted(doors.get(vid, ())):                                                 # S2
            ds = byplat.get(pl)
            if not ds or not any(dev.get(d, {}).get('Name') in parts for d in ds):
                bad.append('S2 VC %d (%s): SmartTubeDoor swings platform %d, whose device %s is no script part: %s' % (vid, name, pl, ds, 'the script turns a real gun' if ds else 'missing'))
        for pl, main, ds in plats:
            arc = 0 if main else 1
            for d in ds:
                x = dev.get(d)
                if not x: continue
                if x['Name'] in TUBE_DOORS and x['Name'] in parts and pl not in doors.get(vid, ()):                   # S3
                    bad.append('S3 VC %d (%s) platform %d: device %d is a %s (%s) but no script moves that platform (SmartTubeDoor): a device id taken over?' % (vid, name, pl, d, x['Name'], x['Function']))
                b = bul.get(x['bullets'][0], {}) if x['bullets'] else {}
                if x['Function'] in ARTILLERY_ONLY and (re.match(r'AA\b', x['Name'] + ' ') or (b.get('Type') == 'Bullet' and not b.get('harmless'))):   # A1
                    bad.append('A1 VC %d (%s) platform %d: device %d "%s" is an AA / machine-gun weapon (bullet type %s) with Function %s: it is in the artillery group' % (vid, name, pl, d, x['Name'], b.get('Type'), x['Function']))
                if x['Type'] != 'Single_Turning_Gun': continue
                for grp, fns in HUD.items():
                    if x['Function'] not in fns: continue
                    cnt[grp][arc] += 1                                                        # the exe: one icon per gun
                    msl = b.get('missile')
                    if msl is not None:
                        if msl in lst: excl = True; continue                                  # C++: a gun of group 6 / 7
                        if msl not in PILOTED_BOMBS:                                          # a bomb stays in its stock group (the exe and Unit_HasWeaponGroup agree)
                            bad.append('M1 VC %d (%s) platform %d: device %d (%s) fires missile plane %s (bullet %d), which weapon_groups.h does not list: counted in the %s group' % (vid, name, pl, d, x['Function'], msl, x['bullets'][0], grp))
                    if x['Name'] in parts: excl = True; continue                              # C++: a script part
                    cnt[grp][2 + arc] += 1
                    where[grp].setdefault(pl, d)
        if slots is not None and mpath:                                                       # P1: one slot of the model, one gun of a group
            pos = slots.get(mpath.lower())
            for grp, pls in where.items():
                seen = {}
                for pl in sorted(pls):
                    p = pos.get(pl) if pos else None
                    if p is None: continue
                    key = tuple(round(c / 0.1) for c in p)
                    if key in seen: bad.append('P1 VC %d (%s) %s group: platforms %d and %d sit on the same slot of %s (%s): one gun drawn twice' % (vid, name, grp, seen[key], pl, mpath, tuple(round(c, 2) for c in p)))
                    else: seen[key] = pl
        if vtype == 'Submarine' and vid in SUB_GUNS:                                          # H1
            want, why = SUB_GUNS[vid]; got = cnt['gun'][2] + cnt['gun'][3]
            if got != want: bad.append('H1 VC %d (%s): %d gun icon(s), history %d (%s)' % (vid, name, got, want, why))
        if excl or any((v[0], v[1]) != (v[2], v[3]) for v in cnt.values()): rows.append((vid, name, {g: tuple(v) for g, v in cnt.items()}))
        for grp in HUD:
            a = ANCHORS.get((vid, grp))
            v = cnt[grp]
            if a and ((v[2], v[3]) != a[0] or (v[0], v[1]) != a[1]): bad.append('VC %d %s group: icons exe %s C++ %s, owner photos say exe %s C++ %s' % (vid, grp, (v[0], v[1]), (v[2], v[3]), a[1], a[0]))
    return bad, rows

def body(text, start_re, end_re):
    m = re.search(start_re, text)
    if not m: return None
    n = re.search(end_re, text[m.end():])
    return text[m.start():m.end() + (n.start() if n else len(text))]

def source_findings(t):
    """t: the four source texts; every C++ body of 0x547A20 must skip a missile launcher / script part before the icon is made, through the one helper"""
    bad = []
    live = body(nocomment(t['live']), r'inline void hud_layout_sights_t\(', r'hud_layout_sights_for_kind_547a20')
    if live is None: bad.append('weapon_more4.h: hud_layout_sights_t (the 0x547A20 body that runs in the game) not found; renamed? update this check')
    elif not re.search(r'leavesStockGroups\(gun\)\s*\)\s*continue;', live) or live.find('leavesStockGroups') > live.find('hud_ptrarray_push(e, E4'):
        bad.append('weapon_more4.h hud_layout_sights_t (runs in the game): no "leavesStockGroups(gun)) continue" before the icon is made: a missile launcher / door gets an icon')
    twin = body(nocomment(t['twin']), r'void HudWeaponGroup_LayoutSightsForKind\(', r'\n// 548300')
    if twin is None: bad.append('xscene428d30_01.cpp: HudWeaponGroup_LayoutSightsForKind (the twin the judge compares) not found; renamed? update this check')
    elif 'leavesStockGroups(addressOf(gun_48))' not in twin or twin.find('leavesStockGroups') > twin.find('GuiWidget_CloneSubtree(self->guiWidget_FC'):
        bad.append('xscene428d30_01.cpp HudWeaponGroup_LayoutSightsForKind (twin row, judge): no leavesStockGroups(addressOf(gun_48)) before the icon is made')
    gh = nocomment(t['groups_h'])
    if not re.search(r'bool leavesStockGroups\(u32 gun\);', gh): bad.append('weapon_groups.h: leavesStockGroups(u32 gun) is not declared')
    if not re.search(r'bool leavesStockGroups\(u32 gun\)\s*\{\s*return leavesStockGroups\(weapons::groups::memory, gun\);\s*\}', nocomment(t['groups_cpp'])):
        bad.append('weapon_groups.cpp: leavesStockGroups(u32) is not the template rule of weapon_groups.h (the rule of Unit_HasWeaponGroup / missileAccepts)')
    if not re.search(r'inline bool leavesStockGroups\(E& e, u32 gun\)\s*\{\s*return missileGroupOf\(e, gun\) != 0 \|\| isScriptPart\(e, gun\) \|\| isAutomaticGun\(e, gun\);\s*\}', gh):
        bad.append('weapon_groups.h leavesStockGroups: not "missileGroupOf != 0 || isScriptPart || isAutomaticGun": missile launchers, script parts or CIWS come back into the stock groups')
    ag = body(gh, r'inline bool isAutomaticGun\(', r'\n\}')
    if ag is None or 'aafire::isCiwsName(name)' not in ag or 'aafire::settings().ciws' not in ag:
        bad.append('weapon_groups.h isAutomaticGun: a CIWS is not told by the rule of gunners.h (isCiwsName under [aa] ciws): it would turn with the mouse of the player')
    sp = body(gh, r'inline bool isScriptPart\(', r'\n\}')
    if sp is None or 'at::deviceName' not in sp or 'kScriptParts' not in sp: bad.append('weapon_groups.h isScriptPart: does not compare the DeviceClass Name (+54h) with kScriptParts')
    if not (script_parts(t['groups_h']) or set()) >= MOVED_PARTS: bad.append('weapon_groups.h kScriptParts lacks %s' % sorted(MOVED_PARTS - (script_parts(t['groups_h']) or set())))
    gm = body(gh, r'inline bool gunMatches\(', r'\ntemplate <class E> inline bool deeperThan3m')
    if gm is None or gm.count('!leavesStockGroups(e, gun)') < 3:
        bad.append('weapon_groups.h gunMatches: the stock groups no longer drop guns of group 6 / 7 and script parts (!leavesStockGroups): the HUD icons would no longer match the guns the group owns')
    ma = body(gh, r'inline int missileAccepts\(', r'\n\}')
    if ma is None or 'leavesStockGroups(e, gun)' not in ma: bad.append('weapon_groups.h missileAccepts (954210): a script part must refuse the stock aim message too')
    return bad

def find_game(arg):
    for g in ([arg] if arg else GAMES):
        if g and os.path.isfile(os.path.join(g, 'scripts', 'datatables', 'autoload', 'vehicleclasses.lua')): return g
    return None

def sources(): return {k: read(os.path.join(R, v)) for k, v in SRC.items()}

def model_slots(game, overlay, vcs, verbose=False):
    """{model path (lower): {platform: (x, y, z)}} of the models of units with two or more guns in a group; None = no reader (numpy / mmodio)"""
    try:
        sys.path.insert(0, os.path.join(R, 'tools', 'mod', 'validate')); import mmodio
    except Exception as e:
        return None
    out = {}
    for vid, name, vtype, mpath, plats in vcs:
        if not mpath or mpath.lower() in out or sum(len(ds) for _, _, ds in plats) < 2: continue
        p = next((os.path.join(b, mpath) for b in (overlay, game) if b and os.path.isfile(os.path.join(b, mpath))), None)
        if p is None: out[mpath.lower()] = {}; continue
        try:
            out[mpath.lower()] = {a['num']: tuple(float(c) for c in a['pts'][0]) for a in mmodio.Model(p).aux() if a['kind'] == 'slot'}
        except Exception as e:
            if verbose: print('  slots of %s: %s' % (mpath, e))
            out[mpath.lower()] = {}
    return out

def load(game, overlay=None):
    def pick(rel):
        for b in (overlay, game):
            if b and os.path.isfile(os.path.join(b, rel)): return os.path.join(b, rel)
        return None
    dt = 'scripts/datatables/'
    texts = [nolong(read(p)) for p in (pick(dt + 'classtables/arcade/deviceclasses.lua'), pick(dt + 'classtables/zz_iowa_abl_devices.lua')) if p]
    smart = pick('scripts/global/smartweapons.lua')
    return devices(texts), bullets(read(pick(dt + 'classtables/arcade/bulletclasses.lua'))), vehicles(nolong(read(pick(dt + 'autoload/vehicleclasses.lua')))), \
        (tube_doors(read(smart)) if smart else None)

def run(game=None, overlay=None, use_slots=False, verbose=False):
    """-> (findings, notes): the source part and the data part (needs game data). Used by tools/mod/burke_dots/install_burke_dots.py (status)"""
    t = sources()
    bad, notes = source_findings(t), []
    lst, parts = listed(t['groups_h']), script_parts(t['groups_h'])
    if lst is None or parts is None: return bad + ['weapon_groups.h: kAntiShipMissiles / kSamMissiles / kScriptParts not found'], notes
    g = find_game(game)
    if not g: return bad, ['INFRA: no game data (scripts/datatables/autoload/vehicleclasses.lua) under %s: the data part did not run' % (game or GAMES)]
    dev, bul, vcs, doors = load(g, overlay)
    if doors is None: return bad + ['smartweapons.lua: no SmartTubeDoor table (S2 / S3 cannot run)'], notes
    slots = model_slots(g, overlay, vcs, verbose) if use_slots else None
    b2, rows = model(dev, bul, vcs, lst, parts, doors, slots)
    bad += b2
    notes.append('data: %s%s; %d units, %d devices; missile classes of groups 6 / 7: %s; script parts: %s; P1 slots: %s' % (
        g, ' + overlay ' + overlay if overlay else '', len(vcs), len(dev), sorted(lst), sorted(parts), 'off' if slots is None else '%d models' % len(slots)))
    notes.append('icons per group as upper/lower arc, exe -> C++ (the C++ skips missile launchers and script parts; "=" = no change):')
    for vid, name, gr in rows:
        notes.append('  VC %4d %-30s %s' % (vid, name[:30], '  '.join('%s %d/%d%s' % (grp, v[2], v[3], '=' if (v[0], v[1]) == (v[2], v[3]) else ' (was %d/%d)' % (v[0], v[1])) for grp, v in gr.items() if any(v))))
    changed = sum(1 for _, _, gr in rows if any((v[0], v[1]) != (v[2], v[3]) for v in gr.values()))
    notes.append('units whose icons change: %d (missile launchers of the mod: devices 676..769; script parts: copies of 698). The stock Ohka / Funryu '
                 'devices (143, 531) are BOMBPLATFORM = no HUD kind' % changed)
    return bad, notes

# ---- selftest: a synthetic world
DEV = 'ArcadeTable[%d] = -- t\n{\n\t["Bullet"] = { [1] = { ["Bullet"] = %d, }, },\n\t["Function"] = "%s",\n\t["Name"] = "%s",\n\t["Type"] = "%s",\n}\n'
def synthetic(klass, door_name='Torpedo door', door_vc=1, door_first=30, aa_function='AAMACHINEGUN', main_slot=(0.0, 3.0, 30.0)):
    """ship 1: a 5in gun (MainPlatform), two tubes (MainPlatform), a launcher (TORPEDO; bullet 500 = missile plane `klass`; no MainPlatform), an AA mount,
    two tube doors (platforms 30 / 31; SmartTubeDoor: ship door_vc, platforms door_first..+1), a 4in gun (40, MainPlatform), a 'Cruise missiles' gun (41);
    slots: platform 1 at main_slot, 40 at (0, 3, 10)"""
    dev = (DEV % (1, 10, 'LIGHTARTILLERYFLAK', '5in', 'Single_Turning_Gun') + DEV % (2, 11, 'TORPEDO', 'tube', 'Single_Turning_Gun') + DEV % (3, 500, 'TORPEDO', 'launcher', 'Single_Turning_Gun')
           + DEV % (4, 12, aa_function, 'AA 25mm', 'Rapid_Turning_Gun' if aa_function == 'AAMACHINEGUN' else 'Single_Turning_Gun')
           + DEV % (5, 197, 'LIGHTARTILLERY', door_name, 'Single_Turning_Gun') + DEV % (6, 197, 'LIGHTARTILLERY', 'Cruise missiles', 'Single_Turning_Gun')
           + DEV % (7, 10, 'LIGHTARTILLERY', '4in', 'Single_Turning_Gun'))
    bul = ('ArcadeTable[10] = -- g\n{\n\t["Type"] = "Artillery",\n}\nArcadeTable[11] = -- t\n{\n\t["Type"] = "Torpedo",\n}\n'
           'ArcadeTable[12] = -- b\n{\n\t["DamageMax"] = 20,\n\t["DamageMin"] = 10,\n\t["Type"] = "Bullet",\n}\n'
           'ArcadeTable[197] = -- harmless\n{\n\t["DamageMax"] = 0,\n\t["DamageMin"] = 0,\n\t["Type"] = "Bullet",\n}\n'
           'ArcadeTable[500] = -- m\n{\n\t["KamikazePlaneClass"] = %d,\n\t["Type"] = "DummyKamikazePlane",\n}\n' % klass)
    plat = lambda n, d, main: '\t\t[%d] =\n\t\t{\n%s\t\t\t["Gun"] =\n\t\t\t{\n\t\t\t\t[1] = %d,\n\t\t\t},\n\t\t}\n' % (n, '\t\t\t["MainPlatform"] = true,\n' if main else '', d)
    vc = ('VehicleClass[1] = -- s\n{\n\t["Comment"] = "synthetic",\n\t["Mesh"] = Platform("models/s.mmod", "models/s.mmod"),\n\t["Platforms"] =\n\t{\n'
          + plat(1, 1, True) + plat(2, 2, True) + plat(3, 2, True) + plat(4, 3, False) + plat(20, 4, False) + plat(30, 5, False) + plat(31, 5, False) + plat(40, 7, True) + plat(41, 6, False)
          + '\t},\n\t["Type"] = "Ship",\n}\n')
    smart = 'SmartTubeDoor = {\n\t[%d] = { ["first"] = %d, ["count"] = 2, ["pitch"] = { 16.7, 16.7 } },\n}\n' % (door_vc, door_first)
    slots = {'models/s.mmod': {1: main_slot, 40: (0.0, 3.0, 10.0), 30: (1.0, -4.0, 40.0), 31: (-1.0, -4.0, 40.0)}}
    return devices([dev]), bullets(bul), vehicles(vc), tube_doors(smart), slots

def selftest():
    t = sources(); fails = []; n = [0]
    def expect(label, got, want_fail):
        n[0] += 0 if not want_fail else 1
        if bool(got) != want_fail: fails.append('%s: %s' % (label, 'expected a finding, got none' if want_fail else 'unexpected findings: %s' % got[:2]))
    expect('real source', source_findings(t), False)
    expect('plant: weapon-module body without the exclusion', source_findings(dict(t, live=t['live'].replace(' || ::weapon_groups::leavesStockGroups(gun)', ''))), True)
    expect('plant: twin body without the exclusion', source_findings(dict(t, twin=t['twin'].replace('weapon_groups::leavesStockGroups(addressOf(gun_48))', 'false'))), True)
    expect('plant: exclusion after the icon is made', source_findings(dict(t, live=t['live'].replace('if (!match || ::weapon_groups::leavesStockGroups(gun)) continue;', 'if (!match) continue;')
                                                                           .replace('++used;\n            e.w32(idx, used);', '++used;\n            if (::weapon_groups::leavesStockGroups(gun)) continue;\n            e.w32(idx, used);'))), True)
    expect('plant: exported helper returns false', source_findings(dict(t, groups_cpp=re.sub(r'(bool leavesStockGroups\(u32 gun\) \{ return )leavesStockGroups\([^;]*\);', r'\1false;', t['groups_cpp']))), True)
    expect('plant: rule without the script parts', source_findings(dict(t, groups_h=t['groups_h'].replace('return missileGroupOf(e, gun) != 0 || isScriptPart(e, gun) || isAutomaticGun(e, gun); }', 'return missileGroupOf(e, gun) != 0; }'))), True)
    expect('plant: rule without the CIWS (it turns with the mouse again, 25.12)', source_findings(dict(t, groups_h=t['groups_h'].replace(' || isAutomaticGun(e, gun); }', '; }'))), True)
    expect('plant: the CIWS test names nothing', source_findings(dict(t, groups_h=t['groups_h'].replace('return aafire::isCiwsName(name);', 'return false;'))), True)
    expect('plant: stock groups stop dropping them', source_findings(dict(t, groups_h=t['groups_h'].replace('&& !leavesStockGroups(e, gun)', ''))), True)
    expect('plant: aim message takes doors again', source_findings(dict(t, groups_h=t['groups_h'].replace('return leavesStockGroups(e, gun) ? 0 : -1;', 'return missileGroupOf(e, gun) ? 0 : -1;'))), True)
    expect('plant: door name gone from kScriptParts', source_findings(dict(t, groups_h=t['groups_h'].replace('{"Torpedo door", ', '{', 1))), True)
    lst, parts = listed(t['groups_h']), script_parts(t['groups_h'])
    def data(**kw):
        d, b, v, s, sl = synthetic(kw.pop('klass', 970), **kw); return model(d, b, v, kw.get('lst', lst), parts, s, sl)
    bad, rows = data(); expect('synthetic: listed class, known door', bad, False)
    row = rows[0][2]
    if row['torpedo'] != (2, 1, 2, 0) or row['gun'] != (2, 3, 2, 1): fails.append('synthetic model: torpedo %s gun %s, want (2,1,2,0) (2,3,2,1)' % (row['torpedo'], row['gun']))
    expect('plant M1: a missile launcher counted (class 4242 is not in weapon_groups.h)', data(klass=4242)[0], True)
    expect('synthetic: Ohka stays a bomb in its stock group', data(klass=156)[0], False)
    expect('plant S1: a new copy of 698 with an unknown name', data(door_name='Torpedo hatch')[0], True)
    expect('plant S3: doors on a ship no script moves (SmartTubeDoor names ship 2)', data(door_vc=2)[0], True)
    expect('plant S2: SmartTubeDoor swings the 5in gun and a tube (platforms 1, 2)', [b for b in data(door_first=1)[0] if b.startswith('S2')], True)
    expect('plant A1: an AA machine gun with Function LIGHTARTILLERY', data(aa_function='LIGHTARTILLERY')[0], True)
    expect('plant P1: two gun platforms on one slot', [b for b in data(main_slot=(0.0, 3.0, 10.0))[0] if b.startswith('P1')], True)
    d, b, v, s, sl = synthetic(970); bad, rows = model(d, b, [(93,) + v[0][1:2] + ('Submarine',) + v[0][3:]], lst, parts, {93: s[1]}, sl)
    expect('plant H1+anchor: the synthetic ship as VC 93 (3 gun icons for a Type B)', bad, True)
    for f in fails: print('SELFTEST FAIL', f)
    print('hud_group_dots selftest: %s' % ('FAIL (%d)' % len(fails) if fails else 'ok (the real source passes, %d plants fail as they must)' % n[0]))
    return 1 if fails else 0

if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    a = sys.argv[1:]
    ov = a[a.index('--overlay') + 1] if '--overlay' in a else None
    pos = [x for i, x in enumerate(a) if not x.startswith('--') and x != '-v' and (i == 0 or a[i - 1] != '--overlay')]
    bad, notes = run(pos[0] if pos else None, ov, '--slots' in a, '-v' in a)
    for n in notes: print(n)
    for b in bad: print('FAIL', b)
    infra = any(n.startswith('INFRA') for n in notes)
    print('hud_group_dots: %d finding(s)%s' % (len(bad), '; INFRA: the data part did not run' if infra else ''))
    sys.exit(1 if bad else (2 if infra else 0))
