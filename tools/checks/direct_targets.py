"""direct_targets.py - every target of a direct C++ call has exactly one body (names step of tools/build/player.py).
own/shared/k3_direct.cpp lists the addresses that C++ calls directly; the body of each one, `extern "C" const x32::Fn k3a_VA = ...`, stands beside its row.
When a file with such a line is deleted and the new body forgets it, every unit still compiles and only the link of the whole game fails (009E3040: the
search for a ship's way moved into path_search.cpp, 20.12). Here: a target without a body, and a body written twice. Bodies that port.py writes
itself (own/shared/k3_wrap.tsv) count, too.
Step 2, the winner: the dispatcher runs at an address the row that replace_install() takes, and it takes our own rows (install(), REPLACE, rep_own) before
every older row (port.py wraps, hooks). If an own row is on there, the direct calls must run that row's body, else callers and dispatcher run two different
bodies (B10.106: 007BB9A0 and 007BCFA0 got own rows, the direct calls still ran the wraps; the game logged K3_BYPASS only in flight). On or off is
answered by rep_rules.h itself (compiled here, with config/game/replace.ini). src/x64/k3/winners_b10.tsv must name the same row.
Not seen here: which of two own rows that are both on runs (the order of start): reported as a fault, too.
Step 3, own wraps (shipproof 23.12): wrap_fn(game::exe::fn::X, ...) in clean/own puts a function in front of X in the dispatcher only; the direct
C++ callers of a K3 target never reach it (and x32::k3_check runs before the own installs, so no K3_BYPASS line either). B20.11: deck_crew wrapped
UnitTraffic_Create 004A6830, called directly by UnitInstance_SEntityInit: gun crews and fire teams were never made in any flight. A wrapped target
must be in src/x64/k3/exclude.txt and dropped (k3/k3drop.py).
  python -B tools/checks/direct_targets.py [--selftest]      exit 1 = a fault"""
import collections, os, pathlib, re, subprocess, sys
R = pathlib.Path(__file__).resolve().parents[2]
OWN = R / 'src/x64/clean/own'
sys.path.insert(0, str(OWN.parent)); sys.path.insert(0, str(R / 'src/x64/k3')); sys.path.insert(0, str(R / 'tools/build'))
TARGET = re.compile(r'&k3a_([0-9A-F]{8})\b')
BODY = re.compile(r'^\s*extern "C" const x32::Fn k3a_([0-9A-F]{8}) =', re.M)


def faults(targets, texts, wrapped):
    """targets: the text of k3_direct.cpp; texts: {file: source}; wrapped: the text of k3_wrap.tsv"""
    bodies = collections.defaultdict(list)
    for name, text in texts.items():
        for va in BODY.findall(text): bodies[va].append(name)
    for line in wrapped.splitlines():
        if line.strip() and not line.startswith('#'): bodies[line.split('\t')[0]].append('k3_wrap.tsv')
    wanted = set(TARGET.findall(targets))
    out = ['%s is called directly and has no body (no line "extern \\"C\\" const x32::Fn k3a_%s = ...")' % (va, va) for va in sorted(wanted - bodies.keys())]
    return out + ['%s has %d bodies: %s' % (va, len(at), ', '.join(at)) for va, at in sorted(bodies.items()) if len(at) > 1], len(wanted)


ROW = r'\{\s*%s\s*,\s*"(\w+)"\s*,\s*"(\w+)"'
REPL = r'\bREPLACE\(\s*%s\s*,\s*(\w+)\s*,\s*(\w+)\s*\)'
FROM = r'rep_came_from\(\s*%s\s*,\s*"(\w+)"\s*\)'
SKEY = r'(?:s32\(\s*(?:::)?game::exe::(?P<sname>fn::[\w:]+)\s*\))'    # {s32(game::exe::fn::director::clearQueued), "lanec_weapons", ..., enter_720850}: 1488 rows that
                                                                       # exe_rows.KEY does not read (B20.1: 720850 on, its direct calls ran the weapon wrap)


KROW = r'\{\s*%s\s*,\s*kModule\s*,\s*"(\w+)"'                               # guestrep3: the module's name stands once per file, constexpr char kModule[] = "..."
MENU = re.compile(r'\bMENU_ROW2?\(\s*(?:::)?(?:game::)?(?:exe::)?(fn::[\w:]+)\s*,\s*([\w:<>, ]+?)\s*\)')
KMODULE = re.compile(r'\bkModule\[\]\s*=\s*"(\w+)"')


