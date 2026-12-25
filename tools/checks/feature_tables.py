r"""feature_tables.py - "a feature is on, its table never loads, and nobody is told" (24.12, Ultra H1: no mission had the table ShipGlobals, six [realism] features did
nothing in every release). One list: src/x64/clean/own/script/feature_tables.h (switch, Lua table, least rows, data file). Three checks with it:
  python -B tools/checks/feature_tables.py                          the sources: every Lua table that own C++ reads has a row of the list, every switch is in the ini
  python -B tools/checks/feature_tables.py --overlay DIR [DIR ..]   a finished overlay (the first folder wins, the game's data last): its scripts run in the order of the
                                                                    mission's state in the Lua VM; an enabled feature with too few rows = fault. --ini FILE: other switches
  python -B tools/checks/feature_tables.py --log FILE [--ini FILE]  a flight's log: every feature that is on has its line "tables: .." and none is MISSING
Exit 0 ok, 1 fault, 2 no Lua VM / no file. Lua VM: BSP_LUA, D:/BSP_work/missionkit/lua/lua_vm64.exe, lua5.1 or luajit on the PATH.
Plants: src/x64/clean/tests/feature_tables/run.py --plant."""
import os, re, sys, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE]
from strike_targets import vm
REPO = os.path.dirname(os.path.dirname(HERE)); OWN = REPO + '/src/x64/clean/own'
LIST = OWN + '/script/feature_tables.h'; INI = REPO + '/config/game/bsp_ultra.ini'
# tables of the game itself that every mission needs (without them no ship loads: nothing silent about it)
GAME = {'VehicleClass', 'DeviceClass', 'Mission', '_G'}
MADE = {'SmartShots', 'SmartAamShot', 'SmartAamFlights'}                     # made by the missile script while it runs, empty before the first shot


def text(path): return open(path, encoding='latin-1', newline='').read()


def rows(source=None):
    got = re.findall(r'^\s*\{"([^"]*)", "([^"]+)", (\d+), "([^"]+)"\},', source or text(LIST), re.M)
    if len(got) < 10: raise SystemExit('feature_tables: %s has %d rows, the list was not understood' % (LIST, len(got)))
    return [(s, p, int(n), f) for s, p, n, f in got]


def switches(path):
    got, section = {}, ''
    for line in text(path).splitlines():
        line = line.split(';')[0].strip()
        if line.startswith('['): section = line[1:line.index(']')].lower()
        elif '=' in line: k, v = line.split('=', 1); got[section + '.' + k.strip().lower()] = v.strip()
    return got


def is_on(switch, ini):
    def one(key):
        m = re.match(r'-?\d+', ini.get(key, '0')); return bool(m and int(m[0]))
    return not switch or any(one(k) for k in switch.split('|'))


def sources(listed=None, extra=None):                       # extra {path: text}: a planted source
    listed = listed or rows(); faults = []; ini = switches(INI); known = {re.match(r'\w+(?:\.\w+)?', p)[0] for _, p, _, _ in listed}
    heads = {k.split('.')[0] for k in known}
    for s, p, _, _ in listed:
        for k in filter(None, s.split('|')):
            if k not in ini: faults.append('%s: the switch %s is not in bsp_ultra.ini' % (p, k))
    seen = 0
    files = {os.path.join(d, f): None for d, _, fs in os.walk(OWN) for f in fs if f.endswith(('.cpp', '.h')) and 'generated' not in d and 'lua64' not in d}
    files.update(extra or {})
    for path, body in files.items():
        body = body if body is not None else text(path)
        for name in set(re.findall(r'(?:getglobal\(L, |\.G[A-Z]\()"((?:Smart|Missile)\w+)"', body)) - MADE:
            seen += 1
            if name not in heads: faults.append('%s reads the Lua table %s, feature_tables.h has no row for it' % (os.path.relpath(path, REPO).replace('\\', '/'), name))
        if 'readGlobals' not in body: continue
        for m in re.finditer(r'readName\(globals, "([A-Za-z_]\w*)"', body):
            seen += 1
            if m[1] not in GAME | heads: faults.append('%s reads the Lua table %s, feature_tables.h has no row for it' % (os.path.relpath(path, REPO).replace('\\', '/'), m[1]))
        for name in re.findall(r'"(Realism[A-Z]\w+)"', body):
            seen += 1
            if 'ShipGlobals.' + name not in known: faults.append('%s reads ShipGlobals.%s, feature_tables.h has no row for it' % (os.path.relpath(path, REPO).replace('\\', '/'), name))
    if seen < 6: faults.append('only %d readers found in own C++: the search is out of date' % seen)
    return faults, '%d rows, %d readers in C++' % (len(listed), seen)


