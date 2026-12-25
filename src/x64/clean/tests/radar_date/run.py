# run.py - the surface radar of the day of the battle ([realism] radar_date; own/ships/radar_date.h, mission_dates.h): builds and runs radar_date_test.cpp; no game.
#   python -B src/x64/clean/tests/radar_date/run.py            key off = as before, key on = the ranges of the day; every mission and class is in the tables
#   python -B src/x64/clean/tests/radar_date/run.py --plant    the same, then each fault below must fail (player.py runs this)
# missions.tsv, classes.tsv, scene_names.tsv: snapshots of the game's data (dates.py --make). Where the data stands (RADAR_DATE_DATA, default
# D:/BSP_work/b2011/data_B2011) they must equal it, so a new mission or a new class with a radar asks for its row. Linux: the same file with g++ (python3).
import os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, HERE); import dates
RULE, DAYS, CODE, DET = 'radar_date.h', 'mission_dates.h', 'radar_date.cpp', 'detection.cpp'
PLANTS = [('a mission without a row', DAYS, r'\n    \{"missions/ijn/alt_coral".*', ''), ('a class without a family', RULE, r'\{69, kJapanese\},', ''), ('a class in the wrong family', RULE, r'\{69, kJapanese\}', '{69, kUsShip}'),
          ('a family for a ship without radar', RULE, r'\{69, kJapanese\},', '{69, kJapanese}, {20, kJapanese},'), ('the steps of a family swapped', RULE, r'(?s)(\{kUsShip,        19410601.*?\n)(    \{kUsShip.*?\n)', r'\2\1'),
          ('SG for all in 1941', RULE, r'19430601, kNoLimit\},( +)// SG common', r'19410701, kNoLimit},\1// SG common'), ('Type 22 in 1942', RULE, '19430701, 3100.0f', '19420101, 3100.0f'),
          ('a mission without a day is dated', RULE, r'date != kNotDated \? rowOf', 'true ? rowOf'),
          ('modern ships are dated', RULE, r'!row \|\| row->family == kLater', '!row'), ('a named ship is misspelt', RULE, 'usn_8_cape", "Helena"', 'usn_8_cape", "Helene"'), ('a named ship is lost', RULE, r'\{"missions/usn/lomp/07_komandorski", "Richmond"\},', ''),
          ('the name is not looked at', CODE, r'&& hasOwnSet\(g_mission.scene, name\)', ''), ('the key is not asked', CODE, r'if \(!realism::settings\(\)\.radarDate\) return;', ''), ('the day of the mission before', CODE, 'g_mission.isDated = g_mission.hasOwnSets = false;', ''),
          ('the limit is lost', DET, r'if \(isTooNew\(now\)\) now\.distSq = mostSq;', ''), ('air search radar is cut too', DET, r'isInAir\(p\) \? 1\.0e18f : ', ''), ('the game list goes in', DET, r' && std::none_of\(given, given \+ count, isTooNew\)', ''),
          ('eyes are cut too', DET, r'e\.raw == realism::kRadar && e\.distSq > mostSq', 'e.distSq > mostSq'), ('no radar = one of 0 m', DET, r'p\.radarMost \* p\.radarMost : -1\.0f', 'p.radarMost * p.radarMost : 0.0f'),
          ('the HUD keeps the old range', DET, r'r\.radarDate \|\| ', ''), ('the ring keeps the old range', DET, r'\? std::min\(ring, most\) : ring', '? ring : ring'), ('every ring is cut', DET, r'std::fabs\(ring - reach\) < 1\.0f', 'reach >= 0.0f')]
ROW, MAP, LOAD, INI = 'src/game/units/sensor/hook/hook/sensorshadow.cpp', 'src/x64/clean/own/generated_menu/h5a9db0_01.cpp', 'src/x64/clean/own/generated_scene/h4dfb70_01.cpp', 'config/game/bsp_ultra.ini'
SITES = [(ROW, 'p.radarMost = radar_date::mostNow(p.observerClass, radar_date::asksName(p.observerClass) ?'), (MAP, '::detection::radarRing(object2->field_8, pointer<const ::detection::Entry>(at<s32>(table, 12)), at<s32>(table, 16), most);'),
         (MAP, 'if (ring > 0.0f) {'), (LOAD, '::radar_date::startFromScene();'), (INI, '\nradar_date=1\n')]
def read(f): return open(os.path.join(REPO, f), encoding='utf-8', errors='replace', newline=None).read()
def sites(read):
    """the game asks the rule: who sees whom, the map, the loading of a scene, the key"""
    bad = ['%s: lost "%s"' % (f, w.strip()) for f, w in SITES if w not in read(f)]
    load = read(LOAD); at = [load.find(w) for w in ('    readScene(self, frame);', '::radar_date::startFromScene();', 'prepareLua(self, frame);')]
    if at != sorted(at): bad.append(LOAD + ': the day must be set between the reading of the scene and its scripts')
    return bad
def against_data(m, c, names, header):
    """the snapshots and the header are what the data says"""
    header_rows = m; m = [r for r in m if r[1] not in {a[1] for a in dates.AHEAD}]            # they came with their branch: the header has them, and that is compared below
    bad = [what for what, a, b in (('missions.tsv', dates.tsv('missions.tsv'), m), ('classes.tsv', dates.tsv('classes.tsv'), c), ('scene_names.tsv', dates.tsv('scene_names.tsv'), names)) if [list(map(str, r)) for r in b] != [r + [''] * (len(b[0]) - len(r)) for r in a]]
    return bad + (['mission_dates.h'] if header != dates.header(header_rows) else [])
