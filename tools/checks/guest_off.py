"""guest_off.py - G1 (step 2b S11): the translated body of an exe function is cut from game_core.lib only where our C++ row surely always runs (names step of
tools/build/player.py). The list is src/x64/k2/guest_off.tsv (one line per address: address, module, row file under src/x64/clean/own, the done entry of
tools/checks/native64_done.tsv the row file adapts); tools/build/core_c.py hands it to src/x64/k2/k2gen.py, which cuts those bodies like the K2 dead ones and
points their entry at guest_off_call (a STOP that names the address). There is no switch that brings a body back: to undo, take the line out.
Rules (each has a plant in --selftest):
  R1 whole file   every row of a listed row file is listed, and every listed address has its row (that module) in that file: a range is a file, never half
  R2 done         the done entry is in native64_done.tsv and the row file includes a header of a done entry (it adapts finished native code)
  R3 runs         rep_rules.h with config/game/replace.ini (the file the game reads) says exactly one own row at the address is on: the row of the file, or,
                  where replace.ini pins the file's row off (ADDRESS:module=0), exactly one other own row (it is the owner then; the pin decided it)
  R4 nobody asks  no 64-bit C++ outside the row file asks for the translation at the address: core_fn( / wrap_fn( / set_fn( / ON(0x / Mark< with the
                  address (number or game::exe::fn name) as its argument; in a file where one of them takes a computed argument, any naming of the address
                  fails; the row file itself may use them only with literal arguments (an address or fn:: name of a body that is not cut).
                  A wrap_fn inside a function that clean/replace.cpp replace_install() calls after its row loop (after k3_check(), the *_install() wraps)
                  asks for nothing: it goes round what runs then, and for a listed address R3 proves that is our row (22.12, hud_readouts round 64DD30)
  R5 the body     no C++ outside the lifted core names the translated body itself (x32::f_ADDR, or f_ADDR in namespace x32: a site table, a second lift).
                  A hook of patches/HOOKS.tsv at the address is no fault: it is a row of a module, and replace_install() sets our own rows first, so while
                  ours is on (R3) the hook is an older version that is never set (clean C++: ... older versions not used)
  R6 a body       the address is not in the K2 dead list (k2gen.py STOPs too: no body, landing owner, a K1 hit inside the function, the entry). A K1 hit at
                  the address itself is a start the dispatcher runs, i.e. our row
  R7 cascade      src/x64/k2/guest_off_cascade.tsv (address, every lifted body that calls it; k2gen.py proves the callers on the lifted graph and that it
                  sits in no pointer table, is named by no C++ number, is no landing owner/K1 hit/entry): every caller is cut (listed here, K2 dead or a
                  cascade line), one of them by G1; no own row at the address; no C++ of src/x64 or src/game names it (number, _ADDR, game::exe::fn name);
                  R5 for its body
  python -B tools/checks/guest_off.py [--selftest] [--list ROWFILE] [--candidates]   exit 1 = a fault; --list prints the lines of a row file to paste into
  the list; --candidates prints the row files that adapt a done entry, are not listed and would pass whole"""
import collections, os, pathlib, re, sys
R = pathlib.Path(__file__).resolve().parents[2]
X64 = R / 'src/x64'; OWN = X64 / 'clean/own'
LIST = X64 / 'k2/guest_off.tsv'; CASCADE = X64 / 'k2/guest_off_cascade.tsv'; GAME = R / 'src/game'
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


def read_cascade(text):
    out = []
    for n, l in enumerate(text.splitlines(), 1):
        if not l.strip() or l.startswith('#'): continue
        f = l.split('\t')
        if len(f) != 2 or not re.fullmatch(r'[0-9A-F]{8}', f[0]) or not re.fullmatch(r'(?:[0-9A-F]{8} ?)+', f[1].strip()): out.append(('bad', n, l)); continue
        out.append((int(f[0], 16), tuple(int(x, 16) for x in f[1].split())))
    return out


