# oob_data.py - the class facts the unit selection page needs in C++ (src/x64/clean/own/menu/order_of_battle_data.inc), read from the game's
# Lua tables: every class the game can offer as an upgrade (50A400: VehicleClass[n] with Unlock = true and Race > 0, 50EF80: and an entry
# in unitlib.lua) with its Race. The C++ side keeps the Allied side's offers to US / British / Dutch / French classes (order_of_battle_rules.h);
# planes and their carrier flag come from airgroup_data.inc (tools/airgroup/airgroup_data.py), not from here.
#   python -B tools/unitsel/oob_data.py gen   [TABLES]     TABLES = the game's scripts/datatables (default assets\tables; a release stage's
#                                                         overlay\scripts\datatables works the same: it holds the same two files)
#   python -B tools/unitsel/oob_data.py check [TABLES] [--selftest]
#       check: the .inc is what gen would write now (a class added to the tables, a race changed -> FAIL until gen runs again).
#       --selftest: plants (a row dropped, a race changed, a class added to the tables) must fail.
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'airgroup'))
import lua_tables as L
TABLES = r'C:\BSP\BSP_Source\assets\tables'
OUT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'menu', 'order_of_battle_data.inc')


def library(text):
    """class numbers of the unit library (unitlib.lua ["VehicleClass"] = n)"""
    return {int(x) for x in re.findall(r'\["VehicleClass"\]\s*=\s*(\d+)', re.sub(r'--[^\n]*', '', text))}


def offers(vc, lib):
    """{class: race} of every class 50A400 / 50EF80 can offer: Unlock = true, Race > 0, in the unit library"""
    out = {}
    for n, c in vc.items():
        race = c.get('Race')
        if c.get('Unlock') is True and isinstance(race, int) and race > 0 and n in lib: out[n] = race
    return out


def read(tables):
    vc = L.read_tables(L.read_file(os.path.join(tables, 'autoload', 'vehicleclasses.lua')), 'VehicleClass')
    return vc, library(L.read_file(os.path.join(tables, 'unitlib.lua')))


def text(rows):
    head = ('// order_of_battle_data.inc - WRITTEN BY tools/unitsel/oob_data.py gen from the game\'s Lua tables; do not edit by hand.\n'
            '// Every class the unit selection page can offer as an upgrade (VehicleClass Unlock = true, Race > 0, in unitlib.lua) and its Race\n'
            '// (global.enums Races: 1 Japan, 2 USA, 3 GB, 4 German, 5 Dutch, 6 French, 7 USSR).\n')
    return head + ''.join('OOB_CLASS(%d, %d)\n' % (n, r) for n, r in sorted(rows.items()))


def check(tables, inc_text=None):
    vc, lib = read(tables)
    want = text(offers(vc, lib)); have = inc_text if inc_text is not None else (open(OUT, encoding='utf-8').read() if os.path.exists(OUT) else '')
    if have == want: return []
    w = set(re.findall(r'OOB_CLASS\(\d+, \d+\)', want)); h = set(re.findall(r'OOB_CLASS\(\d+, \d+\)', have))
    return ['order_of_battle_data.inc is not what gen writes from %s: missing %s, extra %s' % (tables, sorted(w - h)[:8], sorted(h - w)[:8])]


def selftest(tables):
    vc, lib = read(tables); good = text(offers(vc, lib)); missed = []
    plants = {'row_dropped': lambda t: re.sub(r'OOB_CLASS\(977, \d+\)\n', '', t),
              'race_changed': lambda t: t.replace('OOB_CLASS(1951, 7)', 'OOB_CLASS(1951, 2)'),
              'class_added': lambda t: t + 'OOB_CLASS(99999, 2)\n'}
    for nm, f in plants.items():
        t = f(good)
        if t == good or not check(tables, t): missed.append(nm)
    print('oob_data selftest: %d of %d plants caught%s' % (len(plants) - len(missed), len(plants), (' MISSED ' + ', '.join(missed)) if missed else ''))
    return 1 if missed else 0


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    if not a or a[0] not in ('gen', 'check'): print(__doc__ if __doc__ else 'oob_data.py gen|check [TABLES]'); return 2
    tables = a[1] if len(a) > 1 else TABLES
    if a[0] == 'gen':
        vc, lib = read(tables); rows = offers(vc, lib)
        open(OUT, 'w', encoding='utf-8', newline='\n').write(text(rows))
        print('oob_data: %d classes (%d Allied side, %d Soviet) -> %s' % (len(rows), sum(1 for r in rows.values() if r not in (1, 4)),
                                                                     sum(1 for r in rows.values() if r == 7), OUT)); return 0
    bad = check(tables)
    for b in bad: print('FAIL', b)
    if not bad: print('oob_data check: order_of_battle_data.inc = the tables (%s): PASS' % tables)
    rc = 1 if bad else 0
    if '--selftest' in sys.argv: rc |= selftest(tables)
    return rc


if __name__ == '__main__':
    sys.exit(main())