def run_overlay(folders, listed=None):                      # {path: rows}, errors
    files = {}
    for folder in reversed(folders):
        for sub in ('', 'scripts'):
            top = os.path.join(folder, sub) if sub else folder
            for d, ds, fs in os.walk(top):
                if not sub: ds[:] = []
                for f in fs:
                    if f.lower().endswith('.lua') and 'missions' not in os.path.relpath(d, top).lower(): files[os.path.relpath(os.path.join(d, f), folder).replace('\\', '/').lower()] = os.path.abspath(os.path.join(d, f)).replace('\\', '/')
    order = [p for top in ('scripts/global/', 'scripts/datatables/autoload/') for p in sorted(files) if p.startswith(top) and '/' not in p[len(top):]]
    if not order: raise SystemExit('feature_tables: no scripts/global and no scripts/datatables/autoload in ' + ' '.join(folders))
    paths = [p for _, p, _, _ in listed or rows() if not p.endswith('()')]
    with tempfile.TemporaryDirectory() as d:
        with open(d + '/run.lua', 'w', encoding='latin-1', newline='\n') as f:
            f.write('FILES = {%s}\n' % ', '.join('[%s] = %s' % ('"%s"' % k, '"%s"' % v) for k, v in files.items()))
            f.write('ORDER = {%s}\nPATHS = {%s}\n' % (', '.join('"%s"' % p for p in order), ', '.join('"%s"' % p for p in paths)) + text(HERE + '/feature_tables.lua'))
        r = subprocess.run([vm(), d + '/run.lua'], capture_output=True, text=True, encoding='latin-1', timeout=300)
    out = r.stdout + r.stderr
    return {m[1]: int(m[2]) for m in re.finditer(r'^ROWS (\S+) (\d+)', out, re.M)}, re.findall(r'^(?:ERROR|NOFILE) .*', out, re.M) + ([] if r.returncode == 0 else [out[-400:]])


def overlay(folders, ini=INI, listed=None, quiet=False):
    listed = listed or rows(); on = switches(ini); got, errors = run_overlay(folders, listed); faults = []; n = 0
    for e in errors:
        if 'datatables/autoload' in e or 'NOFILE' in e and 'classtables' in e: faults.append('a data file stopped: ' + e)
    for s, p, least, f in listed:
        if p.endswith('()') or not is_on(s, on): continue
        n += 1; have = got.get(p, 0)
        if not quiet: print('  %-36s %5d rows (%s)' % (p, have, s or 'always'))
        if have < least: faults.append('%s: %d of %d rows, so %s is on and does nothing (%s)' % (p, have, least, s or 'always', f))
    return faults, '%d tables of enabled features in %s' % (n, folders[0])


def judge(log, ini=INI, listed=None):
    listed = listed or rows(); on = switches(ini); faults = []; n = 0
    loads = re.split(r'(?=tables: \S+ \d+ rows|tables: MISSING)', log, maxsplit=1)
    body = loads[1] if len(loads) > 1 else ''
    if not body: return ['no line "tables: .." in the log: the check of the mission\'s tables did not run'], ''
    good, missing = {m[1]: int(m[2]) for m in re.finditer(r'tables: (?!MISSING)(\S+) (\d+) rows', body)}, set(re.findall(r'tables: MISSING (\S+):', body))
    for s, p, least, f in listed:
        if not is_on(s, on): continue
        n += 1
        if p in missing: faults.append('%s is MISSING, so %s is on and does nothing (%s)' % (p, s or 'always', f))
        elif p not in good: faults.append('%s: %s is on and says nothing (no "tables:" line)' % (p, s or 'always'))
        elif good[p] < least: faults.append('%s: %d of %d rows' % (p, good[p], least))
    faults += re.findall(r'hooks: (MISSING [^\r\n]*)', log)                # script/feature_hooks.h: the table is there, the rule is never asked
    return faults, '%d tables of enabled features have their line' % n


def main(argv):
    ini = argv[argv.index('--ini') + 1] if '--ini' in argv else INI
    if '--log' in argv:
        path = argv[argv.index('--log') + 1]
        if not os.path.isfile(path): print('feature_tables: no log ' + path); return 2
        faults, said = judge(text(path), ini)
    elif '--overlay' in argv:
        if not vm(): print('feature_tables: no Lua VM'); return 2
        faults, said = overlay([a for a in argv[argv.index('--overlay') + 1:] if not a.startswith('--') and a != ini], ini)
    else: faults, said = sources()
    for f in faults: print('FAULT ' + f)
    print('feature_tables: ' + ('%d faults' % len(faults) if faults else 'ok, ' + said))
    return 1 if faults else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