def wide_texts():
    """{rel: raw text} of every C++ file of src/x64 (SCAN dirs, the skipped ones too but the lifted out/ and clean/tests) and src/game: R5 and R7 look for names"""
    out = {}
    for base, tops in ((X64, SCAN), (GAME, ('.',))):
        for top in tops:
            d = base / top
            for p in d.rglob('*') if d.is_dir() else []:
                if p.suffix not in EXTS: continue
                rel = ('' if base == X64 else 'game/') + p.relative_to(base).as_posix()
                if 'clean/tests/' in rel or '/out/' in rel or rel.startswith('clean/gen_src/'): continue   # 24.12: a stray port.py overlay (ignored) = src/game, read as game/
                out[rel] = p.read_text(encoding='utf-8', errors='replace')
    return out


ASK_ARG = re.compile(r'\b(?:core_fn|wrap_fn|set_fn)\s*\(\s*([^,()]*(?:\([^()]*\))?[^,()]*)|\bON\(\s*(0x[0-9A-Fa-f]+)|\bMark<\s*([^>]*)>')


def post_row_installers(texts):
    """names of the functions replace_install() of clean/replace.cpp calls after k3_check() (every row is in the table then): a wrap_fn there goes round our row"""
    t = texts.get('clean/replace.cpp')   # SKIP keeps it out of sources() (it sets every row); read here, a selftest plant comes in through texts
    if t is None: t = native64_ratchet.strip((X64 / 'clean/replace.cpp').read_text(encoding='utf-8', errors='replace')) if (X64 / 'clean/replace.cpp').exists() else ''
    m = re.search(r'\bvoid\s+replace_install\s*\(\s*\)\s*\{', t)
    if not m: return set()
    body = t[m.end():]; depth = 1
    for i, ch in enumerate(body):
        depth += (ch == '{') - (ch == '}')
        if depth == 0: body = body[:i]; break
    k = body.find('k3_check();')
    return set(re.findall(r'^\s*(\w+_install)\s*\(\s*\)\s*;', body[k:], re.M)) if k >= 0 else set()


def after_rows(t, installers):
    """the text with every wrap_fn( inside the body of a post-row installer renamed wrap_round( (it asks for no body; core_fn/set_fn/ON/Mark stay)"""
    if 'wrap_fn' not in t or not installers: return t
    out, at = [], 0
    for m in re.finditer(r'\bvoid\s+(\w+)\s*\(\s*\)\s*\{', t):
        if m.group(1) not in installers or m.start() < at: continue
        depth, j = 1, m.end()
        while j < len(t) and depth: depth += (t[j] == '{') - (t[j] == '}'); j += 1
        out.append(t[at:m.end()]); out.append(re.sub(r'\bwrap_fn\s*\(', 'wrap_round(', t[m.end():j])); at = j
    return ''.join(out) + t[at:]


LIFT_DEF = re.compile(r'^[^\n;{}()]*?\b(\w*?\b(?:\w+_)?[lf]h?_([0-9a-fA-F]{6,8}))\s*\((?:[^;{}()]|\([^()]*\))*\)\s*\{', re.M)
_family, _defs = {}, {}
def family_only(c, wide):
    """True when every naming of the lift family of address c (l_c, rr32_l_c, lh_c, f_C ...) in the texts is a row keyed by 0xc, a declaration or
    sits inside a body of that family (kept per texts and address)"""
    k = (c, id(wide))
    if k in _family: return _family[k][1]
    ident = re.compile(r'\b\w*[lf]h?_0*%x\b' % c, re.I)
    key = re.compile(r'0x0*%x[uU]?\b' % c, re.I)
    famdef = re.compile(r'^[^\n;]*\b\w*[lf]h?_0*%x\b\s*(?:<[^>\n]*>)?\s*\([^;\n]*\)\s*\{[ \t]*(?://[^\n]*)?$' % c, re.I | re.M)
    needle = ('%x' % c).lower()
    ok = True
    for rel2, t2 in wide.items():
        if needle not in t2.lower() or not ident.search(t2): continue
        bodies = []                                                             # bodies of the lift family of this address (lift, wrapper, thunk)
        for fd in famdef.finditer(t2):
            depth, k0 = 0, fd.end() - 1
            while k0 < len(t2) and t2[k0] != '{': k0 -= 1
            k2 = k0
            for k2 in range(k0, len(t2)):
                depth += (t2[k2] == '{') - (t2[k2] == '}')
                if depth == 0: break
            bodies.append((fd.start(), k2))
        for m in ident.finditer(t2):
            a0 = t2.rfind('\n', 0, m.start()) + 1
            a1 = t2.find('\n', m.end()); a1 = len(t2) if a1 < 0 else a1
            line = t2[a0:a1]
            if key.search(line) or any(b0 <= a0 <= b1 for b0, b1 in bodies): continue
            s2 = line.strip()
            if re.search(r'\)\s*;\s*(//.*)?$', s2) and not re.search(r'[=(,]\s*&?\s*[\w:]*[lf]h?_0*%x\b\s*(<[^>]*>)?\s*\(' % c, s2, re.I): continue   # a declaration
            ok = False; break
        if not ok: break
    _family[k] = (wide, ok)
    return ok


