"""iter_check.py [--tree DIR] [--exe FILE] [--update] [--plant VA] [--rows VA,VA] : the exe's checked-iterator tests must not be dropped (gate1095 19.12, bug class -> check).
The exe stops the game in _invalid_parameter_noinfo (call 00BF6713) when a vector index is outside its vector or a range has first > last, BEFORE it erases,
reads or writes the vector. autocpp/gen.py wrote many of these tests as no-op 'reloads' or left them out; on made-up / broken vectors our C++ then frees or
writes memory the exe never touches (heapfree 18.12, gate1094 and gate1095 19.12: 0050B440 0050B730 00A9E400 00ABE1D0 ... C++-only heap findings).
Rule: every generated / lane C row (own/generated_*, own/lanec_*; a '// VA' line opens the body) whose exe function calls 00BF6713 must have at least one
checked-iterator test in its C++ body (invalidParameter, or a helper named checkedIteratorFailed / checkIndex / checkPoint / checkIterator).
Rows that break the rule today are listed in iter_baseline.tsv (old debt, sent to their owners); a row NOT in the baseline fails (exit 1), so a fixed row
that loses its tests again, or a new generated row without them, fails. --update rewrites the baseline (only rows that still break the rule are kept).
--plant VA: run as if the C++ body of VA had no test (proof that the check fails on the planted bug). Exit 0 = ok, 1 = new rows, 2 = cannot run.
poison1219 19.12: also the std::map / std::set rows of own/shared/library_trees.inc (one template body per kind, library_trees.h / tree_core.h): 004A67C0's
C++-only frees came from insert(hint) and the checked ++ / -- without the exe's tests. Plant: the gate1095 tree (--tree E:/BSP_wt/gate1095_wt) gives 375 NEW rows."""
import os, re, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
a = sys.argv[1:]
def opt(n, d=None):
    if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    return d
TREE = opt('--tree', os.path.normpath(os.path.join(HERE, '..', '..', '..'))); EXE = opt('--exe'); PLANT = opt('--plant'); UPDATE = '--update' in a
ONLY = set((opt('--rows') or '').upper().split(',')) - {''}   # --rows VA,VA: judge only these rows (test_rules.py, fast)
BASE = os.path.join(HERE, 'iter_baseline.tsv')
if not EXE:
    for c in (os.path.join(TREE, 'assets', 'ref', 'bsp_hybrid.exe'), r'C:\BSP\BSP_Source\assets\ref\bsp_hybrid.exe'):
        if os.path.exists(c): EXE = c; break
try:
    import capstone
except ImportError:
    print('iter_check: INFRA: python capstone missing'); sys.exit(2)
if not EXE or not os.path.exists(EXE): print('iter_check: INFRA: no bsp_hybrid.exe (--exe)'); sys.exit(2)
INVALID = 0xBF6713
d = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3C)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; osz = struct.unpack_from('<H', d, pe + 20)[0]
base = struct.unpack_from('<I', d, pe + 24 + 28)[0]; secs = []
for i in range(ns):
    o = pe + 24 + osz + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8); secs.append((base + va, rs, rp))
def raw(v, n):
    for s, rs, rp in secs:
        if s <= v < s + rs: return d[rp + v - s: rp + v - s + n]
    return b''
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def sites(va, limit=20000):   # call sites of 00BF6713 in the exe function at va: recursive descent, conditional and direct jumps followed, calls not
    seen, todo, out = set(), [va], []
    while todo and len(seen) < limit:
        x = todo.pop()
        while x not in seen:
            ins = next(md.disasm(raw(x, 16), x), None)
            if ins is None: break
            seen.add(x); m = ins.mnemonic
            if m == 'call' and ins.op_str == hex(INVALID): out.append(x)
            if m.startswith('ret') or m == 'int3': break
            if m == 'jmp':
                try: x = int(ins.op_str, 16); continue
                except ValueError: break
            if m[0] == 'j' or m.startswith('loop'):
                try: todo.append(int(ins.op_str, 16))
                except ValueError: pass
            x += ins.size
    return sorted(out)
TEST = re.compile(r'invalidParameter|checkedIteratorFailed|checkIndex|checkPoint|checkIterator|BF6713|ownedBy|OfChecked<', re.I)   # poison1219: + the tree helpers (library_trees.h)
HEAD = re.compile(r'^// ([0-9A-F]{6,8})\s*$')
def bodies():   # (va, file, body text) of every generated / lane C row
    own = os.path.join(TREE, 'src', 'x64', 'clean', 'own')
    for dn in sorted(os.listdir(own)):
        if not (dn.startswith('generated_') or dn.startswith('lanec_')): continue
        for fn in sorted(os.listdir(os.path.join(own, dn))):
            if not fn.endswith('.cpp'): continue
            p = os.path.join(own, dn, fn); va = None; buf = []
            for l in open(p, encoding='utf-8', errors='replace'):
                m = HEAD.match(l)
                if m or l.startswith('// ---- ') or l.startswith('x32::Rep rows'):
                    if va: yield va, dn + '/' + fn, ''.join(buf)
                    va = int(m[1], 16) if m else None; buf = []
                elif va: buf.append(l)
            if va: yield va, dn + '/' + fn, ''.join(buf)
