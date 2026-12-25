# exe_names.py - the names of the game program's functions, variables and class tables: src/game/exe/exe.tsv -> functions.h, globals.h, vtables.h
#   python -B tools/build/exe_names.py          writes the three headers, and src/x64/clean/own/exe/addresses.h (the same names as constants for src/x64)
#   python -B tools/build/exe_names.py check    fails when a header is old, or when a source file of src/game or src/x64/clean/own has more raw addresses
#                                               of the game than src/game/exe/raw_baseline.tsv allows (build.py runs this before it compiles; player.py should too)
#                                               The limits themselves only go down: one above that of the branch main fails too (24.12: 0c0ff907e had raised 30)
#   python -B tools/build/exe_names.py count    writes the baselines anew: do it after addresses went away. It refuses to raise a limit (that baseline stays as it was)
#   python -B tools/build/exe_names.py generated  the raw addresses per machine-made folder of own (generated_*, lanec_*): src/game/exe/generated_baseline.tsv,
#                                               a second ratchet that check and count keep too (tools/build/name_generated.py names them)
# A raw address = a number 0x401000 .. 0x1260FFF in C++ text, outside comments, outside src/game/exe and outside the rows that say which function
# of the game a C++ function replaces ({0x..., "module", "name", GAME_MEMBER(...)} and the like).
import collections, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
EXE = ROOT + '/src/game/exe'; TSV = EXE + '/exe.tsv'; BASELINE = EXE + '/raw_baseline.tsv'; GEN_BASELINE = EXE + '/generated_baseline.tsv'
X64 = ROOT + '/src/x64/clean/own'; X64_NAMES = X64 + '/exe/addresses.h'
SKIP = ('generated_', 'lanec_', 'auto', 'crt', 'lua64', 'exe')               # src/x64/clean/own: machine-made or vendored folders, and the names themselves
SKIP_FILES = ('shared/k3_direct.cpp',)                                     # k3/k3gen.py's address list of the K3 targets (one row per replaced function, like the rows below)
LOW, HIGH = 0x401000, 0x1261000                                              # .text .. .ultra2 of bsp_hybrid.exe
CALL = {'thiscall': 'script::thiscall', 'fastcall': 'script::fastcall', 'stdcall': 'script::stdcall_', 'cdecl': 'script::cdecl_'}
HEAD = '// %s - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.\n// %s\n#pragma once\n'

CPP_WORDS = set('alignas alignof and asm auto bool break case catch char class const constexpr continue default delete do double else enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept not nullptr operator or private protected public register return short signed sizeof static struct switch template this throw true try typedef typeid typename union unsigned using virtual void volatile while xor'.split())
WINDOWS_MACROS = set('interface near far NEAR FAR min max small hyper pascal cdecl ERROR OPTIONAL IN OUT CONST VOID TRUE FALSE DELETE PASCAL CALLBACK WINAPI APIENTRY TEXT RGB'.split())   # macros of windows.h: a namespace or name like these breaks files that include it
CPP_WORDS |= WINDOWS_MACROS
def rows():
    out = []
    for n, line in enumerate(open(TSV, encoding='utf-8'), 1):
        if not line.strip() or line.startswith('#'): continue
        f = line.rstrip('\n').split('\t') + [''] * 6
        kind, address, name, signature, state, note = f[:6]
        if kind not in ('fn', 'var', 'vtable', 'slot'): sys.exit('exe.tsv:%d: kind %r' % (n, kind))
        if not all(re.fullmatch(r'[A-Za-z_]\w*', p) and p not in CPP_WORDS for p in name.split('::')): sys.exit('exe.tsv:%d: %r is no C++ name' % (n, name))
        out.append(dict(kind=kind, address=int(address, 16), text=address, name=name, signature=signature, state=state, note=note, line=n))
    seen = collections.Counter((r['kind'], r['name']) for r in out); twice = [k for k, c in seen.items() if c > 1]
    if twice: sys.exit('exe.tsv: twice: %s' % twice)
    return out

def grouped(items, render):                                                  # namespace a::b::name -> nested blocks, in the order of the table
    blocks = collections.OrderedDict()
    for r in items: space, _, short = r['name'].rpartition('::'); blocks.setdefault(space, []).append(render(r, short))
    s = ''
    for space, lines in blocks.items(): s += ('namespace %s {\n' % space if space else '') + ''.join(lines) + ('}  // namespace %s\n' % space if space else '')
    return s