def second_lift(va, rel, wide, g1_rows):
    """N1 6d: True when every naming of cascade body `va` in `rel` sits in a second lift of one of its G1 callers (src/game modules: l_ADDR,
    rr32_l_ADDR, x32::physics::f_ADDR ...) and that lift is reached only through rows keyed by the caller's own address (dcall / hook / physics
    tables: older versions of a G1 address, never set while our row runs, R3), never by a call from other code. g1_rows: G1 callers of va."""
    t = wide[rel]
    names = [m for m in re.finditer(r'(?:0x|_)0*%x[uU]?\b' % va, t, re.I)]
    if not names: return False
    k = (rel, id(t))
    if k not in _defs: _defs[k] = list(LIFT_DEF.finditer(t))
    defs = _defs[k]
    for m in names:
        d = [x for x in defs if x.start() < m.start()]
        if not d: return False
        d = d[-1]
        c = int(d.group(2), 16)
        if c not in g1_rows: return False
        depth, j = 0, t.index('{', d.end() - 1)           # the naming must sit inside that body
        for k in range(j, len(t)):
            depth += (t[k] == '{') - (t[k] == '}')
            if depth == 0: break
        if not (j < m.start() < k): return False
        if not family_only(c, wide): return False
    return True


def retired_network():
    """the addresses of tools/checks/retired_network.tsv (N1: bodies that left the build); their callees may be a cascade (6c)"""
    p = R / 'tools/checks/retired_network.tsv'
    if not p.exists(): return set()
    return {int(l.split('\t')[0], 16) for l in p.read_text(encoding='utf-8').splitlines() if l.strip() and not l.startswith('#') and re.match(r'[0-9A-Fa-f]{6,8}\t', l)}


def ask_args(t):
    """the arguments of the asking calls of a text, or None where one is computed (a variable, an expression: any naming of an address counts then).
    A declaration (`Fn wrap_fn(u32 va, Fn f)`) is no call."""
    out = []
    for m in ASK_ARG.finditer(t):
        a = (m.group(1) if m.group(1) is not None else m.group(2) or m.group(3) or '').strip()
        if re.fullmatch(r'(?:const\s+)?[\w:]+\s*[*&]?\s+\w+', a): continue
        if not re.fullmatch(r'0x[0-9A-Fa-f]+u?|(?:::)?(?:game::exe::)?fn::[\w:]+', a): return None
        out.append(a)
    return out


