# run.py - is it night? (own/mission/day_clock.h, [realism] scene_hour=1): builds and runs day_clock_test.cpp; no game, no install.
#   python -B src/x64/clean/tests/day_clock/run.py            every scene of the game (scenes.tsv) through the rule and through every user of the clock
#   python -B src/x64/clean/tests/day_clock/run.py --plant    the same, then each fault below put into a copy of the source must fail (player.py runs this)
# It also looks at the game: the hour is set after the scene is read and before the scripts, in a row that runs; every user asks day_clock::now, and nobody
# reads the hour on its own. With the game's data at hand (BSP_DATA) it holds scenes.tsv against the scene files. Linux: the same file with g++ (python3).
import glob, os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, HERE); import scenes
OWN = 'src/x64/clean/own/'; LOAD = OWN + 'generated_scene/h4dfb70_01.cpp'; HOOK = 'src/game/units/sensor/hook/hook/sensorshadow.cpp'
PARTS = ['mission/day_clock.cpp', 'mission/day_clock.h', 'weapons/realism.h', 'weapons/torpedo_sight.h']                       # copied, so that a plant can break them
H, CPP, R = 'mission/day_clock.h', 'mission/day_clock.cpp', 'weapons/realism.h'
PLANTS = [('a night scene stays at noon', CPP, 'if (start.moves) clock->hour = start.hour;', ''),
          ('the fog in linear light is taken as it is', CPP, 'std::pow(v, 1.0f / 2.2f)', 'v'),
          ('the sun is not looked at', CPP, 'scene.sunLength > 0', 'false'),
          ('the wrong field of the record', CPP, 'FIELD(0xA10, Fog, fog)', 'FIELD(0xA20, Fog, fog)'),
          ('a limit that takes in dim days', H, 'kDarkHorizon = 0.15f', 'kDarkHorizon = 0.30f'),
          ('a limit that leaves nights out', H, 'kDarkHorizon = 0.15f', 'kDarkHorizon = 0.08f'),
          ('night starts at dusk', H, 'kMidnight = 0.0f', 'kMidnight = 20.0f'),
          ('the known hours are not used', H, 'if (key == known.scene)', 'if (false && key == known.scene)'),
          ('a known hour of no scene', H, 'bsm_05_raid_on_balikpapan', 'bsm_05_raid_on_balikpapan_x'),
          ('the key does not count', CPP, 'if (!realism::settings().sceneHour) return;', ''),
          ('script cut and night multiplied', R, 'return share < cut ? share / cut : 1.0f;', 'return share;'),
          ('night ends the map ring only', R, 'return radius * sensorRangeFactor(kVision, day)', 'return radius * (atNight(day) ? 0.5f : 1.0f)'),
          ('lookouts with a night of their own', 'weapons/torpedo_sight.h', 'l.night && o.side', 'l.daylight < 0.1f && o.side')]
SITES = [(LOAD, ['::day_clock::startFromScene();']), (HOOK, ['day_clock::now(p.day);']), (OWN + 'ai/gun_ring.cpp', ['return day_clock::now(clock) ? realism::sightNow(clock) : 1.0f;']),
         (OWN + 'weapons/torpedo_sight.cpp', ['if (day_clock::now(clock)) l = lightOf(clock);']),
         (OWN + 'fx/night_light.cpp', ['return day_clock::now(clock) && ::realism::atNight(clock);']), (OWN + 'generated_menu/h5a9db0_01.cpp', ['::day_clock::now(day);'])]
# the exe's own functions, translated: they set or print the clock (WeatherConfig_*, SetDayTime, GetDayTime) and decide nothing; exe_fields.h: the layout of its objects
TRANSLATED = re.compile(r'/(generated|lanec|auto)[^/]*/|/exe/|/shared/exe_fields\.h$')
OWN_READER = [(r'\bDayClock\s*(?:\w+\s*)?[{(]\s*[^{}()\s]', 'fills a DayClock itself'), (r'(?:->|\.)(?:morningStart|morningEnd|eveningStart|eveningEnd|nightVisibility)\b', 'reads the hours of the clock'),
              (r'0x21C4\b[^\n]*(?:hour|0x0?4\b)', 'reads the hour at [game+21C4h]'), (r'\bdayClockNow\b|\bdayOf\s*\(', 'has an old reader')]
READERS = ('mission/day_clock.cpp', 'weapons/realism.h')
def read(f):
    f = os.path.join(REPO, f); return open(f, encoding='utf-8', errors='replace', newline=None).read() if os.path.exists(f) else ''
def code(t): return re.sub(r'//[^\n]*', '', t)
def tree(): return [os.path.relpath(f, REPO).replace('\\', '/') for top in (OWN, 'src/game/units/sensor') for e in ('cpp', 'h') for f in glob.glob(os.path.join(REPO, top, '**', '*.' + e), recursive=True)]
def second_readers(files, read):
    out = []
    for f in files:
        if f.startswith(OWN) and f[len(OWN):] in READERS or TRANSLATED.search('/' + f) and '/h5a9db0_01.' not in f: continue
        t = code(read(f)); out += ['%s %s: use day_clock::now and realism.h' % (f, why) for rule, why in OWN_READER if re.search(rule, t)]
    return out
def sites(read):
    bad = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in code(read(f))]
    body = code(read(LOAD)); order = [body.rfind(x) for x in ('exe::Game_ConstructGlobalSubsystems(self);', '    readScene(self, frame);', '::day_clock::startFromScene();', '    runScripts(self, frame);')]
    if -1 in order or order != sorted(order): bad.append('%s: the hour must be set after readScene and before runScripts' % LOAD)
    if not re.search(r'^004DFB70=1\s*$', read('config/game/replace.ini'), re.M): bad.append('replace.ini: 004DFB70=1 is gone, the row that sets the hour does not run')
    if not re.search(r'^scene_hour=1\s*$', read('config/game/bsp_ultra.ini'), re.M): bad.append('bsp_ultra.ini: [realism] scene_hour=1 is gone')
    return bad
