# hud_group_dots.py - check: the weapon-group dots of the HUD (the icons around the crosshair) of every modded ship = the real guns of the group.
# What the exe does (0x547A20 HudWeaponGroup_LayoutSightsForKind, read from the code; owner photos 20/12 burke_gun_two_dots / burke_torpedo_three_dots):
#   it draws ONE icon for EVERY gun of the matching kind of every unit of the screen (there is no "state dot" of the group). The kind comes from the device
#   Function, only for Single_Turning_Gun devices (IsKindOf 36):
#     group 2 (AA)        kind 5: FLAK, LIGHTARTILLERYFLAK            group 3 (guns)    kind 2: LIGHT/MEDIUM/HEAVYARTILLERY, LIGHTARTILLERYFLAK
#     group 4 (torpedoes) kind 7: TORPEDO                             group 5 (depth)   kind 9: DEPTHCHARGELAUNCHER
#   An icon sits on the UPPER arc when its platform is MainPlatform ([platform+0x0E]: the Lua platform reader own/generated_script/h960230_01.cpp reads
#   PilotFires +0C, UseBayDoor +0D, MainPlatform +0E), on the LOWER arc otherwise.
# The mod's missile launchers sit in a stock group by their device Function (Harpoon = TORPEDO, Tomahawk = LIGHTARTILLERY, SM-2 = FLAK) because the missile
# code and the AI find them there; the player fires them from the missile groups 6 / 7. The exe counted them: the Burke showed 2 gun icons for 1 gun and 3
# torpedo icons for 2 tubes. Taking MainPlatform off them (BURKEDOTS 18/12, tools/mod/burke_dots) only moved their icon from the upper to the lower arc.
# Root fix, in the C++: the row 00547A20 skips a gun for which weapon_groups::isMissileLauncher() is true (= weapon_groups.h missileGroupOf != 0, the test
# Unit_HasWeaponGroup and the aim message use already), so an icon is drawn exactly for the guns the group owns. Two bodies exist: the weapon module
# (src/game/.../weapon_more4.h: the one that runs, replace.ini 00547A20=1 and 00547A20:lanec_scene=0) and the generated twin (own/lanec_scene/xscene428d30_01.cpp:
# the one the fault-sim judge compares with the exe). Both must call the helper.
# This check (1) reads the data and prints the expected upper/lower icons per group of every ship with a missile launcher, as the exe draws them and as the C++ does,
# FAILS if a launcher of a missile class that weapon_groups.h does not list would still be counted; (2) FAILS if a C++ body, the helper or its rule lacks the exclusion.
#   python -B tools/checks/hud_group_dots.py [game dir]   exit 0 = ok, 1 = findings, 2 = INFRA (no game data; the source part still ran and can fail)
#   python -B tools/checks/hud_group_dots.py --selftest    plants: exclusion removed (each body, the helper, the groups) -> FAIL; a launcher of an unlisted class -> FAIL
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
SRC = {'live': 'src/game/weapons/weapon/src/weapon_more4.h', 'twin': 'src/x64/clean/own/lanec_scene/xscene428d30_01.cpp',
       'groups_h': 'src/x64/clean/own/weapons/parts/weapon_groups.h', 'groups_cpp': 'src/x64/clean/own/weapons/parts/weapon_groups.cpp'}
GAMES = [os.path.join(R, 'out', 'game'), os.path.join(R, 'assets'), r'C:\BSP\BSP_Source\out\game']
HUD = {'AA': {'FLAK', 'LIGHTARTILLERYFLAK'}, 'gun': {'LIGHTARTILLERY', 'MEDIUMARTILLERY', 'HEAVYARTILLERY', 'LIGHTARTILLERYFLAK'},
       'torpedo': {'TORPEDO'}, 'depthcharge': {'DEPTHCHARGELAUNCHER'}}        # exe 0x547A20 kinds 5 / 2 / 7 / 9 (5459E0, 5459B0, Function 7, Function 9)
PILOTED_BOMBS = {156, 370}                                                    # Ohka, Funryu: DummyKamikazePlanes that stay bombs (weapon_groups.h), carried by BOMBPLATFORM devices
ANCHORS = {(969, 'gun'): ((1, 0), (1, 1)), (969, 'torpedo'): ((2, 0), (2, 1)), (978, 'gun'): ((2, 0), (2, 1))}   # (vehicle, group): ((C++ up, low), (exe up, low)) = owner photos 20/12

def read(p): return open(p, encoding='latin-1').read()
def nocomment(t): return re.sub(r'//[^\n]*', '', t)

