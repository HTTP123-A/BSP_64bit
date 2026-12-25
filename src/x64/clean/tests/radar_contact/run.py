# run.py - what a computer ship does with an echo on its radar ([realism] radar_contact; own/ships/radar_contact.h), which day a class may fire by radar
# (radar_date.h kFireControls), and how the radar of that day sees through smoke (lua_sys_ch.h SmokeV2RadarQ). Builds and runs radar_contact_test.cpp; no game.
#   python -B src/x64/clean/tests/radar_contact/run.py            keys off = the game, keys on = the rule; the game's code asks the rule at its places
#   python -B src/x64/clean/tests/radar_contact/run.py --plant    the same, then each fault below must fail (player.py runs this). Linux: the same with g++
import os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
RULE, DATES, DAY, SMOKE = 'src/x64/clean/own/ships/radar_contact.h', 'src/x64/clean/own/ships/radar_date.h', 'src/x64/clean/own/ships/radar_date.cpp', 'src/game/script/lua/include/lua_sys_ch.h'
PLANTS = [('fires at any echo', RULE, r'c\.onOwnRadar && hasFireControl', 'c.onOwnRadar'), ("fires at another ship's echo", RULE, r'c\.onOwnRadar && hasFireControl', 'hasFireControl'),
          ('no fire by radar', RULE, r' \|\| \(c\.onOwnRadar && hasFireControl\)', ''), ('planes too', RULE, r'c\.isEnemyShip && c\.level', 'c.level'),
          ('goes for what others hold', RULE, r'isUnseen\(c\) && c\.onOwnRadar', 'isUnseen(c)'), ('an echo counts as seen', RULE, r'kRecognised = 2', 'kRecognised = 1'),
          ('depth charges need eyes', RULE, r'category != kDepthCharge && ', ''), ('the key is not asked', RULE, r'"radar_contact", 0\) != 0', '"radar_contact", 0) >= 0'),
          ('fire control for Japan in 1942', DATES, r'\{kJapanese,    19440901\}', '{kJapanese,    19420901}'), ('Savo by radar', DATES, r'\{kUsShip,      19421001\}', '{kUsShip,      19420701}'),
          ('destroyers with the cruisers', DATES, r'\{kUsDestroyer, 19430601\},( +)// FD', r'{kUsDestroyer, 19421001},\1// FD'), ('a family is lost', DATES, r'\{kRoyalNavy,   19430101\},', ''),
          ('a class without radar fires', DATES, r'if \(!row\) return false;', 'if (!row) return true;'), ('the day of the mission before', DAY, r'    g_mission\.date = kNotDated;\n', ''),
          ('the day is not set', DAY, r'        g_mission\.date = day->date;\n', ''),
          ('smoke forgets the day', SMOKE, r'q = std::min\(q, M::Div', 'q = std::max(q, M::Div'), ('smoke over 8 km again', SMOKE, r'c\.Num\(c\.Call\("luaSmokeV2RadarFull", \{\}, 1\)\)', '8000.0'),
          ('smoke asks every time', SMOKE, r'    c\.SetFieldNum\(u, "SmokeRadarQ", q\);\n', ''), ('smoke does not know the name', SMOKE, r'c\.Field\(u, "Name"\)', 'c.Field(u, "Class")')]
AIM, SEARCH, GLUE, LUA, INI = 'src/x64/clean/own/ai/gunnery_rules.cpp', 'src/x64/clean/own/ai/squadron_targets.cpp', 'src/x64/clean/own/ai/radar_contacts.h', 'src/game/script/lua/lua_sys_feature.cpp', 'config/game/bsp_ultra.ini'
SITES = [(AIM, 'if (!mayFireUnseen(unit, category, target)) return false;'), (SEARCH, 'if (::radar_contact::isOn() && !search->best) searchEchoes(search);'), (SEARCH, 'search->reach = 1.0e6f;'), (SEARCH, 'closesOnContact(search->self.get(), target)'),
         (GLUE, '!isLedByComputer(ship)) return true;'), (GLUE, 'if (!radar_contacts::isNight()) return true;'), (GLUE, 'radar_contacts::isNight() && ::radar_contact::closesOn('), (GLUE, 'if (!::radar_contact::isOn() ||'), (LUA, 'luab::Add("SurfaceRadarMost", &SurfaceRadarMost);'),
         (LUA, 'radar_date::mostNow('), (INI, '\nradar_contact=1\n')]
