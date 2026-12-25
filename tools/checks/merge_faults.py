"""merge_faults.py - faults that a merge makes and git does not report.

  python -B tools/checks/merge_faults.py [MERGE] [--range BASE] [--plant]     exit 0 clean, 1 findings, 2 usage / plant missed

Why: git joins two branches line by line. Train 3 joined t3prep and dlss_linux without a conflict and msl::StepDiffAny was there
twice (each side had put it back at another place); the job list of player.py and its EXPECTED drifted apart in the same way.
A finding is new in the merged tree against its first parent (the train): made by the merge itself, or brought in by the branch (StepDiffAny
stood twice in the branch already; the line then ends with "came with the branch").
  TWICE   a definition that stands twice: C++ function / type / macro in one file, Python def / class in one scope, a key written twice in
          one Python dict or set of SCOPE[...] lines, a job name of player.py checks(), a line of EXPECTED, a Lua or shell function, a key
          of one ini section, a key of a .json object, the key column of a .tsv table
  ACROSS  a C++ function with a body, not static / inline / template / in a class, that two files under src/ define with the same
          namespace, name and parameters, one file from each side (test programs apart)
  GONE    a name that one side deleted or renamed (it was defined in the merge base, no definition is left) and a line that the other side
          added still uses
Without MERGE (the job of player.py): the newest merge commit of the first parent line, and only what still stands in HEAD, so a repair
in a later commit counts. --range BASE looks at every merge commit of BASE..HEAD the same way; run it after a train. Only files that the merge changed
in the train are read, so a run takes seconds. No compiler, no game data; the same on Windows and Linux.
"""
import ast, collections, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CPP = ('.cpp', '.h', '.inl', '.hpp', '.c')
SKIP = ('vendor/', 'out/')
KEYWORD = set('if for while switch return sizeof catch else do case new delete throw alignas alignof decltype static_assert defined constexpr noexcept operator requires __declspec __attribute__'.split())


def git(*a, root=ROOT, data=None):
    r = subprocess.run(['git', '-c', 'core.quotepath=off', *a], cwd=root, capture_output=True, input=data)
    if r.returncode: sys.exit('merge_faults: git %s: %s' % (' '.join(a)[:120], r.stderr.decode('utf8', 'replace').strip()[:300]))
    return r.stdout


def blobs(rev, paths, root=ROOT):
    """{path: text} of the paths that exist in rev"""
    paths = list(paths)
    if not paths: return {}
    raw = git('cat-file', '--batch', root=root, data=''.join('%s:%s\n' % (rev, p) for p in paths).encode())
    out, at = {}, 0
    for p in paths:
        end = raw.index(b'\n', at); head = raw[at:end].split(); at = end + 1
        if head[-1] == b'missing': continue
        size = int(head[-1]); out[p] = raw[at:at + size].decode('utf8', 'replace').replace('\r\n', '\n'); at += size + 1
    return out


def blank(text):
    """C++ text with comments, strings and character constants blanked (line breaks stay)"""
    keep = lambda m: re.sub(r'[^\n]', ' ', m.group())
    return re.sub(r'R"([^(\s]*)\((?:.|\n)*?\)\1"|//(?:\\\n|[^\n])*|/\*(?:.|\n)*?\*/|"(?:\\.|[^"\\\n])*"|(?<![0-9a-fA-F])\'(?:\\.|[^\'\\\n])+\'', keep, text)


HEAD = re.compile(r'(?:^|[;{}\n])\s*(?!#)((?:[\w:<>,*&\[\]\s~.]|\((?:[^()]|\([^()]*\))*\))*?)([~\w:]+)\s*(\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))\s*((?:const|noexcept|override|final|->\s*[\w:<>*&\s]+)\s*)*$')


