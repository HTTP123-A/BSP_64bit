"""abi_check.py [--strict] [--out FILE] [ROOT ...] : fault sim B, the static ABI/layout check of the 64-bit port (run by build.py; no compiler needed).
Classes of today's escapes (16.12):
  WIDE    a struct that crosses into exe code holds 8-byte things in x64 (pointer, size_t, std::...): the exe reads a 4-byte layout (gunbot 0x9F5860)
  SIZE    a crossing struct whose static_assert(sizeof) differs from its 32-bit size (only possible through 8-byte members)
  BYVAL   a row (REPLACE / Rep table / FnT) or an exe.tsv signature that takes a struct > 8 bytes BY VALUE (MSVC: hidden pointer, g++: copy; damageByDistance)
  REGARG  (regargs_check.py) a function pointer called once with registers and once without (0xBCCB20 zalloc: the lane C quit crash)
"Crossing" = Legacy32_* names, types of exe.tsv signatures, guest views (incoming<T*>, at<T>, gp<T>, memory<T>, Ref<T>), and what gunbot's
host_layout_scan.py finds (address of a host object handed to exe code). Default roots: src/game src/x64/clean/own vendor (wraps).
Rows: KIND<TAB>severity<TAB>type/function<TAB>file:line<TAB>detail. baseline.tsv (same folder) lists accepted rows; --strict: exit 1 on any CERTAIN row not in it."""
import sys, os, re, subprocess, collections
H = os.path.dirname(os.path.abspath(__file__)); TOP = os.path.abspath(H + '/../../..')
a = sys.argv[1:]
if '--selftest' in a:
    r = subprocess.run([sys.executable, '-B', os.path.abspath(__file__), H + '/fixtures'], capture_output=True, text=True); want = [('WIDE', 'Legacy32_StrRefOld'), ('SIZE', 'Legacy32_StrRefOld'), ('WIDE', 'GunbotIter'), ('BYVAL', 'damageByDistance')]
    got = {tuple(l.split('\t')[0:3:2]) for l in r.stdout.splitlines()}; miss = [w for w in want if w not in got]; print(r.stdout + ('SELFTEST OK' if not miss else 'SELFTEST MISSED %s' % miss)); sys.exit(1 if miss else 0)
strict = '--strict' in a; a = [x for x in a if x != '--strict']
out = None
if '--out' in a: i = a.index('--out'); out = a[i + 1]; del a[i:i + 2]
roots = a or [TOP + '/src/game', TOP + '/src/shared', TOP + '/src/x64/clean/own', r'C:/BSP/BSP_Source/out/wrap']
SC = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'bool': 1, 'u8': 1, 's8': 1, 'int8_t': 1, 'uint8_t': 1, 'BYTE': 1,
      'short': 2, 'unsigned short': 2, 'u16': 2, 's16': 2, 'int16_t': 2, 'uint16_t': 2, 'WORD': 2, 'wchar_t': 2, 'char16_t': 2,
      'int': 4, 'unsigned': 4, 'unsigned int': 4, 'long': 4, 'unsigned long': 4, 'u32': 4, 's32': 4, 'int32_t': 4, 'uint32_t': 4, 'float': 4, 'DWORD': 4, 'BOOL': 4, 'f32': 4, 'Word': 4,
      'long long': 8, 'unsigned long long': 8, 'u64': 8, 's64': 8, 'int64_t': 8, 'uint64_t': 8, 'double': 8, 'f64': 8}
WIDE = {'size_t', 'uintptr_t', 'intptr_t', 'ptrdiff_t', 'HANDLE', 'HWND', 'HMODULE', 'void*', 'P8', 'Slot8', 'SIZE_T', 'ULONG_PTR', 'LONG_PTR', 'DWORD_PTR'}
GUEST4 = re.compile(r'^(?:x32::|game::|ori::)?(Ref|Ptr4|GuestPtr|G32|Guest|GRef|Addr|Ptr32|gptr)\b')
files = {}
for d in roots:
    for dp, dn, fs in os.walk(d):
        if '.git' in dp or os.sep + 'out' in dp: continue
        for f in fs:
            if f.endswith(('.cpp', '.h', '.inc', '.hpp', '.inl')):
                p = os.path.join(dp, f)
                try: files[p] = open(p, encoding='latin1').read()
                except OSError: pass