_named = {}
def body_names(vas, wide):
    """{va: [file]} of C++ that names the translated body f_ADDR as x32::f_ADDR, or bare after a `namespace x32 {` (the namespace opened last before it;
    x32::physics / x32::camera are lifts of their own). One pass over the texts, kept per texts."""
    if id(wide) not in _named:
        rx, out = re.compile(r'(?<![\w])f_([0-9A-F]{8})\b'), collections.defaultdict(set)
        ns = re.compile(r'\bnamespace\s+([\w:]+)\s*\{')
        for rel, t in wide.items():
            if 'f_' not in t: continue
            opens = [(m.start(), m.group(1)) for m in ns.finditer(t)]
            for m in rx.finditer(t):
                last = [n for at, n in opens if at < m.start()]      # the namespace opened last before it: x32 is the core's, x32::physics etc. a lift of its own
                before = t[max(0, m.start() - 5):m.start()]
                if before == 'x32::' or (not before.endswith(':') and last and last[-1] == 'x32'): out[int(m.group(1), 16)].add(rel)   # physics::f_ is another lift
        _named[id(wide)] = (wide, out)
    out = _named[id(wide)][1]
    return {v: sorted(out[v]) for v in vas if v in out}


_tokens = {}
def tokens(wide):
    """({address: files naming 0xADDR or _ADDR}, {fn:: name tail: files}) of the texts, one pass, kept per texts"""
    if id(wide) not in _tokens:
        num, fn = collections.defaultdict(set), collections.defaultdict(set)
        rn, rf = re.compile(r'(?:0x|_)([0-9A-Fa-f]{6,8})u?\b'), re.compile(r'\bfn::([\w:]+)')
        for rel, t in wide.items():
            for x in rn.findall(t): num[int(x, 16)].add(rel)
            for x in rf.findall(t): fn[x].add(rel)
        _tokens[id(wide)] = (wide, num, fn)
    return _tokens[id(wide)][1:]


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


def faults(entries, rows, before, on, texts, done, hooks, modules, dead, cascade=(), wide=None, dead_only=None, k1=frozenset()):
    """entries: read_list(); rows: {va: {(module, name, file under own/)}}; on: direct_targets.rule_of_start(); texts: sources(); done: native64_done rows;
    hooks: {va: [module]} of HOOKS.tsv (no rule any more, kept for the report); modules: names of modules.json; dead: addresses of the K2 dead list;
    cascade: read_cascade(); wide: wide_texts(); dead_only: the K2 dead list (R7 callers); k1: the K1 hits"""
    wide = wide or {}; dead_only = dead if dead_only is None else dead_only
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
        others = sorted({'%s/%s (%s)' % (m, n, f) for m, n, f in rows.get(va, ()) if m != module and state.get((va, m, before.get(va, '')))})
        if mine is not None and not mine:
            if len(others) != 1: out.append('R3 %08X %s is switched off by config/game/replace.ini and %s other own rows are on: %s' % (va, module, len(others) or 'no',
                                            'the cut body would run (STOP)' if not others else ', '.join(others) + '; which one runs depends on the order of start'))
        elif others: out.append('R3 %08X: other own rows are on as well: %s; which one runs depends on the order of start' % (va, ', '.join(others)))
    # R4
    post = post_row_installers(texts)
    texts = {rel: after_rows(t, post) for rel, t in texts.items() if rel != 'clean/replace.cpp'}
    asking = {rel: t for rel, t in texts.items() if ASKS.search(t)}
    args = {rel: ask_args(t) for rel, t in asking.items()}
    for va, (module, rowf, entry) in sorted(listed.items()):
        pat = re.compile(r'0x0*%Xu?\b|0x0*%xu?\b' % (va, va) + ''.join(r'|\bfn::' + re.escape(n.split('fn::', 1)[-1]) + r'\b' for n in by_va.get(va, ()) if n.startswith('fn::')))
        for rel, t in sorted(asking.items()) + ([('clean/own/' + rowf, texts['clean/own/' + rowf])] if 'clean/own/' + rowf in texts and 'clean/own/' + rowf not in asking else []):
            own_file = rel == 'clean/own/' + rowf
            if own_file and not ASKS.search(t): continue
            if own_file and args.get(rel) is None:   # the row file may ask for other bodies by a literal address or fn:: name, never by a computed one
                out.append('R4 %s (row file of %08X) asks the dispatcher for a body by a computed address (core_fn/wrap_fn/set_fn)' % (rowf, va)); continue
            where = t if args.get(rel) is None else ' '.join(args[rel])
            if ASKS.search(t) and pat.search(where): out.append('R4 %08X: %s names it and uses core_fn/wrap_fn/set_fn/ON/Mark: it may ask for the translation' % (va, rel))
    # R5
    named = body_names(set(listed) | {c[0] for c in cascade if c[0] != 'bad'}, wide)
    for va in sorted(listed):
        for rel in named.get(va, ()): out.append('R5 %08X: %s names the translated body f_%08X itself' % (va, rel, va))
    # R6
    for va in sorted(listed):
        if va in dead: out.append('R6 %08X is in the K2 dead list: it has no body to cut' % va)
    # R7
    casc = {}
    for c in cascade:
        if c[0] == 'bad': out.append('guest_off_cascade.tsv line %d is not "ADDRESS<TAB>callers": %s' % (c[1], c[2])); continue
        if c[0] in casc: out.append('R7 %08X is listed twice in guest_off_cascade.tsv' % c[0])
        casc[c[0]] = c[1]
    if casc:
        g1 = set(listed) | set(casc) | retired_network()   # N1 6c: a retired network body (tools/checks/retired_network.tsv) is cut as well
        nums, fns = tokens(wide)
        for va, cs in sorted(casc.items()):
            if va in listed: out.append('R7 %08X is a row address of guest_off.tsv, not a cascade' % va)
            if va in dead or va in k1: out.append('R7 %08X is K2 dead or a K1 hit' % va)
            if rows.get(va): out.append('R7 %08X has own rows (%s): a switch could ask for the body' % (va, ', '.join(sorted('%s/%s' % (m, n) for m, n, f in rows[va]))))
            if not cs: out.append('R7 %08X has no caller' % va)
            left = [c for c in cs if c not in g1 and c not in dead_only]
            if left: out.append('R7 %08X: callers %s are not cut' % (va, ' '.join('%08X' % c for c in left)))
            if cs and not set(cs) & g1: out.append('R7 %08X: only K2 dead bodies call it, no G1 cut or retired caller' % va)
            for rel in named.get(va, ()): out.append('R7 %08X: %s names the translated body f_%08X itself' % (va, rel, va))
        for va in casc:
            at = set(nums.get(va, ()))
            for n in by_va.get(va, ()):
                if n.startswith('fn::'): at |= fns.get(n.split('fn::', 1)[-1], set())
            g1_callers = {c for c in casc[va] if c in listed}
            for rel in sorted(at):
                if rel.startswith('game/') and g1_callers and second_lift(va, rel, wide, g1_callers): continue   # N1 6d: an older lift of a G1 caller
                out.append('R7 %08X: %s names it (a call by address or name would reach the cut body)' % (va, rel))
    return sorted(set(out)), len(listed), len(files)