def cpp_defs(text):
    """[(kind, scope::name, parameters, words before the name, line, guard)] of the definitions outside function bodies; guard = the open #if lines"""
    t = blank(text); out, scopes, guards = [], [], []; start = 0; line = 1; i = 0; n = len(t); stop = re.compile(r'[#\n{};]')
    while True:
        m = stop.search(t, i)
        if not m: break
        i = m.start(); c = t[i]
        if c == '#' and not t[t.rfind('\n', 0, i) + 1:i].strip():
            e = i
            while True:
                e = t.find('\n', e)
                if e < 0: e = n; break
                if t[e - 1] != '\\': break
                e += 1
            d = t[i:e]; w = re.match(r'#\s*(\w+)\s*(.*)', d, re.S)
            if w:
                k, rest = w.group(1), ' '.join(w.group(2).split())
                if k in ('if', 'ifdef', 'ifndef'): guards.append(k + ' ' + rest)
                elif k in ('elif', 'else') and guards: guards[-1] += ' / ' + k + ' ' + rest
                elif k == 'endif' and guards: guards.pop()
                elif k == 'define' and all(s != 'body' for s, _ in scopes):
                    out.append(('macro', re.match(r'\w*', rest).group(), '', '', line, tuple(guards)))
                elif k == 'undef': out = [o for o in out if not (o[0] == 'macro' and o[1] == re.match(r'\w*', rest).group())]
            line += d.count('\n'); i = e; start = i; continue
        if c == '\n': line += 1
        elif c == '{':
            before = t[start:i].strip(); inside = any(s == 'body' for s, _ in scopes); kind, name = 'body', ''
            if not inside:
                m = re.search(r'(?:^|\s)namespace(?:\s+([\w:]+))?\s*$', before)
                y = re.search(r'\b(struct|class|union|enum(?:\s+(?:class|struct))?)\b(?:\s+(?:alignas\s*\([^)]*\)|__declspec\s*\([^)]*\)|\[\[[^\]]*\]\]))*\s*([\w:]+)?(?:\s+final)?(?:\s*:[^:{][^{]*)?$', before)
                path = '::'.join(s for k, s in scopes if s)
                if m: kind, name = 'space', m.group(1) or '(unnamed)'
                elif re.search(r'extern\s*$', re.sub(r'"[^"]*"', '', before)) or (before.startswith('extern') and '(' not in before and '=' not in before): kind = 'space'
                elif y and not before.endswith(')') and '=' not in before.split(y.group())[0][-2:]:
                    kind, name = 'type', y.group(2) or ''
                    if name and 'template' not in before and '<' not in before: out.append(('type', path + '::' + name if path else name, '', before[:y.start()], line, tuple(guards)))
                elif '(' in before:
                    h = HEAD.search(re.sub(r'\)\s*:\s*[^:][\s\S]*$', ')', before) if re.search(r'\)\s*:\s*[^:]', before) else before)
                    if h and h.group(2) not in KEYWORD and '=' not in h.group(1):
                        par = ' '.join(re.sub(r'\s*=\s*[^,()]+(?=[,)])', '', h.group(3)).split())
                        if re.fullmatch(r'(?:\s*[A-Z][A-Z0-9_]*\s*\((?:[^()]|\([^()]*\))*\))*\s*', h.group(1)) and re.fullmatch(r'[A-Z][A-Z0-9_]*', h.group(2)):           # TEST("words") { ..}: a macro makes the function, its words tell one from the other
                            w = re.search(r'.*\b%s\s*\(((?:"(?:\\.|[^"\\])*"|[^")])*)\)' % h.group(2), text[start:i], re.S)
                            if w: par = ' '.join(w.group(1).split())
                        q = path + '::' + h.group(2) if path else h.group(2)
                        out.append(('function', q, par + (' const' if re.search(r'\)\s*const\b[^()]*$', before) else ''), ' '.join(before[:h.start(2)].split()) + (' in-class' if any(k == 'type' for k, _ in scopes) else ''), line, tuple(guards)))
            scopes.append((kind, name)); start = i + 1
        elif c == '}':
            if scopes: scopes.pop()
            start = i + 1
        elif c == ';': start = i + 1
        i += 1
    return out


