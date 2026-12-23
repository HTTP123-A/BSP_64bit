# import_args.py - plan L1: the number of 32-bit stack words each import shim of boot.exe pops (from the IMP / IMPC / IMPO / IMPN lines of
# imports/, eh/, d3d9/, and the local macros that wrap them, e.g. EV/FX/XL in imp_fmod.cpp / imp_xlive.cpp). Writes import_args.inc for the
# Linux boot's survey mode (main_linux.cpp, G64_IMPORT_SURVEY=1): an import without a Linux shim then logs itself, pops its words and returns 0
# instead of stopping, so the order of the first calls can be listed. Run from src/x64:  python -B clean/linux/boot/import_args.py
# Check: every name of imports/IMPORTS.tsv is found (else listed), and no name is found twice with two counts.
import os, re, sys, glob
H = os.path.dirname(os.path.abspath(__file__)); X64 = os.path.normpath(os.path.join(H, '../../..'))
def args(s, i):                                      # s[i] == '(' -> (list of top-level args, index after ')')
    d, cur, out, q = 0, '', [], None
    for j in range(i, len(s)):
        ch = s[j]
        if q: cur += ch; q = None if ch == q and s[j - 1] != '\\' else q; continue
        if ch in '"\'': q = ch; cur += ch; continue
        if ch == '(':
            d += 1
            if d == 1: continue
        elif ch == ')':
            d -= 1
            if d == 0: out.append(cur.strip()); return out, j + 1
        elif ch == ',' and d == 1: out.append(cur.strip()); cur = ''; continue
        cur += ch
    return None, len(s)
BASE = {'IMP': lambda a: (a[0], a[1], a[2], 'std'), 'IMPC': lambda a: (a[0], a[1], '0', 'cdecl'),
        'IMPO': lambda a: (a[0], '#' + a[1], a[2], 'std'), 'IMPN': lambda a: (a[0], a[2].strip('"'), a[3], 'std')}
found = {}; problems = []
for f in sorted(glob.glob(os.path.join(X64, 'imports', '*.cpp')) + glob.glob(os.path.join(X64, 'eh', '*.cpp')) + glob.glob(os.path.join(X64, 'd3d9', '*.cpp'))):
    s = open(f, encoding='utf-8', errors='replace').read()
    s = re.sub(r'//[^\n]*', '', s)
    macros = {}                                      # local macro -> (params, base macro, its args written with the params)
    for m in re.finditer(r'#define\s+(\w+)\(([^)]*)\)[^\n]*?(?<!\w)(IMPN|IMPO|IMPC|IMP)\(', s):
        a, _ = args(s, m.end() - 1)
        if a: macros[m.group(1)] = ([p.strip() for p in m.group(2).split(',')], m.group(3), a)
    for m in re.finditer(r'#define\s+(\w+)\(([^)]*)\)\s+(\w+)\(', s):                    # a macro over a local macro (defined above it)
        if m.group(1) not in macros and m.group(3) in macros:
            a, _ = args(s, m.end() - 1)
            if a: macros[m.group(1)] = ([p.strip() for p in m.group(2).split(',')], m.group(3), a)
    for m in re.finditer(r'(?<![\w#])(IMPN|IMPO|IMPC|IMP|' + '|'.join(map(re.escape, macros)) + r')\(' if macros else r'(?<![\w#])(IMPN|IMPO|IMPC|IMP)\(', s):
        name = m.group(1); line = s.rfind('\n', 0, m.start());
        if s[line + 1:m.start()].lstrip().startswith('#define'): continue
        a, _ = args(s, m.end() - 1)
        if not a: continue
        if name in BASE:
            if name == 'IMP' and a[0] == 'dll': continue                              # the macro's own definition text
            try: dll, nm, n, cc = BASE[name](a)
            except IndexError: continue
        else:
            sub = a
            while name not in BASE:                                                   # a local macro, maybe over another one (CV -> FX -> IMPN)
                params, name, tmpl = macros[name]; env = dict(zip(params, sub)); sub = [env.get(t, t) for t in tmpl]
            try: dll, nm, n, cc = BASE[name](sub)
            except IndexError: continue
        if not re.fullmatch(r'\d+', n.strip()): problems.append('%s: %s!%s count %r not a number' % (os.path.basename(f), dll, nm, n)); continue
        k = (dll.lower(), nm.lower())
        if k in found and found[k][0] != int(n): problems.append('%s!%s: %s and %s words' % (dll, nm, found[k][0], n))
        found[k] = (int(n), cc)
want = [l.split('\t') for l in open(os.path.join(X64, 'imports', 'IMPORTS.tsv'), encoding='utf-8').read().splitlines()[1:] if l.strip()]
missing = [w[1].lower().replace('.dll', '') + '!' + w[2] for w in want if (w[1].lower().replace('.dll', ''), w[2].lower()) not in found]
with open(os.path.join(H, 'import_args.inc'), 'w', newline='\n') as o:
    o.write('// import_args.inc - written by import_args.py: "dll!name" (lower case, as rt.cpp keys it), stack words popped, cdecl\n')
    for (dll, nm), (n, cc) in sorted(found.items()): o.write('{"%s!%s", %d, %s},\n' % (dll, nm, n, 'true' if cc == 'cdecl' else 'false'))
print('import_args: %d shims with a word count, %d of %d imports of IMPORTS.tsv found' % (len(found), len(want) - len(missing), len(want)))
for p in problems: print('  PROBLEM', p)
for m in missing: print('  not found:', m)
sys.exit(1 if problems else 0)
