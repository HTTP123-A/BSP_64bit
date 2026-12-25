# run.py - who sees whom (own/ships/detection.cpp in front of the game's sensor rule): builds and runs detection_test.cpp; no game, no install.
#   python -B src/x64/clean/tests/detection/run.py            keys off = the original machine code (exe_cases.tsv), keys on = the rules
#   python -B src/x64/clean/tests/detection/run.py --plant    the same, then each fault below put into a copy of the source must fail (player.py runs this)
# It also looks at the game: replace.ini runs the row "sensor" for 008048A0, no other own/ row has that address, and the row calls detection.
# Linux: the same file with g++ (python3).
import os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
OWN = C + '/own/'; ROW = REPO + '/src/game/units/sensor/'; HOOK = 'src/game/units/sensor/hook/hook/sensorshadow.cpp'
D = 'detection.cpp'; SUB = 'sub_realism.h'
PLANTS = [('night does not count', D, 'realism::sensorRangeFactor(realism::kVision, p.day) * ', ''),
          ('night shortens radar too', D, 'if (e->raw == realism::kVision) now.distSq', 'if (e->raw != realism::kSonar) now.distSq'),
          ('the factor is not squared', D, 'now.distSq *= f.vision * f.vision', 'now.distSq *= f.vision'),
          ('lookouts of the wrong ship', D, 'realism::lookoutFactor(p.observerClass, p.day);\n    if', 'realism::lookoutFactor(p.targetClass, p.day);\n    if'),
          ('the flash is lost', D, 'needsFlash(p) ? realism::flashFactor', 'false ? realism::flashFactor'), ('the fire is lost', D, 'needsFire(p) ? realism::fireFactor', 'false ? realism::fireFactor'),
          ('flash in the dark', D, 'if (!p.inTheDark) f.vision', 'f.vision'), ('star shells in the dark', D, 'if (night_light::active() && !p.inTheDark)', 'if (night_light::active())'),
          ('the reach of another sense', D, 'if (e->raw == raw) square', 'square'),
          ('radar size is lost', D, 'now.distSq *= f.radar * f.radar', 'now.distSq *= 1.0f'),
          ('light before the night factor', D, 'reconVision(lightPair(p), f.vision)', 'reconVision(lightPair(p), 1.0f)'),
          ('light does not lengthen', D, 'f.vision *= f.light;', ''),
          ('boats are not hunted', D, 'settings().sensors && isUnderWater(p)', 'settings().sensors && false'),
          ('a boat is as large at night as by day', D, 'if (p.isBoat && !isUnderWater(p)) f.vision', 'if (false) f.vision'),
          ('a periscope is halved twice', D, 'if (p.isBoat && !isUnderWater(p)) f.vision', 'if (p.isBoat) f.vision'),
          ('any ship is as small as a boat', D, 'if (p.isBoat && !isUnderWater(p)) f.vision', 'if (!isUnderWater(p)) f.vision'),
          ('night size of the observer', D, 'nightSizeFactor(p.targetClass', 'nightSizeFactor(p.observerClass'),
          ('a surfaced boat is hunted', D, 'settings().sensors && isUnderWater(p)', 'settings().sensors && p.isBoat'),
          ('a deaf boat hunt', D, 'if (hunted) now.distSq = sub_realism', 'if (false) now.distSq = sub_realism'),
          ('no sweep', D, 'if (heard == sonar_arc::kDeaf) continue;', ''),
          ('a held boat is lost abeam', D, 'if (heard == sonar_arc::kHeld) now.hasArc = 0;', ''),
          ('bearing to the wrong side', D, 'std::atan2(p.tx - p.ox, p.tz - p.oz) - p.heading', 'std::atan2(p.tx - p.ox, p.tz - p.oz) + p.heading'),
          ('sonar hears without being asked', D, ' && (kinds & (1u << e->raw))', ''),
          ('the list is copied for nothing', D, 'if (count <= 0 || (f.vision == 1.0f && f.radar == 1.0f && !hunted && std::none_of(given, given + count, isTooNew))) return {given, count};', ''),
          ('every detection is logged', D, 'if (!told.pairs.emplace(key, true).second || ++told.lines > kMostLines) continue;', 'told.pairs.emplace(key, true);'),
          ('the pairs of the mission before stay told', D, 'told.pairs.clear(); told.lines = 0; told.mission', 'told.mission'),
          ('the crew is not told', D, 'if (night_light::active()) night_light::reconSeen', 'if (false) night_light::reconSeen')]