def comment(r): return '   // ' + '; '.join(x for x in (r['state'], r['note']) if x and x != '-') if r['state'] not in ('', '-') or r['note'] else ''
def function(r, short):
    m = re.fullmatch(r'\s*(.+?)\s+(thiscall|fastcall|stdcall|cdecl)\s*\((.*)\)\s*', r['signature'])
    if not m: sys.exit('exe.tsv:%d: signature %r' % (r['line'], r['signature']))
    result, convention, parameters = m.groups(); names = [re.findall(r'(\w+)\s*$', p)[0] for p in parameters.split(',') if p.strip()]
    if convention in ('thiscall', 'fastcall') and not names: sys.exit('exe.tsv:%d: %s needs the object first' % (r['line'], convention))
    if convention in ('thiscall', 'fastcall') and '*' not in parameters.split(',')[0]:                     # a number in ecx (a size): as the object word
        names[0] = 'reinterpret_cast<const void*>(static_cast<uintptr_t>(%s))' % names[0]
    return 'inline %s %s(%s) { return %s<%s, %s>(%s); }%s\n' % (result, short, parameters, CALL[convention], result, r['text'], ', '.join(names), comment(r))
def variable(r, short): return 'inline %s& %s() { return variable<%s>(%s); }%s\n' % (r['signature'], short, r['signature'], r['text'], comment(r))
def constant(r, short): return 'constexpr u32 %s = %s;%s\n' % (short, r['text'], comment(r))

def headers():
    R = rows(); fn = [r for r in R if r['kind'] == 'fn' and r['signature'] != '-']                     # signature '-': not known yet, a name for src/x64 only
    named = sorted({t for r in fn for t in re.findall(r'\b(\w+(?:::\w+)+)\s*\*', r['signature'])})        # result types of ours: declared, not included
    fwd = ''.join('namespace %s { struct %s; }\n' % tuple(t.rsplit('::', 1)) for t in named)
    out = {}
    out['functions.h'] = HEAD % ('functions.h', 'The functions of the game that our C++ calls. A row whose state is "cpp" should not be here: call the C++ function.') + \
        '#include "call_conv.h"\n\n' + fwd + '\nnamespace exe {\n' + grouped(fn, function) + '}  // namespace exe\n'
    out['globals.h'] = HEAD % ('globals.h', 'The variables of the game that our C++ reads or writes: exe::helmDelay() = 4.') + \
        '#include "call_conv.h"\n\nnamespace exe {\n' + grouped([r for r in R if r['kind'] == 'var' and r['signature'] != '-'], variable) + '}  // namespace exe\n'
    out['vtables.h'] = HEAD % ('vtables.h', 'Class tables of the game (the first word of an object) and the places of functions in them (vcall<void, exe::slot::unit::afterPlacing>).') + \
        '#include "call_conv.h"\n\nnamespace exe::vtable {\n' + grouped([r for r in R if r['kind'] == 'vtable'], constant) + '}  // namespace exe::vtable\n' + \
        'namespace exe::slot {\n' + grouped([r for r in R if r['kind'] == 'slot'], constant) + '}  // namespace exe::slot\n'
    return out
def x64_names():                                                              # src/x64 calls by address with game::call: the names as constants
    R = rows(); kinds = (('fn', 'functions'), ('var', 'variables'), ('vtable', 'class tables'), ('slot', 'byte offsets in a class table'))
    s = HEAD % ('addresses.h', 'The names of exe.tsv for src/x64: call(exe::fn::ship::bindSectionPoints, ship). Typed calls like src/game/exe/functions.h come later.')
    s += '#include <cstdint>\n\n// EXE_ROW(fn::menu::Name) = the first field (the key) of a row of ours that takes over a function of the game\n' \
         '// (tools read it through src/x64/clean/exe_rows.py)\n#define EXE_ROW(name) ::game::exe::name\n\nnamespace game::exe {\n'
    for kind, what in kinds:
        s += 'namespace %s {                                                              // %s\n' % (kind, what)
        s += grouped([r for r in R if r['kind'] == kind], lambda r, short: 'inline constexpr uint32_t %s = %s;%s\n' % (short, r['text'], comment(r)))
        s += '}  // namespace %s\n' % kind
    s += '// values written by name_generated.py in vendor code: floatBits(0.01f) = the bits of a float the game passes in a word; maxItems(12) = max_size of a\n' \
         '// vector of the game whose items are 12 bytes long\n' \
         'consteval uint32_t floatBits(float f) { return __builtin_bit_cast(uint32_t, f); }\n' \
         'consteval uint32_t maxItems(uint32_t bytes) { return 0xFFFFFFFFu / bytes; }\n'
    return s + '}  // namespace game::exe\n'