def key_value(m, A):
    return A[m.group('sname')] if m.groupdict().get('sname') else exe_rows_value(m, A)


def exe_rows_value(m, A):
    import exe_rows
    return exe_rows.value(m, A)


def own_rows(texts):
    """{va: [(module, name, file)]} of the rows our C++ registers as its own (install / REPLACE / rep_own), plus the module a moved row came from"""
    import exe_rows, k3rows
    A = exe_rows.names(str(OWN.parent)); rows = collections.defaultdict(set); before = {}
    for name, text in texts.items():
        if 'ROW' not in text and 'REPLACE' not in text and '"' not in text: continue
        f = name if name.endswith(('.cpp', '.inc')) and '/' in name else name
        for rx in (ROW % exe_rows.KEY, REPL % exe_rows.KEY, ROW % SKEY):
            for m in re.finditer(rx, text):
                try: va = key_value(m, A)
                except KeyError: continue
                rows[va].add((m.group(m.lastindex - 1), m.group(m.lastindex), f))
        module = KMODULE.search(text)
        for rx in (KROW % exe_rows.KEY, MENU) if module else ():
            for m in re.finditer(rx, text):
                try: va = A[m[1]] if rx is MENU else exe_rows.value(m, A)
                except KeyError: continue
                rows[va].add((module[1], m.group(m.lastindex), f))
        for m in re.finditer(FROM % exe_rows.KEY, text):
            try: before[exe_rows.value(m, A)] = m.group(m.lastindex)
            except KeyError: pass
    macro, _ = k3rows.load(str(OWN.parent).replace('\\', '/'))       # rows written with a macro (ROW(...), MEMBER(...))
    for va, lst in macro.items():
        for f, module, adapter, line, mac in lst: rows[va].add((module, mac, f[len('own/'):] if f.startswith('own/') else f))
    return rows, before


def rule_of_start():
    """a function (va, module, before) -> on, from rep_rules.h compiled with the replace.ini the game reads"""
    import hashlib, tempfile, toolchain
    src = '#include "rep_rules.h"\n#include <cstdio>\nint main(int, char** v) { std::FILE* f = std::fopen(v[1], "r"); const auto sw = x32::rep_rules::read(f); if (f) std::fclose(f);\n' \
          '  char m[200], b[200]; unsigned va; while (std::scanf("%x %199s %199s", &va, m, b) == 3) std::printf("%d\\n", x32::rep_rules::on(sw, m, va, b[0] == 45 ? "" : b) ? 1 : 0); }\n'
    rules = (OWN.parent / 'rep_rules.h').read_bytes()
    d = pathlib.Path(tempfile.gettempdir()) / ('direct_targets_' + hashlib.sha1(rules + src.encode()).hexdigest()[:12]); d.mkdir(exist_ok=True)
    exe = d / 'rep_on.exe'
    if not exe.exists():
        (d / 'rep_on.cpp').write_text(src)
        env = dict(os.environ); env.update(toolchain.env())
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O1', '/EHsc', '/std:c++20', '/I' + str(OWN.parent), '/Fe' + str(exe), '/Fo' + str(d / 'rep_on.obj'), str(d / 'rep_on.cpp')],
                           env=env, capture_output=True, text=True, creationflags=0x4000 if os.name == 'nt' else 0)
        if r.returncode: sys.exit('direct_targets: rep_rules.h does not compile: ' + r.stdout[-800:])
    ini = str(R / 'config/game/replace.ini')
    def on(asks):
        out = subprocess.run([str(exe), ini], input=''.join('%08X %s %s\n' % (va, m, b or '-') for va, m, b in asks), capture_output=True, text=True).stdout.split()
        return {k: v == '1' for k, v in zip(asks, out)}
    return on


