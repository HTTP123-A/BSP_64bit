# objective_targets.py - check (crash2, 24.12): a unit that has ended, or a value that is no table, must not reach the read of a vector (LuaObject_ReadVector3, 888760).
#   python -B tools/checks/objective_targets.py              1. the list of readers below  2. builds and runs tests/lua_handles/objective_targets_test.cpp; exit 1 = a fault
#   python -B tools/checks/objective_targets.py --selftest   then each plant, the old text of the functions among them: every plant must FAIL with its own text
#   python -B tools/checks/objective_targets.py --readers [--selftest]     only the list: a second, any platform
# Why: USN04 stopped at address 1C when the Shoho was gone before luaObj_Add named it: "not a unit" was taken for "a place" or "a list of places".
# Two lines on DisplayUnitHP took the unit out of the field Ptr without asking whether there is one (address 174): the second list, UNITS, names every reader of Ptr.
import concurrent.futures, os, re, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lua_handles as L
R, CLEAN, TEST = L.R, L.CLEAN, L.TEST
WORK = R + '/out/objective_targets'; UNIT = 'objective_targets.cpp'
SOURCES = L.LUA + [s for s in L.ROWS if s not in L.LUA] + ['own/script/' + L.V]
BASE = '57442efbd'                                                             # the last commit with the old text
PLANTS = {   # name: (old text, new text, text the failing test must print)
    'an ended unit is a list': ('? Kind::kTable : Kind::kNothing;', '? Kind::kTable : Kind::kTable;', 'Add: a unit that has ended'),
    'no test for a table': ('    if (!thiscall<bool, ::game::exe::fn::luaObject::isTable>(o)) return Kind::kNothing;', '    if (!thiscall<bool, ::game::exe::fn::luaObject::isTable>(o)) return Kind::kTable;', 'at address 1C'),
    'entries are not looked at': ('of != Kind::kNothing) one(entry, of);', 'true) one(entry, of);', 'no table: the game stops at 1C'),
    'places are lost': ('kind == Kind::kUnit || kind == Kind::kPlace) one', 'kind == Kind::kUnit) one', 'a place'),
    'a list ends at an ended unit': ('call.count(); ++k)', 'call.count() - 1; ++k)', 'a unit'),
    'the counter gets every entry': ('if (unit.address != 0) units', 'units', 'the game stops at 174'),
    'RemoveUnit adds': ('removeFromObjective(set, name, target);', 'addToObjective(set, name, target);', 'RemoveUnit'),
}