def table(out):
    """scenes.tsv with the light that the sea table names; a scene without a row there ("-", the newest missions) must be a day scene by the rule"""
    sea, rows, bad = scenes.sea_presets.read()[1], scenes.read(), []
    bad += ['sea_presets.tsv has the scene %s, scenes.tsv does not (scenes.py --make)' % k for k in sea if k != '*' and k not in {r[0] for r in rows}]
    path = os.path.join(out, 'rows.tsv'); open(path, 'w', encoding='utf-8', newline='\n').write(''.join('\t'.join(r + [sea.get(r[0], {}).get('time', '-')]) + '\n' for r in rows))
    return path, bad
def build(out, change=None):
    shutil.rmtree(out, ignore_errors=True)
    for part in PARTS:
        t = read(OWN + part)
        if change and change[0] == part:
            if t.count(change[1]) != 1: return None, 'the text to break is there %d times' % t.count(change[1])
            t = t.replace(change[1], change[2])
        home = part.split('/')[0]; t = re.sub(r'#include "(\.\./)?((?:\w+/)?\w+\.h)"', lambda m: '#include "own/%s%s"' % ('' if m[1] else home + '/', m[2]), t)
        f = os.path.join(out, 'own', part); os.makedirs(os.path.dirname(f), exist_ok=True); open(f, 'w', encoding='utf-8', newline='\n').write(t)
    exe = os.path.join(out, 'day_clock_test.exe'); files = [os.path.join(HERE, 'day_clock_test.cpp'), os.path.join(out, 'own', CPP)]
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/Od', '/fp:precise', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/DNOMINMAX', '/I' + out, '/I' + C, '/I' + os.path.join(os.path.dirname(C), 'runtime'), '/Fo' + out + '\\', '/Fe' + exe] + files
        r = subprocess.run(cmd, env=toolchain.env(), capture_output=True, cwd=out)
    else:
        words = [C + '/linux/native/inc', '-include', C + '/linux/native/compat_gcc.h', '-include', C + '/pre_x64.h']            # as linux/boot/rows.mk builds own/
        r = subprocess.run(['g++', '-std=c++20', '-O0', '-w', '-fwrapv', '-fno-strict-aliasing', '-I' + words[0]] + words[1:] + ['-I' + out, '-I' + C, '-pthread', '-o', exe] + files, capture_output=True, cwd=out)
    return (exe, '') if r.returncode == 0 else (None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
def run(exe, rows):
    text = ''; code = 0
    for more in ([], ['off']):
        r = subprocess.run([exe, rows] + more, capture_output=True, timeout=60); text += r.stdout.decode('utf-8', 'replace'); code = code or r.returncode
    return code, text
def main():
    top = os.path.join(os.environ.get('DAY_CLOCK_OUT') or os.path.join(C, 'obj', 't'), 'day_clock'); os.makedirs(top, exist_ok=True)
    files = tree(); rows, wrong = table(top); wrong += sites(read) + second_readers(files, read)
    data = scenes.sea_presets.DATA
    if os.path.isdir(os.path.join(data, 'universe', 'scenes')): wrong += scenes.differences(data, scenes.read())
    else: print('day_clock: no scene files at %s: scenes.tsv is taken as it is' % data)
    if wrong: print('FAIL day_clock:\n  ' + '\n  '.join(wrong[:30])); return 1
    exe, text = build(os.path.join(top, 'good'))
    if not exe: print('FAIL day_clock: does not compile\n' + text); return 1
    status, text = run(exe, rows); print(text.rstrip())
    if status: return 1
    if '--plant' not in sys.argv: return 0
    missed = []
    for i, (what, part, old, new) in enumerate(PLANTS):
        exe, text = build(os.path.join(top, 'plant'), (part, old, new))
        if not exe: missed.append('%s (not built: %s)' % (what, text[-300:]))
        elif run(exe, rows)[0] != 1: missed.append(what)
    put = lambda name, change: (lambda f: change(read(f)) if f == name else read(f))
    second = OWN + 'fx/night_light.cpp'
    for what, found in (
        ('a second reader', second_readers(files, put(second, lambda t: t + '\nbool g() { ::realism::DayClock c{rdg<float>(x + 4)}; return true; }\n'))),
        ('a night of its own by the hours', second_readers(files, put(second, lambda t: t + '\nbool g(const Clock* c) { return c->hour > c->eveningEnd; }\n'))),
        ('the hour set after the scripts', sites(put(LOAD, lambda t: t.replace('    ::day_clock::startFromScene();', '').replace('    runScripts(self, frame);', '    runScripts(self, frame);\n    ::day_clock::startFromScene();')))),
        ('the hour not set at all', sites(put(LOAD, lambda t: t.replace('    ::day_clock::startFromScene();', '')))),
        ('the row is off', sites(put('config/game/replace.ini', lambda t: t.replace('\n004DFB70=1', '\n004DFB70=0')))),
        ('the key is off', sites(put('config/game/bsp_ultra.ini', lambda t: t.replace('\nscene_hour=1', '\nscene_hour=0'))))):
        if not found: missed.append(what)
    print('day_clock plants: %s' % ('NOT caught: ' + '; '.join(missed) if missed else 'all %d caught' % (len(PLANTS) + 6))); return 1 if missed else 0
if __name__ == '__main__': sys.exit(main())
