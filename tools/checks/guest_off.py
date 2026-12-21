"""guest_off.py - G1 (step 2b S11): the translated body of an exe function is cut from game_core.lib only where our C++ row surely always runs (names step of
tools/build/player.py). The list is src/x64/k2/guest_off.tsv (one line per address: address, module, row file under src/x64/clean/own, the done entry of
tools/checks/native64_done.tsv the row file adapts); tools/build/core_c.py hands it to src/x64/k2/k2gen.py, which cuts those bodies like the K2 dead ones and
points their entry at guest_off_call (a STOP that names the address). There is no switch that brings a body back: to undo, take the line out.
Rules (each has a plant in --selftest):
  R1 whole file   every row of a listed row file is listed, and every listed address has its row (that module) in that file: a range is a file, never half
  R2 done         the done entry is in native64_done.tsv and the row file includes a header of a done entry (it adapts finished native code)
  R3 runs         rep_rules.h with config/game/replace.ini (the file the game reads) says the row is on, and no other own row at the address is on
  R4 nobody asks  no 64-bit C++ outside the row file asks for the translation at the address: a file with core_fn( / wrap_fn( / set_fn( / ON(0x / Mark<
                  that names the address (number or game::exe::fn name) fails; the row file itself may not use them at all
  R5 hooks        no patches/HOOKS.tsv line at the address whose module is a module of the 64-bit build (modules.json)
  R6 a body       the address is not in the K2 dead list or the K1 hits (k2gen.py STOPs too: no body, landing owner, K1 hit)
  python -B tools/checks/guest_off.py [--selftest] [--list ROWFILE]      exit 1 = a fault; --list prints the lines of a row file to paste into the list"""
import collections, os, pathlib, re, sys
R = pathlib.Path(__file__).resolve().parents[2]
X64 = R / 'src/x64'; OWN = X64 / 'clean/own'
LIST = X64 / 'k2/guest_off.tsv'
sys.path.insert(0, str(R / 'tools/checks')); sys.path.insert(0, str(X64 / 'clean'))
import direct_targets, exe_rows, native64_ratchet

ASKS = re.compile(r'\b(?:core_fn|wrap_fn|set_fn)\s*\(|\bON\(\s*0x|\bMark<')
SCAN = ('clean', 'boot', 'runtime', 'd3d9', 'eh', 'imports', 'patches', 'test', 'renderer')
SKIP = ('clean/tests/', 'clean/linux/', 'clean/changes/', 'clean/replace.cpp', 'clean/count_calls.cpp', 'clean/time_calls.cpp', 'clean/capture_calls.cpp',
        'runtime/rt.cpp', 'own/shared/k3_direct.')   # the generic dispatcher tools (every address alike) and the Linux judge, which links its own full core
EXTS = ('.cpp', '.h', '.inc', '.inl', '.hpp')


def read_list(text):
    out = []
    for n, l in enumerate(text.splitlines(), 1):
        if not l.strip() or l.startswith('#'): continue
        f = l.split('\t')
        if len(f) < 4 or not re.fullmatch(r'[0-9A-F]{8}', f[0]): out.append(('bad', n, l)); continue
        out.append((int(f[0], 16), f[1], f[2], f[3]))
    return out


def sources():
    """{relpath under src/x64: text with comments and strings removed} of the 64-bit C++ that could ask for a body (own/ files and files with core_fn/wrap_fn/set_fn/ON/Mark)"""
    out = {}
    for top in SCAN:
        for p in (X64 / top).rglob('*') if (X64 / top).is_dir() else []:
            if p.suffix not in EXTS: continue
            rel = p.relative_to(X64).as_posix()
            if any(s in rel for s in SKIP): continue
            t = p.read_text(encoding='utf-8', errors='replace')
            if ASKS.search(t) or rel.startswith('clean/own/'): out[rel] = native64_ratchet.strip(t)   # only these can ask (src/game has no core_fn/wrap_fn/set_fn)
    return out


