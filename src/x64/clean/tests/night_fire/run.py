# run.py - from how far a computer ship opens fire at night ([realism] night_fire; own/weapons/night_fire.h and the data of tools/sub/fx/zz_realism_z_night_fire.lua).
# Builds and runs night_fire_test.cpp; no game.
#   python -B src/x64/clean/tests/night_fire/run.py            key off = the game, key on = the rule; the data against history; the game's code asks the rule at its places
#   python -B src/x64/clean/tests/night_fire/run.py --plant    the same, then each fault below must fail (player.py runs this). Linux: the same with g++
import os, posixpath, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
OWN = 'src/x64/clean/own/'
RULE, LOOK, REAL, NEAR, DATA = OWN + 'weapons/night_fire.h', OWN + 'weapons/night_look.h', OWN + 'weapons/realism.h', OWN + 'weapons/approach.h', 'tools/sub/fx/zz_realism_z_night_fire.lua'
PLANTS = [('no limit by sight', RULE, r': std::min\(sees \* t\.sight, t\.most\);', ': kAnyMetres;'), ('the share is not asked', RULE, r'sees \* t\.sight', 'sees'), ('star shells make a day', RULE, r'std::min\(sees \* t\.sight, t\.most\)', 'sees * t.sight'),
          ('blind when the row cannot say', RULE, r'sees < 0\.0f \? kAnyMetres', 'sees < 0.0f ? 0.0f'), ("another ship's echo is enough", RULE, r' && detection::holds\(ship, target, 1u << realism::kRadar\) == 0', ' && false'),
          ('eyes for radar', RULE, r'1u << realism::kRadar', '1u << realism::kVision'), ('the captain forgets his radar', RULE, r' && !inTheDark && detection', ' && detection'),
          ('radar without fire control', RULE, r'!radar_date::firesByRadarOn\(classId, date\)', '!radar_date::rowOf(classId)'), ('the day is not asked', RULE, r' && r->from <= \(date \? date : kUndated\)', ''),
          ('no day = no row', RULE, r'\(date \? date : kUndated\)', 'date'), ('the type is not asked', RULE, r'\(r->type == realism::kOtherType \|\| r->type == type\) && ', ''),
          ('any navy', RULE, r'r->navy == navy && ', ''), ('modern ships cut', RULE, r'if \(navy == radar_date::kLater\) return kAnyMetres;', ''), ('the captain stays outside', RULE, r'std::min\(wanted', 'std::max(wanted'),
          ('one navy moves', RULE, r'"RoyalNavy", "German"', '"German", "RoyalNavy"'), ('a typo is taken', RULE, r'row\.navy < 0 \|\| ', ''), ('the key is not asked', RULE, r'realism::settings\(\)\.nightFire && table', 'table'),
          ('no table is a table', RULE, r' && table\(\)\.loaded\.load\(std::memory_order_acquire\)', ''), ('the nearer of the two', LOOK, r'std::max\(sight, radar\)', 'std::min(sight, radar)'),
          ("another target's look", LOOK, r'id == target && ', ''), ('looks once', LOOK, r'kKeep = 0\.25f', 'kKeep = 1.0e9f'), ('fire counts by day', REAL, r'settings\(\)\.nightFire && atNight\(day\)', 'settings().nightFire'),
          ('fire without the key', REAL, r'settings\(\)\.nightFire && atNight\(day\)', 'atNight(day)'), ('a fire that is out', REAL, r' && fireSeconds > 0\.0f', ''),
          ('as impatient as by day', NEAR, r'kAtNight = 420\.0f', 'kAtNight = 120.0f'), ('waits for ever', NEAR, r'closing \* patience > distance - opening', 'true'), ('days of eight digits', RULE, r'kCentury = 19000000', 'kCentury = 0'), ('Savo by radar', DATA, r'(Navy = "UsShip", From = )421001(, Metres = 2480)', r'\g<1>420701\2'), ('Japan by radar in 1942', DATA, r'(Navy = "Japanese", From = )440901', r'\g<1>421001'),
          ('the Royal Navy is forgotten', DATA, r'\t\t\{ Navy = "RoyalNavy"[^\n]*\n', ''), ('a PT boat with fire control', DATA, r'Navy = "UsSubmarine"', 'Navy = "UsPtBoat"'), ('history metres for game metres', DATA, r'Metres = 5270', 'Metres = 17000'),
          ('no limit in the data', DATA, r'Most = 3720', 'Most = 12000'), ('as far as the lookout', DATA, r'Sight = 0\.6', 'Sight = 1.0'), ('a navy that does not exist', DATA, r'Navy = "Japanese"', 'Navy = "Japan"')]
GUN, FIRE, RING, SEES, HOOK, READ = OWN + 'weapons/gunners.h', OWN + 'weapons/gun_fire.h', OWN + 'ai/gun_ring.cpp', OWN + 'ships/detection.cpp', 'src/game/units/sensor/hook/hook/sensorshadow.cpp', OWN + 'weapons/racks/launch.cpp'
SITES = [(OWN + 'weapons/artillery_crew.h', 'takeBackLeave(crew, target, point);'), (OWN + 'weapons/artillery_crew.h', 'crew->mayFireSoon = gun->salvo = 0;'), (GUN, 'if (!mayFireAtNight(unit, target, distance, range)) return false;'), (GUN, '!isKind(target, kShip) || !isNightNow()) return true;'), (GUN, 'isPrimary && distance < range && !own.approach.isWorthWaiting('),
         (GUN, 'realism::Approach::kAtNight) &&'), (RING, 'holdAtNight(ring, fighting(ring->ship())->longRange'), (RING, 'targetOf(ring), true)'), (SEES, 'realism::fireFactor(p.day, p.fireSeconds)'), (SEES, 'if (!p.inTheDark) f.vision *='),
         (HOOK, 'float sightMetres(const void* observer'), (HOOK, 'if (detection::needsFire(p))'), (READ, 'ShipGlobals'), (READ, 'readNightFire(ship)'), (FIRE, 'hooks::happened(hooks::kNightFire)'),
         (OWN + 'script/feature_hooks.h', 'night_fire'), ('config/game/bsp_ultra.ini', '\nnight_fire=1\n'), ('tools/sub/install_sub_fx.py', 'zz_realism_z_night_fire.lua')]