def py_keys(text, path):
    out = []
    try: tree = ast.parse(text)
    except SyntaxError as e: return [(('python does not parse', '%s' % e.msg), e.lineno or 0)] * 2
    def body(nodes, scope):
        for n in nodes:
            if isinstance(n, (ast.FunctionDef, ast.ClassDef, ast.AsyncFunctionDef)):
                if not n.decorator_list: out.append((('def', scope + n.name), n.lineno))
                body(n.body, scope + n.name + '.')
            elif not scope and isinstance(n, ast.Assign) and len(n.targets) == 1 and isinstance(n.targets[0], ast.Subscript) and isinstance(n.targets[0].slice, ast.Constant) and re.match(r'[A-Z]', ast.unparse(n.targets[0])):
                out.append((('entry', scope + ast.unparse(n.targets[0])), n.lineno))
    body(tree.body, '')
    for n in ast.walk(tree):
        if isinstance(n, ast.Dict):
            c = collections.Counter(repr(k.value) for k in n.keys if isinstance(k, ast.Constant))
            out += [(('dict key', repr(k.value)), k.lineno) for k in n.keys if isinstance(k, ast.Constant) and c[repr(k.value)] > 1]
        if path.endswith('player.py') and isinstance(n, ast.Call) and isinstance(n.func, ast.Attribute) and n.func.attr == 'append' and getattr(n.func.value, 'id', '') == 'jobs' \
           and n.args and isinstance(n.args[0], ast.Tuple) and isinstance(n.args[0].elts[0], ast.Constant):
            out.append((('job', n.args[0].elts[0].value), n.lineno)); out.append((('job command', ast.unparse(n.args[0].elts[1])), n.lineno))
        if isinstance(n, ast.Assign) and getattr(n.targets[0], 'id', '') == 'EXPECTED' and isinstance(n.value, ast.Call) and isinstance(n.value.func, ast.Attribute) and isinstance(n.value.func.value, ast.Constant):
            out += [(('EXPECTED', l), n.lineno + i) for i, l in enumerate(n.value.func.value.value.split('\n')) if l]
    return out


def tsv_keys(text):
    """the key columns of a table are not written down: the shortest run of first columns that is unique in the table (see twice()), so every length is given"""
    return [l.split('\t') for l in text.split('\n') if l.strip() and not l.startswith('#')]


def json_keys(text):
    out = []
    def pairs(p):
        c = collections.Counter(k for k, _ in p)
        out.extend((('json key', k, str(p[0][0])), 0) for k in c for _ in range(c[k])) if any(v > 1 for v in c.values()) else None
        return dict(p)
    try: json.loads(text.lstrip('\ufeff'), object_pairs_hook=pairs)
    except ValueError as e: return [(('json does not parse', str(e)[:80]), 0)] * 2
    return out