def gui_rows(texts):
    """the X64_GUI_ROW tables of own/*_cpp.cpp (weapon_cpp ...), registered under one module name each: own rows like the others (23.12: R3 did not see them)"""
    out = []
    for name, text in sorted(texts.items()):
        module = re.search(r'\bgui_register\("(\w+)"', text)
        if module: out += [(int(a, 16), module[1], n, name) for a, n in re.findall(r'^\s*X64_GUI_ROW\((0x[0-9A-Fa-f]+),[^"\n]*"([^"]*)"', text, re.M)]
    return out


def load():
    targets, texts, wrapped = direct_targets.read()
    rows, before = direct_targets.own_rows(texts)
    for va, module, name, rowf in gui_rows({p.name: p.read_text(encoding='latin1') for p in OWN.glob('*_cpp.cpp')}): rows.setdefault(va, set()); rows[va] = set(rows[va]) | {(module, name, rowf)}
    done = native64_ratchet.read_tsv(str(R / 'tools/checks/native64_done.tsv'))
    hooks = collections.defaultdict(list)
    for l in (X64 / 'patches/HOOKS.tsv').read_text(encoding='latin1').splitlines():
        p = l.split('\t')
        if len(p) > 3 and re.fullmatch(r'[0-9A-Fa-f]{8}', p[2]): hooks[int(p[2], 16)].append(p[3].split(' ')[0])
    import json
    modules = set(json.loads((X64 / 'clean/modules.json').read_text(encoding='utf-8')))
    dead = {int(l.split()[0], 16) for l in (X64 / 'k2/dead.txt').read_text().splitlines() if l.strip()}
    k1 = {int(l.split()[0], 16) for l in (X64 / 'k2/k1_hits.txt').read_text().splitlines() if l.strip()}
    return rows, before, done, hooks, modules, dead, k1


