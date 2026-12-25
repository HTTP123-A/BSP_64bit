# gone_units.py - check (A40 sweep, 24.12): a script function of the game that is given a unit which is gone does nothing instead of reading through address 0.
#   python -B tools/checks/gone_units.py              the table, the test on the shipped Lua, the generated code
#   python -B tools/checks/gone_units.py --selftest   and the plants: each must be caught
# 1. own/lua64/dead_units.inc is what tests/dead_units/scan.tsv + flown.tsv say (make.py), and the scan has every unit argument of tests/script_data.inc.
# 2. tests/dead_units/gone_units_test.cpp: every function of the table called from Lua through own/lua64.cpp (cl.exe, Windows; the same header is compiled by
#    g++ in the Linux build, there all calls were flown on the A40).
# 3. The functions that take lists of units ask in their own code: tests/sweep (objectives), own/script/objective_targets.cpp DisplayUnitHP (read here).
# 4. No number is taken through a pointer: `...->characters.get() - 1` of a word that holds a medal went through the check of an address (rewards screen, Linux).
import importlib.util, os, re, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lua_handles as H
WORK = H.R + '/out/gone_units'; TESTS = H.CLEAN + '/tests/dead_units'
spec = importlib.util.spec_from_file_location('dead_units_make', TESTS + '/make.py'); M = importlib.util.module_from_spec(spec); spec.loader.exec_module(M)
D = 'own/lua64/dead_units.h'
PLANTS = [                                                                    # name, file, old, new, what the failing test must print
    ('nobody asks', 'own/lua64.cpp', '    if (int results; answersForGoneUnit(L, f, &results)) return results;\n', '', 'gone, Ptr empty'),
    ('only a table that says Dead', D, '    if (isPointer) return word == 0', '    if (isPointer && !isDead) return false;\n    if (isPointer) return word == 0', 'Ptr empty and no Dead'),
    ('a handle that has ended counts as a unit', D, ' || (script::hasObject && !script::hasObject(word))', '', 'its handle has ended'),
    ('a table without Ptr is a unit', D, 'return isNil && isDead;', 'return false;', 'gone, no Ptr'),
    ('a place is a unit that is gone', D, 'return isNil && isDead;', 'return isNil;', 'is a place'),
    ('a unit that sinks counts as gone', D, '    if (isPointer) return word == 0', '    if (isDead) return true;\n    if (isPointer) return word == 0', 'still there'),
    ('only the first argument', D, 'for (unsigned bits = row.arguments; bits;', 'for (unsigned bits = row.arguments & 1; bits;', 'argument 2'),
    ('a number is answered with nothing', D, 'if (row.answer == GoneAnswer::zero) lua_pushinteger(L, 0);', 'if (false) {}', 'wanted 0'),
    ('no is answered with yes', D, 'lua_pushboolean(L, 0);', 'lua_pushboolean(L, 1);', 'gets true'),
    ('the words of the question stay on the stack', D, '    lua_pop(L, 2);\n', '', None),
    ('a row is missing', 'own/lua64/dead_units.inc', None, None, 'table'),
]
NUMBER = re.compile(r'as<\w+>\([^;\n]*->characters\.get\(\) *[-+] *\w+\)')


def table(inc=None):
    """-> faults of the table itself"""
    bad = []; text = open(M.INC, encoding='utf-8').read() if inc is None else inc
    if text != M.make(): bad.append('own/lua64/dead_units.inc is not what tests/dead_units/*.tsv say: run tests/dead_units/make.py')
    scanned = {(a, n) for a, _, n, _, _, _ in M.rows(TESTS + '/scan.tsv', 6)}; data = open(H.CLEAN + '/tests/script_data.inc', encoding='utf-8').read(); seen = 0
    for a, name, kinds in re.findall(r'\{0x([0-9A-F]+), "([^"]+)", "([^"]*)"\}', data):
        for i, k in enumerate(kinds.split(',')):
            if set(k) & set('utUL'):
                seen += 1
                if (a, str(i + 1)) not in scanned: bad.append('%s argument %d takes a unit and is not in scan.tsv' % (name, i + 1))
    if seen < 250: bad.append('only %d unit arguments read from script_data.inc' % seen)
    return bad


def in_rows(read=lambda f: open(H.CLEAN + '/' + f, encoding='utf-8').read()):
    s = read('own/script/objective_targets.cpp'); bad = []
    if 'if (unit.address != 0) units.append(unit);' not in s or 'if (units.count != 0) showHealthOf(' not in s: bad.append('DisplayUnitHP takes a unit that is gone or an empty list')
    return bad