# ---- raw addresses in the sources
HEX = re.compile(r'\b0x([0-9A-Fa-f]{6,8})[uU]?\b')
TABLE = re.compile(r'^\s*\{\s*0x[0-9A-Fa-f]+u?\s*,\s*["(&]|GAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL)\s*\(|^\s*(?:X\d+_)?_?(?:MEMBER|CDECL|REGISTERS|STDCALL|DELETE_WITH|AIH|AIP|ANP|GUI_ROW|TYPE_NUMBER|TYPE_TEST|ROW|CLASS|THING|VALUE|ENTER|LEAVE|MENU_ROW|MENU_ROW2|S_)\s*\(')
def raw(path):
    text = open(path, encoding='utf-8', errors='replace').read()
    text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), text, flags=re.S)
    n = 0
    for line in text.split('\n'):
        line = re.sub(r'//.*', '', re.sub(r'"(?:\\.|[^"\\])*"', '""', line))
        if TABLE.search(line): continue
        n += sum(1 for m in HEX.finditer(line) if LOW <= int(m[1], 16) < HIGH)
    return n
def census():
    out = {}
    walks = [(d.replace('\\', '/'), fs) for d, _, fs in os.walk(ROOT + '/src/game')] + [(d.replace('\\', '/'), fs) for d, _, fs in os.walk(X64)]
    for d, fs in walks:
        if d == EXE or d.startswith(EXE + '/'): continue
        if d.startswith(X64 + '/') and d[len(X64) + 1:].split('/')[0].startswith(SKIP): continue
        for f in fs:
            if f.endswith(('.cpp', '.h', '.inc', '.hpp', '.c')) and f != 'argcount.inc':
                p = d + '/' + f
                if p[len(X64) + 1:] in SKIP_FILES: continue
                c = raw(p)
                if c: out[p[len(ROOT) + 1:]] = c
    return out

# ---- values in src/x64/clean/own (lane E rule, own/CONVENTIONS.md): addresses only by their exe.tsv names, other numbers decimal and named
VALUES = EXE + '/value_baseline.tsv'
ANY_HEX = re.compile(r'\b0x([0-9A-Fa-f]+)[uUlL]*\b')
LAYOUT = re.compile(r'\b(?:\w+_)?(?:AT|FIELD|FIELD_AT|AT_OFFSET|MORE)\s*\(|\b(?:offsetof|sizeof|static_assert|alignas)\s*\(|\b(?:unknown|pad|gap|before_)\w*\s*\[|\[\s*0x[0-9A-Fa-f]+\s*(?:[-+]\s*0x[0-9A-Fa-f]+\s*)?\]')
BITS = re.compile(r'(?<![&|])[&|^](?![&|=])|~|<<|>>|[&|^]=|(?i:flag|mask|bits?\b|bit[A-Z0-9_])')
ROW = re.compile(r'^\s*\{\s*0x[0-9A-Fa-f]{6,8}u?\s*,')                                   # rows that start with a function of the game
DEFINES = re.compile(r'\b(?:constexpr|const)\b'); ALIAS = re.compile(r'(?<![=!<>])=\s*(?:(?:::)?(?:game::)?exe::)?(?:fn|var|vtable|slot)::')       # each name = exe::... in a definition
RAW_CONST = re.compile(r'\b(?:constexpr|const)\b[^;=(]*\b(?:u32|uint32_t|uintptr_t|unsigned|int|s32)\b[^;(]*=\s*0x([0-9A-Fa-f]{6,8})\b')
def pattern(v): return v >= 0xFF and (v + 1) & v == 0 or v == 0x80000000                 # all ones, the sign bit: bit patterns
def values(path, lines=None):                                                # (address definitions, hex values that are not flags, addresses or layout)
    text = open(path, encoding='utf-8', errors='replace').read()
    text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), text, flags=re.S)
    names = hexes = 0
    for line in text.split('\n'):
        line = re.sub(r'//.*', '', re.sub(r'"(?:\\.|[^"\\])*"', '""', line))
        a = (len(ALIAS.findall(line)) if DEFINES.search(line) else 0) + sum(1 for m in RAW_CONST.finditer(line) if LOW <= int(m[1], 16) < HIGH)
        h = 0 if TABLE.search(line) or ROW.search(line) or LAYOUT.search(line) or BITS.search(line) else sum(1 for m in ANY_HEX.finditer(line) if not LOW <= int(m[1], 16) < HIGH and not pattern(int(m[1], 16)))
        names += a; hexes += h
        if lines is not None and (a or h): lines.append(('name ' if a else 'hex  ') + line.strip()[:150])
    return names, hexes
