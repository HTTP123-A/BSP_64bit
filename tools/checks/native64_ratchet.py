# native64_ratchet.py - check: every 32-bit dependency count in src/x64/clean/own may only go down (Step 2a S0, 19/12).
# Per top folder of own/ (files directly in own/ = folder "(root)"; generated_*/lanec_*/auto* folders are "generated", the rest "readable") the script counts:
#   ref_field   Ref<> / Counted<> fields                      at_off     at<T>(p, off)
#   raw_mem     m8/m16/m32/m64/mf/md, gp<>, global<>          address_of addressOf(
#   addr_math   u32(x)<<, .address +/-, advance(              exe_call   call*/callVia*/callVirtual*, exe::Fn(
#   exe_var     exe::var::X and g_XXXXXX                      game_row   GAME_*( rows
#   singleton   fixed object slots outside shared/owners.h are always errors in readable code
#   container   String / Array< / Vector< / List< / Tree<     heap_pool  game heap and pool calls
# Comments and string literals are removed first, so a count inside a comment or a "string" is not a hit.
# tools/checks/native64_baseline.tsv: folder, metric, count (one line per folder and metric > 0). A count above its baseline = exit 1.
#   --update lowers the baseline to the current counts and never raises it (a new folder or metric above 0 stays a failure).
# tools/checks/native64_done.tsv: glob (relative to own/; a folder name = the whole folder), reason. Every file matched must count 0 in every metric, else exit 1
#   naming file, metric and count. A finished folder stays at 0.
#   python -B tools/checks/native64_ratchet.py [--root WT] [--update] [--init] [--list] [--self-test]
#   exit 0 = held (improvements printed), 1 = a count rose or a done entry is not 0, 2 = usage / missing baseline.
#   --init writes a first baseline (refuses to overwrite one). --list prints the per-folder table.
import fnmatch, os, re, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
SKIP_NONE = ()
GEN = re.compile(r'^(generated_|lanec_|auto)')
EXTS = ('.cpp', '.h', '.inc', '.inl', '.hpp', '.c', '.cc')

# comments and literals: one pass, left to right (a // inside a string is not a comment). Block comments keep their newlines.
STRIP = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\[^\'\n]{1,4}|[^\'\\\n])\'', re.S)
def _blank(m):
    s = m.group(0)
    if s.startswith('/*'): return '\n' * s.count('\n')
    if s[0] == '"': return '""'
    if s[0] == "'": return "''"
    return ''
def strip(text): return STRIP.sub(_blank, text)

METRICS = (
    ('ref_field', re.compile(r'\b(?:hot::|game::)?(?:Ref|Counted)<[^;()]*>\s+\w+(?:\s*,\s*\w+)*\s*;')),
    ('at_off', re.compile(r'\bat<[^>]+>\s*\(')),
    ('raw_mem', re.compile(r'\b(?:x32::)?m(?:8|16|32|64|f|d)\s*\(|\bgp<|\bglobal<')),
    ('address_of', re.compile(r'\baddressOf\(')),
    ('addr_math', re.compile(r'\bu32\(\s*\w+\s*\)\s*<<|\.address\s*[+\-]|\badvance\(')),
    ('exe_call', re.compile(r'\b(?:call|callRegisters|callFloat|callFloatRegisters|callVirtual|callVirtualFloat|callVia|callRegistersVia|callFloatVia)\s*(?:<[^>]*>)?\s*\(|\bexe::[A-Z]\w*\s*\(')),
    ('exe_var', re.compile(r'\bexe::var::[A-Za-z0-9_:]+|\bg_[0-9A-F]{6}\b')),
    ('game_row', re.compile(r'\bGAME_[A-Z0-9_]+\s*\(')),
    ('container', re.compile(r'\bString\b|\b(?:Array|Vector|List|Tree)<')),
    ('heap_pool', re.compile(r'\b(?:game::)?(?:allocate|allocateArray<[^>]*>|release)\s*\(|\bpool(?:Allocate|Release)\(|\btakeObject\(|\bgiveBack\(|\bgetSingleton\(|\bsingletons\(\)')),
)
NAMES = [n for n, _ in METRICS]

