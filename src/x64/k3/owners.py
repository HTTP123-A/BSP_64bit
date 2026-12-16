# owners.py - who owns an address at run time, from the same sources the runtime uses. Used by k3scan.py (selection) and k3gen.py (refuses a target).
# A K3 target A is allowed only if, at run time, g_dir[A] is surely the adapter of the ONE row text we bind to:
#   rows   : the register test of the replace.ini (autotrain_x/clean/obj/t/reg/out_rows.txt = what replace_install sees: clean rows, own rows, the rows that
#            hooks_to_table() makes from dll/features Install() hooks, ADDR:module pins): exactly ONE row ON for A, and its switch is the
#            module written in our row text  (G30: 6 addresses had 2 rows, the one on was vdclass/collide/gunbot/coord, we had bound the lanec_* text that is off)
#   marks  : boot/hooks.cpp ON(0x..) -> set_fn(.., "mark") before replace_install, the row's set_fn is refused (G30: 005884A0, 0073CB10)
#   hooks  : patches/HOOKS.tsv (the hook list the register test is run with)
#   set_fn / wrap_fn by constant address anywhere else in our C++ (ship_wake etc.; not the generic counters count_calls/time_calls, not rows/replace.cpp)
#   exclude: k3/exclude.txt (addresses a gate logged as K3_BYPASS)
import os, re, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/'); SUB = os.path.dirname(W)
ROWS = os.environ.get('K3_ROWS', SUB + '/autotrain_x/clean/obj/t/reg/out_rows.txt')   # the register test's rows of the replace.ini that flies
GENERIC = ('/clean/replace.cpp', '/clean/count_calls.cpp', '/clean/time_calls.cpp', '/runtime/rt.cpp', '/clean/tests/')
def load(tree):
    """tree = the C++ tree that is linked (gen_src/dll present). Returns (rows {va: [(switch, on)]}, blocked {va: reason})"""
    rows = collections.defaultdict(list)
    for l in open(ROWS):
        p = l.rstrip('\n').split('\t')
        if len(p) == 4: rows[int(p[0], 16)].append((p[1], p[3] == '1'))
    blocked = {}
    for m in re.finditer(r'\bON\(0x([0-9A-Fa-f]+)', open(tree + '/boot/hooks.cpp', encoding='latin1').read()): blocked[int(m[1], 16)] = 'boot/hooks.cpp mark'
    for l in open(tree + '/patches/HOOKS.tsv', encoding='latin1'):
        p = l.split('\t')
        if len(p) > 2 and re.fullmatch(r'[0-9A-Fa-f]{8}', p[2]): blocked.setdefault(int(p[2], 16), 'HOOKS.tsv')
    hexw = re.compile(r'0x0*([0-9A-Fa-f]{5,8})u?\b')
    for top in ('clean', 'boot', 'runtime', 'd3d9', 'eh', 'imports', 'patches'):
        for dp, _, fs in os.walk(tree + '/' + top):
            d = dp.replace('\\', '/')
            for fn in fs:
                p = d + '/' + fn
                if not fn.endswith(('.cpp', '.h', '.inc', '.hpp')) or any(g in p for g in GENERIC) or fn.startswith('k3_direct'): continue
                t = open(p, encoding='latin1').read()
                if 'wrap_fn(' not in t and not re.search(r'(?<![\w.])set_fn\(', t): continue
                for x in hexw.findall(t):
                    v = int(x, 16)
                    if 0x400000 <= v < 0x1270000: blocked.setdefault(v, 'set_fn/wrap_fn in ' + p[len(tree) + 1:])
    ex = W + '/k3/exclude.txt'
    if os.path.exists(ex):
        for l in open(ex):
            if l.strip(): blocked[int(l, 16)] = 'k3/exclude.txt (gate K3_BYPASS)'
    return rows, blocked
def why_not(va, module, rows, blocked):
    """None = va may be bound to the row text of `module`; else the reason"""
    if va in blocked: return blocked[va]
    on = [m for m, o in rows.get(va, []) if o]                    # replace_install: with ONE row on, that row is set (other rows off do not matter)
    if len(on) != 1: return '%d rows on for the address' % len(on)
    if on[0] != module: return 'the row on is %s, our text is %s' % (on[0], module)
    return None