def read(f): return open(os.path.join(REPO, f), encoding='utf-8', newline=None).read()
def rows(text):
    """the data file as the test reads it: comments off, one line per row"""
    code = re.sub(r'--[^\n]*', '', text); out = ['%s %s' % (k, re.search(r'\b%s = ([\d.]+)' % k, code)[1]) for k in ('Sight', 'Most')]
    for body in re.findall(r'\{ (Navy = [^{}]*) \}', code):
        f = dict(re.findall(r'(\w+) = "?([\w.]+)"?', body)); out.append('%s %s %s %s' % (f['Navy'], f.get('Type', '-'), f['From'], f['Metres']))
    return out
def sites(read):
    bad = ['%s: lost "%s"' % (f, w.strip()) for f, w in SITES if w not in read(f)]
    least = re.search(r'"ShipGlobals\.RealismNightFire", (\d+),', read(OWN + 'script/feature_tables.h'))
    if not least or int(least[1]) != len(rows(read(DATA))): bad.append('feature_tables.h: wants %s entries of RealismNightFire, the data has %d' % (least and least[1], len(rows(read(DATA)))))
    return bad
def build(out, plant=None):
    """the test with one plant: the file it changes stands before the tree's own on the include path"""
    shutil.rmtree(out, ignore_errors=True); todo, done = [RULE, NEAR], set()
    while todo:                                                            # the rule and all that it includes, every include by its full name: only these copies are seen
        f = todo.pop(); text = read(f)
        if f in done: continue
        done.add(f)
        if plant and plant[1] == f:
            text, n = re.subn(plant[2], plant[3], text)
            if n != 1: return None, 'the text to break is there %d times' % n
        def full(m):
            for g in (posixpath.normpath(posixpath.join(posixpath.dirname(f), m[1])), 'src/x64/clean/' + m[1]):
                if g.startswith(OWN) and os.path.exists(os.path.join(REPO, g)): todo.append(g); return '#include "%s"' % g[len('src/x64/clean/'):]
            return m[0]
        text = re.sub(r'#include "([^"]+)"', full, text); to = out + f[len('src/x64/clean'):]; os.makedirs(os.path.dirname(to), exist_ok=True); open(to, 'w', encoding='utf-8', newline='\n').write(text)
    if plant and plant[1] not in done: return None, 'the rule does not include it'
    exe = os.path.join(out, 'night_fire_test.exe'); src = [HERE + '/night_fire_test.cpp']; inc = [out, C]
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/Od', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/DNOMINMAX'] + ['/I' + i for i in inc] + ['/Fo' + out + '\\', '/Fe' + exe] + src, env=toolchain.env(), capture_output=True, cwd=out)
    else: r = subprocess.run(['g++', '-std=c++20', '-O0', '-Wall', '-Wno-unknown-pragmas'] + ['-I' + i for i in inc] + ['-pthread', '-o', exe] + src, capture_output=True)
    return (exe, '') if r.returncode == 0 else (None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
def main():
    out = os.path.join(os.environ.get('NIGHT_FIRE_OUT') or os.path.join(C, 'obj', 't'), 'night_fire'); wrong = sites(read)
    if wrong: print('FAIL night_fire:\n  ' + '\n  '.join(wrong)); return 1
    exe, text = build(out)
    if not exe: print('night_fire: does not build\n' + text); return 1
    run = lambda exe, mode, data: subprocess.run([exe, mode], input='\n'.join(rows(data)), capture_output=True, text=True)
    for mode in ('off', 'on'):
        r = run(exe, mode, read(DATA)); print(r.stdout.strip())
        if r.returncode: return 1
    if '--plant' not in sys.argv: return 0
    missed = ['site: ' + w for f, w in SITES if not sites(lambda g: read(g).replace(w, '') if g == f else read(g))]
    if not sites(lambda g: re.sub(r'\n[^\n]*From = 441001[^\n]*', '', read(g)) if g == DATA else read(g)): missed.append('a row less than the program wants')
    for plant in PLANTS:
        data, use = read(DATA), exe
        if plant[1] == DATA:
            data, n = re.subn(plant[2], plant[3], data)
            if n != 1: missed.append('%s (the text to break is there %d times)' % (plant[0], n)); continue
        else:
            use, text = build(out + '_plant', plant)
            if not use: missed.append(plant[0] + ' (' + text[-300:] + ')'); continue
        failed = [run(use, mode, data).returncode for mode in ('off', 'on')]; print('plant %-32s -> %s' % (plant[0], 'caught' if 1 in failed else 'NOT CAUGHT %s' % failed))
        if 1 not in failed: missed.append(plant[0])
    if missed: print('FAIL: plants not caught: ' + '; '.join(missed)); return 1
    print('night_fire: %d plants caught' % (len(PLANTS) + len(SITES) + 1)); return 0
if __name__ == '__main__': sys.exit(main())