# Every place that reads a vector from a script value: file -> (count, what makes sure that it is a table). A new reader, or one more in a file, is a FAIL until it is read and listed.
READ = re.compile(r'\bexe::LuaObject_ReadVector3\(|\btoVector\(')
G, ARG = 'src/x64/clean/own/generated_', 'an argument that the script must give as a table'
READERS = {
    'src/x64/clean/own/script/objective_targets.cpp': (1, 'kindOf: only a place, or a table without the field Ptr, gets there'),
    'src/x64/clean/own/script/spawning.cpp': (1, 'module off, the generated twin runs: refPos and lookAt of SpawnNew'),
    'src/game/script/game_calls.h': (1, 'the call itself'), 'src/game/script/lua_cpp/lua_types.h': (1, 'BindingCall::vector: ' + ARG),
    G + 'camera_and_input/xcamera_and_input7a6b90e_01.cpp': (2, 'rotation of a camera: asked for nil first'),
    G + 'scene/xscene4969d0e_01.cpp': (1, 'field Position of a table of the data'),
    G + 'script/xscript88d6e0e_01.cpp': (1, 'IsVector3Table is asked first'),
    G + 'script/xscript894820e_01.cpp': (1, ARG), G + 'script/xscript894c00e_01.cpp': (1, ARG), G + 'script/xscript8ae480e_01.cpp': (2, ARG),
    G + 'script/xscript8af020e_01.cpp': (1, 'IsInBorderZone: a unit or ' + ARG + '; an ended unit is a table and reads as 0, 0, 0'),
    G + 'script/xscript8bbe00e_01.cpp': (1, ARG), G + 'script/xscript945450e_01.cpp': (2, ARG),
    G + 'script/xscript945a20e_01.cpp': (2, 'SpawnNew: refPos, a unit or ' + ARG + ' (an ended unit reads as 0, 0, 0); lookAt: asked for nil first'),
    G + 'script/xscript980e00e_01.cpp': (3, 'targetPos of an order written by the game itself'),
    'src/x64/clean/own/lanec_script/xscript88a720_01.cpp': (1, 'SortByDistance: IsVector3Table is asked first'),
}
PTR = re.compile(r'(?:kText_Ptr|"Ptr"|text::Ptr)(?=\s*[;)])')
UNITS = {
    'src/x64/clean/own/script/objective_targets.cpp': (2, 'unitIn asks isUnit first; kindOf asks only whether the field is there'),
    'src/x64/clean/own/lua64/dead_units.h': (1, 'isGoneUnit: asks for a table first, and is there to find the ended unit'),
    G + 'script/xscript888900e_01.cpp': (7, 'the helpers of the game: isUnit, isKind2 (both ask first), 3 that hand the pointer on: 0 = the unit has ended'),
    G + 'script/xscript888d20e_01.cpp': (1, 'helper that hands the pointer on'), G + 'script/xscript889940e_01.cpp': (1, 'collector of a list, hands every pointer on'),
    G + 'script/xscript928a00t_01.cpp': (1, 'writes the field'), G + 'script/h928c80_01.cpp': (1, 'empties the field when the unit ends'),
    'src/x64/clean/own/lanec_script/xscript88a720_01.cpp': (1, 'OPEN, as in the exe: SortByDistance reads the pose of an ended unit in its list without asking (24.12, not changed, not flown)'),
}
def readers(read=None, extra=()):
    """-> faults: files that read a vector, or the unit of a table, and are not listed, or whose count changed"""
    return readers_of(READ, READERS, 'LuaObject_ReadVector3\\(|toVector\\(', 'read(s) of a vector', read, extra) + readers_of(PTR, UNITS, 'kText_Ptr|"Ptr"|text::Ptr', 'use(s) of the field Ptr', read, extra)
def readers_of(rx, listed, words, what, read, extra):
    r = subprocess.run(['git', 'grep', '--untracked', '-lE', words, '--', 'src/game', 'src/x64/clean/own', ':!*/exe/*', ':!src/game/dll', ':!src/game/lua_bindhot', ':!src/x64/clean/own/shared/k3_direct*'], cwd=R, capture_output=True, text=True)
    read = read or (lambda n: open(R + '/' + n, encoding='utf-8', errors='replace').read()); found = {}
    for n in set(r.stdout.split()) | set(extra):
        hits = len(rx.findall(re.sub(r'//[^\n]*|constexpr u32 kText_\w+ =[^\n]*', '', read(n))))
        if hits: found[n] = hits
    if len(found) < 5: return ['only %d files with a reader found: nothing was checked' % len(found)]
    return ['%s: %d %s, %s: make sure that the value is a table and no ended unit, then list it' % (n, c, what, 'listed %d' % listed[n][0] if n in listed else 'not listed')
            for n, c in sorted(found.items()) if c != listed.get(n, (0,))[0]] + ['%s: listed, but has no %s any more' % (n, what) for n in listed if n not in found]

def everywhere(work, items):
    with concurrent.futures.ThreadPoolExecutor(max(1, min(3, int(os.getenv('BSP_CHECK_JOBS', '3'))))) as ex: return list(ex.map(work, items))

def build_run(tag, plant=None):
    """-> (exit code of the test, output); 2 = not built"""
    import toolchain
    d = WORK + '/' + re.sub(r'\W', '_', tag); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    unit = open(CLEAN + '/own/script/' + UNIT, encoding='utf-8').read()
    if plant == 'old': unit = subprocess.run(['git', 'show', BASE + ':src/x64/clean/own/script/objectives.cpp'], cwd=R, capture_output=True, text=True, encoding='utf-8', check=True).stdout.replace('"../shared/', '"own/shared/').replace('const Row kRows[] = {', 'void noCounter(Call&) {}\nconst Row kRows[] = {\n    ROW(0x8C1B10, "DisplayUnitHP", noCounter),')
    elif plant:
        if unit.count(plant[0]) < 1: return 2, 'the plant fits no place: update the plant'
        i = unit.rindex(plant[0]); unit = unit[:i] + plant[1] + unit[i + len(plant[0]):]
    open(d + '/' + UNIT, 'w', encoding='utf-8', newline='\n').write(unit)
    fault = L.compile_one(d + '/' + UNIT, d + '/unit.o', d, INC)
    if fault: return 2, fault
    exe = d + '/objective_targets_test.exe'                                     # image and stack below 4 GB, as effect_rows_test
    code, text = L.run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/HIGHENTROPYVA:NO', '/BASE:0x40000000', WORK + '/pre.o', WORK + '/test.o', d + '/unit.o']
                       + ['%s/s%d.o' % (WORK, i) for i in range(len(SOURCES))], d)
    if code: return 2, 'does not link\n' + text[-2500:]
    try: return L.run([exe], d, 60)
    except subprocess.TimeoutExpired: return 2, 'the test hangs'