def tables(text):
    return {int(m.group(1)): m.group(0) for m in re.finditer(r'^ArcadeTable\[(\d+)\] =[^\n]*\n\{.*?^\}', text, re.S | re.M)}

def listed(groups_h):
    """the missile classes weapon_groups.h puts in group 6 / 7 (missileGroupOfClass)"""
    out = set()
    for name in ('kAntiShipMissiles', 'kSamMissiles'):
        m = re.search(name + r'\[\]\s*=\s*\{([^}]*)\}', groups_h)
        if not m: return None
        out |= {int(x) for x in re.findall(r'\d+', m.group(1))}
    return out

def model(dev_text, bul_text, vc_text, lst):
    """-> (findings, rows): rows = [(vid, name, {group: (exe_up, exe_low, cpp_up, cpp_low)})] for every vehicle with a missile launcher in a stock group"""
    dev, bul = tables(dev_text), tables(bul_text)
    msl = {n: (int(m.group(1)) if (m := re.search(r'\["KamikazePlaneClass"\] = (\d+)', b)) else 0) for n, b in bul.items() if '"DummyKamikazePlane"' in b}
    def fn(d): m = re.search(r'\["Function"\] = "(\w+)"', dev.get(d, '')); return m.group(1) if m else '?'
    def typ(d): m = re.search(r'\["Type"\] = "(\w+)"', dev.get(d, '')); return m.group(1) if m else '?'
    def first_bullet(d): x = re.findall(r'\["Bullet"\] = (\d+),', dev.get(d, '')); return int(x[0]) if x else None
    bad, rows = [], []
    for m in re.finditer(r'^VehicleClass\[(\d+)\][^\n]*\n', vc_text, re.M):
        vid = int(m.group(1)); s = m.start(); e = vc_text.find('\nVehicleClass[', s + 10); blk = vc_text[s:e if e > 0 else len(vc_text)]
        c = re.search(r'\["Comment"\] = "([^"]*)"', blk); name = c.group(1) if c else ''
        cnt = {g: [0, 0, 0, 0] for g in HUD}; any_msl = False
        for p in re.finditer(r'\t\t\[(\d+)\] =\s*\n\t\t\{\s*\n((?:(?!\n\t\t\}).)*?)\n\t\t\}', blk, re.S):
            g = re.search(r'\["Gun"\] =\s*\{([^}]*)\}', p.group(2))
            if not g: continue
            arc = 0 if re.search(r'\["MainPlatform"\]\s*=\s*true', p.group(2)) else 1       # 0 = upper arc, 1 = lower arc
            for d in (int(x) for x in re.findall(r'\[\d+\]\s*=\s*(\d+)', g.group(1))):
                if typ(d) != 'Single_Turning_Gun': continue
                b = first_bullet(d)
                for grp, fns in HUD.items():
                    if fn(d) not in fns: continue
                    cnt[grp][arc] += 1                                                    # the exe: one icon per gun
                    if b is not None and b in msl:
                        any_msl = True
                        if msl[b] in lst: continue                                        # C++: skipped (a gun of group 6 / 7)
                        if msl[b] not in PILOTED_BOMBS:                                   # a bomb stays in its stock group (the exe and Unit_HasWeaponGroup agree)
                            bad.append('VC %d (%s) platform %s: device %d (%s) fires missile plane %s (bullet %d), which weapon_groups.h does not list: counted in the %s group' % (vid, name, p.group(1), d, fn(d), msl[b], b, grp))
                    cnt[grp][2 + arc] += 1
        if any_msl: rows.append((vid, name, {g: tuple(v) for g, v in cnt.items()}))
    for vid, name, gr in rows:
        for grp, v in gr.items():
            a = ANCHORS.get((vid, grp))
            if a and ((v[2], v[3]) != a[0] or (v[0], v[1]) != a[1]): bad.append('VC %d %s group: icons exe %s C++ %s, owner photos say exe %s C++ %s' % (vid, grp, (v[0], v[1]), (v[2], v[3]), a[1], a[0]))
    return bad, rows

def body(text, start_re, end_re):
    m = re.search(start_re, text)
    if not m: return None
    n = re.search(end_re, text[m.end():])
    return text[m.start():m.end() + (n.start() if n else len(text))]

