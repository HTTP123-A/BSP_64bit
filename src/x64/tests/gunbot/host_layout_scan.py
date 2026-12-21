# host_layout_scan.py : x64 port: host objects whose ADDRESS goes to 32-bit exe code (GuestFn call / asm_call args / (u32)(uintptr_t)&x)
# while their type holds 8-byte things (pointers, size_t, uintptr_t ...): the exe reads them as a 4-byte layout (gunbot 0x9F5860, B10.13).
# python tests\gunbot\host_layout_scan.py <dir> [<dir> ...]  -> one row per suspect: verdict<TAB>file:line<TAB>name<TAB>type<TAB>call
import sys, os, re
WIDE = re.compile(r'\*|\bsize_t\b|\buintptr_t\b|\bintptr_t\b|\bptrdiff_t\b|\blong double\b|\bHANDLE\b|\bstd::|\bP8\b|\bSlot8\b')
files = {}
for d in sys.argv[1:]:
    for dp, dn, fs in os.walk(d):
        for f in fs:
            if f.endswith(('.cpp', '.h', '.inc', '.hpp', '.inl')):
                p = os.path.join(dp, f); files[p] = open(p, encoding='latin1').read()
# --compiled <clean dir>: keep only what clean\modules.json compiles (src, extra, own) and the headers they include
if os.environ.get('SCAN_COMPILED'):
    import json
    C = os.environ['SCAN_COMPILED']; M = json.load(open(C + '/modules.json'))
    norm = lambda q: os.path.normcase(os.path.abspath(q))
    byname = {}
    for q in files: byname.setdefault(os.path.basename(q).lower(), []).append(q)
    todo = [C + '/gen_src/' + m['src'] for m in M.values() if 'src' in m] + [C + '/gen_src/' + x for m in M.values() for x in m.get('extra', [])] + [C + '/own/' + m['own'] for m in M.values() if 'own' in m]
    keep = set(); idx = {norm(q): q for q in files}
    while todo:
        q = idx.get(norm(todo.pop()))
        if not q or q in keep: continue
        keep.add(q)
        for inc in re.findall(r'^\s*#\s*include\s*["<]([^">]+)[">]', files[q], re.M):
            for r in byname.get(os.path.basename(inc).lower(), []): todo.append(r)
    for q in list(files):
        if q not in keep: del files[q]
    print('# compiled closure: %d files' % len(files), file=sys.stderr)
BRACES = re.compile(r'[{}]')
alias = set(); structs = {}
for p, s in files.items():
    if 'GuestFn<' in s:
        for m in re.finditer(r'\busing\s+(\w+)\s*=\s*(?:x32::)?GuestFn<', s): alias.add(m[1])
    if 'struct' not in s and 'class' not in s: continue
    for m in re.finditer(r'\b(?:struct|class)\s+(?:alignas\(\d+\)\s*)?(\w+)\s*(?::[^{;]*)?\{', s):
        d = 1; k = m.end()
        for brace in BRACES.finditer(s, k):
            d += 1 if brace[0] == '{' else -1
            if not d:
                k = brace.end()
                break
        else: k = len(s)
        structs.setdefault(m[1], []).append((p, s[m.end():k - 1]))
def body_wide(name, seen=(), near=''):
    defs = structs.get(name, [])
    for lvl in (lambda q: q == near, lambda q: os.path.dirname(q) == os.path.dirname(near), lambda q: True):
        d = [b for q, b in defs if lvl(q)]
        if d: defs = d; break
    else: defs = []
    for b in defs:
        b = re.sub(r'//[^\n]*', '', b); b = re.sub(r'\([^()]*\)\s*(const\s*)?(\{[^{}]*\}|;)', ';', b)   # drop member functions
        if WIDE.search(b): return True
        for t in re.findall(r'^\s*(\w+)\s+\w+\s*[;\[]', b, re.M):
            if t in structs and t not in seen and t != name and body_wide(t, seen + (name,), near): return True
    return False
def args_of(s, k):                       # s[k] == '(' -> list of top level args, end
    d = 0; a = []; cur = ''; i = k
    while i < len(s):
        c = s[i]
        if c in '([{': d += 1
        if c in ')]}': d -= 1
        if d == 0: a.append(cur); return a, i
        if c == ',' and d == 1: a.append(cur); cur = ''
        elif not (i == k): cur += c
        i += 1
    return a, i