def done_entry_of(rowf, done):
    p = OWN / rowf
    if not p.exists(): return None
    inc = re.findall(r'#\s*include\s+"([^"]+)"', p.read_text(encoding='utf-8', errors='replace'))
    incs = {os.path.normpath(os.path.join(os.path.dirname(rowf), i)).replace('\\', '/') for i in inc} | {i[len('own/'):] for i in inc if i.startswith('own/')}
    return next((i for i in sorted(incs) if native64_ratchet.done_matches(done, i)), None)


def candidates(entries, rows, before, on, texts, done, hooks, modules, dead, wide, k1):
    """the not yet listed row files that include a done header, each tried whole on top of the list: print the list lines of those that pass, then the rest"""
    listed = {e[2] for e in entries if e[0] != 'bad'}
    byfile = collections.defaultdict(set)
    for va, lst in rows.items():
        for m, n, f in lst: byfile[f].add((va, m))
    tried = []
    for f in sorted(byfile):
        e = None if f in listed else done_entry_of(f, done)
        if e: tried.append((f, [(va, m, f, e) for va, m in sorted(byfile[f])]))
    base = set(faults(entries, rows, before, on, texts, done, hooks, modules, dead, wide=wide, k1=k1)[0])
    ok, no = [], []
    for f, lines in tried:
        if len({va for va, *_ in lines}) != len(lines): no.append((f, ['an address with two rows in the file'])); continue
        bad = sorted(set(faults(entries + lines, rows, before, on, texts, done, hooks, modules, dead, wide=wide, k1=k1)[0]) - base)
        (no if bad else ok).append((f, bad or lines))
    for f, lines in ok:
        for va, m, rf, e in lines: print('%08X\t%s\t%s\t%s' % (va, m, rf, e))
    for f, bad in no: print('# %s: %d faults, e.g. %s' % (f, len(bad), bad[0][:200]), file=sys.stderr)
    print('# %d row files would pass (%d addresses), %d not' % (len(ok), sum(len(l) for _, l in ok), len(no)), file=sys.stderr)