def faults(entries, rows, before, on, texts, done, hooks, modules, dead):
    """entries: read_list(); rows: {va: {(module, name, file under own/)}}; on: direct_targets.rule_of_start(); texts: sources(); done: native64_done rows;
    hooks: {va: [module]} of HOOKS.tsv; modules: names of modules.json; dead: addresses of the K2 dead list and the K1 hits"""
    out = []
    names = exe_rows.names(str(OWN.parent)); by_va = collections.defaultdict(list)
    for n, v in names.items(): by_va[v].append(n)
    listed = {}
    for e in entries:
        if e[0] == 'bad': out.append('guest_off.tsv line %d is not "ADDRESS<TAB>module<TAB>row file<TAB>done entry": %s' % (e[1], e[2])); continue
        va, module, rowf, entry = e
        if va in listed: out.append('%08X is listed twice' % va); continue
        listed[va] = (module, rowf, entry)
    files = {rowf for _, rowf, _ in listed.values()}
    # R1
    # k3rows reads only the first row macro on a line. Never accept a partial table.
    for f in sorted(files):
        if re.search(r'\)\s*,[ \t]*ROW\s*\(', texts.get('clean/own/' + f, '')):
            out.append('R1 %s: put each ROW macro on its own line before listing the file' % f)
    for va, lst in sorted(rows.items()):
        for m, n, f in lst:
            if f in files and va not in listed: out.append('R1 %08X %s/%s stands in %s, which is guest off, and is not listed: a range is a whole file' % (va, m, n, f))
    for va, (module, rowf, entry) in sorted(listed.items()):
        if not any(m == module and f == rowf for m, n, f in rows.get(va, ())): out.append('R1 %08X: no row of %s in %s' % (va, module, rowf))
    # R2
    for rowf in sorted(files):
        entries_of = {entry for m, f, entry in listed.values() if f == rowf}
        for entry in sorted(entries_of):
            if not native64_ratchet.done_matches(done, entry): out.append('R2 %s: %s is not in native64_done.tsv' % (rowf, entry))
        p = OWN / rowf
        inc = re.findall(r'#\s*include\s+"([^"]+)"', p.read_text(encoding='utf-8', errors='replace')) if p.exists() else []
        incs = {os.path.normpath(os.path.join(os.path.dirname(rowf), i)).replace('\\', '/') for i in inc} | {i[len('own/'):] for i in inc if i.startswith('own/')}
        if not any(native64_ratchet.done_matches(done, i) for i in incs): out.append('R2 %s includes no header of a native64 done entry: it adapts nothing finished' % rowf)
    # R3
    asks = sorted({(va, m, before.get(va, '')) for va in listed for m, n, f in rows.get(va, ())})
    state = on(asks) if asks else {}
    for va, (module, rowf, entry) in sorted(listed.items()):
        mine = state.get((va, module, before.get(va, '')))
        if mine is not None and not mine: out.append('R3 %08X %s is switched off by config/game/replace.ini: the cut body would run (STOP)' % (va, module))
        others = sorted({'%s/%s (%s)' % (m, n, f) for m, n, f in rows.get(va, ()) if m != module and state.get((va, m, before.get(va, '')))})
        if others: out.append('R3 %08X: other own rows are on as well: %s; which one runs depends on the order of start' % (va, ', '.join(others)))
    # R4
    asking = {rel: t for rel, t in texts.items() if ASKS.search(t)}
    for va, (module, rowf, entry) in sorted(listed.items()):
        pat = re.compile(r'0x0*%X\b|0x0*%x\b' % (va, va) + ''.join(r'|\bfn::' + re.escape(n.split('fn::', 1)[-1]) + r'\b' for n in by_va.get(va, ()) if n.startswith('fn::')))
        for rel, t in sorted(asking.items()) + ([('clean/own/' + rowf, texts['clean/own/' + rowf])] if 'clean/own/' + rowf in texts and 'clean/own/' + rowf not in asking else []):
            own_file = rel == 'clean/own/' + rowf
            if own_file:
                if ASKS.search(t): out.append('R4 %s (row file of %08X) asks the dispatcher for a body by address (core_fn/wrap_fn/set_fn)' % (rowf, va))
                continue
            if ASKS.search(t) and pat.search(t): out.append('R4 %08X: %s names it and uses core_fn/wrap_fn/set_fn/ON/Mark: it may ask for the translation' % (va, rel))
    # R5
    for va in sorted(listed):
        for m in hooks.get(va, ()):
            if m in modules: out.append('R5 %08X: patches/HOOKS.tsv hooks it for %s, a module of the 64-bit build' % (va, m))
    # R6
    for va in sorted(listed):
        if va in dead: out.append('R6 %08X is in the K2 dead list or a K1 hit: it has no body to cut' % va)
    return sorted(set(out)), len(listed), len(files)


