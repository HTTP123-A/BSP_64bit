"""class_layer.py - layer "classes" of scale_release_stage (24.12, task prepclass): every unit class the missions make is in the data. STAGED only: no install.
29 PrepareClass calls (and as many SpawnNew groups) name a class the data does not have: the Lua error ends the precache function, the units of the
group are not made. The mod base (KK, before our first layer) dropped classes of the sold game and renumbered others; its scripts kept the old numbers.
Two kinds of edit:
  1. RESTORED: a class of the sold game that was dropped. New file autoload/zz_restored_classes.lua: each is a copy of its sister class (the same hull
     and mesh, still in the data; the copy has our scale, speeds and sensors, so the file must load after every other file that writes VehicleClass) with
     the values in which the sold game's class differs from the sold game's sister.
  2. RENAMED: a number the mod base moved: 2006 -> 253 North Carolina, 2007 -> 254 Nagato, 2008 -> 255 Yamato 1945, 903 -> 252 Brooklyn, 901 -> 378 Porter
     (competitive902.lua prepares the new and weighs the old numbers under the same names; global.enums), 316 -> 18 Cleveland, 317 -> 19 Northampton (the
     sold scripts say 18 / 19 on the same lines), 1785 -> 175 Emily (a slip of the key: the two sister functions say 175). Only in the listed files.
Run after the last layer that writes one of these scripts or scene9.scn and before loctext / loc, or alone:
  python -B class_layer.py stage OUT OVERLAY .. GAME     only the changed files go into OUT (a data layer over the overlays; the first folder wins)
  BSP_STAGE_OUT=<dir> python -B class_layer.py [--check] [--plant]
Checks: C1 tools/checks/class_refs.py + rule prepare_class of data_limits.py find nothing; C2 a renamed file is its input with only the numbers changed;
C3 the game's class files run in a Lua VM: each restored class = its sister + the listed values, nothing shared; C4 files.tsv. Lua VM: as strike_targets.py."""
import csv, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'classes_input'))
LAYER, TSV, AUTO = 'classes', 'classes_changes.tsv', 'scripts/datatables/autoload/'
OWN_VALUES = {AUTO + 'zz_zz_gun_arcs.lua'}      # measured on each class's own model after this layer: a restored class and its sister differ there on purpose (gunarcs_stage_layer.py checks them)
NEW = AUTO + 'zz_restored_classes.lua'


def repo():
    for r in (os.environ.get('BSP_CLASSES_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO'), r'C:\BSP\w\prepclass'):
        if r and os.path.isfile(os.path.join(r, 'tools', 'checks', 'class_refs.py')): return r
    sys.exit('class_layer: no tools/checks/class_refs.py')
sys.path.insert(0, os.path.join(repo(), 'tools', 'checks'))
import class_refs as R