def value_census():
    out = {}
    for d, _, fs in os.walk(X64):
        d = d.replace('\\', '/')
        if d != X64 and d[len(X64) + 1:].split('/')[0].startswith(SKIP): continue
        for f in fs:
            if f.endswith(('.cpp', '.h', '.inc', '.hpp')):
                if d == X64 and f.startswith(SKIP): continue
                p = d + '/' + f; n = values(p)
                if any(n): out[p[len(ROOT) + 1:]] = n
    return out
# ---- the limits (raw_baseline.tsv, value_baseline.tsv, generated_baseline.tsv) only go down
def limits(text): return {l.split('\t')[-1]: tuple(int(x) for x in l.split('\t')[:-1]) for l in text.splitlines() if l.strip() and not l.startswith('#')}
def raised(old, new):
    """[(path, new limit, old limit)] that went up. A path that old does not have (a file that moved) may take over what the paths that are gone had"""
    if not old: return []
    zero = (0,) * len(next(iter(old.values()))); up = [(p, n, old[p]) for p, n in sorted(new.items()) if p in old and any(a > b for a, b in zip(n, old[p]))]
    fresh = [(p, n, zero) for p, n in sorted(new.items()) if p not in old and any(n)]; gone = [n for p, n in old.items() if p not in new]
    return up + (fresh if any(sum(f[1][i] for f in fresh) > sum(g[i] for g in gone) for i in range(len(zero))) else [])
def told(up): return ''.join('\n   %s: %s, before %s' % (p, ' '.join(map(str, n)), ' '.join(map(str, o))) for p, n, o in up)
def read(path): return open(path, encoding='utf-8').read() if os.path.exists(path) else ''
def ratchet(ref='main'):                                                     # the committed limits against those of the installed release
    import subprocess
    for path in (BASELINE, VALUES, GEN_BASELINE):
        name = path[len(ROOT) + 1:]; r = subprocess.run(['git', 'show', ref + ':' + name], cwd=ROOT, capture_output=True, creationflags=0x08000000 if os.name == 'nt' else 0)
        if r.returncode: print('exe_names: WARNING: %s not compared with the one of %s: %s' % (name, ref, r.stderr.decode('utf-8', 'replace').strip()[:160])); continue
        up = raised(limits(r.stdout.decode('utf-8')), limits(read(path)))
        if up: sys.exit('exe_names: %s has limits above those of %s. They only go down: name the numbers (own/CONVENTIONS.md), do not raise the limit:%s' % (name, ref, told(up)))
def write_limits(path, head, new):
    up = raised(limits(read(path)), new)
    if up: sys.exit('exe_names count: nothing written to %s, it would raise limits, and they only go down. Name the new numbers instead (exe_names.py list PATH):%s' % (path[len(ROOT) + 1:], told(up)))
    open(path, 'w', encoding='utf-8', newline='\n').write(head + ''.join('%s\t%s\n' % ('\t'.join(map(str, n)), p) for p, n in sorted(new.items())))
def by_folder(c):
    g = collections.OrderedDict()
    for p, (a, h) in sorted(c.items()):
        k = p.split('/')[4] if p.count('/') > 4 else '(top)'; x = g.setdefault(k, [0, 0]); x[0] += a; x[1] += h
    return g

def generated():                                                             # machine-made folders of own: raw addresses per folder
    out = {}
    for d in sorted(os.listdir(X64)):
        if not d.startswith(('generated_', 'lanec_')) or not os.path.isdir(X64 + '/' + d): continue
        out[d] = sum(raw((dp + '/' + f).replace('\\', '/')) for dp, _, fs in os.walk(X64 + '/' + d) for f in fs if f.endswith(('.cpp', '.h', '.inc', '.hpp', '.c')))
    return out
