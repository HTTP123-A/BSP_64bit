"""rows_on.py - which C++ row really runs at each exe address, its source file and how that source is written (for census.py).

What runs is taken from the game itself: rows_list.txt (G64_ROWS_LIST, written by every tools/win4060 hidden_run.ps1 flight and by the Linux boot).
The first census guessed it from the sources and knew one registration form only ({0x..., "module", "name"}): it missed X64_GUI_ROW, the hook tables of
src/game (hooks_to_table) and the MEMBER/ROW/CDECL... macros, and so called 1,673 functions "lifted" that run our C++.
The sources are read only to find the FILE of a row. A running row without a file is reported, never dropped.
  python -B tools/retire/rows_on.py --selftest                 the plants below, no list needed
  python -B tools/retire/rows_on.py REPO ROWS_LIST             the known rows must be counted, prints the rows per style; exit 1 = a fault"""
import collections, json, os, re, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [ROOT + '/tools/checks', ROOT + '/src/x64/clean']
import enabled_rows as E, exe_rows

FORM = re.compile(r'(?:\bX64_GUI_ROW\(\s*|\{\s*\d+\s*,\s*|\{\s*|\b[A-Z]\w*\(\s*(?:\d+\s*,\s*)?)(' + E.KEY + r')\s*,(?:\s*"([\w.-]+)"\s*,\s*")?')
# rows that must be counted, one of each registration form: (address, module). Each was "lifted" in the first census.
KNOWN = (('0085AD80', 'weapon_cpp'), ('00859550', 'weapon_cpp'), ('006FDF20', 'anim_cpp'), ('00547480', 'weapon'), ('0084C4E0', 'guns'))
LEAST_ROWS = 25000                                                        # a shorter list is a cut file, not a game
REGISTERS = re.compile(r'\bc\.e(?:ax|bx|cx|dx|si|di|sp|bp)\b|\bm(?:8|16|32|f)\(|\bgoto L_|\bST\(\d\)')
OFFSETS = re.compile(r'\b(?:e|E|g|mem)\.(?:r|w)(?:8|16|32|f|64)\(|\b(?:at|rd|wr)<[\w:]+>\([^;\n]*\+\s*0x[0-9A-Fa-f]+|\+\s*0x[0-9A-Fa-f]{2,4}\)')


def read(path):
    try:
        with open(path, encoding='utf8', errors='replace') as f: return path, f.read()
    except OSError: return path, ''


def style(text):
    """lifted = registers, flags and labels of the exe; offsets = our structure, but fields as numbers; readable"""
    lines = text.count('\n') or 1
    if len(REGISTERS.findall(text)) > lines / 12: return 'lifted'
    return 'offsets' if len(OFFSETS.findall(text)) > lines / 12 else 'readable'


def registrations(text, names):
    """(address, module or '') of every row registration in a source text"""
    for key, module in FORM.findall(text):
        try: yield '%08X' % E.address(key, names), module
        except (KeyError, ValueError): pass                               # a name that exe.tsv does not have: no address


def read_list(path):
    rows = {}
    for l in open(path, encoding='utf8', errors='replace'):
        a = l.split()
        if len(a) >= 2 and re.fullmatch('[0-9A-F]{8}', a[0]): rows[a[0]] = a[1]
    return rows


def faults(rows, least=LEAST_ROWS):
    out = [] if len(rows) >= least else ['only %d rows in the list (a whole game has 30,000)' % len(rows)]
    return out + ['%s is not counted as a row of %s (found: %s)' % (a, m, rows.get(a)) for a, m in KNOWN if rows.get(a) != m]


def folder_of(path):                                                      # the implementation of a hook table lies beside it
    return path.rsplit('/', 1)[0]


def built_from(repo, texts):
    """module -> (its file, the text of that file and of everything of src/game it includes): what modules.json compiles for the src/game modules"""
    vendor = dict(l.rstrip('\n').split('\t')[:2] for l in open(repo + '/src/game/vendor_map.tsv', encoding='utf8') if not l.startswith('#') and '\t' in l)
    by_name = collections.defaultdict(list)
    for path in texts:
        if '/src/game/' in path: by_name[os.path.basename(path)].append(path)
    out = {}
    for name, spec in json.load(open(repo + '/src/x64/clean/modules.json', encoding='utf8')).items():
        if 'src' not in spec: continue
        first = repo + '/' + vendor.get(spec['src'], 'src/x64/' + spec['src'].removeprefix('../x64/')); seen, todo = set(), [first]
        while todo:
            path = todo.pop()
            if path in seen or path not in texts: continue
            seen.add(path)
            for inc in re.findall(r'#\s*include\s*"([^"]+)"', texts[path]):
                near = [q for q in by_name[os.path.basename(inc)] if q.endswith('/' + inc.replace('../', ''))]
                todo += near if len(near) == 1 else [q for q in near if folder_of(q) == folder_of(path)]
        old = out.get(spec.get('module', name))
        body = '\n'.join(texts[q] for q in sorted(seen) if '/src/game/exe/' not in q)
        out[spec.get('module', name)] = (first[len(repo) + 1:], (old[1] if old else '') + body)
    return out