def winner_faults(targets, texts, wrapped, rows, before, on, winners):
    """an own row on at a direct target whose direct calls run another body; two own rows on; winners_b10.tsv naming another row"""
    wrap = {l.split('\t')[0]: l.split('\t')[1] for l in wrapped.splitlines() if l.strip() and not l.startswith('#')}
    inc = collections.defaultdict(set)                                  # a .inc and the files that include it are one unit
    for name, text in texts.items():
        for m in re.finditer(r'#\s*include\s+"([^"]+\.inc)"', text): inc[name].add(next((n for n in texts if n.endswith('/' + m[1].split('/')[-1]) or n == m[1]), m[1]))
    body = collections.defaultdict(set)
    for name, text in texts.items():
        for va in BODY.findall(text): body[va] |= {name} | {k for k, v in inc.items() if name in v}
    asks = sorted({(va, m, before.get(va, '')) for va, lst in rows.items() for m, n, f in lst})
    state = on(asks); out = []
    wanted = set(TARGET.findall(targets))
    for t in sorted(wanted):
        va = int(t, 16); lit = sorted({(m, n, f) for m, n, f in rows.get(va, ()) if state[(va, m, before.get(va, ''))]})
        if not lit: continue
        if len({m for m, n, f in lit}) > 1: out.append('%s: own rows %s are all on; which one runs depends on the order of start' % (t, ', '.join('%s/%s' % (m, n) for m, n, f in lit))); continue
        m, n, f = lit[0]
        if t in wrap and not body.get(t): out.append('%s: the own row %s/%s (%s) wins at start, the direct calls run the wrap of %s (k3_wrap.tsv)' % (t, m, n, f, wrap[t]))
        elif body.get(t) and not ({x for _, _, x in lit} & body[t]): out.append('%s: the own row %s/%s (%s) wins at start, the direct calls run the body in %s' % (t, m, n, f, ', '.join(sorted(body[t]))))
    for va, (module, name) in sorted(winners.items()):
        lit = {m for m, n, f in rows.get(va, ()) if state[(va, m, before.get(va, ''))]}
        if lit and module not in lit: out.append('%08X: winners_b10.tsv names %s, the own row on at start is %s' % (va, module, ', '.join(sorted(lit))))
    return out


WRAP = re.compile(r'\bwrap_fn\(\s*(?:::)?game::exe::(fn::[\w:]+)\s*,')


def wrap_faults(targets, texts, A=None):
    """own wrap_fn of an address that C++ also calls directly (k3_direct.cpp): the direct callers skip the wrap"""
    if A is None:
        import exe_rows
        A = exe_rows.names(str(OWN.parent))
    wanted = set(TARGET.findall(targets)); out = []
    for name, text in sorted(texts.items()):
        for m in WRAP.finditer(text):
            va = A.get(m[1])
            if va is not None and '%08X' % va in wanted:
                out.append('%08X: %s wraps %s, but C++ calls it directly (K3): the wrap never runs for those callers; add it to src/x64/k3/exclude.txt and run k3/k3drop.py'
                           % (va, name, m[1]))
    return out


def read_winners(text=None):
    text = text if text is not None else (R / 'src/x64/k3/winners_b10.tsv').read_text(encoding='utf-8')
    return {int(f[0], 16): (f[1], f[2]) for f in (l.split('\t') for l in text.splitlines() if l.strip() and not l.startswith('#')) if len(f) >= 3}


def read():
    texts = {p.relative_to(OWN).as_posix(): p.read_text(encoding='utf-8', errors='replace') for p in (*OWN.rglob('*.cpp'), *OWN.rglob('*.inc'))}
    texts.update({p.name: p.read_text(encoding='utf-8', errors='replace') for p in OWN.parent.glob('*.cpp')})
    return texts['shared/k3_direct.cpp'], texts, (OWN / 'shared/k3_wrap.tsv').read_text(encoding='utf-8')