def own_dir(root): return os.path.join(root, 'src', 'x64', 'clean', 'own')

def count_text(text):
    t = strip(text)
    return {n: len(p.findall(t)) for n, p in METRICS}

def _count_file(p):
    return count_text(open(p, encoding='utf-8', errors='replace').read())

def _count_chunk(paths): return [_count_file(p) for p in paths]

def scan(root, jobs=0, done=()):
    """-> {folder: {metric: n}}, {relpath: {metric: n}} (only files with a nonzero count), kinds {folder: 'readable'|'generated'}"""
    own = own_dir(root)
    items = []                                                   # (top, relpath, path)
    for d, dirs, fs in os.walk(own):
        dirs.sort()
        rel = os.path.relpath(d, own).replace('\\', '/')
        top = '(root)' if rel == '.' else rel.split('/')[0]
        for f in sorted(fs):
            if f.endswith(EXTS): items.append((top, f if rel == '.' else rel + '/' + f, os.path.join(d, f)))
    jobs = jobs or max(1, min(4, os.cpu_count() or 1, int(os.getenv('BSP_CHECK_JOBS', '4'))))
    if jobs > 1 and len(items) > 400:
        from concurrent.futures import ProcessPoolExecutor
        n = 64; chunks = [[i[2] for i in items[k:k + n]] for k in range(0, len(items), n)]
        with ProcessPoolExecutor(jobs) as ex: counts = [c for part in ex.map(_count_chunk, chunks) for c in part]
    else: counts = [_count_file(i[2]) for i in items]
    folders, files, kinds = {}, {}, {}
    for (top, r, path), c in zip(items, counts):
        # Done code must not use the other shell spellings either.
        if done and done_matches(done, r):
            with open(path, encoding='utf-8', errors='replace') as source:
                c['container'] += len(re.findall(r'\b(?:NativeString|OwnedString)\b', strip(source.read())))
        fo = folders.setdefault(top, {n: 0 for n in NAMES})
        kinds[top] = 'generated' if GEN.match(top) else 'readable'
        nz = {n: v for n, v in c.items() if v}
        for n, v in nz.items(): fo[n] += v
        if nz: files[r] = nz
    return folders, files, kinds

def read_tsv(path):
    rows = []
    if os.path.exists(path):
        for l in open(path, encoding='utf-8'):
            l = l.rstrip('\n')
            if l.strip() and not l.startswith('#'): rows.append(l.split('\t'))
    return rows

def read_baseline(path):
    b = {}
    for r in read_tsv(path):
        if len(r) >= 3: b[(r[0], r[1])] = int(r[2])
    return b

def write_baseline(path, b):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# native64 baseline (tools/checks/native64_ratchet.py): folder, metric, count. Counts only go down: --update lowers, never raises.\n')
        for (fo, m), v in sorted(b.items()):
            if v: f.write('%s\t%s\t%d\n' % (fo, m, v))

def done_matches(done, relfile):
    for r in done:
        g = r[0].strip('/')
        if relfile == g or relfile.startswith(g + '/') or fnmatch.fnmatchcase(relfile, g) or fnmatch.fnmatchcase(relfile, g + '/*'): return r
    return None

def check(folders, files, kinds, baseline, done):
    """-> (failures, improvements) as lists of text lines"""
    fails, better = [], []
    for fo in sorted(folders):
        for m in NAMES:
            now, was = folders[fo][m], baseline.get((fo, m), 0)
            if now > was: fails.append('RISE   %-26s %-10s %-9s %d -> %d (+%d)' % (fo, kinds[fo], m, was, now, now - was))
            elif now < was: better.append('better %-26s %-10s %-9s %d -> %d (-%d)' % (fo, kinds[fo], m, was, now, was - now))
    for (fo, m), was in sorted(baseline.items()):
        if fo not in folders and was: better.append('gone   %-26s %-10s %-9s %d -> 0' % (fo, '-', m, was))
    for rel, c in sorted(files.items()):
        r = done_matches(done, rel)
        if r:
            for m, v in sorted(c.items()): fails.append('DONE   %s: %s = %d, but "%s" is in native64_done.tsv (%s)' % (rel, m, v, r[0], r[1] if len(r) > 1 else ''))
    return fails, better

