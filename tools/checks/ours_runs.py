"""ours_runs.py - what we added to a function of the game (a comment "// ours", or a call of one of our own rule headers) must sit in the row that runs.
Found 23.12.2026: [aa] ciws and [realism] open_fire were written into the readable gun crews (weapons/gunners.h) while config/game/replace.ini kept those
rows off, so the machine-written crews ran and both features did nothing, with their keys at 1 and their log lines printed.
Checked: every row {address, "module", "name", GAME_MEMBER(function)} of own/ every ROW of a SCRIPT_MODULE and every X64_GUI_ROW of own/weapons whose function (or a function of the same
file that it calls) carries an addition, against replace.ini by the order of rep_rules.h (ADDRESS:module, ADDRESS, module, all).
  python -B tools/checks/ours_runs.py [--selftest] [--list]     exit 1 = an addition in a row that is off"""
import functools, re, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[2]; CLEAN = ROOT / 'src/x64/clean'; OWN = CLEAN / 'own'
sys.path.insert(0, str(CLEAN))
import exe_rows
MARK = re.compile(r'//[^\n]*\bours\b(?!elves)|\b(?:aafire|realism|scale_fire)::\w')
ROW = re.compile(r'\{\s*(0x[\da-fA-F]+u?|EXE_ROW\([\w:]+\))\s*,\s*"([\w.-]+)"\s*,\s*"[^"]*"\s*,\s*\w+\(\s*&?([\w:]+)')
SCRIPT = re.compile(r'\bROW\((0x[\da-fA-F]+),\s*"[^"]*",\s*(\w+)\)')                  # own/script: the module stands below, SCRIPT_MODULE(name, kRows)
GUI = re.compile(r'X64_GUI_ROW\((0x[\da-fA-F]+),\s*\w+,\s*(\w+)::(\w+)::(\w+),')
TWIN = {(0x857780, 'lanec_shared'): 'weapons/weapon/src/weapon_more5_f.h'}       # the row that runs carries the same addition (that file of src/game)
CALLED = {(0x6E6490, 'weapon_cpp'): (0x70C370, 'weapon_cpp', 'shells', 'flakStep', 'shellStep(tickPart')}   # not its own row: this row, which runs, calls it (a shell with a ceiling of its own)
OPEN = {}   # rows whose additions do not run yet: (address, module): why

def switches(text):
    return {k: int(v) for k, v in re.findall(r'^\s*([^;\s=]+)\s*=\s*(-?\d+)', text, re.M)}
def is_on(va, module, s):
    h = '%08X' % va
    return bool(next((s[k] for k in (h + ':' + module, h, module, 'all') if k in s), 0))
HEAD = re.compile(r'\b(\w+)\s*\((?:[^()]|\([^()]*\))*\)\s*(?:const\s*)?\{')
def bodies(text):                                                           # function name -> its text: from a line that starts at the margin to the brace at the margin
    out, name, block = {}, None, []
    for line in text.split('\n'):
        if name is None:
            m = HEAD.search(line) if line[:1].isalpha() and '(' in line and '{' in line and not line.startswith(('namespace', 'struct', 'enum', 'if ')) else None
            if not m: continue
            name, block = m[1], [line]
            if line.split('//')[0].count('{') > line.split('//')[0].count('}'): continue
        else:
            block.append(line)
            if not line.startswith('}'): continue
        out[name] = out.get(name, '') + '\n'.join(block) + '\n'; name = None
    return out
def additions(name, funcs):                                                 # in the function or one that it calls in the same file
    text = funcs.get(name, '')
    hit = MARK.search(text)
    if hit: return hit[0]
    for other in set(re.findall(r'\b(\w+)\s*\(', text)) - {name}:
        hit = MARK.search(funcs.get(other, ''))
        if hit: return '%s: %s' % (other, hit[0])
    return None
@functools.lru_cache(None)
def of_header(package):
    head = OWN / 'weapons' / (package + '.h')
    return bodies(head.read_text(encoding='utf-8')) if head.exists() else {}