def source_findings(t):
    """t: the four source texts; every C++ body of 0x547A20 must skip a launcher of group 6 / 7 before the icon is made, through the one helper whose rule is missileGroupOf != 0"""
    bad = []
    live = body(nocomment(t['live']), r'inline void hud_layout_sights_t\(', r'hud_layout_sights_for_kind_547a20')
    if live is None: bad.append('weapon_more4.h: hud_layout_sights_t (the 0x547A20 body that runs in the game) not found; renamed? update this check')
    elif not re.search(r'isMissileLauncher\(gun\)\s*\)\s*continue;', live) or live.find('isMissileLauncher') > live.find('hud_ptrarray_push(e, E4'):
        bad.append('weapon_more4.h hud_layout_sights_t (runs in the game): no "isMissileLauncher(gun)) continue" before the icon is made: a missile launcher gets an icon in a stock group')
    twin = body(nocomment(t['twin']), r'void HudWeaponGroup_LayoutSightsForKind\(', r'\n// 548300')
    if twin is None: bad.append('xscene428d30_01.cpp: HudWeaponGroup_LayoutSightsForKind (the twin the judge compares) not found; renamed? update this check')
    elif 'isMissileLauncher(addressOf(gun_48))' not in twin or twin.find('isMissileLauncher') > twin.find('GuiWidget_CloneSubtree(self->guiWidget_FC'):
        bad.append('xscene428d30_01.cpp HudWeaponGroup_LayoutSightsForKind (twin row, judge): no isMissileLauncher(addressOf(gun_48)) before the icon is made')
    if not re.search(r'bool isMissileLauncher\(u32 gun\);', nocomment(t['groups_h'])): bad.append('weapon_groups.h: isMissileLauncher(u32 gun) is not declared')
    if not re.search(r'bool isMissileLauncher\(u32 gun\)\s*\{\s*return missileGroupOf\([^;]*\)\s*!=\s*0;\s*\}', nocomment(t['groups_cpp'])):
        bad.append('weapon_groups.cpp: isMissileLauncher is not "return missileGroupOf(..) != 0" (the rule of Unit_HasWeaponGroup / missileAccepts)')
    gm = body(nocomment(t['groups_h']), r'inline bool gunMatches\(', r'\ntemplate <class E> inline bool deeperThan3m')
    if gm is None or gm.count('!missileGroupOf(e, gun)') < 3:
        bad.append('weapon_groups.h gunMatches: the stock groups no longer drop guns of group 6 / 7 (!missileGroupOf): the HUD icons would no longer match the guns the group owns')
    return bad

def find_game(arg):
    for g in ([arg] if arg else GAMES):
        if g and os.path.isfile(os.path.join(g, 'scripts', 'datatables', 'autoload', 'vehicleclasses.lua')): return g
    return None

def sources(): return {k: read(os.path.join(R, v)) for k, v in SRC.items()}

def run(game=None):
    """-> (findings, notes): the source part and the data part (needs game data). Used by tools/mod/burke_dots/install_burke_dots.py (status)"""
    t = sources()
    bad, notes = source_findings(t), []
    lst = listed(t['groups_h'])
    if lst is None: return bad + ['weapon_groups.h: kAntiShipMissiles / kSamMissiles not found'], notes
    g = find_game(game)
    if not g: return bad, ['INFRA: no game data (scripts/datatables/autoload/vehicleclasses.lua) under %s: the data part did not run' % (game or GAMES)]
    base = os.path.join(g, 'scripts', 'datatables')
    b2, rows = model(read(os.path.join(base, 'classtables', 'arcade', 'deviceclasses.lua')), read(os.path.join(base, 'classtables', 'arcade', 'bulletclasses.lua')),
                     read(os.path.join(base, 'autoload', 'vehicleclasses.lua')), lst)
    bad += b2
    notes.append('data: %s; missile classes of groups 6 / 7 (weapon_groups.h): %s' % (g, sorted(lst)))
    notes.append('icons per group as upper/lower arc, exe -> C++ (the C++ skips the missile launchers; "=" = no change):')
    for vid, name, gr in rows:
        notes.append('  VC %4d %-30s %s' % (vid, name[:30], '  '.join('%s %d/%d%s' % (grp, v[2], v[3], '=' if (v[0], v[1]) == (v[2], v[3]) else ' (was %d/%d)' % (v[0], v[1])) for grp, v in gr.items() if any(v))))
    changed = sum(1 for _, _, gr in rows if any((v[0], v[1]) != (v[2], v[3]) for v in gr.values()))
    notes.append('ships whose icons change: %d of %d with a missile launcher. Each has one (device bullet DummyKamikazePlane, the mod\'s devices 676..769); the stock Ohka / Funryu '
                 'devices (143, 531) are BOMBPLATFORM = no HUD kind, so no stock unit is touched' % (changed, len(rows)))
    return bad, notes