def windows(platform, count, low): return [(('Platforms', platform, 'Windows', w, 'MinVertAngle'), low) for w in range(1, count + 1)]
def gun(platform, n): return (('Platforms', platform, 'Gun', 1), n)
def color(*rgb): return [(('Camos', 1, 'GunColor', k), v) for k, v in enumerate(rgb, 1)]
# number: (name of the sold game, sister class, values of the sold game that differ from the sold game's sister; None = the sold class has no such entry)
RESTORED = {
    36: ('US Troop Transport', 234, [(('Armour',), 20), (('InnerExplosionEfx', 1), 155), gun(4, 20), gun(5, 20), (('SMIcon',), 'gui/units/trooptransportus_sm.tga')] + color(0.2039, 0.2784, 0.2784)),
    86: ('Japanese Troop Transport', 224, [(('Armour',), 20), (('ArmorIndexes', 2), 50), (('ArmorIndexes', 3), 50), gun(4, 35), gun(5, 35), (('SMIcon',), 'gui/units/trooptransportijn_sm.tga')] + color(0.3608, 0.4784, 0.3725)),
    203: ('MISSION - Kamikaze - A6M Zero US10', 45, [(('KamikazeBulletClass',), 35), (('SMIcon',), None)]),
    204: ('MISSION - Kamikaze D3A Val US10', 46, [(('KamikazeBulletClass',), 35), (('SMIcon',), None)]),
    226: ('Mission - SB Boat (japanese LST - Strafeable)', 91, [(('Armour',), 15), (('UnderwaterArmour',), 15), (('CapturePower',), 20), (('LandedDamage',), 150), gun(3, 52), gun(4, 52), gun(5, 52), gun(6, 52),
                                                               (('SMIcon',), None), (('UnitlibViewDistance',), None)] + color(0.5, 0.5, 0.5)),
    # torpedo tubes T 3 / T 4 are out, and out of the lists of sides, too (the sold file left them in the lists); HP_Realistic is the mod base's twin of HP
    240: ('Mission - Japanese PT (2 torpedo tubes)', 77, [(('HP',), 500), (('HP_Realistic',), 500)] + windows(3, 4, -0.034907) + windows(4, 5, -0.05236) + [
        (('Platforms', 7), None), (('Platforms', 8), None), (('PlatformDirections', 'LEFT', 2), None), (('PlatformDirections', 'RIGHT', 2), None),
        (('Platforms', 9, 'Windows', 1, 'MinHorzAngle'), 2.792527), (('Platforms', 9, 'Windows', 1, 'MaxHorzAngle'), 2.792527), (('SMIcon',), None), (('UnitlibViewDistance',), None)]),
}
CA, NC, YA = {'316': '18', '317': '19'}, {'2006': '253'}, {'2008': '255'}
M, IJN, USN = 'scripts/missions/', 'scripts/missions/cotp-ijn/', 'scripts/missions/cotp-usn/'
# file: ({old word: new word}, how many are replaced); comments are left alone
RENAMED = {
    M + 'chg/chg_1_monster.lua': (CA, 1), M + 'multi/siege06.lua': (CA, 1), M + 'multi/siege07.lua': (CA, 2), M + 'multi/siege12.lua': (CA, 1), M + 'multi/siege13.lua': (CA, 6), M + 'multi/siege14.lua': (CA, 1),
    M + 'multi/competitive04.lua': (CA, 2), M + 'multi/competitive07.lua': (CA, 5), M + 'multi/escort11.lua': (CA, 16), M + 'ijn/jm/jm07.lua': ({**CA, **YA}, 2),
    M + 'multi/competitive902.lua': ({**NC, '2007': '254', '903': '252', '901': '378'}, 30),
    USN + 'prcpus/prcp_06_2ndbattle.lua': (NC, 2), USN + 'usn_06_guadalcanal_2nd_battle.lua': (NC, 2), USN + 'prcpus/usn_14_battle_of_okinawa.lua': (YA, 1), USN + 'usn_14_battle_of_okinawa.lua': (YA, 2),
    USN + 'prcpus/prcp_08_philsea.lua': ({'1785': '175'}, 1), USN + 'prcpus/usn_08_battle_of_philippine_sea.lua': ({'1785': '175'}, 1),
    IJN + 'jm07.lua': (YA, 1), IJN + 'jm09.lua': (YA, 1), IJN + 'jm14.lua': (YA, 1), IJN + 'prcpijn/jm07.lua': (YA, 2), IJN + 'prcpijn/prcpjm07.lua': (YA, 2), IJN + 'prcpijn/jm13.lua': (YA, 1), IJN + 'prcpijn/prcpjm13.lua': (YA, 1),
    IJN + 'prcpijn/jm14.lua': ({**YA, '2007': '254'}, 7), IJN + 'prcpijn/jm15.lua': (YA, 2), M + 'ijn/jm/jm11.lua': (YA, 1), M + 'ijn/jm/jm14.lua': (YA, 1), M + 'ijn/esmp/09_samar.lua': (YA, 1),
    'universe/scenes/missions/multi/scene9.scn': ({'Cleveland_1941': 'Cleveland', 'Northampton_1941': 'Northampton'}, 120),
}


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def lua(v): return 'nil' if v is None else '"%s"' % v if isinstance(v, str) else '%.6g' % v
def path(p): return ''.join('[%s]' % lua(k) for k in p)