structs = collections.defaultdict(list); asserts = {}
import bisect, functools
def closing(s, br, k):          # position after the brace that closes the one before k (br: positions of all braces)
    i = bisect.bisect_left(br, k); d = 1
    while d and i < len(br): d += 1 if s[br[i]] == '{' else -1; i += 1
    return br[i - 1] + 1 if not d else len(s)
for p, s in files.items():
    br = None
    definitions = re.finditer(r'\b(?:struct|class)\s+(?:alignas\(\d+\)\s*)?(\w+)\s*(?:final\s*)?(?::[^{;]*)?\{', s) if 'struct' in s or 'class' in s else ()
    for m in definitions:
        if br is None: br = [b.start() for b in re.finditer(r'[{}]', s)]
        k = closing(s, br, m.end())
        packs = re.findall(r'#\s*pragma\s+pack\s*\(\s*(push\s*,\s*(\d+)|pop|(\d+))', s[:m.start()]); pk = []
        for x in packs:
            if x[0].startswith('push'): pk.append(int(x[1]))
            elif x[0] == 'pop': pk and pk.pop()
            else: pk.append(int(x[2]))
        structs[m[1]].append((p, s.count('\n', 0, m.start()) + 1, s[m.end():k - 1], pk[-1] if pk else 8))
    for m in re.finditer(r'static_assert\s*\(\s*sizeof\s*\(\s*([\w:]+)\s*\)\s*==\s*(0x[0-9A-Fa-f]+|\d+)', s): asserts[m[1].split('::')[-1]] = int(m[2], 0)
@functools.lru_cache(maxsize=4096)
def members(body):
    b = re.sub(r'//[^\n]*|/\*.*?\*/', '', body, flags=re.S)
    b = re.sub(r'\{[^{}]*\}', ';', b); b = re.sub(r'\{[^{}]*\}', ';', b)            # bodies of member functions / initialisers
    out_ = []
    for st in b.split(';'):
        st = ' '.join(st.split())
        if not st or '(' in st or st.startswith(('static ', 'using ', 'typedef ', 'friend ', 'enum ', 'template', 'public', 'private', 'protected', 'constexpr ', 'inline ')) or ':' in st.replace('::', ''): continue
        st = re.sub(r'\s*=.*$', '', st); st = re.sub(r'^(?:const |volatile |mutable |alignas\(\d+\) )+', '', st)
        parts = [x.strip() for x in st.split(',')]
        m = re.match(r'^(.+?)\s*([*&]*)\s*(\w+)\s*((?:\[[^\]]*\])*)$', parts[0])
        if not m: continue
        out_.append((m[1].strip(), m[2], m[3], m[4]))
        for x in parts[1:]:          # int a, b[2], *c;
            mm = re.match(r'^([*&]*)\s*(\w+)\s*((?:\[[^\]]*\])*)$', x)
            if mm: out_.append((m[1].strip(), mm[1], mm[2], mm[3]))
    return out_
def dim(x):
    n = 1
    for k in re.findall(r'\[([^\]]*)\]', x):
        try: n *= int(eval(k, {}, {}))
        except Exception: return None
    return n
memo = {}
def pick(name, near):          # the definition of that name nearest to the file `near` (names repeat between modules)
    L = structs[name]
    if not near or len(L) == 1: return L[0]
    na = os.path.abspath(near); return max(L, key=lambda d: len(os.path.commonpath([os.path.abspath(d[0]), na])))