def twice(path, text):
    """{key: [lines]} of what stands more than once in one file"""
    ext = os.path.splitext(path)[1].lower(); keys = []
    if ext in CPP:
        for kind, name, par, before, line, guard in cpp_defs(text): keys.append(((kind, name + par, ' | '.join(guard)), line))
    elif ext == '.py': keys = py_keys(text, path)
    elif ext == '.json': keys = json_keys(text)
    elif ext == '.lua':
        t = re.sub(r'--\[\[(?:.|\n)*?\]\]', lambda m: re.sub(r'[^\n]', ' ', m.group()), text)
        keys = [(('function', m.group(1)), t.count('\n', 0, m.start(1)) + 1) for m in re.finditer(r'^(?:local\s+)?function\s+([\w.:]+)', t, re.M)]
    elif ext == '.sh': keys = [(('function', m.group(1)), text.count('\n', 0, m.start(1)) + 1) for m in re.finditer(r'^([\w-]+)\s*\(\)\s*\{', text, re.M)]
    elif ext == '.ini':
        sec = ''
        for i, l in enumerate(text.split('\n'), 1):
            m = re.match(r'\s*\[([^\]]+)\]', l)
            if m: sec = m.group(1); keys.append((('section', sec), i)); continue
            m = re.match(r'\s*([\w.]+)\s*=', l)
            if m: keys.append((('[%s]' % sec, m.group(1)), i))
    elif ext == '.tsv': keys = [(('row', '\t'.join(r)), i) for i, r in enumerate(tsv_keys(text), 1) if '/tests/' not in path] + [(('table key', r[0]), i) for i, r in enumerate(tsv_keys(text), 1) if len(r) > 1]
    seen = collections.defaultdict(list)
    for k, line in keys: seen[k].append(line)
    return {k: v for k, v in seen.items() if len(v) > 1}


def words(text): return set(re.findall(r'[A-Za-z_]\w{3,}', text))


def names_of(path, text):
    """names a file defines at its top level (for GONE)"""
    ext = os.path.splitext(path)[1].lower()
    if ext in CPP:
        return {re.split(r'::', n)[-1] for k, n, *_ in cpp_defs(text)} | set(re.findall(r'^\s*(?:inline\s+|static\s+|extern\s+|constexpr\s+|thread_local\s+)+[\w:<>*&\s]*?\b(\w+)\s*(?:=|;|\[)', blank(text), re.M))
    if ext == '.py': return {k[1].split('.')[0] for k, _ in py_keys(text, path) if k[0] == 'def'}
    if ext == '.lua': return {m.group(1) for m in re.finditer(r'^(?:local\s+)?function\s+([\w.:]+)', text, re.M)}
    return set()


def code_ext(p): return p.lower().endswith(CPP + ('.py', '.lua'))
def usable(p): return not p.startswith(SKIP)
def link_name(d): return d[1], re.sub(r'\b(?:const|struct|class)\b|\s|(?<=[\w*&])\b\w+(?=[,)])', '', re.sub(r'([\w>*&]+)\s+(\w+)(?=\s*[,)\[])', r'\1', d[2]))


def across_defs(text):
    if not re.search(r'\)\s*(?:const|noexcept|\s)*\{', text): return set()
    return {link_name(d) for d in cpp_defs(text) if d[0] == 'function' and '(unnamed)' not in d[1] and not re.search(r'\b(static|inline|template|constexpr|consteval|__forceinline|in-class|friend)\b', d[3])}


