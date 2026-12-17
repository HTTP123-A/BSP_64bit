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
def _block(blocked, va, why):                                     # a set_fn/wrap_fn after install outranks a plain HOOKS.tsv line (B10.51: autostart set_fn(0x535EE0))
    if va not in blocked or (blocked[va] == 'HOOKS.tsv' and '/linux/' not in why): blocked[va] = why   # clean/linux: Linux-only build, the game never runs it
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
    for top in ('clean', 'boot', 'runtime', 'd3d9', 'eh', 'imports', 'patches', 'test'):   # test: autostart set_fn(0x535EE0) in the gate's runs (B10.51 K3_BYPASS)
        for dp, _, fs in os.walk(tree + '/' + top):
            d = dp.replace('\\', '/')
            for fn in fs:
                p = d + '/' + fn
                if not fn.endswith(('.cpp', '.h', '.inc', '.hpp')) or any(g in p for g in GENERIC) or fn.startswith('k3_direct'): continue
                t = open(p, encoding='latin1').read()
                if 'wrap_fn(' not in t and not re.search(r'(?<![\w.])set_fn\(', t): continue
                if top == 'test':                                 # test/: only the literal set_fn(0x..)/wrap_fn(0x..) (autostart gcall()s other addresses)
                    for x in re.findall(r'(?<![\w.])(?:set_fn|wrap_fn)\(\s*0x0*([0-9A-Fa-f]{5,8})', t): _block(blocked, int(x, 16), 'set_fn/wrap_fn in ' + p[len(tree) + 1:])
                    continue
                for x in hexw.findall(t):
                    v = int(x, 16)
                    if 0x400000 <= v < 0x1270000: _block(blocked, v, 'set_fn/wrap_fn in ' + p[len(tree) + 1:])
    ex = W + '/k3/exclude.txt'
    if os.path.exists(ex):
        for l in open(ex):
            if l.strip(): blocked[int(l, 16)] = 'k3/exclude.txt (gate K3_BYPASS)'
    RT.clear()                                                    # REPLACE() rows of the runtime units (build.py rt: top-level .cpp of these folders): they are linked into
    for top in ('runtime', 'eh', 'imports', 'd3d9', 'patches', 'boot', 'clean'):   # the game but NOT into the register test, and REPLACE bodies come first (clean.h)
        for fn in sorted(os.listdir(tree + '/' + top)) if os.path.isdir(tree + '/' + top) else []:
            if fn.endswith('.cpp'):
                for m in re.finditer(r'^REPLACE\(0x0*([0-9A-Fa-f]+),\s*(\w+),', open(tree + '/' + top + '/' + fn, encoding='latin1').read(), re.M):
                    RT[int(m[1], 16)] = (m[2], top + '/' + fn)
    return rows, blocked
import json as _json
FEATURES = {k for k, v in _json.load(open(W + '/clean/modules.json')).items() if 'src' in v}   # switches of dll/features modules (rows made by hooks_to_table)
RT = {}                                                           # va -> (module, file) of a runtime REPLACE row (B10.51: draw_calls beat wrap/last46 at B21820..B24610)
WINNERS = {}                                                      # K3 batch 5: K3_WINNERS = k3/winners5.tsv (k5scan.py): va -> the switch whose row the register test saw set
if os.environ.get('K3_WINNERS'):
    for _l in open(os.environ['K3_WINNERS']):
        _p = _l.rstrip('\n').split('\t')
        if len(_p) >= 2: WINNERS[int(_p[0], 16)] = _p[1]
def why_not(va, module, rows, blocked):
    """None = va may be bound to the row text of `module`; else the reason"""
    if va in RT:                                                  # checked before the register test's winner: that test does not link the runtime units.
        if module == RT[va][0]: return None                       # rep_own order: clean.lib own rows first, then the runtime REPLACE rows, then rows made from
        if module == 'WRAP' or WINNERS.get(va) in FEATURES:          # dll/features hooks (modules.json "src") and wraps are not own rows -> the REPLACE row beats them
            return 'runtime REPLACE row %s (%s) wins over the hook/wrap, not in the register test; our text is %s' % (RT[va][0], RT[va][1], module)
    if WINNERS and va in WINNERS:                                 # the register test ran replace_install with the ini that flies: hooks, 2 rows, pins are in it
        if va in blocked and blocked[va] != 'HOOKS.tsv': return blocked[va]
        return None if module in (WINNERS[va], 'WRAP', 'OLD', 'TU') else 'the register test sets %s, our text is %s' % (WINNERS[va], module)
    if va in blocked: return blocked[va]
    on = [m for m, o in rows.get(va, []) if o]                    # replace_install: with ONE row on, that row is set (other rows off do not matter)
    if len(on) != 1: return '%d rows on for the address' % len(on)
    if on[0] != module: return 'the row on is %s, our text is %s' % (on[0], module)
    return None
