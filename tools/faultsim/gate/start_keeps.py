"""start_keeps.py - a start that sets a word that an owner of its row follows as a pointer must keep() it (21.12, 9EB660).
The judge edits the made-up words of the odd cases (fs_cmp_apply); a word the start keep()s is never edited. An owner's import follows a pointer word
(types/*.tsv: a field rule 'ptr->...') and refuses one that points into no block, so an edited pointer word is a start the game never has: the row was red
for the judge, not for the code (9EB660: 40 of 1044 cases, the start set every way's neighbour word +82C+2C*k but did not keep it).
Static: in each start file (judge/starts/setup_*.cpp) the addresses of set()/point() and keep() are worked out as <base> + offset, where base is a member
of the start's world (w.nav, ...) and the offsets follow local 'const u32 x = ...' names and constant loops. A row of the file (Many) whose type
table says 'use arg(k)' or 'use' (ecx) has its shell where the row's start puts arg(k) / c.ecx. Not seen (no finding): through(...) rows, SETUP(VA) files,
words set at an address that depends on a value of the run (random(), a count), and sets in other files.
  python -B start_keeps.py check      every finding, exit 1 if any      python -B start_keeps.py selftest"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); TREE = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
STARTS = os.path.join(TREE, 'tools', 'faultsim', 'judge', 'starts'); TYPES = os.path.join(TREE, 'tools', 'native64', 'types')
LOOP_MAX = 64

def pointer_fields(table):
    """(self per row VA: 'ecx' or 'arg(k)', [(offset, size, name)] of the type's pointer words)"""
    fields, rows = [], {}
    for l in table.splitlines():
        c = l.split('\t')
        if c[0] == 'field' and len(c) > 5 and c[5].startswith('ptr'): fields.append((int(c[1], 16), int(c[2], 16), c[3]))
        if c[0] == 'row' and len(c) > 3 and c[3].split() and c[3].split()[0] == 'use':
            how = c[4].strip() if len(c) > 4 else ''
            if how.startswith('through'): continue
            rows['%08X' % int(c[1], 16)] = how or 'ecx'
    return rows, fields

def split_top(s, sep):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{': depth += 1
        elif ch in ')]}': depth -= 1
        if ch == sep and depth == 0: out.append(cur); cur = ''
        else: cur += ch
    return out + [cur]

def wrapped(s):
    if not (s.startswith('(') and s.endswith(')')): return False
    depth = 0
    for i, ch in enumerate(s):
        depth += {'(': 1, ')': -1}.get(ch, 0)
        if depth == 0 and i < len(s) - 1: return False
    return True

def value(expr, names):
    """the set of (base, offset) an expression can be (base None: a number); None when it depends on anything else"""
    expr = expr.strip()
    if wrapped(expr): return value(expr[1:-1], names)
    if any(x in expr for x in '?:<>=&|!,'): return None
    acc = {(None, 0)}
    for t in split_top(expr.replace('-', '+-'), '+'):
        t = t.strip()
        if not t: continue
        neg = t.startswith('-'); t = t[1:].strip() if neg else t
        prod = None
        for f in split_top(t, '*'):
            f = f.strip()
            m = re.fullmatch(r'(0x[0-9A-Fa-f]+|\d+)u?', f)
            if m: v = {(None, int(m[1], 0))}
            elif f in names: v = names[f]
            elif re.fullmatch(r'w\.\w+', f): v = {(f, 0)}
            elif wrapped(f): v = value(f[1:-1], names)
            else: return None
            if v is None: return None
            if prod is None: prod = v; continue
            nxt = set()
            for a in prod:
                for b in v:
                    if a[0] and b[0]: return None
                    if b[0]: a, b = b, a
                    if a[0] and b[1] != 1: return None                # a base times a number is no address
                    nxt.add((a[0], a[1] * b[1]))
            prod = nxt
        new = set()
        for a in acc:
            for b in prod:
                if a[0] and b[0]: return None
                new.add((a[0] or b[0], a[1] + (-b[1] if neg else b[1])))
        acc = new
        if len(acc) > 4096: return None
    return acc

def bodies(text):
    """(name, body) of each top-level static function"""
    for m in re.finditer(r'^static [^;{=]*?\b(\w+)\s*\(([^;{]*)\)\s*\{', text, re.M):
        i, depth = m.end(), 1
        while depth and i < len(text):
            depth += {'{': 1, '}': -1}.get(text[i], 0); i += 1
        yield m[1], text[m.end():i - 1], m[2]

def names_of(body, fn='', params=''):
    names = {}
    for p_ in re.findall(r'\bu32\s+(\w+)', params or ''): names[p_] = {('%s:%s' % (fn, p_), 0)}   # 21.12 (B10.107): a helper's u32 parameter is an object of its own
    for m in re.finditer(r'for\s*\(\s*u32\s+(\w+)\s*=\s*(\w+)\s*;\s*\1\s*<\s*(\w+)\s*;', body):
        lo, hi = value(m[2], names), value(m[3], names)
        if lo and hi and len(lo) == 1 and len(hi) == 1 and next(iter(lo))[0] is None and next(iter(hi))[0] is None:
            a, b = next(iter(lo))[1], next(iter(hi))[1]
            if 0 <= b - a <= LOOP_MAX: names[m[1]] = {(None, x) for x in range(a, b)}
    for m in re.finditer(r'for\s*\(\s*u32\s+(\w+)\s*:\s*\{([^}]*)\}\s*\)', body):
        vs = [value(x, names) for x in m[2].split(',')]
        if all(vs): names[m[1]] = set().union(*vs)
    for m in re.finditer(r'const u32 ([^;]*);', body):
        for d in split_top(m[1], ','):
            n = re.fullmatch(r'\s*(\w+)\s*=\s*(.*)', d, re.S)
            if n:
                v = value(n[2], names)
                if v is not None: names[n[1]] = v
                elif re.fullmatch(r'\s*\w+\s*\(.*\)\s*', n[2], re.S): names[n[1]] = {('%s:%s' % (fn, n[1]), 0)}   # 21.12: an object a helper makes (object(), empty(), aShip() ..)
    return names

def calls(body, fn):
    for m in re.finditer(r'(?<![\w.])%s\(' % fn, body):
        i, depth = m.end(), 1
        while depth and i < len(body):
            depth += {'(': 1, ')': -1}.get(body[i], 0); i += 1
        yield split_top(body[m.end():i - 1], ',')

def problems(text, tables, name='start'):
    """[text] for every pointer word that a start sets and does not keep"""
    sets, keeps, selves = set(), [], {}
    for fn, body, params in bodies(text):
        names = names_of(body, fn, params)
        for a in calls(body, 'set'):
            v = value(a[0], names)
            if v: sets |= {(b, o, 4) for b, o in v if b}
        for a in calls(body, 'point'):
            v = value(a[0], names)
            if v: sets |= {(b, o, 8) for b, o in v if b}
        for a in calls(body, 'keep'):
            v, n = value(a[0], names), value(a[1], names) if len(a) > 1 else None
            size = next(iter(n))[1] if n and len(n) == 1 and next(iter(n))[0] is None else 4   # a size from a value of the run: only its first word is sure
            if v: keeps += [(b, o, size) for b, o in v if b]
        for k, e in re.findall(r'(arg\(\d\)|c\.ecx)\s*=\s*([^;]+);', body):
            v = value(e, names)
            if v and len(v) == 1 and next(iter(v))[0]: selves.setdefault(fn, {})['ecx' if k == 'c.ecx' else k] = next(iter(v))
    rows = {}
    for m in re.finditer(r'\w+\(\{([^}]*)\},\s*(\w+)\)', text):
        for va in re.findall(r'0x([0-9A-Fa-f]+)', m[1]): rows['%08X' % int(va, 16)] = m[2]
    out = []
    for typ, table in sorted(tables.items()):
        trows, fields = pointer_fields(table)
        for va, how in sorted(trows.items()):
            if va not in rows or how not in selves.get(rows[va], {}): continue
            base, off = selves[rows[va]][how]
            for fo, fs, fname in fields:
                at = off + fo
                if any(b == base and o < at + fs and at < o + s for b, o, s in sets) and not any(b == base and o <= at and at + fs <= o + s for b, o, s in keeps):
                    out.append('%s: row %s (%s): the start sets %s +%X = %s+%X (%s, a pointer the owner follows) but does not keep() it: the odd-case edit may put any word there' % (name, va, typ, how, fo, base, at, fname))
    # 21.12 (B10.107: 7BB170 roster count FFFFFFFF, 9F6C80/9F8160/9F8470 home +404): an object of an owner type is often not the row's own shell but one the start
    # makes in a helper (a squadron of a plane). A helper object that sets all the words an owner checks (ptr, roster; two or more)
    # is taken for that type when it sets every checked word of the type (two or more): each of them must be kept. Objects of the world (w.*) are left to the row rule above.
    for base in sorted({b for b, o, z in sets if ':' in b}):
        mine = [(o, z) for b, o, z in sets if b == base]
        for typ, table in sorted(tables.items()):
            fl = owned_fields(table)
            hit = [f for f in fl if any(o < f[0] + f[1] and f[0] < o + z for o, z in mine)]
            ck = [f for f in fl if f[3]]; sz = re.search(r'^shell\t\w+\t((?:0x)?[0-9A-Fa-f]+)\b', table, re.M)
            if sz and any(o + z > int(sz[1], 16) for o, z in mine): continue   # a word beyond the type's size: another, larger object
            if len(ck) < 2 or max(f[0] for f in ck) < 0x40 or not all(f in hit for f in ck): continue   # +0/+4/+8 alone fit any small object: a signature needs a word at +40 or beyond        # the whole signature: every checked word of the type is set (a few common small offsets matched dozens of types)
            for fo, fs, fname, checked in hit:
                if checked and not any(b == base and o <= fo and fo + min(fs, 4) <= o + s for b, o, s in keeps):
                    out.append('%s: %s looks like a %s (sets %s): it sets +%X (%s, a word the owner checks) but does not keep() it: the odd-case edit may put any word there' % (name, base, typ, ' '.join(f[2] for f in hit), fo, fname))
    return out

CHECKED_NATIVE = ('roster',)   # native fields whose words the owner checks on import (a fixed list with its count): like pointers, an edited word is refused
def owned_fields(table):
    """[(offset, size, name, checked)] of the fields an owner imports (not ignore); checked = ptr or a native roster"""
    out = []
    for l in table.splitlines():
        c = l.split('\t')
        if c[0] == 'field' and len(c) > 5 and not c[5].startswith('ignore'): out.append((int(c[1], 16), int(c[2], 16), c[3], c[5].startswith('ptr') or c[4] in CHECKED_NATIVE))
    return out

def tables():
    return {f[:-4]: open(os.path.join(TYPES, f), encoding='utf-8').read() for f in os.listdir(TYPES) if f.endswith('.tsv')}
def check():
    t, bad = tables(), []
    for f in sorted(os.listdir(STARTS)):
        if f.startswith('setup_') and f.endswith('.cpp'): bad += problems(open(os.path.join(STARTS, f), encoding='utf-8').read(), t, f)
    return bad
def selftest():
    t = tables(); real = open(os.path.join(STARTS, 'setup_ship_ai.cpp'), encoding='utf-8').read()
    assert not [p for p in problems(real, t) if '9EB660' in p], 'the 9EB660 start keeps every neighbour word: ' + '; '.join(problems(real, t))
    planted = real.replace('keep(a + 0x24, 4); ', '')
    assert planted != real, 'setup_ship_ai.cpp lost its keep of the neighbour words'
    got = [p for p in problems(planted, t) if '9EB660' in p and 'DriveSectors' in p]
    assert len(got) == 12, 'planted (the 9EB660 start without its keep): all 12 neighbour words must be found, got %d: %s' % (len(got), got[:2])
    small = ('static void w1() { const u32 b = w.nav + 0x10; for (u32 i = 0; i < 2; ++i) { const u32 a = b + 8 * i; set(a + 4, 0u); } }\n'
             'static void c1(x32::Cpu& c, u32) { w1(); c.ecx = w.nav; }\nstatic Many v({0x00ABCDEF}, c1);\n')
    tab = {'T': 'row\tABCDEF\tx\tuse\nfield\t1C\t4\tp\tq\tptr->handle(x)\nfield\t14\t4\tf\tg\tcopy\n'}
    assert len(problems(small, tab)) == 1 and '+1C' in problems(small, tab)[0], 'synthetic: the pointer word at +1C is set and not kept: ' + str(problems(small, tab))
    assert not problems(small.replace('set(a + 4, 0u);', 'set(a + 4, 0u); keep(a + 4, 4);'), tab), 'synthetic: kept, no finding'
    assert not problems(small.replace('c.ecx = w.nav;', 'c.ecx = w.ship;'), tab), 'synthetic: another object, no finding'
    pt = open(os.path.join(STARTS, 'setup_plane_twins.cpp'), encoding='utf-8').read()   # planted 21.12 (B10.107): a squadron made in a helper, its roster and home set and not kept
    assert not [p for p in problems(pt, t) if 'SquadronRecord' in p], 'setup_plane_twins.cpp keeps its squadron words: ' + '; '.join(problems(pt, t))
    unkept = re.sub(r' *keep\(squadron \+ 0x3CC[^;]*;| *keep\(squadron \+ 0x404[^;]*;', '', pt); assert unkept != pt, 'setup_plane_twins.cpp lost its keeps of the squadron words'
    got = [p for p in problems(unkept, t) if 'SquadronRecord' in p]
    assert any('+3CC' in p for p in got) and any('+404' in p for p in got), 'planted (squadron without keeps): roster +3CC and home +404 must be found: %s' % got
    print('start_keeps selftest: ok (3 plants caught, 3 clean)')

if __name__ == '__main__':
    if sys.argv[1:] == ['selftest']: selftest()
    elif sys.argv[1:] == ['check']:
        b = check(); print('\n'.join(b) or 'start_keeps: every pointer word a start sets is kept'); sys.exit(1 if b else 0)
    else: print(__doc__); sys.exit(2)