def selftest(real, start):
    targets, texts, wrapped = real
    rows, before, on, winners = start
    wrapped_va = next(l.split('\t')[0] for l in wrapped.splitlines() if l.strip() and not l.startswith('#'))
    planted = {**rows, int(wrapped_va, 16): rows.get(int(wrapped_va, 16), set()) | {('planes_steps', 'planted', 'planes/plane_steps.cpp')}}
    assert any(wrapped_va + ': the own row planes_steps/planted' in x for x in winner_faults(targets, texts, wrapped, planted, before, on, winners)), 'plant not caught: an own row wins over a wrapped direct target'
    va, (module, name) = next((va, w) for va, w in winners.items() if any(m == w[0] for m, n, f in rows.get(va, ())))
    assert any('%08X: winners_b10.tsv names' % va in x for x in winner_faults(targets, texts, wrapped, rows, before, on, {va: ('planted_module', name)})), 'plant not caught: winners_b10.tsv names a row that does not run'

    # B20.1 (ab7b53ad3): 720850 on as the lane C row {s32(game::exe::fn::director::clearQueued), "lanec_weapons", ...} (W2-3 took its pin out),
    # the direct calls still ran the weapon wrap: the game stopped at start with K3_BYPASS 00720850
    name = 'lanec_weapons/xweapons4887a0_01.cpp'; line = re.search(r'^extern "C" const x32::Fn k3a_00720850 =.*\n', texts[name], re.M)
    old = {**texts, name: texts[name].replace(line[0], '')}
    old_wrap = wrapped + '00720850\tweapon\tCC_FASTCALL\tweapon32_wd_internal_clear_primary_720850\n'
    assert any(x.startswith('00720850: the own row lanec_weapons/') for x in winner_faults(targets, old, old_wrap, rows, before, on, winners)), 'plant not caught: 720850 before the B20.1 fix'
    assert any(x.startswith('00720850: winners_b10.tsv names weapon') for x in winner_faults(targets, texts, wrapped, rows, before, on, {**winners, 0x720850: ('weapon', 'weapon WeaponDirector_InternalClearPrimaryCommand')})), 'plant not caught: 720850 winners line before the B20.1 fix'

    # t5 25.12: rows with kModule and MENU_ROW were not read, so nothing was said about 1000 addresses of guestrep3
    for name, va in (('text/scene_tokenizer.cpp', 0x8D9980), ('files/scene_paths.cpp', 0x7B34F0)):
        old = {**texts, name: texts[name].replace('k3a_%08X' % va, 'k3a_gone'), 'ai/second.cpp': 'extern "C" const x32::Fn k3a_%08X = GAME_MEMBER(old);\n' % va}
        assert any(x.startswith('%08X: the own row ' % va) for x in winner_faults(targets, old, wrapped, own_rows(old)[0], before, on, {})), 'plant not caught: the direct calls of %s run an older body' % name

    clean = faults(*real)[0]
    planted = dict(texts); name = 'ai/path_search.cpp'; line = re.search(r'^extern "C" const x32::Fn k3a_([0-9A-F]{8}) =.*\n', texts[name], re.M)
    planted[name] = texts[name].replace(line[0], '')
    assert set(faults(targets, planted, wrapped)[0]) - set(clean), 'plant not caught: a body taken away'
    planted = {**texts, 'ai/second.cpp': line[0]}
    assert set(faults(targets, planted, wrapped)[0]) - set(clean), 'plant not caught: a body written twice'
    first = next(l for l in wrapped.splitlines() if l.strip() and not l.startswith('#'))
    assert set(faults(targets, texts, wrapped.replace(first, '', 1))[0]) - set(clean), 'plant not caught: a wrapped body taken away'
    # shipproof 23.12: deck_crew wrapped UnitTraffic_Create while UnitInstance_SEntityInit called it directly (gun crews / fire teams never made)
    assert not wrap_faults(targets, texts), 'own wraps of direct targets in the real tree: ' + '; '.join(wrap_faults(targets, texts))
    t0 = sorted(TARGET.findall(targets))[0]
    import exe_rows
    A = exe_rows.names(str(OWN.parent)); nm = next(k for k, v in A.items() if v == int(t0, 16) and k.startswith('fn::'))
    planted = {**texts, 'ships/planted_wrap.cpp': 'void f() { g_next = wrap_fn(::game::exe::%s, &mine); }' % nm}
    assert any(x.startswith(t0 + ': ships/planted_wrap.cpp wraps') for x in wrap_faults(targets, planted, A)), 'plant not caught: an own wrap of a direct target'
    print('direct_targets selftest ok: 10 plants caught')


if __name__ == '__main__':
    real = read()
    rows, before = own_rows(real[1]); start = (rows, before, rule_of_start(), read_winners())
    if '--selftest' in sys.argv: selftest(real, start)
    bad, count = faults(*real)
    bad += winner_faults(*real, *start)
    bad += wrap_faults(real[0], real[1])
    for line in bad: print('FAIL ' + line)
    print('direct_targets: %d targets, %d wrong' % (count, len(bad)))
    sys.exit(1 if bad else 0)