def snapshot(): return [(a, b, int(c), (d + [''])[0]) for a, b, c, *d in dates.tsv('missions.tsv')]
def build(out, plant=None, parts=None):
    """the test, with one plant; parts: the folder of the whole build, whose objects of the untouched sources are used again"""
    shutil.rmtree(out, ignore_errors=True); os.makedirs(out + '/own/ships')
    for f in (RULE, DAYS, CODE, DET):                                       # copies, so that a plant changes one; their includes go to the tree
        text = open(C + '/own/ships/' + f, encoding='utf-8').read()
        if plant and plant[1] == f:
            text, n = re.subn(plant[2], plant[3], text)
            if n != 1: return None, 'the text to break is there %d times' % n
        text = re.sub(r'#include "(\.\./)?((?:\w+/)*\w+\.h)"', lambda m: '#include "own/%s%s"' % ('' if m[1] else 'ships/', m[2]), text)
        open(out + '/own/ships/' + f, 'w', encoding='utf-8', newline='\n').write(text)
    exe = os.path.join(out, 'radar_date_test.exe'); ext = '.obj' if os.name == 'nt' else '.o'
    touched = {RULE: ('radar_date_test.cpp', CODE), DAYS: ('radar_date_test.cpp', CODE)}.get(plant[1], (plant[1],)) if plant else ('radar_date_test.cpp', CODE, DET)
    src = [HERE + '/radar_date_test.cpp', out + '/own/ships/' + CODE, out + '/own/ships/' + DET]; src = [f if os.path.basename(f) in touched else os.path.join(parts, os.path.basename(f)[:-4] + ext) for f in src]
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/Od', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/DNOMINMAX', '/I' + out, '/I' + C, '/I' + C + '/own/ships', '/Fo' + out + '\\', '/Fe' + exe] + src, env=toolchain.env(), capture_output=True, cwd=out)
    else:
        cc = ['g++', '-std=c++20', '-O1', '-Wall', '-Wno-unknown-pragmas', '-I' + out, '-I' + C, '-pthread']; r = subprocess.run(cc + ['-c'] + [f for f in src if f.endswith('.cpp')], capture_output=True, cwd=out)
        if r.returncode == 0: r = subprocess.run(cc + ['-o', exe] + [f if f.endswith('.o') else os.path.join(out, os.path.basename(f)[:-4] + '.o') for f in src], capture_output=True, cwd=out)
    return (exe, '') if r.returncode == 0 else (None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
def main():
    out = os.path.join(os.environ.get('RADAR_DATE_OUT') or os.path.join(C, 'obj', 't'), 'radar_date'); header = open(dates.HEADER, encoding='utf-8').read(); data = None
    wrong = sites(read) + (['mission_dates.h is not what dates.py makes of missions.tsv'] if header != dates.header(snapshot()) else [])
    if os.path.isfile(dates.DATA + dates.TABLES + 'missiontree.lua'):
        data = dates.from_data(dates.DATA); wrong += [f + ' is not what the data says: python -B dates.py --make, then look at the difference' for f in against_data(*data, header)]
    if wrong: print('FAIL radar_date:\n  ' + '\n  '.join(wrong)); return 1
    print('radar_date: tables %s' % ('equal the data in ' + dates.DATA if data else 'equal their snapshots (no data here to compare with)'))
    exe, text = build(out)
    if not exe: print('radar_date: does not build\n' + text); return 1
    run = lambda exe, mode: subprocess.run([exe, mode, HERE], capture_output=True, text=True)
    for mode in ('off', 'on'):
        r = run(exe, mode); print(r.stdout.strip())
        if r.returncode: return 1
    if '--plant' not in sys.argv: return 0
    missed = [w for f, w in SITES if not sites(lambda g: read(g).replace(w, '') if g == f else read(g))]
    if not sites(lambda g: read(g).replace('::radar_date::startFromScene();', '').replace('exe::SceneDatabase_RegisterEntityClasses();', '::radar_date::startFromScene();') if g == LOAD else read(g)): missed.append('the day is set after the scripts')
    rows = snapshot(); new = rows + [('NEW01', 'missions/usn/new', 19430101, 'New')]
    if header == dates.header(new): missed.append('a new mission in the tree')
    late = header.replace('alt_coral", 1942', 'alt_coral", 1944')
    if late == header or late == dates.header(rows): missed.append('a day of two years later')
    if data and not against_data(new, data[1], data[2], header): missed.append('a new mission in the data')
    if data and not against_data(data[0], data[1][:-1], data[2], header): missed.append('a class lost its radar in the data')
    for plant in PLANTS:
        exe, text = build(out + '_plant', plant, out)
        if not exe: missed.append(plant[0] + ' (' + text[-300:] + ')'); continue
        failed = [run(exe, mode).returncode for mode in ('off', 'on')]; print('plant %-36s -> %s' % (plant[0], 'caught' if 1 in failed else 'NOT CAUGHT %s' % failed))
        if 1 not in failed: missed.append(plant[0])
    if missed: print('FAIL: plants not caught: ' + '; '.join(missed)); return 1
    print('radar_date: %d plants caught' % (len(PLANTS) + len(SITES) + 3 + 2 * bool(data))); return 0
if __name__ == '__main__': sys.exit(main())