def layout(name, bits, seen=(), near=None):          # -> (size, align, wide_path or '') ; None if unknown
    key = (name, bits, near and os.path.dirname(near))
    if key in memo: return memo[key]
    if name in seen or name not in structs: return None
    p, ln, body, pack = pick(name, near); off = 0; al = 1; wide = ''
    for t, star, nm, arr in members(body):
        n = dim(arr)
        if n is None: memo[key] = None; return None
        t = re.sub(r'^std::(u?int\d+_t)$', r'\1', t); t0 = re.sub(r'<.*>', '', t).strip()
        if star: sz = 8 if bits == 64 else 4; w = 'pointer ' + nm if bits == 64 else ''
        elif GUEST4.match(t): sz, w = 4, ''
        elif t in SC: sz, w = SC[t], ''
        elif t0 in WIDE or t in WIDE: sz = 8 if bits == 64 else 4; w = t + ' ' + nm if bits == 64 else ''
        elif t.startswith('std::'): sz = None; w = t + ' ' + nm
        else:
            r = layout(t.split('::')[-1], bits, seen + (name,), p)
            if r is None: memo[key] = None; return None
            sz, a2, w2 = r; w = (nm + '.' + w2) if w2 else ''; sa = min(a2, pack)
            off = (off + sa - 1) // sa * sa; off += sz * n; al = max(al, sa); wide = wide or w; continue
        if sz is None: memo[key] = (0, 1, w); return memo[key]
        sa = min(sz, pack); off = (off + sa - 1) // sa * sa; off += sz * n; al = max(al, sa); wide = wide or w
    off = (off + al - 1) // al * al; memo[key] = (off, al, wide); return memo[key]
hosthit = {}; hostrows = []; cross = collections.defaultdict(set); uses = collections.defaultdict(list)
for nm in structs:
    if nm.startswith('Legacy32_'): cross[nm].add('Legacy32 name')
for p, s in files.items():
    for m in re.finditer(r'\b(incoming|at|gp|memory|Ref)<\s*(?:const\s+)?([A-Za-z_][\w:]*)\s*\*?\s*>', s):
        t = m[2].split('::')[-1]
        if t in structs: cross[t].add('guest view %s<> in %s' % (m[1], p)); uses[t].append(p)
ET = TOP + '/src/game/exe/exe.tsv'
if os.path.exists(ET):
    for l in open(ET, encoding='latin1'):
        p = l.rstrip('\n').split('\t')
        if len(p) > 3 and p[0] == 'fn':
            for t in re.findall(r'[(,]\s*(?:const\s+)?([A-Za-z_]\w*)\s*[*&]?\s*\w*', p[3]):
                if t in structs: cross[t].add('exe.tsv %s' % p[2])
hls = TOP + '/src/x64/tests/gunbot/host_layout_scan.py'
if os.path.exists(hls):
    r = subprocess.run([sys.executable, '-B', hls, *[x for x in roots if 'clean/own' not in x]], capture_output=True, text=True, errors='replace')
    if r.returncode: sys.exit('host_layout_scan failed: ' + r.stderr)
    for l in r.stdout.splitlines():
        q = l.split('\t')
        if len(q) >= 4 and q[0] == 'WIDE' and q[3].lstrip().startswith('struct'): hostrows.append(('WIDE', 'CERTAIN', q[2], q[1], 'unnamed %s, its address goes to exe code: %s' % (q[3][:60], q[4][:80] if len(q) > 4 else '')))
        if len(q) >= 4 and q[0] in ('WIDE', 'CERTAIN'):
            t_ = re.sub(r'^(const\s+|static\s+)*', '', q[3]).split('::')[-1].strip(' *&')
            cross[t_].add('host object handed to exe code (%s)' % q[1]); hosthit[t_] = q[1]
def ancestors(path):
    while True:
        yield path
        parent = os.path.dirname(path)
        if parent == path: break
        path = parent

