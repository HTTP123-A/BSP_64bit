# run.py - own/script/feature_tables.h + tools/checks/feature_tables.py: a feature that is on must have its Lua table, and the log must say so.
#   python -B src/x64/clean/tests/feature_tables/run.py            the sources, the reader on the heap of the shipped Lua (Windows), the judge on a made log
#   python -B src/x64/clean/tests/feature_tables/run.py --plant    and every plant must be caught (player.py runs this form)
#   .. --data OVERLAY [OVERLAY ..]                                  the overlay check, too: the finished data passes; one table taken away, one renamed = caught
import os, re, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path[:0] = [REPO + '/tools/checks', REPO + '/tools/build']
import feature_tables as T
WORK = os.path.join(REPO, 'out', 'feature_tables').replace('\\', '/')


def made_log(ini, leave_out='', short=''):                  # what report() of the header writes when all is there
    on = T.switches(ini); out = ['[ 5.9 t1] effects: 209 of 209']
    for s, p, n, f in T.rows():
        if T.is_on(s, on) and p != leave_out: out.append('[ 5.9 t1] tables: %s' % ('MISSING %s: 0 of %d rows, so x is on and does nothing (%s)' % (p, n, f) if p == short else '%s %d rows (x)' % (p, n)))
    return '\n'.join(out)


def heap(plant=None):                                       # -> (exit, text); plant (old, new) in a copy of the header
    import lua_handles as H, toolchain
    d = WORK + ('/plant' if plant else '/clean'); shutil.rmtree(d, ignore_errors=True); os.makedirs(d); H.WORK = WORK
    if not plant:
        open(WORK + '/pre.cpp', 'w').write('// pre_x64.h is forced in.\n')
        code, out = H.run([toolchain.tool('cl.exe')] + H.FLAGS + ['/Yc' + H.PRE, '/Fp' + WORK + '/pre.pch', '/Fo' + WORK + '/pre.o', WORK + '/pre.cpp'], WORK)
        if code: return 2, 'pre_x64.h: ' + out[-1500:]
        fault = H.compile_one(H.CLEAN + '/own/crt/crt2008_math.c', WORK + '/crt.o', WORK)
        if fault: return 2, fault
    for f in (HERE + '/feature_tables_test.cpp', H.TEST + '/lua_host.cpp', H.TEST + '/lua_host.h', T.LIST): shutil.copy(f, d)
    if plant:
        s = T.text(d + '/feature_tables.h')
        if s.count(plant[0]) != 1: return 2, 'the plant fits %d places' % s.count(plant[0])
        open(d + '/feature_tables.h', 'w', encoding='latin-1', newline='').write(s.replace(*plant))
    fault = H.compile_one(d + '/feature_tables_test.cpp', d + '/test.o', d, [d, H.CLEAN + '/own/script'])
    if fault: return 2, fault
    exe = d + '/feature_tables_test.exe'
    code, text = H.run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/HIGHENTROPYVA:NO', '/BASE:0x40000000', d + '/test.o', WORK + '/pre.o', WORK + '/crt.o'], d)
    return (2, 'does not link\n' + text[-1500:]) if code else H.run([exe], d, 60)


HEAP_PLANTS = {'the array part is not read': ('i < table->arraySize', 'i < 0'), 'the last row of the span is lost': ('key.number <= last', 'key.number < last'),
               'a number counts as a table': ('if (table.type == lua_heap::kTable) eachRow(table.word, [&](const auto&, const auto&) { ++rows; });', 'rows = table.type == lua_heap::kTable ? (eachRow(table.word, [&](const auto&, const auto&) { ++rows; }), rows) : table.type;'),
               'a missing table says nothing': ('say(std::string("tables: MISSING ")', 'if (rows) say(std::string("tables: MISSING ")')}


def main(argv):
    bad = []; plant = '--plant' in argv
    def want(name, faults, part=None):                      # part None: no fault wanted
        ok = not faults if part is None else any(part in f for f in faults)
        print('  %-62s %s' % (name, 'ok' if ok else 'WRONG: %s' % (faults[:2] or 'nothing said')))
        if not ok: bad.append(name)
    want('the sources', T.sources()[0]); want('a log with every line', T.judge(made_log(T.INI))[0])
    if os.name == 'nt':
        os.makedirs(WORK, exist_ok=True); code, out = heap(); want('the reader on the heap of Lua', [] if code == 0 else [out[-1500:]])
    if plant:
        rows = T.rows(); fire = 'ShipGlobals.RealismOpenFire'
        want('plant: a new C++ reader without a row', T.sources(extra={REPO + '/new.cpp': 'readGlobals(globals); readName(globals, "NewTable", all);'})[0], 'NewTable')
        want('plant: a new ShipGlobals table without a row', T.sources(extra={REPO + '/new.cpp': 'readGlobals(globals); readName(ship, "RealismNew", x);'})[0], 'RealismNew')
        want('plant: a switch that is not in the ini', T.sources([(s.replace('open_fire', 'open_fyre'), p, n, f) for s, p, n, f in rows])[0], 'open_fyre')
        want('plant: a log of a build without the check', T.judge('effects: 209 of 209')[0], 'did not run')
        want('plant: a feature that is on has no line', T.judge(made_log(T.INI, leave_out=fire))[0], fire + ': ')
        want('plant: a table is missing in the flight', T.judge(made_log(T.INI, short=fire))[0], fire + ' is MISSING')
        want('plant: a rule that nobody asks', T.judge(made_log(T.INI) + '\n[ 90.1 t1] hooks: MISSING [realism] open_fire: 20 shells')[0], 'MISSING [realism] open_fire')
        if os.name == 'nt':
            for name, p in HEAP_PLANTS.items(): code, out = heap(p); want('plant: ' + name, [out] if code == 1 else [], 'FAIL')
    if '--data' in argv:
        data = argv[argv.index('--data') + 1:]
        want('the overlay', T.overlay(data, quiet=True)[0])
        def planted(name, rel, change, part):
            with tempfile.TemporaryDirectory() as d:
                src = next(os.path.join(x, rel) for x in data if os.path.isfile(os.path.join(x, rel))); os.makedirs(os.path.dirname(d + '/' + rel))
                s = T.text(src); new = change(s)
                if new == s: bad.append(name); print('  %s: the plant fits nowhere' % name); return
                open(d + '/' + rel, 'w', encoding='latin-1', newline='').write(new); want('plant: ' + name, T.overlay([d] + data, quiet=True)[0], part)
        a = 'scripts/datatables/autoload/'
        planted('the loader of ShipGlobals is gone (every release before)', a + 'shipglobals.lua', lambda s: '-- nothing\n', 'ShipGlobals.RealismOpenFire: 0 of 4')
        planted('a global has another name', a + 'zz_shelltrail_map.lua', lambda s: s.replace('ShellTrails', 'ShellTrail'), 'ShellTrails: 0 of 188')
        planted('rows of a table are lost', a + 'zz_fire_fx.lua', lambda s: s.replace('Effects[1125]', 'Effects[2125]'), 'Effects[1120..1130]: 10 of 11')
        planted('a data file stops half way', a + 'zz_realism_y_detection.lua', lambda s: 'NoSuch.table = 1\n' + s, 'a data file stopped')
    print('feature_tables: ' + ('FAILED: ' + ', '.join(bad) if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