DEV = 'ArcadeTable[%d] = -- t\n{\n\t["Bullet"] = { [1] = { ["Bullet"] = %d, }, },\n\t["Function"] = "%s",\n\t["Type"] = "Single_Turning_Gun",\n}\n'
def synthetic(klass):
    """one ship: a 5in gun (MainPlatform), two tubes (MainPlatform), a launcher (TORPEDO; bullet 500 = missile plane `klass`; platform without MainPlatform)"""
    dev = DEV % (1, 10, 'LIGHTARTILLERYFLAK') + DEV % (2, 11, 'TORPEDO') + DEV % (3, 500, 'TORPEDO')
    bul = ('ArcadeTable[10] = -- g\n{\n\t["Type"] = "Shell",\n}\nArcadeTable[11] = -- t\n{\n\t["Type"] = "Torpedo",\n}\n'
           'ArcadeTable[500] = -- m\n{\n\t["KamikazePlaneClass"] = %d,\n\t["Type"] = "DummyKamikazePlane",\n}\n' % klass)
    plat = lambda n, d, main: '\t\t[%d] =\n\t\t{\n%s\t\t\t["Gun"] =\n\t\t\t{\n\t\t\t\t[1] = %d,\n\t\t\t},\n\t\t}\n' % (n, '\t\t\t["MainPlatform"] = true,\n' if main else '', d)
    vc = ('VehicleClass[1] = -- s\n{\n\t["Comment"] = "synthetic",\n\t["Platforms"] =\n\t{\n' + plat(1, 1, True) + plat(2, 2, True) + plat(3, 2, True) + plat(4, 3, False) + '\t},\n}\n')
    return dev, bul, vc

def selftest():
    t = sources(); fails = []; n = [0]
    def expect(label, got, want_fail):
        n[0] += 0 if not want_fail else 1
        if bool(got) != want_fail: fails.append('%s: %s' % (label, 'expected a finding, got none' if want_fail else 'unexpected findings: %s' % got[:2]))
    expect('real source', source_findings(t), False)
    expect('plant: weapon-module body without the exclusion', source_findings(dict(t, live=t['live'].replace(' || ::weapon_groups::isMissileLauncher(gun)', ''))), True)
    expect('plant: twin body without the exclusion', source_findings(dict(t, twin=t['twin'].replace('weapon_groups::isMissileLauncher(addressOf(gun_48))', 'false'))), True)
    expect('plant: exclusion after the icon is made', source_findings(dict(t, live=t['live'].replace('if (!match || ::weapon_groups::isMissileLauncher(gun)) continue;', 'if (!match) continue;')
                                                                           .replace('++used;\n            e.w32(idx, used);', '++used;\n            if (::weapon_groups::isMissileLauncher(gun)) continue;\n            e.w32(idx, used);'))), True)
    expect('plant: helper returns false', source_findings(dict(t, groups_cpp=re.sub(r'(bool isMissileLauncher\(u32 gun\) \{ return )missileGroupOf\([^;]*\) != 0;', r'\1false;', t['groups_cpp']))), True)
    expect('plant: stock groups stop dropping missile guns', source_findings(dict(t, groups_h=t['groups_h'].replace('&& !missileGroupOf(e, gun)', ''))), True)
    lst = listed(t['groups_h'])
    bad, rows = model(*synthetic(970), lst); expect('synthetic: listed class', bad, False)
    row = rows[0][2]
    if row['torpedo'] != (2, 1, 2, 0) or row['gun'] != (1, 0, 1, 0): fails.append('synthetic model: torpedo %s gun %s, want (2,1,2,0) (1,0,1,0)' % (row['torpedo'], row['gun']))
    bad, rows = model(*synthetic(4242), lst); expect('plant: a missile launcher counted (class 4242 is not in weapon_groups.h)', bad, True)
    bad, rows = model(*synthetic(970), lst - {970}); expect('plant: a missile launcher counted (970 taken out of the list)', bad, True)
    bad, rows = model(*synthetic(156), lst); expect('synthetic: Ohka stays a bomb in its stock group', bad, False)
    for f in fails: print('SELFTEST FAIL', f)
    print('hud_group_dots selftest: %s' % ('FAIL (%d)' % len(fails) if fails else 'ok (the real source passes, %d plants fail as they must)' % n[0]))
    return 1 if fails else 0

if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    bad, notes = run(next((a for a in sys.argv[1:] if not a.startswith('--')), None))
    for n in notes: print(n)
    for b in bad: print('FAIL', b)
    infra = any(n.startswith('INFRA') for n in notes)
    print('hud_group_dots: %d finding(s)%s' % (len(bad), '; INFRA: the data part did not run' if infra else ''))
    sys.exit(1 if bad else (2 if infra else 0))
