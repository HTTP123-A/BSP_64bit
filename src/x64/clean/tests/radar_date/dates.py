# dates.py - the day of every mission, from the game's own mission tree (scripts/datatables/missiontree.lua: ["date"] = { y, m, d }), and which class has a
# surface radar (datatables/autoload/zz_realism_x_recon.lua). Used by run.py.
#   python -B dates.py --make [DATA]    writes own/ships/mission_dates.h, missions.tsv, classes.tsv, scene_names.tsv from a data stage (default D:/BSP_work/b2011/data_B2011)
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); HEADER = C + '/own/ships/mission_dates.h'
DATA = os.environ.get('RADAR_DATE_DATA') or 'D:/BSP_work/b2011/data_B2011'; TABLES = '/overlay/scripts/datatables/'
# reviewed: where the date of the tree is not the day of the battle. id -> (date, why)
REVIEWED = {'PRCP02': (19421112, 'the tree says 12.2.1942; the battles for the field were fought in October and November 1942')}
# missions of a branch that is not in the data yet (newmis3 16c9d3872: tools/newmis/r3_*.py), as its tree will have them; their row is here before they are
AHEAD = [('WW2JAVA', 'missions/newmis/ww2_java_sea', 19420227, ''), ('WW2CESP', 'missions/newmis/ww2_cape_esperance', 19421011, ''), ('WW2KMDR', 'missions/newmis/ww2_komandorski', 19430326, ''),
         ('WW2TRUK', 'missions/newmis/ww2_truk', 19440217, '')]
AHEAD_SHIPS = {('missions/newmis/ww2_cape_esperance', 'Helena'): 'Brooklyn', ('missions/newmis/ww2_cape_esperance', 'Boise'): 'Brooklyn', ('missions/newmis/ww2_komandorski', 'Richmond'): 'Omaha'}
def not_dated(ident, scene):
    """missions that are no battle of a day; their dates in the tree are fillers (1940-09-08, 2007-02-10, 1942-05-04)"""
    if scene.startswith('traininggrounds/'): return 'training'
    if scene.startswith('missions/multi/'): return 'multiplayer map'
    return None
def missions(text):
    """[(id, scene key as day_clock.h keyOf, yyyymmdd of the tree or 0, name)]"""
    text = re.sub(r'--\[(=*)\[.*?\]\1\]', '', text, flags=re.S); text = '\n'.join(re.sub(r'^((?:[^"\n]|"(?:\\.|[^"\\\n])*")*?)--.*$', r'\1', l) for l in text.split('\n'))
    ids = list(re.finditer(r'\["id"\]\s*=\s*"([^"]*)"', text)); out = []
    for i, m in enumerate(ids):
        block = text[m.start():ids[i + 1].start() if i + 1 < len(ids) else len(text)]; s = re.search(r'\["sceneFile"\]\s*=\s*(sceneFilePath\w*\s*\.\.\s*)?"([^"]*)"', block)
        if not s: continue
        key = re.sub(r'^universe/scenes/', '', re.sub(r'\.scn\s*$', '', s[2].replace('\\', '/').lower().strip()))
        if s[1] and not key.startswith('missions/'): key = 'missions/' + key
        d = re.search(r'\["date"\]\s*=\s*\{\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)', block); n = re.search(r'\["name"\]\s*=\s*"((?:\\.|[^"\\])*)"', block)
        out.append((m[1], re.sub(r'^realistic/', '', key), int('%04d%02d%02d' % tuple(map(int, d.groups()))) if d else 0, n[1] if n else ''))
    return out
def dated(rows):
    """[(scene, date or 0, ids, comment)], one row a scene. A multiplayer entry (its id is a number) on a campaign scene takes the day of the campaign mission"""
    out = {}; rows = rows + [r for r in AHEAD if r[1] not in {x[1] for x in rows}]
    for ident, scene, date, name in sorted(rows, key=lambda r: r[0].isdigit()):
        why = not_dated(ident, scene); note = ''
        if why: date = 0
        elif ident in REVIEWED: date, note = REVIEWED[ident]
        elif ident.isdigit() and scene not in out: date, why = 0, 'multiplayer only'
        if scene in out: out[scene][1].append(ident); continue
        label = re.sub(r'^(New|PRCP|LOMP|ESMP|CCP|Vanilla|Bonus) - ', '', name) if not name.startswith('FE.') and not name.endswith('.name') else ''
        out[scene] = [date, [ident], '; '.join(x for x in (label, why, note) if x)]
    return [(s, d, ids, c) for s, (d, ids, c) in sorted(out.items(), key=lambda kv: (kv[1][0] == 0, kv[1][0], kv[0]))]