SITES = [(HOOK, ['if (!detection::active()) return Compute(pc, in, e, n, obs, best, nullptr);', 'const detection::Factors factors = detection::factorsOf(pair);',
                 'const detection::Entries now = detection::entriesNow(pair, factors, given.first, n, in.mask);',
                 'const int found = Compute(pc, in, reinterpret_cast<const BsrEntry*>(now.first), now.count, obs, best, &held);', 'if (isPass) detection::seen(pair, factors, given, now, held);',
                 'const int found = Evaluate(pc, in, ents, n, obs, tgt, c->ocls, catT, &best, true);', 'p.observerClass = Field<int>(ocls, 0x70);', 'p.signature = in.tgtSig; }',
                 'p.factors = env * env * p.signature * (in.w74 * in.w74);', 'if (in.tgtKind8 && !in.tgtFlag922) p.factors *= in.w78 * in.w78;',
                 'if (detection::needsFlash(p)) {', 'if (detection::needsFire(p))',  'if (detection::needsHeading(p)) p.heading = HeadCb(obs);', '[0x5C / 4])(tgt, 6);',
                 'return Evaluate(pc, in, ents, n, obs, tgt, ocls, catT, &best, false) ? 1 : 0;', 'Gather(obs, tgt, senses, 1.0f, ocls, in, ents, n, begin, catT);']),
         ('src/x64/clean/own/ships/reports.cpp', ['detection::hasRules() ? detection::holds(unit, target, senses) : -1; held >= 0', '{0x804350, "ship_reports", "seesUnit"'])]
def read(f):
    f = os.path.join(REPO, f); return open(f, encoding='utf-8', errors='replace', newline=None).read() if os.path.exists(f) else ''
def sites(read):
    """the row that runs is the one with our rules"""
    bad = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in read(f)]
    ini = read('config/game/replace.ini')
    for want in (r'^sensor=1\s*$', r'^008048A0=1\s*$'):
        if not re.search(want, ini, re.M): bad.append('replace.ini: %s is gone' % want)
    if not re.search(r'^00804350:unit_entity=0', ini, re.M): bad.append('replace.ini: the port row unit_entity of 00804350 would hide ours (the HUD asks by the day ranges)')
    if re.search(r'^008048A0:sensor=0', ini, re.M): bad.append('replace.ini switches the row sensor of 008048A0 off')
    if not re.search(r'^\[sensor\]\s*\n(?:(?!\[)[^\n]*\n)*?replace=1\s*$', read('config/game/bsp_ultra.ini'), re.M): bad.append('bsp_ultra.ini: [sensor] replace=1 is gone')
    return bad
def second_body():
    """another own/ row of the same function would hide ours or be hidden by it"""
    out = []
    for dp, _, fs in os.walk(OWN):
        for f in fs:
            if f.endswith('.cpp') and re.search(r'\{\s*(?:0x0*8048A0u?|EXE_ROW\([\w:]*Recon_EvaluateSensors\))\s*,', open(os.path.join(dp, f), encoding='utf-8', errors='replace').read(), re.I): out.append(os.path.join(dp, f))
    return out