def read(f): return open(os.path.join(REPO, f), encoding='utf-8', newline=None).read()
CHEAP = ['!::radar_contact::isOn()', '!isLedByComputer(ship)', '!radar_contacts::isNight()', 'contactOf(ship, target, reconLevel(target))']   # asking the own radar is a whole pass over the sensors, for every gun of every ship that has a target: last, and never by day
def order(read):
    body = read(GLUE).split('inline bool mayFireUnseen(', 1)[-1]; at = [body.find(w) for w in CHEAP]
    return [] if -1 not in at and at == sorted(at) else ['%s: mayFireUnseen must ask in this order: %s' % (GLUE, ', '.join(CHEAP))]
def sites(read): return ['%s: lost "%s"' % (f, w.strip()) for f, w in SITES if w not in read(f)] + order(read)
def build(out, plant=None):
    """the test with one plant: the file it changes stands before the tree's own on the include path"""
    shutil.rmtree(out, ignore_errors=True); os.makedirs(out + '/own/ships'); day = os.path.join(REPO, DAY); q = '"%s"'
    if plant:
        text, n = re.subn(plant[2], plant[3], read(plant[1]))
        if n != 1: return None, 'the text to break is there %d times' % n
        name = plant[1].split('/')[-1]; to = out + ('/' + name if plant[1] == SMOKE else '/own/ships/' + name)
        text = re.sub(r'#include "\.\./', '#include "own/', text); open(to, 'w', encoding='utf-8', newline='\n').write(text)
        if plant[1] == DAY: day = to
    if not plant or plant[1] != DAY:                                       # radar_date.cpp takes radar_date.h from its own folder first: a copy sees the planted one
        text = re.sub(r'#include "\.\./', '#include "own/', read(DAY)).replace('#include "radar_date.h"', '#include "own/ships/radar_date.h"'); day = out + '/radar_date.cpp'; open(day, 'w', encoding='utf-8', newline='\n').write(text)
    if plant and plant[1] == DATES: open(out + '/own/ships/mission_dates.h', 'w', encoding='utf-8', newline='\n').write(read('src/x64/clean/own/ships/mission_dates.h'))
    if plant and plant[1] == DAY: text = open(day, encoding='utf-8').read().replace('#include "radar_date.h"', '#include "own/ships/radar_date.h"'); open(day, 'w', encoding='utf-8', newline='\n').write(text)
    exe = os.path.join(out, 'radar_contact_test.exe'); src = [HERE + '/radar_contact_test.cpp', day]; inc = [out, C, REPO + '/src/game/script/lua/include']
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/Od', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/DNOMINMAX'] + ['/I' + i for i in inc] + ['/Fo' + out + '\\', '/Fe' + exe] + src, env=toolchain.env(), capture_output=True)
    else: r = subprocess.run(['g++', '-std=c++20', '-O0', '-Wall', '-Wno-unknown-pragmas'] + ['-I' + i for i in inc] + ['-pthread', '-o', exe] + src, capture_output=True)
    return (exe, '') if r.returncode == 0 else (None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
def main():
    out = os.path.join(os.environ.get('RADAR_CONTACT_OUT') or os.path.join(C, 'obj', 't'), 'radar_contact'); wrong = sites(read)
    if wrong: print('FAIL radar_contact:\n  ' + '\n  '.join(wrong)); return 1
    exe, text = build(out)
    if not exe: print('radar_contact: does not build\n' + text); return 1
    run = lambda exe, mode: subprocess.run([exe, mode], capture_output=True, text=True)
    for mode in ('off', 'on'):
        r = run(exe, mode); print(r.stdout.strip())
        if r.returncode: return 1
    if '--plant' not in sys.argv: return 0
    import echo_judge                                                       # the judge of the flight (echo_tail.lua): offline nothing shows that a ship really goes
    if echo_judge.selftest(): return 1
    missed = ['site: ' + w for f, w in SITES if not sites(lambda g: read(g).replace(w, '') if g == f else read(g))]
    night = '    if (!radar_contacts::isNight()) return true;'; first = lambda t: t.replace(night, '    // later').replace("    const bool may = ::radar_contact::mayFireAt(", night + '\n    const bool may = ::radar_contact::mayFireAt(')
    if not order(lambda f: first(read(f)) if f == GLUE else read(f)): missed.append('the radar is asked by day too')   # as it was up to 25.12
    for plant in PLANTS:
        exe, text = build(out + '_plant', plant)
        if not exe: missed.append(plant[0] + ' (' + text[-300:] + ')'); continue
        failed = [run(exe, mode).returncode for mode in ('off', 'on')]; print('plant %-32s -> %s' % (plant[0], 'caught' if 1 in failed else 'NOT CAUGHT %s' % failed))
        if 1 not in failed: missed.append(plant[0])
    if missed: print('FAIL: plants not caught: ' + '; '.join(missed)); return 1
    print('radar_contact: %d plants caught' % (len(PLANTS) + len(SITES))); return 0
if __name__ == '__main__': sys.exit(main())