def lowered(baseline, folders):
    nb = dict(baseline)
    for fo in folders:
        for m in NAMES:
            if (fo, m) in nb: nb[(fo, m)] = min(nb[(fo, m)], folders[fo][m])
    for k in list(nb):
        if k[0] not in folders: nb[k] = 0
    return nb

def singleton_slots(root):
    # Keep the protected list independent of the C++ so deleting an accessor cannot remove a check.
    names = {r[0] for r in read_tsv(os.path.join(HERE, 'native64_singletons.tsv'))}
    if not names:
        raise ValueError('singleton: missing or empty native64_singletons.tsv')
    variables = {r[2]: int(r[1], 16) for r in read_tsv(os.path.join(root, 'src', 'game', 'exe', 'exe.tsv'))
                 if r[0] == 'var'}
    addresses = {variables[name] for name in names}
    return {name: va for name, va in variables.items() if va in addresses}


SLOT_TOKEN = re.compile(r'\b(?P<scope>var|slots)\s*::\s*(?P<name>\w+(?:\s*::\s*\w+)*)'
                        r"|\b(?P<number>0[xX][\da-fA-F']+|[0-9][0-9']{5,})[uUlL]*\b")
SLOT_ALIAS = re.compile(r'\bnamespace\s+(\w+)\s*=\s*(?:::)?(?:game::)?(?:exe::)?var((?:::\w+)*)\s*;')


def singleton_findings(rel, source, slots):
    if rel == 'shared/owners.h' or GEN.match(rel):
        return []
    code = strip(source)
    addresses = set(slots.values())
    failures = []
    aliases = {'var': '', 'slots': ''}
    for alias, scope in SLOT_ALIAS.findall(code):
        aliases[alias] = scope[2:] + '::' if scope else ''
    token = SLOT_TOKEN
    if len(aliases) > 2:
        token = re.compile(SLOT_TOKEN.pattern.replace('var|slots', '|'.join(aliases)))
    for m in token.finditer(code):
        if m['name']:
            if aliases[m['scope']] + re.sub(r'\s+', '', m['name']) not in slots:
                continue
        else:
            number = m['number'].replace("'", '')
            if int(number, 16 if number.lower().startswith('0x') else 10) not in addresses:
                continue
            # The generated table declares the constants. It does not read the slots.
            if rel == 'exe/addresses.h' and re.search(r'inline constexpr uint32_t \w+ = $', code[max(0, m.start()-128):m.start()]):
                continue
        line = code.count('\n', 0, m.start()) + 1
        failures.append('singleton %s:%d: %s belongs in shared/owners.h' % (rel, line, m[0]))
    return failures


def check_singletons(root):
    own = own_dir(root)
    slots = singleton_slots(root)
    failures = []
    for folder, dirs, files in os.walk(own):
        if folder == own:
            dirs[:] = sorted(d for d in dirs if not GEN.match(d))
        for name in sorted(files):
            if name.endswith(EXTS):
                path = os.path.join(folder, name)
                rel = os.path.relpath(path, own).replace('\\', '/')
                with open(path, encoding='utf-8', errors='replace') as f:
                    failures.extend(singleton_findings(rel, f.read(), slots))
    return failures