def selftest(entries, rows, before, on, texts, done, hooks, modules, dead, cascade, wide, k1):
    base_args = dict(entries=entries, rows=rows, before=before, on=on, texts=texts, done=done, hooks=hooks, modules=modules, dead=dead, cascade=cascade, wide=wide, k1=k1)
    base = set(faults(**base_args)[0])
    real = [e for e in entries if e[0] != 'bad']
    assert real, 'guest_off selftest: the list is empty, nothing to plant on'
    va, module, rowf, entry = real[0]
    n = [0]
    def caught(why, **k):
        a = dict(base_args); a.update(k); n[0] += 1
        new = set(faults(**a)[0]) - base
        assert new, 'guest_off selftest: plant not caught: ' + why
    def passes(why, **k):
        a = dict(base_args); a.update(k); n[0] += 1
        new = set(faults(**a)[0]) - base
        assert not new, 'guest_off selftest: a good case fails: %s: %s' % (why, sorted(new)[:2])
    other = ('planted_module', 'planted', 'planted/other.cpp')
    caught('R1 a row of the file left out', entries=[e for e in entries if e != real[0]])
    caught('R1 packed row macros', texts={**texts, 'clean/own/' + rowf: 'ROW(1, a), ROW(2, b),'})
    caught('R1 an address without its row', entries=entries + [(0x401000, module, rowf, entry)])
    caught('R2 a done entry that is not done', entries=[(va, module, rowf, 'planted/not_done.cpp')] + [e for e in entries if e != real[0]])
    caught('R3 the row switched off, no other row', on=lambda asks: {k: False if k[0] == va else v for k, v in on(asks).items()})
    caught('R3 a second own row on', rows={**rows, va: set(rows[va]) | {other}}, on=lambda asks: {k: True if k[1] == 'planted_module' else v for k, v in on(asks).items()})
    passes('R3 the row pinned off, one other own row on', rows={**rows, va: set(rows[va]) | {other}},
           on=lambda asks: {k: (k[1] == 'planted_module') if k[0] == va else v for k, v in on(asks).items()})
    got = gui_rows({'x_cpp.cpp': '    X64_GUI_ROW(0x%X, CC_FASTCALL, a::b::step, "Step", 0, 0x00),\nconst bool done = x32::gui_register("x_cpp", kRows, 1);' % va})
    if got != [(va, 'x_cpp', 'Step', 'x_cpp.cpp')]: raise SystemExit('guest_off selftest: a X64_GUI_ROW table is not read: %s' % got)
    caught('R3 the row pinned off, two other own rows on', rows={**rows, va: set(rows[va]) | {other, ('planted_2', 'p2', 'planted/two.cpp')}},
           on=lambda asks: {k: (k[1] in ('planted_module', 'planted_2')) if k[0] == va else v for k, v in on(asks).items()})
    caught('R4 core_fn of the address', texts={**texts, 'clean/own/planted/wrap.cpp': 'void f(Cpu& c) { x32::core_fn(0x%X)(c); }' % va})
    caught('R4 a computed core_fn in a file that names the address', texts={**texts, 'clean/own/planted/wrap.cpp': 'u32 a = 0x%X; void f(Cpu& c) { x32::core_fn(a)(c); }' % va})
    passes('R4 a file that names the address and asks for another one', texts={**texts, 'clean/own/planted/wrap.cpp': 'u32 a = 0x%X; void f(Cpu& c) { x32::core_fn(0x401000)(c); }' % va})
    inst = 'void x_install() { const u32 vas[] = {0x%X}; for (u32 v : vas) { Fn f = wrap_fn(v, g); } }' % va
    texts = {**texts, 'clean/replace.cpp': native64_ratchet.strip((X64 / 'clean/replace.cpp').read_text(encoding='utf-8', errors='replace'))}
    assert post_row_installers(texts) and 'g_stop_note = stop_note;' in texts['clean/replace.cpp'], 'guest_off selftest: clean/replace.cpp replace_install() changed shape (no *_install() after k3_check() / no g_stop_note line)'
    rp = re.sub(r'(?m)^[ \t]+k3_check\(\);', lambda m: m.group(0) + '\n    x_install();', texts['clean/replace.cpp'], count=1)
    passes('R4 a computed wrap_fn in an installer replace_install() calls after the rows', texts={**texts, 'clean/replace.cpp': rp, 'clean/own/planted/wrap.cpp': inst})
    caught('R4 the same wrap_fn in an installer nobody calls after the rows', texts={**texts, 'clean/own/planted/wrap.cpp': inst})
    caught('R4 the installer is called before the rows are in', texts={**texts, 'clean/replace.cpp': texts['clean/replace.cpp'].replace('g_stop_note = stop_note;', 'g_stop_note = stop_note; x_install();', 1), 'clean/own/planted/wrap.cpp': inst})
    caught('R4 a core_fn of the address inside a post-row installer', texts={**texts, 'clean/replace.cpp': rp,
           'clean/own/planted/wrap.cpp': 'void x_install() { x32::core_fn(0x%X)(c); }' % va})
    caught('R4 a wrap_fn outside the installer in the same file', texts={**texts, 'clean/replace.cpp': rp, 'clean/own/planted/wrap.cpp': inst + ' void later() { wrap_fn(0x%X, g); }' % va})
    caught('R4 the row file asks for a body by a computed address', texts={**texts, 'clean/own/' + rowf: texts.get('clean/own/' + rowf, '') + ' Fn old = wrap_fn(1, nullptr);'})
    caught('R4 the row file asks for its own body', texts={**texts, 'clean/own/' + rowf: texts.get('clean/own/' + rowf, '') + ' x32::core_fn(0x%X)(c);' % va})
    passes('R4 the row file asks for a body that is not cut', texts={**texts, 'clean/own/' + rowf: texts.get('clean/own/' + rowf, '') + ' x32::core_fn(0x401000)(c);'})
    caught('R5 a site table names the translated body', wide={**wide, 'game/planted/sites.inc': '{0x%X, x32::f_%08X},' % (va, va)})
    caught('R5 a second lift in namespace x32', wide={**wide, 'game/planted/lift.cpp': 'namespace x32 {\nvoid f_%08X(Cpu& c) {}\n}' % va})
    passes('R5 a hook of a 64-bit module (an older row, never set)', hooks={**hooks, va: [module]})
    caught('R6 a dead address', dead=dead | {va})
    cva = 0x00401010
    while cva in rows or cva in dead: cva += 0x10
    good = [(cva, (va,))]
    passes('R7 a cascade body only the cut row calls', cascade=good)
    caught('R7 a caller that stays', cascade=[(cva, (va, 0x00401000))])
    assert retired_network(), 'guest_off selftest: tools/checks/retired_network.tsv has no address'
    passes('R7 a cascade body only a retired network body calls', cascade=[(cva, (min(retired_network()),))])
    lift = 'template <int PC> CallRet l_%x(E& e, u32 esp) {\n    { u32 V = 0x%xu; esp -= 4; }\n}\n' % (va, cva)
    table = '    {0x%xU, &l_%x<0>, 5u},\nCallRet l_%x(E& e, u32 esp);\n' % (va, va, va)
    passes('R7 a second lift of the G1 caller pushes it, reached only by rows keyed by the caller', cascade=good,
           wide={**wide, 'game/planted/lift.h': lift, 'game/planted/rows.cpp': table})
    caught('R7 the second lift is also called from other code', cascade=good,
           wide={**wide, 'game/planted/lift.h': lift, 'game/planted/rows.cpp': table + 'void go(E& e) { l_%x<0>(e, 0); }\n' % va})
    caught('R7 a naming outside any lift of a G1 caller', cascade=good, wide={**wide, 'game/planted/lift.h': 'void other() { push(0x%xu); }\n' % cva})
    caught('R7 only K2 dead callers', cascade=[(cva, (next(iter(dead)),))])
    caught('R7 an own row at the cascade address', cascade=good, rows={**rows, cva: {other}})
    caught('R7 C++ names the cascade address', cascade=good, wide={**wide, 'game/planted/call.cpp': 'call_v(e, 0x%X, s, {});' % cva})
    caught('R7 a cascade address that is a row address', cascade=[(va, (real[-1][0],))])
    print('guest_off selftest ok: %d plants (caught and passed as they should)' % n[0])