def look(merge, root=ROOT, now=None):
    """[finding] of one merge commit (a tree with two parents); now = a later commit: only what still stands there"""
    now = now or merge
    par = git('rev-list', '--parents', '-n', '1', merge, root=root).decode().split()[1:]
    if len(par) != 2: return ['%s is not a merge of two parents' % merge]
    base = git('merge-base', *par, root=root).decode().split()[0]
    diff = lambda a, b: {p for p in git('diff', '--name-only', '--no-renames', a, b, root=root).decode('utf8', 'replace').split('\n') if p and usable(p)}
    ours, theirs = diff(base, par[0]), diff(base, par[1]); mine = diff(par[0], merge); out = []
    M, A, B = blobs(now, mine, root), blobs(par[0], mine, root), blobs(par[1], mine, root)
    for p in sorted(M):
        t = twice(p, M[p])
        if not t: continue
        a, b = twice(p, A.get(p, '')), twice(p, B.get(p, ''))
        for k, lines in t.items():
            if len(lines) > max(len(a.get(k, [])), 1):
                if k[0] == 'table key' and a_table_repeats(p, k[1], A, B): continue
                out.append('TWICE   %s: %s stands %d times (lines %s), %s' % (p, ' '.join(str(x) for x in k if x)[:160], len(lines), ', '.join(map(str, lines[:6])), 'came with the branch' if len(b.get(k, [])) >= len(lines) else 'made by the merge'))
    # across files: what each side added
    new = {}
    for side, rev, files in (('first', par[0], ours), ('second', par[1], theirs)):
        cpp = [p for p in files if p.startswith('src/') and p.lower().endswith('.cpp') and not re.search(r'(^|/)tests?/|_test\w*\.cpp$|/msl_step/', p)]
        was, side_now = blobs(base, cpp, root), blobs(rev, cpp, root); new[side] = collections.defaultdict(set)
        for p, x in side_now.items():
            for d in across_defs(x) - across_defs(was.get(p, '')): new[side][d].add(p)
    left = blobs(now, {p for s in new.values() for v in s.values() for p in v}, root)
    for d in sorted(set(new['first']) & set(new['second'])):
        for p in sorted(new['first'][d]):
            for q in sorted(new['second'][d]):
                if p != q and d in across_defs(left.get(p, '')) and d in across_defs(left.get(q, '')): out.append('ACROSS  %s%s is defined in %s and in %s' % (*d, p, q))
    # gone names
    for files, other, rev, orev in ((ours, theirs, par[0], par[1]), (theirs, ours, par[1], par[0])):
        code = [p for p in files if code_ext(p)]
        was, side_now = blobs(base, code, root), blobs(rev, code, root)
        gone = {n for p in was for n in names_of(p, was[p])} - {n for x in side_now.values() for n in words(x)}
        gone = {n for n in gone if len(n) > 3}
        if not gone: continue
        added = git('diff', '-U0', '--no-renames', '%s' % base, orev, '--', *[p for p in other if code_ext(p)] or ['no/such/file'], root=root).decode('utf8', 'replace')
        path = ''; hits = {}
        for l in added.split('\n'):
            if l.startswith('+++ '): path = l[6:]
            elif l.startswith('+'):
                for n in gone & words(blank(l[1:]) if path.lower().endswith(CPP) else l[1:]): hits.setdefault((n, path), l[1:].strip()[:120])
        if not hits: continue
        text = blobs(now, {p for _, p in hits}, root)
        for (n, p), l in sorted(hits.items()):
            if not re.search(r'\b%s\b' % re.escape(n), text.get(p, '')) or n in names_of(p, text[p]): continue
            r = subprocess.run(['git', 'grep', '-lw', '-e', n, now, '--', 'src', 'tools', 'tests'], cwd=root, capture_output=True).stdout.decode('utf8', 'replace').split()
            where = [f.split(':', 1)[1] for f in r if code_ext(f)]
            if any(n in names_of(f, x) for f, x in blobs(now, where[:200], root).items()): continue
            out.append('GONE    %s: uses %s, which the other side removed: %s' % (p, n, l))
    return out


def a_table_repeats(p, key, A, B):
    """a table whose first column repeats in a parent is not keyed by it"""
    return any(k[0] == 'table key' for t in (A.get(p), B.get(p)) if t for k in twice(p, t))