rows = list(hostrows)
for t, why in sorted(cross.items()):
    if t not in structs: continue
    cand = structs[t]
    if len(cand) > 1 and uses[t]:
        # Index common paths once, instead of comparing every definition with every use.
        locations = {os.path.abspath(u) for u in uses[t]}
        prefixes = {os.path.normcase(p) for u in locations for p in ancestors(u)}
        def near(d):
            return next((len(p) for p in ancestors(os.path.abspath(d[0])) if os.path.normcase(p) in prefixes), 0)
        cand = sorted(cand, key=near, reverse=True)
    if uses[t] and all(not w.startswith(('Legacy32', 'exe.tsv', 'host')) for w in why) and len(structs[t]) > 1 and os.path.dirname(os.path.abspath(cand[0][0])) not in {os.path.dirname(os.path.abspath(u)) for u in uses[t]}: continue   # name only: another struct of that name
    structs[t] = cand + []; memo.clear()
    p, ln, _, _ = structs[t][0]; where = '%s:%d' % (os.path.relpath(p, TOP), ln); sev = 'CERTAIN' if any(not w.startswith('guest view') for w in why) else 'LIKELY'
    r64, r32 = layout(t, 64), layout(t, 32)
    if r64 and r64[2]: rows.append(('WIDE', sev, t, where, '%s; crosses: %s' % (r64[2], '; '.join(sorted(w.replace(TOP, '').replace(os.sep, '/') for w in why))[:200])))
    if t in asserts and r64 and r64[2] and r32 and asserts[t] in (r32[0], r64[0]) and r32[0] != r64[0]: rows.append(('SIZE', sev, t, where, 'static_assert %d; 32-bit layout %d, x64 layout %d (%s)' % (asserts[t], r32[0], r64[0], 'does not compile in x64: latent, breaks when ported' if asserts[t] == r32[0] else 'the exe reads 32-bit offsets')))
# BYVAL: rows of our C++ and exe.tsv signatures
for p, s in files.items():          # rows: the functions a Rep table or REPLACE() of the SAME file names
    if 'REPLACE' not in s and ('"' not in s or ('0x' not in s and 'EXE_ROW(' not in s)): continue
    rowfn = {m[1].split('::')[-1] for m in re.finditer(r'\{\s*(?:0x[0-9A-Fa-f]+|EXE_ROW\(\s*[\w:]+\s*\))\s*,\s*"[^"]*"\s*,\s*"[^"]*"\s*,\s*(?:&)?([\w:]+)\s*\}', s)} | set(re.findall(r'\bREPLACE\s*\(\s*0x[0-9A-Fa-f]+\s*,\s*\w+\s*,\s*(\w+)\s*\)', s))
    if not rowfn: continue
    for m in re.finditer(r'\b(\w+)\s*\(([^()]*)\)\s*(?:const\s*)?\{', s):
        if m[1] not in rowfn: continue
        for arg in m[2].split(','):
            arg = ' '.join(arg.split()); mm = re.match(r'^(?:const\s+)?([A-Za-z_][\w:]*)\s+(\w+)$', arg)
            if not mm: continue
            t = mm[1].split('::')[-1]; r = layout(t, 64, (), p) if t in structs else None
            if r and r[0] > 8: rows.append(('BYVAL', 'CERTAIN', m[1], '%s:%d' % (os.path.relpath(p, TOP), s.count('\n', 0, m.start()) + 1), '%s %s by value, %d bytes' % (mm[1], mm[2], r[0])))
if os.path.exists(ET):
    for l in open(ET, encoding='latin1'):
        p = l.rstrip('\n').split('\t')
        if len(p) > 3 and p[0] == 'fn':
            for t in re.findall(r'[(,]\s*(?:const\s+)?([A-Za-z_]\w*)\s+\w+\s*(?=[,)])', p[3]):
                r = layout(t, 32) if t in structs else None
                if r and r[0] > 8: rows.append(('BYVAL', 'CERTAIN', p[2], 'src/game/exe/exe.tsv', 'exe signature takes %s by value, %d bytes' % (t, r[0])))
base = set()
bf = H + '/baseline.tsv'
if os.path.exists(bf): base = {tuple(l.rstrip('\n').split('\t')[:3]) for l in open(bf) if l.strip() and l[0] != '#'}
o = open(out, 'w', encoding='utf-8') if out else sys.stdout
new = 0
for r in rows:
    k = r[:3] in base; new += (not k and r[1] == 'CERTAIN')
    print('\t'.join(r) + ('' if not k else '\t(baseline)'), file=o)
print('# abi_check: %d files, %d structs, %d crossing, %d rows (%d CERTAIN not in baseline)' % (len(files), len(structs), len(cross), len(rows), new), file=sys.stderr)
sys.exit(1 if strict and new else 0)