def run(root, update=False, init=False, listing=False):
    base_p, done_p = os.path.join(HERE, 'native64_baseline.tsv'), os.path.join(HERE, 'native64_done.tsv')
    done = read_tsv(done_p)
    folders, files, kinds = scan(root, done=done)
    if listing:
        print('%-26s %-9s ' % ('folder', 'kind') + ' '.join('%9s' % n for n in NAMES))
        for fo in sorted(folders): print('%-26s %-9s ' % (fo, kinds[fo]) + ' '.join('%9d' % folders[fo][n] for n in NAMES))
        for k in ('readable', 'generated'):
            print('%-26s %-9s ' % ('TOTAL', k) + ' '.join('%9d' % sum(folders[f][n] for f in folders if kinds[f] == k) for n in NAMES))
        return 0
    if init:
        if os.path.exists(base_p): print('refusing: %s exists (use --update to lower it)' % base_p); return 2
        write_baseline(base_p, {(fo, m): folders[fo][m] for fo in folders for m in NAMES})
        print('baseline written: %s' % base_p); return 0
    if not os.path.exists(base_p): print('native64_ratchet: no baseline (%s); run with --init once' % base_p); return 2
    baseline = read_baseline(base_p)
    fails, better = check(folders, files, kinds, baseline, done)
    # recorded rises (native64_reasons.tsv): printed with their reason; a line that no longer matches its baseline count is stale
    for r in read_tsv(os.path.join(HERE, 'native64_reasons.tsv')):
        if len(r) < 4: fails.append('REASON bad line: %s' % '\t'.join(r)); continue
        if baseline.get((r[0], r[1])) != int(r[2]): fails.append('REASON stale: %s %s %s (baseline %s): lower or drop the line' % (r[0], r[1], r[2], baseline.get((r[0], r[1]))))
        else: print('reason %-26s %-9s %d: %s' % (r[0], r[1], int(r[2]), r[3]))
    fails.extend(check_singletons(root))
    for l in better: print(l)
    for l in fails: print(l)
    if update and not fails:
        write_baseline(base_p, lowered(baseline, folders))
        print('baseline lowered (%d improvements); never raised' % len(better))
    elif update: print('baseline NOT updated: fix the failures first')
    if fails:
        print('native64_ratchet FAILED: %d finding(s). A 32-bit dependency count may only go down; a "done" folder stays at 0.' % len(fails)); return 1
    print('native64_ratchet ok: %d folders, %d improvement(s)' % (len(folders), len(better))); return 0