def restored_lua():
    o = ['-- generated by tools/scale_release_stage/class_layer.py (24.12): classes of the sold game that the mod base dropped while missions still make them.',
         '-- Each is a copy of its sister class with the values in which the sold game\'s class differs. This file must run after every other file that writes',
         '-- VehicleClass (scale, speeds, sensors): the name sorts after zz_realism_*.', 'local function copy(t)', '\tif type(t) ~= "table" then return t end', '\tlocal c = {}',
         '\tfor k, v in pairs(t) do c[k] = copy(v) end', '\treturn c', 'end']
    for i, (name, sister, values) in RESTORED.items():
        o += ['', '-- %d %s' % (i, name), 'VehicleClass[%d] = copy(VehicleClass[%d])' % (i, sister), 'VehicleClass[%d]["Comment"] = "%s"' % (i, name)]
        o += ['VehicleClass[%d]%s = %s' % (i, path(p), lua(v)) for p, v in values]
    return '\r\n'.join(o) + '\r\n'


def rename(rel, t):
    """(new text, [(line, old, new)]) with every whole word of the file's list outside a Lua comment changed"""
    words, want = RENAMED[rel]; done = []
    pat = re.compile(r'(?<![\w.])(%s)(?![\w.])' % '|'.join(words))
    skip = [m.span() for m in re.finditer(r'--\[\[.*?\]\]|--[^\n]*', t, re.S)] if rel.endswith('.lua') else []
    def one(m):
        if any(a <= m.start() < b for a, b in skip): return m[0]
        done.append((t.count('\n', 0, m.start()) + 1, m[0], words[m[0]])); return words[m[0]]
    new = pat.sub(one, t)
    if len(done) != want: raise ValueError('class_layer: %s has %d of the old numbers, wanted %d (an earlier layer changed it: look at the file, then correct RENAMED)' % (rel, len(done), want))
    return new, done


def find(rel, dirs):
    """(folder, the file's own spelling) of the first folder that has it; the letters' case does not matter"""
    for base in dirs:
        cur = []
        for part in rel.split('/'):
            d = os.path.join(base, *cur); hit = [x for x in os.listdir(d) if x.lower() == part.lower()] if os.path.isdir(d) else []
            if not hit: break
            cur.append(hit[0])
        else: return base, '/'.join(cur)
    raise FileNotFoundError(rel)