def generated_check(write=False):
    c = generated()
    if write:
        write_limits(GEN_BASELINE, '# generated_baseline.tsv - raw addresses of the game per machine-made folder of src/x64/clean/own (exe_names.py count). Only goes down.\n', {d: (n,) for d, n in c.items()})
        print('%d raw addresses in %d machine-made folders' % (sum(c.values()), len(c))); return
    allowed = {}
    if os.path.exists(GEN_BASELINE):
        for line in open(GEN_BASELINE):
            if line.strip() and not line.startswith('#'): n, d = line.rstrip('\n').split('\t'); allowed[d] = int(n)
    more = [(d, n, allowed.get(d, 0)) for d, n in sorted(c.items()) if n > allowed.get(d, 0)]
    if [d for d, n in allowed.items() if c.get(d, 0) < n]: print('exe_names: fewer raw addresses in machine-made folders than the baseline: run "python -B tools/build/exe_names.py count" to keep it so')
    if more: sys.exit('exe_names: new raw addresses in machine-made folders (tools/build/name_generated.py apply FOLDER names them):\n' + '\n'.join('   %s: %d, allowed %d' % m for m in more))
    print('exe_names: %d raw addresses in %d machine-made folders, none new' % (sum(c.values()), len(c)))

def stale_names():                                                            # 17/12 lane B: names used in C++ text that exe.tsv no longer has
    """game::exe::var|fn|vtable::... written in vendor/bsp_src, src/game or own that addresses.h does not declare (a rename in exe.tsv must change
    every user; B10.71: vendor/bsp_src effect game_calls.h kept data::data_F8D388 after it became effects::livingSprites, seen only by a full build)"""
    import subprocess
    ns, have = [], set()
    for l in x64_names().splitlines():
        t = l.split('//')[0].strip(); m = re.match(r'namespace ([\w:]+) \{$', t)
        if m: ns.append(m[1]); continue
        if t.startswith('}') and ns: ns.pop(); continue
        m = re.match(r'inline constexpr \w+ (\w+) =', t)
        if m: have.add('::'.join(ns) + '::' + m[1])
    have |= {n.rsplit('::', k)[0] for n in list(have) for k in (1, 2, 3) if n.count('::') > k}   # namespaces (aliases, using) count
    out = subprocess.run(['git', 'grep', '-nE', r'game::exe::(var|fn|vtable)::[A-Za-z_0-9]+(::[A-Za-z_0-9]+)*', '--', 'src/game', 'src/x64/clean/own', ':!*.md'],
                         cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace').stdout
    bad = []
    for line in out.splitlines():
        for n in re.findall(r'game::exe::(?:var|fn|vtable)::[A-Za-z_0-9]+(?:::[A-Za-z_0-9]+)*', line):
            if n not in have: bad.append('   %s: %s' % (line.split(':', 2)[0] + ':' + line.split(':', 2)[1], n))
    return bad
def conflict_markers():                                                       # 17/12 lane B: a merge committed with <<<<<<< / >>>>>>> lines
    import subprocess
    return subprocess.run(['git', 'grep', '-nIE', r'^(<<<<<<<|>>>>>>>) ', '--', '.', ':!*.md'], cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace').stdout.splitlines()
RETIRED_TREES = {'vendor/_retired/bsp_src_20261218': 'aee060be1f28b38c75e35baf22c38ab6b275d210'}   # 18/12 one tree: retired copies are frozen; their git tree hash is pinned here
def retired_changed():
    import subprocess
    return [d for d, h in RETIRED_TREES.items() if subprocess.run(['git', 'rev-parse', 'HEAD:' + d], cwd=ROOT, capture_output=True, text=True).stdout.strip() != h
            or subprocess.run(['git', 'status', '--porcelain', '--', d], cwd=ROOT, capture_output=True, text=True).stdout.strip()]
def main():
    what = sys.argv[1] if len(sys.argv) > 1 else 'write'
    if what == 'write':
        for p, text in [(EXE + '/' + n, t) for n, t in headers().items()] + [(X64_NAMES, x64_names())]:
            os.makedirs(os.path.dirname(p), exist_ok=True)
            if not os.path.exists(p) or open(p, encoding='utf-8').read() != text: open(p, 'w', encoding='utf-8', newline='\n').write(text); print('wrote', p)
        return
    if what == 'count':
        c = census(); write_limits(BASELINE, '# raw_baseline.tsv - raw addresses of the game per source file (exe_names.py count). Only goes down.\n', {p: (n,) for p, n in c.items()}); print('%d raw addresses in %d files' % (sum(c.values()), len(c)))
    if what == 'values':                                                     # per folder of own: address definitions, hex values
        for k, (a, h) in by_folder(value_census()).items(): print('%-16s names %4d  hex %5d' % (k, a, h))
        return
    if what == 'list':                                                       # list PATH-PART: the lines that count
        for p in sorted(value_census()):
            if sys.argv[2] in p:
                ls = []; values(ROOT + '/' + p, ls); print('%s: %d %d' % ((p,) + values(ROOT + '/' + p))); print(''.join('   %s\n' % l for l in ls), end='')
        return
    if what == 'count':
        c = value_census(); write_limits(VALUES, '# value_baseline.tsv - per file of src/x64/clean/own: address definitions outside exe.tsv, hex numbers that are no flag, address or\n'
            '# struct layout (exe_names.py count; own/CONVENTIONS.md). Only goes down.\n', c)
        print('values: %d address definitions, %d hex numbers in %d files' % (sum(a for a, h in c.values()), sum(h for a, h in c.values()), len(c))); generated_check(True); return
    if what == 'generated':
        for d, n in sorted(generated().items()): print('%7d  %s' % (n, d))
        return
    if what == 'check':
        bad = [p for p, t in [(EXE + '/' + n, t) for n, t in headers().items()] + [(X64_NAMES, x64_names())] if not os.path.exists(p) or open(p, encoding='utf-8').read() != t]
        if bad: sys.exit('exe_names: %s older than exe.tsv: python -B tools/build/exe_names.py' % ', '.join(bad))
        rc = retired_changed()
        if rc: sys.exit('exe_names: retired source tree changed (frozen, edit src/game): ' + ', '.join(rc))
        cm = conflict_markers()
        if cm: sys.exit('exe_names: merge conflict markers in tracked files:\n' + '\n'.join('   ' + l[:160] for l in cm[:20]))
        st = stale_names()
        if st: sys.exit('exe_names: names that exe.tsv no longer has (renamed or removed: change these users too):\n' + '\n'.join(st[:30]))
        allowed = {}
        if os.path.exists(BASELINE):
            for line in open(BASELINE):
                if line.strip() and not line.startswith('#'): n, p = line.rstrip('\n').split('\t'); allowed[p] = int(n)
        ratchet()
        c = census(); more = [(p, n, allowed.get(p, 0)) for p, n in sorted(c.items()) if n > allowed.get(p, 0)]
        fewer = [p for p, n in allowed.items() if c.get(p, 0) < n]
        if fewer: print('exe_names: fewer raw addresses than the baseline in %d files: run "python -B tools/build/exe_names.py count" to keep it so' % len(fewer))
        bad = ''                                                             # one kind of fault must not hide the other: both are told, then it fails
        if more: bad = 'exe_names: new raw addresses of the game (name them in src/game/exe/exe.tsv):\n' + '\n'.join('   %s: %d, allowed %d' % m for m in more)
        else: print('exe_names: %d raw addresses in %d files, none new' % (sum(c.values()), len(c)))
        allowed = {}
        if os.path.exists(VALUES):
            for line in open(VALUES):
                if line.strip() and not line.startswith('#'): a, h, p = line.rstrip('\n').split('\t'); allowed[p] = (int(a), int(h))
        v = value_census(); worse = [(p, n, allowed.get(p, (0, 0))) for p, n in sorted(v.items()) if n[0] > allowed.get(p, (0, 0))[0] or n[1] > allowed.get(p, (0, 0))[1]]
        if worse: bad += '\n' * bool(bad) + 'exe_names: new address definitions or hex numbers in own (see own/CONVENTIONS.md; exe_names.py list PATH):\n' + '\n'.join('   %s: %s, allowed %s' % w for w in worse)
        if bad: sys.exit(bad)
        print('exe_names: own has %d address definitions and %d hex numbers outside exe.tsv, none new' % (sum(a for a, h in v.values()), sum(h for a, h in v.values()))); generated_check(); return
    sys.exit(__doc__ if False else 'use: exe_names.py [check|count]')
if __name__ == '__main__': main()