def build(out, change=None, parts=None):
    """the test with detection.cpp as it is or with one change; parts: the folder of an earlier build whose other objects are used again"""
    shutil.rmtree(out, ignore_errors=True); os.makedirs(out); text = read('src/x64/clean/own/ships/' + D)
    if change:
        if text.count(change[0]) != 1: return None, 'the text to break is there %d times' % text.count(change[0])
        text = text.replace(*change)
    text = re.sub(r'#include "(\.\./)?((?:\w+/)?\w+\.h)"', lambda m: '#include "own/%s%s"' % ('' if m[1] else 'ships/', m[2]), text)
    unit = os.path.join(out, 'detection_unit.cpp'); open(unit, 'w', encoding='utf-8', newline='\n').write(text)
    ext = '.obj' if os.name == 'nt' else '.o'; exe = os.path.join(out, 'detection_test.exe'); others = [os.path.join(HERE, 'detection_test.cpp'), ROW + 'src/sensor_eval.cpp']
    names = [os.path.splitext(os.path.basename(f))[0] + ext for f in others]; files = [unit] + ([os.path.join(parts, n) for n in names] if parts else others)
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/fp:precise', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/DNOMINMAX', '/I' + C, '/I' + C + '/own/ships', '/I' + ROW + 'include', '/Fo' + out + '\\', '/Fe' + exe] + files
        r = subprocess.run(cmd, env=toolchain.env(), capture_output=True, cwd=out)
    else:
        cc = ['g++', '-std=c++20', '-O1', '-ffp-contract=off', '-Wall', '-Wno-unknown-pragmas', '-I' + C, '-I' + ROW + 'include', '-pthread']
        r = subprocess.run(cc + ['-c'] + [f for f in files if f.endswith('.cpp')], capture_output=True, cwd=out)
        if r.returncode == 0: r = subprocess.run(cc + ['-o', exe] + [f if f.endswith('.o') else os.path.join(out, os.path.splitext(os.path.basename(f))[0] + '.o') for f in files], capture_output=True, cwd=out)
    return (exe, '') if r.returncode == 0 else (None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
def main():
    out = os.path.join(os.environ.get('DETECTION_OUT') or os.path.join(C, 'obj', 't'), 'detection'); table = os.path.join(HERE, 'exe_cases.tsv')
    wrong = sites(read) + ['a second row of 8048A0: ' + f for f in second_body()]
    if wrong: print('FAIL detection, the game side:\n  ' + '\n  '.join(wrong)); return 1
    exe, text = build(out)
    if not exe: print('detection: does not build\n' + text); return 1
    run = lambda mode: subprocess.run([exe, mode, table], capture_output=True, text=True)
    for mode in ('off', 'on'):
        r = run(mode); print(r.stdout.strip())
        if r.returncode: return 1
    if '--plant' not in sys.argv: return 0
    breaks = [('the row leaves our list out', HOOK, 'reinterpret_cast<const BsrEntry*>(now.first), now.count', 'e, n'), ('the HUD writes the log', HOOK, 'catT, &best, false)', 'catT, &best, true)'), ('the row is switched off', 'config/game/replace.ini', '\nsensor=1', '\nsensor=0')]
    missed = [what for what, f, a, b in breaks if not sites(lambda g: read(g).replace(a, b) if g == f else read(g))]
    for what, _, a, b in PLANTS:
        exe, text = build(out + '_plant', (a, b), out)
        if not exe: missed.append(what + ' (' + text[-300:] + ')'); continue
        failed = run('on').returncode; print('plant %-34s -> %s' % (what, 'caught' if failed == 1 else 'NOT CAUGHT (exit %d)' % failed))
        if failed != 1: missed.append(what)
    if subprocess.run([sys.executable, '-B', os.path.join(HERE, 'judge_flight.py'), '--selftest']).returncode: missed.append('judge_flight.py')
    if missed: print('FAIL: plants not caught: ' + '; '.join(missed)); return 1
    print('detection: %d plants caught' % (len(PLANTS) + len(breaks))); return 0
if __name__ == '__main__': sys.exit(main())