def main(a):
    if set(a) - {'--selftest', '--readers'}: print(open(__file__, encoding='utf-8').read().split('import')[0]); return 2
    plants = '--selftest' in a; wrong = readers()
    print('objective_targets readers: ' + ('FAILED\n' + '\n'.join(wrong) if wrong else 'ok, %d files' % (len(READERS) + len(UNITS))))
    if wrong: return 1
    if plants:
        new, old = 'src/x64/clean/own/script/planted.cpp', 'src/x64/clean/own/script/spawning.cpp'
        real = lambda n: open(R + '/' + n, encoding='utf-8', errors='replace').read()
        for name, n, text in (('a new reader', new, 'place = exe::LuaObject_ReadVector3(&v, o);'), ('one more in a file', old, real(old) + '\nVec3 p = lua_cpp::toVector(o);'), ('a reader is gone', old, ''), ('a new reader of Ptr', new, 'unit = lua_cpp::toPointer(lua_cpp::getByName(o, &v, "Ptr"));')):
            got = readers(lambda f: text if f == n else real(f), (n,))
            if len(got) != 1 or n not in got[0]: print('objective_targets plant "%s" NOT CAUGHT: %s' % (name, got)); return 1
        print('objective_targets readers: 4 plants caught')
    if '--readers' in a: return 0
    if os.name != 'nt': print('objective_targets: the test needs Windows (memory at the addresses of the game)'); return 2
    import toolchain
    global INC
    L.WORK = WORK; os.makedirs(WORK, exist_ok=True); INC = [WORK, WORK + '/gen_src/modules/lua_cpp', WORK + '/gen_src/modules/gui', WORK + '/gen_src/modules', CLEAN + '/own/script']
    open(WORK + '/pre.cpp', 'w').write('// pre_x64.h is forced in.\n')
    code, out = L.run([toolchain.tool('cl.exe')] + L.FLAGS + ['/Yc' + L.PRE, '/Fp' + WORK + '/pre.pch', '/Fo' + WORK + '/pre.o', WORK + '/pre.cpp'], WORK)
    if code: print('objective_targets: cannot build pre_x64.h\n' + out[-2500:]); return 1
    L.game_sources()
    jobs = [(CLEAN + '/' + s, '%s/s%d.o' % (WORK, i), INC if s in L.ROWS or s.endswith(L.V) else []) for i, s in enumerate(SOURCES)] + [(TEST + '/objective_targets_test.cpp', WORK + '/test.o', INC)]
    faults = [f for f in everywhere(lambda j: L.compile_one(j[0], j[1], WORK, j[2]), jobs) if f]
    if faults: print('objective_targets: ' + '\n'.join(faults)); return 1
    code, out = build_run('clean')
    print(out.strip() if code == 0 else 'objective_targets: FAILED (exit %d)\n%s' % (code, out))
    if code or not plants: return 1 if code else 0
    every = [('the old text (%s)' % BASE, 'old', 'no table: the game stops at 1C')] + [(n, p, p[2]) for n, p in PLANTS.items()]; missed = 0
    for (name, _, text), (code, out) in zip(every, everywhere(lambda one: build_run('plant ' + one[0], one[1]), every)):
        caught = code == 1 and any(l.startswith('FAIL ') and text in l for l in out.splitlines()); missed += not caught
        print('objective_targets plant %-34s %s' % (name + ':', 'caught: ' + next(l for l in out.splitlines() if text in l)[:130] if caught else 'NOT CAUGHT (exit %d)\n%s' % (code, out[-1500:])))
    print('objective_targets selftest: ' + ('%d plant(s) not caught' % missed if missed else 'ok, %d plants' % (len(every) + 4)))
    return 1 if missed else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