def load():
    targets, texts, wrapped = direct_targets.read()
    rows, before = direct_targets.own_rows(texts)
    done = native64_ratchet.read_tsv(str(R / 'tools/checks/native64_done.tsv'))
    hooks = collections.defaultdict(list)
    for l in (X64 / 'patches/HOOKS.tsv').read_text(encoding='latin1').splitlines():
        p = l.split('\t')
        if len(p) > 3 and re.fullmatch(r'[0-9A-Fa-f]{8}', p[2]): hooks[int(p[2], 16)].append(p[3].split(' ')[0])
    import json
    modules = set(json.loads((X64 / 'clean/modules.json').read_text(encoding='utf-8')))
    dead = {int(l.split()[0], 16) for f in ('k2/dead.txt', 'k2/k1_hits.txt') for l in (X64 / f).read_text().splitlines() if l.strip()}
    return rows, before, done, hooks, modules, dead


def selftest(entries, rows, before, on, texts, done, hooks, modules, dead):
    base = set(faults(entries, rows, before, on, texts, done, hooks, modules, dead)[0])
    real = [e for e in entries if e[0] != 'bad']
    assert real, 'guest_off selftest: the list is empty, nothing to plant on'
    va, module, rowf, entry = real[0]
    def caught(why, **k):
        a = dict(entries=entries, rows=rows, before=before, on=on, texts=texts, done=done, hooks=hooks, modules=modules, dead=dead); a.update(k)
        new = set(faults(**a)[0]) - base
        assert new, 'guest_off selftest: plant not caught: ' + why
    caught('R1 a row of the file left out', entries=[e for e in entries if e != real[0]])
    caught('R1 packed row macros', texts={**texts, 'clean/own/' + rowf: 'ROW(1, a), ROW(2, b),'})
    caught('R1 an address without its row', entries=entries + [(0x401000, module, rowf, entry)])
    caught('R2 a done entry that is not done', entries=[(va, module, rowf, 'planted/not_done.cpp')] + [e for e in entries if e != real[0]])
    caught('R3 the row switched off', on=lambda asks: {k: False if k[0] == va else v for k, v in on(asks).items()})
    caught('R3 a second own row on', rows={**rows, va: set(rows[va]) | {('planted_module', 'planted', 'planted/other.cpp')}},
           on=lambda asks: {k: True if k[1] == 'planted_module' else v for k, v in on(asks).items()})
    caught('R4 core_fn of the address', texts={**texts, 'clean/own/planted/wrap.cpp': 'void f(Cpu& c) { x32::core_fn(0x%X)(c); }' % va})
    caught('R4 the row file asks for a body', texts={**texts, 'clean/own/' + rowf: texts.get('clean/own/' + rowf, '') + ' Fn old = wrap_fn(1, nullptr);'})
    caught('R5 a hook of a 64-bit module', hooks={**hooks, va: [module]})
    caught('R6 a dead address', dead=dead | {va})
    print('guest_off selftest ok: 10 plants caught')


if __name__ == '__main__':
    entries = read_list(LIST.read_text(encoding='utf-8')) if LIST.exists() else []
    rows, before, done, hooks, modules, dead = load()
    if '--list' in sys.argv:
        f = sys.argv[sys.argv.index('--list') + 1]
        for va, lst in sorted(rows.items()):
            for m, n, rf in sorted(lst):
                if rf == f: print('%08X\t%s\t%s\t%s' % (va, m, rf, 'DONE_ENTRY'))
        sys.exit(0)
    on, texts = direct_targets.rule_of_start(), sources()
    if '--selftest' in sys.argv: selftest(entries, rows, before, on, texts, done, hooks, modules, dead)
    bad, n, nf = faults(entries, rows, before, on, texts, done, hooks, modules, dead)
    for line in bad: print('FAIL ' + line)
    print('guest_off: %d addresses in %d row files whose translated body is cut, %d faults' % (n, nf, len(bad)))
    sys.exit(1 if bad else 0)