def decl(s, pos, name):                  # nearest declaration before pos
    best = None
    if s.find(name, 0, pos) < 0: return None
    # A suffix of a type token cannot match if the whole token failed.
    pattern = re.compile(r'(struct\s*\{[^{}]*\}|(?<![\w:])[\w:]+(?:<[^;(){}]*?>)?(?:\s*[*&])*)\s*\b%s\b\s*(\[[^\]]*\])?\s*(?=[;={(\[,])' % re.escape(name))
    for m in pattern.finditer(s, 0, pos):
        t = m[1].strip()
        if t in ('return', 'else', 'case', 'goto', 'sizeof', 'delete', 'new', 'throw') or t.endswith('.') or t.endswith('->'): continue
        best = (t, m[2] or '', m.start())
    return best
rows = []
CAST = re.compile(r'\(\s*(?:x32::)?u32\s*\)\s*\(\s*uintptr_t\s*\)\s*\(?\s*&\s*(\w+)|static_cast<(?:x32::)?u32>\(\s*reinterpret_cast<uintptr_t>\(\s*&\s*(\w+)|\bKey\(\s*&\s*(\w+)|\bguest_ptr\(\s*&\s*(\w+)')
for p, s in files.items():
    if 'GuestFn' not in s and 'fn_cast' not in s and 'uintptr_t' not in s: continue
    gvars = set(re.findall(r'(\w+)\s*=\s*(?:x32::)?fn_cast<', s))
    # Only aliases present as whole words can declare variables here.
    words = set(re.findall(r'\w+', s))
    gvars |= {m[1] for a in alias if a in words for m in re.finditer(r'\b%s\s+(\w+)\s*[;={(]' % a, s)}
    sites = []
    for m in re.finditer(r'(?:x32::)?fn_cast<[^;]*?>\s*\([^;]*?\)\s*(?=\()', s): sites.append(m.end())
    for g in gvars:
        for m in re.finditer(r'(?<![\w.>])%s\s*(?=\()' % re.escape(g), s): sites.append(m.end())
    for k in sites:
        a, e = args_of(s, k)
        for x in a:
            for m in re.finditer(r'(?<![&\w])&\s*(\w+)\b(?!\s*[\[.]|->)', x): rows.append((p, k, m[1], s[k:e + 1][:100]))
    for m in CAST.finditer(s):
        n = next(g for g in m.groups() if g); rows.append((p, m.start(), n, s[m.start():m.start() + 100].split('\n')[0]))

# wide pass: any statement that calls into the exe (indicator) and takes &x / &x.y / &x[i] or names a local array
IND = re.compile(r'GuestFn|fn_cast<|\bExe(?:This|Cdecl|Std|Fast|Call)\w*<|asm_calli?\(|\.call\(|uintptr_t\)\s*\(?&|\bP\(&|\bA\(&')
for p, s in files.items():
    if not IND.search(s): continue
    for st in re.finditer(r'[^;{}]*', s):
        t = st[0]
        if len(t) > 2000 or not IND.search(t) or '&' not in t: continue
        for m in re.finditer(r'(?<![&\w)\]])&\s*(\w+)', t): rows.append((p, st.start() + m.start(), m[1], t.strip()[:100]))
seen = set()
for p, k, n, call in rows:
    s = files[p]; line = s.count('\n', 0, k) + 1
    if (p, line, n) in seen: continue
    seen.add((p, line, n))
    d = decl(s, k, n)
    if not d: v, t = 'UNKNOWN', '?'
    else:
        t = d[0] + d[1]
        if d[0].startswith('struct'): v = 'WIDE' if WIDE.search(d[0][6:]) else 'ok'
        elif re.search(r'\*\s*$', d[0]): v = 'PTRVAR'           # guest writes/reads 4 bytes of an 8-byte pointer
        elif WIDE.search(d[0]): v = 'WIDE'
        else:
            base = re.sub(r'^(const\s+|static\s+|volatile\s+|alignas\(\d+\)\s*)*', '', d[0]).split('::')[-1].split('<')[0]
            v = 'WIDE' if body_wide(base, (), p) else 'ok'
    if v != 'ok': print('%s\t%s:%d\t%s\t%s\t%s' % (v, p, line, n, t.replace('\n', ' ')[:80], call.replace('\n', ' ')))