def header(rows):
    lines = ['// mission_dates.h - the day of the battle of every mission: scene -> YYYYMMDD. Made by tests/radar_date/dates.py --make from the dates of the mission tree',
             '// (scripts/datatables/missiontree.lua), what-if battles by the date they are given there; its REVIEWED and not_dated say where the tree is not followed.',
             '// kNotDated = looked at, no day of its own. A scene that is not here has no mission in the tree (tests/radar_date/run.py asks for every one that has).',
             '#pragma once', '#include <string_view>', '', 'namespace radar_date {', 'constexpr int kNotDated = 0;',
             'struct MissionDate { std::string_view scene; int date; };                    // the scene as day_clock::keyOf writes it', 'inline constexpr MissionDate kMissionDates[] = {']
    for scene, date, ids, comment in dated(rows): lines.append('    {"%s", %s},' % (scene, date or 'kNotDated') + '  // %s%s' % (' '.join(ids), ': ' + comment if comment else ''))
    return '\n'.join(lines + ['};', 'constexpr const MissionDate* dateOf(std::string_view scene) {', '    for (const MissionDate& row : kMissionDates) if (row.scene == scene) return &row;', '    return nullptr;', '}', '}  // namespace radar_date', ''])
def classes(lua):
    """[(class, recon class, surface radar in metres, name)] of the classes with one"""
    radar = {int(a): float(b) for a, b in re.findall(r'^RcShip\((\d+), [\d.]+, [\d.]+, ([\d.]+)', lua, re.M)}
    radar.update({int(a): float(b) for a, b in re.findall(r'^RcSub\((\d+), [\d.]+, [\d.]+, [\d.]+, ([\d.]+)', lua, re.M)}); radar.update({int(a): float(b) for a, b in re.findall(r'^RcPlane\((\d+), \d+, ([\d.]+)', lua, re.M)})
    return sorted((int(a), int(b), radar[int(b)], n.strip()) for a, b, n in re.findall(r'^RcSet\((\d+), (\d+)[^)]*\)\s*-- (.*)', lua, re.M) if radar.get(int(b), 0) > 0)
def ships_in(scene_text):
    """names and ship classes of a scene file (the enum name of VehicleClass)"""
    out = {}
    for block in re.split(r'\nentity ', scene_text)[1:]:
        name = re.match(r'"([^"]*)"', block); kind = re.search(r'\bType = E ShipClasses : (\w+)', block)
        if name and kind: out[name[1]] = kind[1]
    return out
def own_sets():
    text = open(C + '/own/ships/radar_date.h', encoding='utf-8').read(); return re.findall(r'\{"(missions/[^"]+)", "([^"]+)"\}', text[text.index('kOwnSets[] ='):])
def read(path): return open(path, encoding='latin1', newline=None).read()
def tsv(name): return [l.rstrip('\n').split('\t') for l in open(os.path.join(HERE, name), encoding='utf-8') if l.strip() and l[0] != '#']
UNNAMED = {'982', '985', '1023'}                                       # classes whose names stay out of git: the table says 'class N'
def from_data(data):
    """the three tables as the data has them: missions, classes, scene names of kOwnSets as (scene, name, class id)"""
    m = missions(read(data + TABLES + 'missiontree.lua')); c = classes(read(data + TABLES + 'autoload/zz_realism_x_recon.lua'))
    c = [tuple(r[:3]) + ('class %s' % r[0],) + tuple(r[4:]) if str(r[0]) in UNNAMED else r for r in c]
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'day_clock')); import scenes
    files = dict(scenes.sea_presets.scenes(os.environ.get('BSP_ASSETS') or 'C:/BSP/BSP_Source/assets')); files.update(scenes.sea_presets.scenes(data + '/overlay'))
    os.environ['MK_STAGE'] = data; sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(C))), 'tools', 'missionkit')); import mklib
    enum = mklib.enums().get('ShipClasses', {})
    names = []
    for scene, name in own_sets():
        kind = ships_in(read(files[scene])).get(name) if scene in files else AHEAD_SHIPS.get((scene, name)); names.append((scene, name, enum.get(kind, kind)))
    return m, c, names
def write(name, head, rows): open(os.path.join(HERE, name), 'w', encoding='utf-8', newline='\n').write('# made by dates.py --make; see there\n# ' + head + '\n' + ''.join('\t'.join(map(str, r)) + '\n' for r in rows))
if __name__ == '__main__':
    if '--make' not in sys.argv: sys.exit(__doc__ or 'dates.py --make [DATA]')
    data = next((a for a in sys.argv[1:] if not a.startswith('--')), DATA); m, c, names = from_data(data)
    write('missions.tsv', 'id\tscene\tdate in the tree\tname', m); write('classes.tsv', 'class\trecon class\tsurface radar, m\tname', c); write('scene_names.tsv', 'scene\tname\tclass', names)
    open(HEADER, 'w', encoding='utf-8', newline='\n').write(header(m)); print('%d missions, %d classes, %d named ships' % (len(m), len(c), len(names)))