PLANTS = [   # (what, {path: base}, {path: first side}, {path: second side}, words of the finding)
    ('a C++ function put back by both sides', {'src/a.h': 'namespace msl {\nint one(int x) { return x; }\n\n\n\n\n\n\nint two() { return 2; }\n}\n'},
     {'src/a.h': 'namespace msl {\nint Any(int x) { return x + 1; }\nint one(int x) { return x; }\n\n\n\n\n\n\nint two() { return 2; }\n}\n'},
     {'src/a.h': 'namespace msl {\nint one(int x) { return x; }\n\n\n\n\n\n\nint two() { return 2; }\nint Any(int x) { return x + 1; }\n}\n'}, 'TWICE   src/a.h: function msl::Any'),
    ('a function that the branch itself holds twice (StepDiffAny)', {'src/a.h': 'int k;\n'}, {'src/k.txt': 'k'}, {'src/a.h': 'int k;\ninline bool Any(const D& d) { return d.x; }\n// moved\ninline bool Any(const D& d) { return d.x; }   // used by MOD\n'}, 'came with the branch'),
    ('one job in the list twice', {'tools/build/player.py': 'def checks(jobs):\n    a = 1\n\n\n\n\n\n    b = 2\n'},
     {'tools/build/player.py': "def checks(jobs):\n    jobs.append(('x', [1]))\n    a = 1\n\n\n\n\n\n    b = 2\n"}, {'tools/build/player.py': "def checks(jobs):\n    a = 1\n\n\n\n\n\n    b = 2\n    jobs.append(('x', [2]))\n"}, 'job x stands 2'),
    ('one line of EXPECTED twice', {'tools/t.py': 'EXPECTED = """/a\n/b\n/c\n/d\n/e\n/f""".splitlines()\n'}, {'tools/t.py': 'EXPECTED = """/new\n/a\n/b\n/c\n/d\n/e\n/f""".splitlines()\n'},
     {'tools/t.py': 'EXPECTED = """/a\n/b\n/c\n/d\n/e\n/new\n/f""".splitlines()\n'}, 'EXPECTED /new stands 2'),
    ('one key of a table twice', {'data/t.tsv': 'a\t1\nb\t2\nc\t3\nd\t4\ne\t5\nf\t6\n'}, {'data/t.tsv': 'n\t7\na\t1\nb\t2\nc\t3\nd\t4\ne\t5\nf\t6\n'}, {'data/t.tsv': 'a\t1\nb\t2\nc\t3\nd\t4\ne\t5\nn\t8\nf\t6\n'}, 'table key n stands 2'),
    ('one ini key twice', {'config/x.ini': '[a]\nk=1\nl=1\nm=1\nn=1\no=1\np=1\n'}, {'config/x.ini': '[a]\nz=1\nk=1\nl=1\nm=1\nn=1\no=1\np=1\n'}, {'config/x.ini': '[a]\nk=1\nl=1\nm=1\nn=1\no=1\nz=0\np=1\n'}, '[a] z stands 2'),
    ('one function in two files', {'src/k.txt': 'k'}, {'src/a.cpp': 'namespace own {\nvoid fill(int* at, int n) { *at = n; }\n}\n'}, {'src/b.cpp': 'namespace own { void fill(int* p, int count)\n{ *p = count; } }\n'}, 'ACROSS  own::fill'),
    ('one test of a macro twice', {'src/a.cpp': 'int c;\n'}, {'src/k.txt': 'k'}, {'src/a.cpp': 'int c;\nTEST("one") { run(1); }\nTEST("one") { run(2); }\n'}, 'function TEST"one" stands 2'),
    ('a removed function that the other side calls', {'src/a.h': 'int oldName(int x) { return x; }\nint keep() { return 1; }\n', 'src/c.cpp': 'int c;\n'},
     {'src/a.h': 'int newName(int x) { return x; }\nint keep() { return 1; }\n'}, {'src/c.cpp': 'int c;\nint d() { return oldName(3); }\n'}, 'GONE    src/c.cpp: uses oldName'),
    ('a removed Python helper that the other side calls', {'tools/h.py': 'def helper_old():\n    pass\ndef other():\n    pass\n', 'tools/u.py': 'x = 1\n'},
     {'tools/h.py': 'def other():\n    pass\n'}, {'tools/u.py': 'x = 1\nimport h; h.helper_old()\n'}, 'GONE    tools/u.py: uses helper_old')]