def collect(read_all):
    names = exe_rows.names(str(CLEAN)); found = []
    for path, text in read_all:
        if MARK.search(text):
            funcs = bodies(text)
            script = re.search(r'\bSCRIPT_MODULE\((\w+),', text)
            rows = ROW.findall(text) + ([(k, script[1], fn) for k, fn in SCRIPT.findall(text)] if script else [])
            for key, module, fn in rows:
                va = int(key.rstrip('u'), 16) if key.startswith('0x') else names.get(key[8:-1])
                why = additions(fn.split('::')[-1], funcs) if va else None
                if why: found.append((va, module, fn, path, why))
        for key, ns, package, fn in GUI.findall(text):
            why = additions(fn, of_header(package)) if ns == 'weapon_cpp' else None
            if why: found.append((int(key, 16), ns, fn, 'weapons/' + package + '.h', why))
    return found
def faults(found, s): return [f for f in found if not is_on(f[0], f[1], s) and (f[0], f[1]) not in TWIN and not is_called(f, s)]
def is_called(f, s):
    by = CALLED.get((f[0], f[1]))
    return bool(by) and is_on(by[0], by[1], s) and by[4] in of_header(by[2]).get(by[3], '')

def main():
    with ThreadPoolExecutor(16) as pool:                                    # 3,200 files: one after the other takes minutes on a cold disk
        texts = list(pool.map(lambda p: (p.relative_to(OWN).as_posix(), p.read_text(encoding='utf-8', errors='replace')), sorted(OWN.rglob('*.cpp'))))
    found = collect(texts)
    s = switches((ROOT / 'config/game/replace.ini').read_text(encoding='utf-8'))
    if '--list' in sys.argv:
        for f in found: print('%08X %-14s %-28s %s  <- %s  %s' % (f[0], f[1], f[2], f[3], f[4][:70], 'on' if is_on(f[0], f[1], s) else 'OFF'))
    if '--selftest' in sys.argv:
        crews = [f for f in found if f[0] in (0x902920, 0x9030C0)]
        assert len(crews) == 2, 'the additions in the two gun crews are not seen: %s' % crews
        off = dict(s, **{'00902920:weapon_cpp': 0, '009030C0:weapon_cpp': 0})
        assert {f[0] for f in faults(found, off)} >= {0x902920, 0x9030C0}, 'the fault of 23.12. is not found'
        only = [('x.cpp', 'void helper(int a) {\n    go();   // ours: more\n}\nvoid main_(int a) {\n    helper(a);\n}\nrows[] = {{0x401000, "m", "n", GAME_MEMBER(main_)}, {0x401010, "m", "n", GAME_MEMBER(plain)}};')]
        got = collect(only)
        lua = collect([('y.cpp', 'void cross(Call& call) {\n    far();   // ours\n}\nRow kRows[] = {\n    ROW(0x401020, "Cross", cross),\n};\nSCRIPT_MODULE(script_x, kRows)\n')])
        assert [(g[0], g[1]) for g in lua] == [(0x401020, 'script_x')], lua
        assert [(g[0], g[2]) for g in got] == [(0x401000, 'main_')], got
        assert faults(got, {'all': 0}) and not faults(got, {'all': 0, 'm': 1}) and faults(got, {'m': 1, '00401000:m': 0})
        assert (0x6E6490, 'weapon_cpp') in {(f[0], f[1]) for f in faults(found, dict(s, **{'0070C370:weapon_cpp': 0}))}, 'a called addition whose caller is off'
        print('ours_runs selftest PASS: the two crews of 23.12. and a helper with an addition are found when their row is off')
    off = faults(found, s); bad = [f for f in off if (f[0], f[1]) not in OPEN]
    for f in off:
        if f not in bad: print('OPEN %08X %s %s: features that do nothing in the game: %s' % (f[0], f[1], f[2], OPEN[f[0], f[1]]))
    for at in OPEN:
        if at not in {(f[0], f[1]) for f in off}: print('FAIL %08X %s runs now: take it out of OPEN' % at); bad.append(at)
    for at, file in TWIN.items():
        if 'ours' not in (ROOT / 'src/game' / file).read_text(encoding='utf-8', errors='replace'): print('FAIL %08X %s: no addition in %s any more' % (*at, file)); bad.append(at)
    for f in bad:
        if len(f) > 2: print('FAIL %08X %s %s (%s): our addition (%s) lies in a row that replace.ini keeps off: it does nothing in the game' % (f[0], f[1], f[2], f[3], f[4][:80]))
    print('ours_runs: %d rows with an addition of ours, %d off: %d open, %d new' % (len(found), len(off), len(off) - len([f for f in bad if len(f) > 2]), len(bad)))
    return bool(bad)
if __name__ == '__main__': sys.exit(main())