def template_rows():   # poison1219 19.12: the std::map / std::set rows of own/shared/library_trees.inc share one template body each (library_trees.h,
    # tree_core.h); gate1095 left them out (not generated). 4A67C0's C++-only frees came from there: insert(hint) and the checked ++ / -- had no tests.
    own = os.path.join(TREE, 'src', 'x64', 'clean', 'own'); inc = os.path.join(own, 'shared', 'library_trees.inc')
    if not os.path.exists(inc): return
    adr = open(os.path.join(own, 'exe', 'addresses.h'), encoding='utf-8', errors='replace').read(); spans = {}
    for m in re.finditer(r'^namespace (\w+) \{', adr, re.M): spans.setdefault(m[1], (m.end(), adr.find('}  // namespace ' + m[1], m.end())))
    def va_of(ns, n):
        s = spans.get(ns); m = re.search(r'inline constexpr uint32_t %s = 0x([0-9A-F]+);' % re.escape(n), adr[s[0]:s[1]]) if s else None
        return int(m[1], 16) if m else None
    src = ''.join(open(os.path.join(own, 'shared', f), encoding='utf-8', errors='replace').read() for f in ('library_trees.h', 'tree_core.h'))
    def body_of(name):   # the template's text up to its closing brace
        m = re.search(r'^template <[^\n]*?[\s*&]%s\(' % re.escape(name), src, re.M)
        if not m: return None
        i = src.index('{', m.end()); depth = 0
        for j in range(i, len(src)):
            depth += src[j] == '{'; depth -= src[j] == '}'
            if depth == 0: return src[m.start():j + 1]
        return None
    cache = {}
    for m in re.finditer(r'EXE_ROW\(fn::(\w+)::(\w+)\), "\w+", (\w+)<', open(inc, encoding='utf-8', errors='replace').read()):
        va = va_of(m[1], m[2]); tm = m[3]
        if va is None: continue
        if tm not in cache: cache[tm] = body_of(tm)
        if cache[tm] is not None: yield va, 'shared/library_trees.inc:' + tm, cache[tm]
def tail_target(va):
    jump = raw(va, 5)
    if len(jump) == 5 and jump[0] == 0xE9:
        return va + 5 + struct.unpack_from('<i', jump, 1)[0]

def checked_forwarder(target, f, body, checked):
    # A pure tail jump inherits the target's sites. Require the C++ to
    # forward self unmodified to the same K3 target (e.g. 006E35A0).
    if target not in checked: return False
    m = re.fullmatch(r'\s*void \w+\(\w+\* self\)\s*\{\s*exe::(\w+)\(self\);\s*\}\s*', body)
    if not m: return False
    header = os.path.join(TREE, 'src', 'x64', 'clean', 'own', re.sub(r'_\d+\.cpp$', '_calls.h', f))
    if not os.path.isfile(header): return False
    with open(header, encoding='utf-8', errors='replace') as h:
        return bool(re.search(r'^inline \w+ %s\(Word self\) \{ return callVia<\w+>\(k3_%08X, [\w:]+, self\); \}$' %
                              (m[1], target), h.read(), re.M))

rows = {}
checked = set()
forwarders = {}
needed = set(ONLY)
for k in ONLY:
    target = tail_target(int(k, 16))
    if target is not None: needed.add('%08X' % target)
import itertools
for va, f, body in itertools.chain(bodies(), template_rows()):
    if va < 0x401000 or va >= 0xC85000: continue
    k = '%08X' % va
    if ONLY and k not in needed: continue
    has = bool(TEST.search(body)) and k != PLANT
    if has: checked.add(va)
    if ONLY and k not in ONLY: continue
    if not has and k != PLANT:
        target = tail_target(va)
        if target is not None: forwarders[k] = (target, f, body)
    rows.setdefault(k, [f, has])[1] |= has   # a row written twice (two owners): any body with a test counts
bad = {}
for k, (f, has) in sorted(rows.items()):
    if has or (k in forwarders and checked_forwarder(*forwarders[k], checked)): continue
    s = sites(int(k, 16))
    if s: bad[k] = (len(s), f)
old = {l.split('\t')[0] for l in open(BASE, encoding='utf-8') if l.strip() and not l.startswith('#')} if os.path.exists(BASE) else set()
new = sorted(k for k in bad if k not in old)
if UPDATE and ONLY: print('iter_check: --update needs every row (no --rows)'); sys.exit(2)
if UPDATE:
    hdr = [l for l in open(BASE, encoding='utf-8') if l.startswith('#')] if os.path.exists(BASE) else []
    if not hdr: hdr = ['# iter_baseline.tsv - generated / lane C rows whose exe calls 00BF6713 (checked iterator) and whose C++ body has no such test (iter_check.py, gate1095 19.12).\n',
                       '# Old debt, sent to the row owners: fix one by putting the exe\'s tests back (see own/generated_menu/xmenu50a380e_01.cpp), then drop its line. va<TAB>exe sites<TAB>file\n']
    open(BASE, 'w', encoding='utf-8', newline='\n').write(''.join(hdr) + ''.join('%s\t%d\t%s\n' % (k, n, f) for k, (n, f) in sorted(bad.items())))
    print('iter_check: baseline written, %d rows' % len(bad)); sys.exit(0)
print('iter_check: %d rows, %d without the exe\'s checked-iterator tests (%d in iter_baseline.tsv), %d NEW%s' % (len(rows), len(bad), len(bad) - len(new), len(new), (': ' + ' '.join('%s (%d sites, %s)' % (k, bad[k][0], bad[k][1]) for k in new[:8])) if new else ''))
sys.exit(1 if new else 0)