def self_test():
    ok = True
    def expect(cond, what):
        nonlocal ok
        print(('ok   ' if cond else 'FAIL ') + what)
        ok = ok and cond
    menu = 'menu/test.cpp'
    slots = {'theGame': 12345678, 'mission::renderer': 12345679}
    for line in ('global<Ref<Game>>(exe::var::theGame)', 'm32(0x00BC614Eu)',
                 'static Game* game() { return global<Game*>(var::theGame); }',
                 'namespace m = exe::var::mission; auto r = global<u32>(m::renderer);'):
        hits = singleton_findings(menu, '// test\n' + line, slots)
        expect(len(hits) == 1 and 'singleton menu/test.cpp:2:' in hits[0], 'singleton plant: ' + line)
    expect(not singleton_findings(menu, 'owners::game<Ref<Game>>(); // var::theGame', slots), 'owner read passes')
    # 1. comments and strings do not count (plant 3)
    t = ('// Ref<u32> a; exe::var::Foo m32(1) addressOf(x) g_ABCDEF\n'
         '/* at<u32>(p, 4);\n GAME_METHOD(1) call(0x1) String */\n'
         'const char* s = "exe::var::Bar // m32( Ref<int> x;";\n'
         'char c = \'"\'; int n = 1\'000;\n')
    c = count_text(t)
    expect(sum(c.values()) == 0, 'comment / block comment / string / char literal text counts 0 (got %r)' % {k: v for k, v in c.items() if v})
    # 2. every metric hits one real line
    real = {'ref_field': 'Ref<Foo> a;', 'at_off': 'at<u32>(p, 4);', 'raw_mem': 'u32 v = m32(a);', 'address_of': 'f(addressOf(x));',
            'addr_math': 'p = advance(q, 4);', 'exe_call': 'call<u32>(0x401000);', 'exe_var': 'u32 v = exe::var::Foo;',
            'game_row': 'GAME_METHOD(0x401000, "A") {}', 'container': 'String s;', 'heap_pool': 'auto* p = allocate(8);'}
    for n in NAMES:
        c = count_text(real[n] + '\n')
        expect(c[n] == 1, 'metric %s counts one real line (%d)' % (n, c[n]))
    expect(count_text('Ref<u32> a; // Ref<u32> b;\n')['ref_field'] == 1, 'a trailing comment on a real hit line does not double count')
    # 3. ratchet on a fixture tree
    with tempfile.TemporaryDirectory() as tmp:
        own = own_dir(tmp); os.makedirs(os.path.join(own, 'fx')); os.makedirs(os.path.join(own, 'generated_ai'))
        open(os.path.join(own, 'fx', 'a.cpp'), 'w').write('Ref<u32> a;\nu32 v = exe::var::Foo;\n// Ref<u32> c;\n')
        open(os.path.join(own, 'fx', 'b.cpp'), 'w').write('int x;\n')
        open(os.path.join(own, 'generated_ai', 'g.cpp'), 'w').write('call(0x1);\n')
        folders, files, kinds = scan(tmp)
        expect(folders['fx']['ref_field'] == 1 and folders['fx']['exe_var'] == 1 and kinds['generated_ai'] == 'generated' and kinds['fx'] == 'readable', 'scan: folder counts and kinds')
        base = {(fo, m): folders[fo][m] for fo in folders for m in NAMES}
        f, b = check(folders, files, kinds, base, [])
        expect(not f and not b, 'held counts: no failure')
        open(os.path.join(own, 'fx', 'b.cpp'), 'a').write('u32 w = exe::var::Bar;\n')       # plant: one more exe::var in a readable file
        f, b = check(*scan(tmp), base, [])
        expect(len(f) == 1 and 'fx' in f[0] and 'exe_var' in f[0] and '1 -> 2' in f[0], 'plant: one more exe::var read -> RISE naming folder and count (%s)' % (f[0] if f else '-'))
        os.remove(os.path.join(own, 'fx', 'b.cpp'))
        open(os.path.join(own, 'fx', 'a.cpp'), 'w').write('Ref<u32> a;\n')
        f, b = check(*scan(tmp), base, [])
        expect(not f and len(b) == 1, 'improvement: lower count passes and is reported')
        fo, fi, ki = scan(tmp)
        f, b = check(fo, fi, ki, base, [['fx', 'test']])
        expect(len(f) == 1 and f[0].startswith('DONE   fx/a.cpp: ref_field = 1'), 'done entry with a Ref<u32> field fails naming file and count (%s)' % (f[0] if f else '-'))
        f, b = check(fo, fi, ki, base, [['fx/a.cpp', 'file entry']])
        expect(len(f) == 1, 'done entry as a file path works')
        f, b = check(fo, fi, ki, base, [['generated_*', 'glob'], ['other', 'x']])
        expect(len(f) == 1 and 'generated_ai/g.cpp' in f[0], 'done entry as a glob works, only matching files')
        open(os.path.join(own, 'zz.cpp'), 'w').write('String s;\n')                          # a new folder "(root)" above 0 has baseline 0
        f, b = check(*scan(tmp), base, [])
        expect(any('(root)' in x for x in f), 'a new folder with a count above 0 fails (baseline 0)')
        with open(os.path.join(own, 'fx', 'b.cpp'), 'w') as f:
            f.write('NativeString a; OwnedString b; // String c;\n')
        done = [['fx/b.cpp', 'test']]
        _, files, _ = scan(tmp, done=done)
        expect(files['fx/b.cpp']['container'] == 2, 'done code rejects both shell string types')
    # 4. --update never raises
    z = {n: 0 for n in NAMES}
    fo = {'a': dict(z, ref_field=7, at_off=2), 'new': dict(z, ref_field=9)}
    nb = lowered({('a', 'ref_field'): 5, ('a', 'at_off'): 4, ('gone', 'at_off'): 3}, fo)
    expect(nb == {('a', 'ref_field'): 5, ('a', 'at_off'): 2, ('gone', 'at_off'): 0}, '--update: lowers, never raises, adds no key (%r)' % nb)
    print('self-test', 'PASSED' if ok else 'FAILED'); return 0 if ok else 1

def main():
    a = sys.argv[1:]
    root = os.environ.get('BSP_WT') or os.path.abspath(os.path.join(HERE, '..', '..'))
    flags = set()
    while a:
        if a[0] == '--root': root = os.path.abspath(a[1]); a = a[2:]
        elif a[0] in ('--update', '--init', '--list', '--self-test'): flags.add(a[0]); a = a[1:]
        else: print(__doc__); return 2
    if '--self-test' in flags: return self_test()
    t0 = time.time()
    r = run(root, '--update' in flags, '--init' in flags, '--list' in flags)
    print('(%.1f s)' % (time.time() - t0))
    return r

if __name__ == '__main__': sys.exit(main())