def numbers(extra=''):
    names = subprocess.run(['git', 'grep', '-hE', r'characters\.get\(\) *[-+]', '--', 'src/x64/clean/own'], cwd=H.R, capture_output=True, text=True, encoding='utf-8', errors='replace').stdout + extra
    return ['a number goes through the check of a pointer: ' + l.strip()[:160] for l in names.splitlines() if NUMBER.search(l)]


def build_run(tag, plant=None):
    import toolchain
    d = '%s/%s' % (WORK, tag); shutil.rmtree(d, ignore_errors=True); os.makedirs(d); shutil.copytree(H.CLEAN + '/own/lua64', d + '/own/lua64')
    src = open(H.CLEAN + '/own/lua64.cpp', encoding='utf-8').read().replace('#include "../../d3d9/frame_audit.h"', '#include "%s/src/x64/d3d9/frame_audit.h"' % H.R).replace('#include "own/lua64/has_object.h"', '#include "lua64/has_object.h"')
    open(d + '/own/lua64.cpp', 'w', encoding='utf-8', newline='\n').write(src)
    for f in ('lua_host.cpp', 'lua_host.h'): shutil.copy(H.TEST + '/' + f, d)
    shutil.copy(TESTS + '/gone_units_test.cpp', d)
    if plant:
        f, old, new = plant; s = open(d + '/' + f, encoding='utf-8').read()
        if s.count(old) != 1: return 2, 'the plant fits %d places of %s: update the plant' % (s.count(old), f)
        open(d + '/' + f, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new))
    fault = H.compile_one(d + '/gone_units_test.cpp', d + '/test.o', d, [d, H.CLEAN + '/own/script'])
    if fault: return 2, fault
    exe = d + '/gone_units_test.exe'
    code, text = H.run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/HIGHENTROPYVA:NO', '/BASE:0x40000000', d + '/test.o', WORK + '/pre.o', WORK + '/crt.o'], d)
    return (2, 'does not link\n' + text[-2500:]) if code else H.run([exe], d, 120)


def main(a):
    if a not in ([], ['--selftest']): print(open(__file__, encoding='utf-8').read().split('import')[0]); return 2
    bad = table() + in_rows() + numbers()
    if bad: print('gone_units: FAILED\n  ' + '\n  '.join(bad[:20])); return 1
    print('gone_units: the table is what the scan says, no number taken as a pointer')
    if os.name != 'nt': print('gone_units: the test on the shipped Lua needs Windows'); return 0
    import toolchain
    os.makedirs(WORK, exist_ok=True); open(WORK + '/pre.cpp', 'w').write('// pre_x64.h is forced in.\n')
    code, out = H.run([toolchain.tool('cl.exe')] + H.FLAGS + ['/Yc' + H.PRE, '/Fp' + WORK + '/pre.pch', '/Fo' + WORK + '/pre.o', WORK + '/pre.cpp'], WORK)
    if code: print('gone_units: cannot build pre_x64.h\n' + out[-2500:]); return 1
    H.WORK = WORK; fault = H.compile_one(H.CLEAN + '/own/crt/crt2008_math.c', WORK + '/crt.o', WORK)
    if fault: print('gone_units: ' + fault); return 1
    code, out = build_run('clean'); print('\n'.join(l for l in out.splitlines() if not l.startswith('log:'))[-1500:].rstrip())
    if code: print('gone_units: FAILED (exit %d)' % code); return 1
    if not a: print('gone_units: PASS'); return 0
    wrong = 0
    for name, f, old, new, want in PLANTS:
        if want == 'table': t = open(M.INC, encoding='utf-8').read().splitlines(True); found = bool(table(''.join(t[:9] + t[10:])))
        else: code, out = build_run('plant', (f, old, new)); found = code == 1 and 'FAIL' in out and (want is None or want in out)
        wrong += not found; print('gone_units plant %-46s %s' % (name, 'caught' if found else 'NOT CAUGHT (exit %d)\n%s' % (code, out[-1200:]))); sys.stdout.flush()
    screens = open(H.CLEAN + '/own/script/objective_targets.cpp', encoding='utf-8').read()
    for name, found in (('DisplayUnitHP takes every unit', in_rows(lambda f: screens.replace('if (unit.address != 0) units', 'units'))), ('the medal is an address again', numbers('\n        auto* object2 = as<Object_27>(pointer<String>(value29)->characters.get() - 1);\n'))):
        wrong += not found; print('gone_units plant %-46s %s' % (name, 'caught' if found else 'NOT CAUGHT'))
    print('gone_units selftest: ' + ('%d plant(s) not caught' % wrong if wrong else 'ok, %d plants' % (len(PLANTS) + 2))); return 1 if wrong else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