def load(repo, rows_list):
    """{address: (module, file, kind)}; kind:
    hand       our C++ (own/)
    registers  our C++ that works on the exe's registers and stack itself (lua64, crt_*, hot_*)
    offsets    hand port of src/game with fields as numbers: e.r32(gun + 0x3F4)
    machine    written by a tool from the exe (generated_, lanec_, auto), checked in
    unplaced   runs, but its file was not found"""
    rows = read_list(rows_list); bad = faults(rows)
    if bad: raise SystemExit('ROWS_ON FAIL\n  ' + '\n  '.join(bad))
    clean = repo + '/src/x64/clean'; names = exe_rows.names(clean); files = []
    for base in (clean, repo + '/src/game'):
        for d, ds, fs in os.walk(base):
            ds[:] = [x for x in ds if x not in ('tests', '__pycache__')]
            files += [d.replace('\\', '/') + '/' + f for f in fs if f.endswith(('.cpp', '.h', '.inc', '.inl'))]
    with ThreadPoolExecutor(24) as pool: texts = dict(pool.map(read, files))
    where, tables = collections.defaultdict(list), collections.defaultdict(list)   # address -> (module or '', file) of the clean tree / of src/game
    for path, text in texts.items():
        if path.endswith(('/exe/addresses.h', '/exe/functions.h')): continue
        into = where if path.startswith(clean + '/') else tables
        for a, module in registrations(text, names):
            if a in rows: into[a].append((module, path[len(repo) + 1:]))
    ports = built_from(repo, texts); styles = {}
    def style_of(key, text):
        if key not in styles: styles[key] = {'readable': 'hand', 'offsets': 'offsets', 'lifted': 'registers'}[style(text)]
        return styles[key]
    folders = collections.defaultdict(list)
    for path, text in texts.items(): folders[folder_of(path)].append(text)
    rows_per_folder = collections.Counter((rows[a], folder_of(p)) for a, hits in tables.items() for p in {q for _, q in hits})
    out = {}
    for a, module in rows.items():
        hits = where.get(a, []); own = 'src/x64/clean/own/' + module + '.cpp'   # gui_cpp, weapon_cpp ...: the table gui_gen.py wrote
        path = own if any(p == own for _, p in hits) else next((p for m, p in hits if m == module), '')
        if not path and module in ports: out[a] = (module, ports[module][0], style_of(module, ports[module][1])); continue
        if not path: path = next((p for m, p in hits if not m), '')
        if not path and tables.get(a) and not module.startswith('no_'):   # the AI modules: their tables lie in src/game/ai
            path = max((p for _, p in tables[a]), key=lambda p: (rows_per_folder[module, folder_of(p)], p))
            out[a] = (module, path, style_of(folder_of(path), '\n'.join(folders[repo + '/' + folder_of(path)]))); continue
        if not path: out[a] = (module, '', 'unplaced'); continue
        top = path.split('/')[4] if path.startswith('src/x64/clean/own/') else ''
        out[a] = (module, path, 'machine' if top.startswith(('generated', 'auto', 'lanec')) else style_of(path, texts[repo + '/' + path]))
    return out


def selftest():
    names = {'fn::gun::step': 0x72D130}
    text = ('{0x72D5B0, "weapon_gun_setup", "selectMode", GAME_MEMBER(f)}, X64_GUI_ROW(0x85AD80, CC_FASTCALL, weapon_cpp::turret::step, "TurningGun_StepAim", 0, 0x00),\n'
            '    {157, 0x547480, (void*)f, "HudWeaponGroup_GunSightStatus"},\n    {68, ::game::exe::fn::gun::step, (void*)f, "x"},\nMEMBER(0x401230, f)\nS_(12, 0x84C4E0, f)\n')
    got = {a for a, _ in registrations(text, names)}
    assert got == {'0072D5B0', '0085AD80', '00547480', '0072D130', '00401230', '0084C4E0'}, got
    good = dict(KNOWN); assert not faults(good, 1)
    for a, _ in KNOWN:                                                    # plant: each known row dropped in turn (what the first census did)
        assert faults({k: v for k, v in good.items() if k != a}, 1), a
    assert faults(good)                                                   # plant: a cut list
    assert style('c.eax = m32(c.esp + 4);\n' * 20) == 'lifted' and style('e.w8(gun + 0x490, 0);\n' * 20) == 'offsets' and style('gun->wanted = wish;\n' * 20) == 'readable'
    print('ROWS_ON SELFTEST PASS: 6 registration forms, %d dropped rows and a cut list caught, 3 styles' % len(KNOWN))


if __name__ == '__main__':
    selftest()
    if len(sys.argv) > 2:
        rows = load(sys.argv[1].replace('\\', '/'), sys.argv[2])
        print('ROWS_ON PASS: %d running rows' % len(rows), dict(collections.Counter(k for _, _, k in rows.values())))
        print('  unplaced by module', collections.Counter(m for m, _, k in rows.values() if k == 'unplaced').most_common(8))