# ---- as a step of build_release.py
def note(at, how):
    """files.tsv: the layer's name behind the file's other layers, or a new line"""
    p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
    for i, l in enumerate(lines):
        c = l.split('\t')
        if i and c[0].lower() == at.lower(): c[1] += '+' + LAYER; lines[i] = '\t'.join(c); break
    else: lines.append('\t'.join((at, LAYER, how)))
    open(p, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')


def apply():
    if listed(): sys.exit('class_layer: the overlay already has this layer')
    table = ['file\tline\told\tnew']; todo = []
    for rel in RENAMED:
        base, at = find(rel, (OUT, GAME)); src = rd(os.path.join(base, at)); new, done = rename(rel, src); todo.append((rel, base, at, src, new))      # all first: nothing is written when one file is not as expected
        table += ['%s\t%d\t%s\t%s' % (at, *d) for d in done]
    for rel, base, at, src, new in todo:
        wr(os.path.join(INPUT, at), src); wr(os.path.join(OUT, at), new)
        if base == GAME: wr(os.path.join(BEFORE, at), src)
        note(at, 'True')
    wr(os.path.join(OUT, NEW), restored_lua()); note(NEW, 'False')
    table += ['%s\t\t-\tVehicleClass[%d] %s (copy of %d + %d values)' % (NEW, i, n, s, len(v)) for i, (n, s, v) in RESTORED.items()]
    wr(os.path.join(STAGE, TSV), '\n'.join(table) + '\n'); print('layer classes: %d classes restored, %d numbers in %d files' % (len(RESTORED), sum(n for _, n in RENAMED.values()), len(RENAMED)))


def listed(): return {r['file'].lower() for r in csv.DictReader(open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8'), delimiter='\t') if LAYER in r['layer'].split('+')}


def vm():
    for p in (os.environ.get('BSP_LUA') or '', 'D:/BSP_work/missionkit/lua/lua_vm64.exe'):
        if p and os.path.isfile(p): return p
    return shutil.which('lua5.1') or shutil.which('luajit')


RUN = r'''
PC = true
function DoFile(n) n = string.lower(string.gsub(n, "\\", "/")); assert(loadfile(assert(files[n], "no file " .. n)))() end
for _, n in ipairs(order) do DoFile(n) end
local bad = 0
local function say(t) bad = bad + 1; print("C3 " .. t) end
local function same(a, b, want, at, i)
	if want[at] ~= nil then if a ~= want[at] and not (want[at] == "\0nil" and a == nil) then say(i .. at .. " = " .. tostring(a)) end want[at] = false return end
	if type(b) ~= "table" then if a ~= b then say(i .. at .. " = " .. tostring(a) .. ", the sister has " .. tostring(b)) end return end
	if type(a) ~= "table" then say(i .. at .. " is no table") return end
	if a == b then say(i .. at .. " is shared with the sister") end
	local keys = {}
	for k in pairs(a) do keys[k] = true end
	for k in pairs(b) do keys[k] = true end
	for k in pairs(keys) do same(a[k], b[k], want, at .. "[" .. tostring(k) .. "]", i) end
end
for i, w in pairs(restored) do
	if not VehicleClass[i] or not VehicleClass[w.sister] then say(i .. " or its sister " .. w.sister .. " is not there")
	else
		same(VehicleClass[i], VehicleClass[w.sister], w.want, "", i)
		for at, v in pairs(w.want) do if v and v ~= "\0nil" then say(i .. at .. " was not reached") end end
	end
end
os.exit(bad == 0 and 0 or 1)
'''


def run_classes(data):
    """C3: every file of the autoload folder in the order of the names, then the restored classes against their sisters"""
    if not vm(): return ['C3 no Lua VM (BSP_LUA)']
    with tempfile.TemporaryDirectory(prefix='classes_') as d:
        d = d.replace('\\', '/'); names = data.names('scripts/', '.lua'); order = ['scripts/fundamentals.lua', 'scripts/global/luamw_init.lua', *('scripts/datatables/%sglobals.lua' % n for n in ('', 'ship', 'plane'))] + [n for n in names if n.startswith(AUTO) and n not in OWN_VALUES]; rows = []
        for k, n in enumerate(['gamemode.lua', 'unlocks.lua'] + [n for n in names if '/missions/' not in n]):
            wr('%s/%d.lua' % (d, k), data.text(n)); rows.append('["%s"]="%s/%d.lua"' % (n, d, k))
        want = ','.join('[%d]={sister=%d,want={["[Comment]"]="%s",%s}}' % (i, s, n, ','.join('["%s"]=%s' % (''.join('[%s]' % k for k in p), '"\\0nil"' if v is None else lua(v)) for p, v in vals)) for i, (n, s, vals) in RESTORED.items())
        wr(d + '/run.lua', 'files={%s}\norder={%s}\nrestored={%s}\n%s' % (',\n'.join(rows), ','.join('"%s"' % n for n in order), want, RUN))
        r = subprocess.run([vm(), d + '/run.lua'], capture_output=True, text=True, encoding='latin-1', timeout=300)
    return [l for l in (r.stdout + r.stderr).splitlines() if l.strip()] or ['C3 Lua VM: exit %d' % r.returncode] if r.returncode else []


def problems(data, inputs, names):
    res = R.check(data)[0]; out = ['C1 ' + t for s, _, t in res if s == 'FAIL'] + ['C1 ' + t for _, t in R.D.rule_prepare_class(None, data)]
    for rel, src in inputs.items():
        if data.text(rel) != rename(rel, src)[0].replace('\r\n', '\n'): out.append('C2 %s: more than the numbers changed' % rel)
    out += ['C4 %s is not in files.tsv as %s' % (rel, LAYER) for rel in [*RENAMED, NEW] if rel not in names]
    return out


def run_checks(plant):
    data, names = R.Data([OUT], GAME), listed(); inputs = {rel: rd(os.path.join(INPUT, find(rel, (INPUT,))[1])) for rel in RENAMED}
    later = {rel for rel in inputs if data.text(rel) != rename(rel, inputs[rel])[0].replace('\r\n', '\n') and layers_after(rel)}                   # a later step (loctext, loc) edited the script: C2 was checked when this layer ran
    checked = {k: v for k, v in inputs.items() if k not in later}; bad = problems(data, checked, names) + run_classes(data)
    for b in bad: print('FAIL ' + b)
    print('classes layer: %s (%d classes restored, %d files renumbered%s)' % ('FAIL' if bad else 'PASS', len(RESTORED), len(RENAMED), ', %d edited again by a later layer' % len(later) if later else ''))
    if bad or not plant: return 1 if bad else 0
    zz, chg, okinawa, missed = data.text(NEW), M + 'chg/chg_1_monster.lua', USN + 'usn_14_battle_of_okinawa.lua', 0
    cases = {'class_%d_out' % i: ({NEW: re.sub(r'(?m)^(?=VehicleClass\[%d\])' % i, '-- ', zz)}, names, False) for i in RESTORED}
    cases.update({'old_number': ({chg: inputs[chg]}, names, False), 'other_edit': ({okinawa: data.text(okinawa) + '\n-- x'}, names, False), 'not_listed': ({}, names - {NEW}, False),
                  'wrong_value': ({NEW: zz.replace('"KamikazeBulletClass"] = 35', '"KamikazeBulletClass"] = 21', 1)}, names, True), 'shared_table': ({NEW: zz.replace('copy(VehicleClass[234])', 'VehicleClass[234]')}, names, True),
                  'loads_too_early': ({NEW: '', AUTO + 'zz_a_restored_classes.lua': zz}, names, True)})
    for name, (over, lst, run) in cases.items():
        data.over = {k: v.replace('\r\n', '\n') for k, v in over.items()}; got = run_classes(data) if run else problems(data, checked, lst); data.over = {}
        print('  plant %-16s %s' % (name, 'caught' if got else 'NOT CAUGHT')); missed += not got
    return 1 if missed else 0


def layers_after(rel):
    for r in csv.DictReader(open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8'), delimiter='\t'):
        if r['file'].lower() == rel: l = r['layer'].split('+'); return LAYER in l and l[-1] != LAYER
    return False


def stage(out, dirs):
    for rel in RENAMED:
        base, at = find(rel, dirs); wr(os.path.join(out, at), rename(rel, rd(os.path.join(base, at)))[0])
    wr(os.path.join(out, NEW), restored_lua()); print('classes: %d files -> %s' % (len(RENAMED) + 1, out))
    data = R.Data([out, *dirs[:-1]], dirs[-1]); bad = ['C1 ' + t for s, _, t in R.check(data)[0] if s == 'FAIL'] + ['C1 ' + t for _, t in R.D.rule_prepare_class(None, data)] + run_classes(data)
    for b in bad: print('FAIL ' + b)
    print('classes: C1 C3 ' + ('FAIL' if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    if sys.argv[1:2] == ['stage']: sys.exit(stage(sys.argv[2], sys.argv[3:]))
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