CLEAN = [('tests that a macro names by their words', {'src/a.cpp': 'int c;\n'}, {'src/k.txt': 'k'}, {'src/a.cpp': 'int c;\nDEAD("x", a::b)\nTEST("one (a)") { run(1); }\nTEST("two") { run(2); }\n'}),
         ('overloads, a declaration, #if twins, one side only', {'src/a.h': 'int f(int);\nint f(int x) { return x; }\n\n\n\n\n#ifdef W\nint g() { return 1; }\n#else\nint g() { return 2; }\n#endif\n'},
          {'src/a.h': 'int f(int);\nint f(float x) { return x; }\nint f(int x) { return x; }\n\n\n\n\n#ifdef W\nint g() { return 1; }\n#else\nint g() { return 2; }\n#endif\n'},
          {'src/a.h': 'int f(int);\nint f(int x) { return x; }\n\n\n\n\n#ifdef W\nint g() { return 1; }\n#else\nint g() { return 2; }\n#endif\nstruct S { int v() { return 1; } };\nstruct R { int v() { return 1; } };\n'}),
         ('a removed name that is still defined elsewhere', {'src/a.h': 'int kept(int x) { return x; }\n', 'src/c.cpp': 'int c;\n'}, {'src/a.h': '// moved\n', 'src/b.h': 'int kept(int x) { return x; }\n'}, {'src/c.cpp': 'int c;\nint d() { return kept(3); }\n'})]


def plant():
    import tempfile
    bad = 0
    for k in ('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE', 'GIT_COMMON_DIR'): os.environ.pop(k, None)   # set by a git hook: they would win over the folder (temp_git_check.py)
    with tempfile.TemporaryDirectory() as tmp:
        for i, case in enumerate(PLANTS + [c + (None,) for c in CLEAN]):
            what, base, first, second, want = case; root = os.path.join(tmp, str(i)); os.makedirs(root)
            run = lambda *a: git('-c', 'user.name=plant', '-c', 'user.email=plant@plant', '-c', 'commit.gpgsign=false', '-c', 'core.autocrlf=false', *a, root=root).decode().strip()
            def put(files):
                for p, x in files.items():
                    os.makedirs(os.path.dirname(os.path.join(root, p)), exist_ok=True); open(os.path.join(root, p), 'w', newline='\n').write(x)
                run('add', '-A'); run('commit', '-q', '-m', 'x'); return run('rev-parse', 'HEAD')
            run('init', '-q'); b = put(base); one = put(first); run('checkout', '-q', '--detach', b); put(second); two = run('rev-parse', 'HEAD')
            run('checkout', '-q', '--detach', one); run('merge', '-q', '--no-ff', '-m', 'm', two)
            got = look('HEAD', root); ok = not got if want is None else any(want in g for g in got)
            if want and ok:   # the repair in a later commit counts, the merge itself keeps its finding
                old = run('rev-parse', 'HEAD'); run('read-tree', '-u', '--reset', b); run('commit', '-q', '-m', 'repair'); ok = not look(old, root, 'HEAD') and bool(look(old, root))
            if not ok: bad += 1; print('merge_faults: %s: %s: %s' % ('clean merge reported' if want is None else 'PLANT MISSED', what, got))
    print('merge_faults: %d plants, %d clean merges: %s' % (len(PLANTS), len(CLEAN), 'FAILED' if bad else 'MERGE FAULTS PLANT CAUGHT')); return 2 if bad else 0


def main(a):
    if '--plant' in a:
        r = plant()
        if r or len(a) == 1: return r
        a = [x for x in a if x != '--plant']
    if '--range' in a:
        i = a.index('--range'); merges = git('rev-list', '--first-parent', '--merges', '--reverse', a[i + 1] + '..HEAD').decode().split()
    elif a: merges = [a[0]]
    else: merges = git('rev-list', '--first-parent', '--merges', '-n', '1', 'HEAD').decode().split()
    n = 0; now = 'HEAD' if '--range' in a or not a else None
    for m in merges:
        for f in look(m, now=now): n += 1; print('%s  %s' % (m[:9], f))
    print('merge_faults: %d merge(s), %d finding(s)' % (len(merges), n)); return 1 if n else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
