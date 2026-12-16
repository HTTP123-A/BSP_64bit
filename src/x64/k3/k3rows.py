# k3rows.py - K3 batch 4 (lane A): rows written with a file macro instead of {0xA, "module", "name", GAME_X(F)}.
#   import k3rows; R = k3rows.load(C)      C = the clean folder; R = {va: [(tu_file, module, adapter_expr, insert_line)]}
#   python -B k3/k3rows.py [TREE]          prints the counts per macro and per folder
# A row macro is a one-line  #define NAME(PARAMS) {KEY, MODULE, NAME, ADAPTER}  (ROW, MENU_ROW, MEMBER/REGISTERS/STDCALL/CDECL of shared/library_rows.h, ...).
# The define is looked up in the file of the row line, then in the headers it includes (one level), then in the .cpp that includes a .inc row file.
# The row line is expanded like the preprocessor would (#P, P, __VA_ARGS__), the key read by exe_rows, the module literal (or kModule = "..."),
# and the adapter is the 4th item: the k3 thunk  extern "C" const x32::Fn k3a_A = (ADAPTER);  goes after the "};" that closes the row table, in the
# translation unit that holds the table (for a .inc: the .cpp that includes it), so ADAPTER means there what it means in the table.
import os, re, sys, collections
DEF = re.compile(r'^\s*#\s*define\s+(\w+)\(([^)]*)\)\s*(\{.*\})\s*,?\s*(?://.*)?$')
INC = re.compile(r'^\s*#\s*include\s+"([^"]+)"')
def split_top(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '(<{[': depth += 1
        elif ch in ')>}]': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out
def call_args(line, start):
    """the text inside the parentheses that open at line[start] (balanced), or None"""
    depth = 0
    for i in range(start, len(line)):
        if line[i] == '(': depth += 1
        elif line[i] == ')':
            depth -= 1
            if depth == 0: return line[start + 1:i]
    return None
def expand(params, body, args):
    ps = [p.strip() for p in params.split(',') if p.strip()]
    va = '...' in ps
    named = [p for p in ps if p != '...']
    if len(args) < len(named) or (not va and len(args) != len(named)): return None
    sub = dict(zip(named, args[:len(named)]))
    if va: sub['__VA_ARGS__'] = ', '.join(args[len(named):])
    body = re.sub(r'#\s*(\w+)', lambda m: '"%s"' % sub[m[1]] if m[1] in sub else m[0], body)
    return re.sub(r'\b(\w+)\b', lambda m: sub.get(m[1], m[1]), body)
def load(C):
    sys.path.insert(0, C); import exe_rows
    A = exe_rows.names(C); own = C + '/own'
    texts = {}
    for dp, _, fs in os.walk(own):
        for fn in fs:
            if fn.endswith(('.cpp', '.h', '.inc')): texts[(dp + '/' + fn).replace('\\', '/')] = open(dp + '/' + fn, encoding='latin1').read().split('\n')
    defs = {p: {m[1]: (m[2], m[3]) for m in (DEF.match(l) for l in L) if m} for p, L in texts.items()}
    incl = {p: [os.path.normpath(os.path.join(os.path.dirname(p), m[1])).replace('\\', '/') for m in (INC.match(l) for l in L) if m] for p, L in texts.items()}
    includer = collections.defaultdict(list)
    for p, ii in incl.items():
        for q in ii: includer[q].append(p)
    kmod = lambda p: next((m[1] for q in [p] + incl.get(p, []) for l in texts.get(q, []) for m in [re.search(r'\bkModule\b\s*(?:\[\])?\s*=\s*"(\w+)"', l)] if m), None)
    out = collections.defaultdict(list); bad = collections.Counter()
    for p, L in texts.items():
        if p.endswith('.h'): continue
        tus = [p] if not p.endswith('.inc') else includer.get(p, [])
        scope = [p] + incl.get(p, []) + [q for t in tus for q in [t] + incl.get(t, [])]
        names = {}
        for q in reversed(scope): names.update(defs.get(q, {}))
        if not names: continue
        call = re.compile(r'^\s*(%s)\s*\(' % '|'.join(sorted(map(re.escape, names), key=len, reverse=True)))
        for i, l in enumerate(L):
            m = call.match(l)
            if not m or l.lstrip().startswith('#'): continue
            a = call_args(l, m.end() - 1)
            if a is None: bad['multi-line'] += 1; continue
            e = expand(*names[m[1]], split_top(a))
            if not e: bad['arguments'] += 1; continue
            items = split_top(e.strip()[1:-1])
            if len(items) != 4: bad['not 4 items'] += 1; continue
            km = re.fullmatch(exe_rows.KEY, items[0].strip())
            if not km: bad['key'] += 1; continue
            try: va = exe_rows.value(km, A)
            except KeyError: bad['key name'] += 1; continue
            mod = items[1].strip()
            mod = mod[1:-1] if mod.startswith('"') else (kmod(p) or next((kmod(t) for t in tus if kmod(t)), None) if mod == 'kModule' else None)
            if not mod: bad['module (gui_rows.h X64_GUI_ROW and other non-Rep tables)'] += 1; continue
            for t in tus:
                T = texts[t]; k = i if t == p else next((j for j, x in enumerate(T) if INC.match(x) and x.split('"')[1].endswith(os.path.basename(p))), None)
                j = next((j for j in range(k, len(T)) if re.match(r'\s*\};', T[j])), None) if k is not None else None
                if j is None: bad['no table end'] += 1; continue
                if not T[j].startswith('};'): bad['table not at file scope (thunk would sit in a function)'] += 1; continue
                out[va].append((t[len(C) + 1:], mod, items[3].strip(), j + 1, m[1]))
    return out, bad
if __name__ == '__main__':
    W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')
    C = (sys.argv[1] if len(sys.argv) > 1 else W) .replace('\\', '/') + '/clean'
    R, bad = load(C)
    print('row-macro rows: %d addresses, %d rows; not read: %s' % (len(R), sum(map(len, R.values())), dict(bad)))
    print('by macro:', collections.Counter(r[4] for v in R.values() for r in v).most_common(20))
    print('by folder:', collections.Counter('/'.join(r[0].split('/')[:2]) for v in R.values() for r in v).most_common(20))