if __name__ == '__main__':
    entries = read_list(LIST.read_text(encoding='utf-8')) if LIST.exists() else []
    cascade = read_cascade(CASCADE.read_text(encoding='utf-8')) if CASCADE.exists() else []
    rows, before, done, hooks, modules, dead, k1 = load()
    if '--list' in sys.argv:
        f = sys.argv[sys.argv.index('--list') + 1]
        for va, lst in sorted(rows.items()):
            for m, n, rf in sorted(lst):
                if rf == f: print('%08X\t%s\t%s\t%s' % (va, m, rf, 'DONE_ENTRY'))
        sys.exit(0)
    on, texts, wide = direct_targets.rule_of_start(), sources(), wide_texts()
    if '--candidates' in sys.argv: candidates(entries, rows, before, on, texts, done, hooks, modules, dead, wide, k1); sys.exit(0)
    if '--selftest' in sys.argv: selftest(entries, rows, before, on, texts, done, hooks, modules, dead, cascade, wide, k1)
    bad, n, nf = faults(entries, rows, before, on, texts, done, hooks, modules, dead, cascade, wide, k1=k1)
    for line in bad: print('FAIL ' + line)
    print('guest_off: %d addresses in %d row files + %d cascade bodies whose translated body is cut, %d faults' % (n, nf, len(cascade), len(bad)))
    sys.exit(1 if bad else 0)
