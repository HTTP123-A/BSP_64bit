# k3scan.py - K3 (step10_fast.md lane A, round 3): C++ -> C++ calls that still go through the address dispatcher. Read only.
#   python -B k3/k3scan.py [TREE]      TREE = the C++ tree that is linked (default ../gunbot_c, which holds the generated gen_src/wrap)
# Inputs: TREE/clean/{own,gen_src,wrap,x64}, the register rows of the B10.16 replace.ini (autotrain_x/clean/obj/t/reg/out_rows.txt, written by twicecheck),
#         TREE/patches/HOOKS.tsv, the lifted bodies (guest64/game_core/gen) for "leaf" (the game's function calls nobody).
# Site = one call by a constant address in our C++:
#   game.h  call<R>(0xA, ...) / callRegisters / callFloat / callFloatRegisters   -> x32::call(c, A) -> g_dir[A]
#   env     call(0xA, ...) / e.call(0xA, ...) in gen_src env headers              -> x32::asm_call / x32::call
#   slot    CALLF/CALLD/TAILF/TAILD(site, s_A | 0xA)  (lifter-form C++)            -> *slot / x32::call
# C++ -> C++ = the address has a C++ row ON with this replace.ini. Batch 1 (safest) = form game.h, exactly one row on, ONE row text GAME_*(F) in clean/own
#   (a thunk k3_<addr> is generated beside that row, where F is visible; the site calls it directly), F not a template, the game's function is a leaf (its lifted body has no CALL/TAIL), no HOOKS.tsv line, no wrap_fn.
# Output: k3/k3scan.txt (counts per module), k3/batch1.tsv (file, line, address, F, macro, row file).
import collections, glob, os, re, sys
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/'); SUB = os.path.dirname(W)
NOLEAF = '--batch2' in sys.argv or '--batch4' in sys.argv; B4 = '--batch4' in sys.argv; sys.argv = [a for a in sys.argv if a not in ('--batch2', '--batch4')]
# --batch4: ALSO rows written with a file macro (k3rows.py: ROW, MENU_ROW, MEMBER of library_rows.h ...), only where the row's file lies under a folder of
#   K3_ROW_DIRS (comma list below clean/, e.g. own/scene,own/menu: the owners of those files agreed); output batch4.tsv with 2 more columns (module, insert line)   # batch 2: the same rule without 'leaf'
TREE = (sys.argv[1] if len(sys.argv) > 1 else SUB + '/gunbot_c').replace('\\', '/'); C = TREE + '/clean'
LEAD = os.environ.get('K3_LEAD', SUB + '/guest64/game_core/gen')   # K3_LEAD / K3_ROWS (owners.py): the one-tree layout (src/x64) has neither beside it
sys.path.insert(0, W + '/k3'); import owners; OWN_ROWS, OWN_BLOCKED = owners.load(TREE); ROWS = owners.ROWS   # run-time ownership (owners.py)
on = collections.Counter(); anyrow = set()
for l in open(ROWS):
    p = l.rstrip('\n').split('\t')
    if len(p) == 4: anyrow.add(int(p[0], 16)); on[int(p[0], 16)] += p[3] == '1'
ON = {v for v, n in on.items() if n}
hooked = {int(l, 16) for l in open(W + '/k3/exclude.txt') if l.strip()} if os.path.exists(W + '/k3/exclude.txt') else set()   # + addresses a gate logged as K3_BYPASS (boot/hooks.cpp 'mark' etc.)
for l in open(TREE + '/patches/HOOKS.tsv'):
    p = l.split('\t')
    if len(p) > 2 and re.fullmatch(r'[0-9A-Fa-f]{8}', p[2]): hooked.add(int(p[2], 16))
# leaf: the lifted body calls nothing
fn_re = re.compile(r'^(?:static )?void f_([0-9A-F]{8})\(Cpu& c'); calls_re = re.compile(r'\b(CALLF|CALLD|CALLI|TAILF|TAILD|TAILI)\(|x32::call\(')
leaf = set()
for f in glob.glob(LEAD + '/g_*.cpp'):
    cur, has = None, False
    for line in open(f, encoding='latin1'):
        m = fn_re.match(line)
        if m:
            if cur is not None and not has: leaf.add(cur)
            cur, has = int(m[1], 16), bool(calls_re.search(line)); continue
        if cur is not None and calls_re.search(line): has = True
    if cur is not None and not has: leaf.add(cur)
# rows written in our C++: {0xA, "module", "name", GAME_X(F)}
sys.path.insert(0, W + '/clean'); import exe_rows; ROWN = exe_rows.names(C) if os.path.exists(C + '/own/exe/addresses.h') else {}        # row keys: 0x... or EXE_ROW(fn::name)
row_re = re.compile(r'\{\s*(' + exe_rows.KEY + r')\s*,\s*"(\w+)"\s*,\s*"[^"]*"\s*,\s*(GAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL))\(\s*([^()]+?)\s*\)\s*\}')
site_game = re.compile(r'(?<![\w.>])(call|callRegisters|callFloat|callFloatRegisters)\s*(<[^;()]*>)?\s*\(\s*0x0*([0-9A-Fa-f]{5,8})u?\b|(?<![\w.>])(call|callRegisters|callFloat|callFloatRegisters)\s*(<[^;()]*>)?\s*\(\s*game::exe::fn::([\w:]+)')
EXE_FN = {f[2]: int(f[1], 16) for f in (l.rstrip('\n').split('\t') for l in open(os.path.dirname(W) + '/game/exe/exe.tsv', encoding='utf-8')) if f[0] == 'fn' and len(f) > 2}   # 16/12 names: game::exe::fn::X of tools/build/name_generated.py = the address of row X
site_value = lambda m: int(m[3], 16) if m[3] else EXE_FN[m[6]]
site_env = re.compile(r'(?:\be\.|->|\.)call\s*\(\s*0x0*([0-9A-Fa-f]{5,8})u?\b|\bx32::(?:call|asm_call)\s*\(\s*[^,]*,\s*0x0*([0-9A-Fa-f]{5,8})u?\b')
site_slot = re.compile(r'\b(?:CALLF|CALLD|TAILF|TAILD)\(\s*0x[0-9A-Fa-f]+u?\s*,\s*(?:s_|0x0*)([0-9A-Fa-f]{6,8})u?\b')
rows_in = collections.defaultdict(list); sites = []
for top in ('own', 'gen_src', 'wrap', 'x64'):
    for dp, _, fs in os.walk(C + '/' + top):
        for fn in fs:
            if not fn.endswith(('.cpp', '.h', '.inc', '.hpp', '.inl')): continue
            p = (dp + '/' + fn).replace('\\', '/'); rel = p[len(C) + 1:]
            parts = rel.split('/'); mod = parts[1] if top == 'own' and len(parts) > 2 else parts[2] if top == 'gen_src' and len(parts) > 3 and parts[1] == 'modules' else '/'.join(parts[:2])
            for i, line in enumerate(open(p, encoding='latin1'), 1):
                s = line.lstrip()
                if s.startswith('//'): continue
                for m in row_re.finditer(line): rows_in[exe_rows.value(m, ROWN)].append((rel, m[5], m[6].strip(), m[4]))
                for m in site_game.finditer(line): sites.append((mod, rel, i, site_value(m), 'game.h'))
                for m in site_env.finditer(line): sites.append((mod, rel, i, int(m[1] or m[2], 16), 'env'))
                for m in site_slot.finditer(line): sites.append((mod, rel, i, int(m[1], 16), 'slot'))
cc = [s for s in sites if s[3] in ON]
per = collections.defaultdict(collections.Counter)
for mod, rel, i, v, k in cc: per[mod][k] += 1
batch, why_not = [], collections.Counter()
if B4:
    import k3rows; R4, _ = k3rows.load(C); R4N = {}
    for n_, v_ in sorted(ROWN.items()): R4N.setdefault(v_, n_)   # address -> first exe.tsv name (fn::...)
    R4_DIRS = [d.strip() for d in os.environ.get('K3_ROW_DIRS', '').split(',') if d.strip()]
    R4_SITES = [d.strip() for d in os.environ.get('K3_SITE_DIRS', 'own/generated_,own/lanec_').split(',') if d.strip()]
for mod, rel, i, v, k in cc:
    if k != 'game.h': why_not['not game.h form'] += 1; continue
    if on[v] != 1: why_not['two or more rows on'] += 1; continue
    r = rows_in.get(v, [])
    if not r and B4 and len(R4.get(v, [])) == 1 and any(R4[v][0][0].startswith(d) for d in R4_DIRS):
        t4, m4, e4, j4, _ = R4[v][0]
        e4 = re.sub(r'\b0x0*([0-9A-Fa-f]{5,8})u?\b', lambda m: ('::game::exe::' + R4N[int(m[1], 16)]) if int(m[1], 16) in R4N else m[0], e4)   # exe_names: no new raw game addresses
        if any(0x400000 <= int(x, 16) < 0x1270000 for x in re.findall(r'\b0x0*([0-9A-Fa-f]{5,8})u?\b', e4)): why_not['adapter names a game address with no exe.tsv name'] += 1; continue
        if v in hooked: why_not['HOOKS.tsv'] += 1; continue
        w = owners.why_not(v, m4, OWN_ROWS, OWN_BLOCKED)
        if w: why_not['owner: ' + re.sub(r' in .*|\d+ rows.*|the row on is .*', lambda m: m[0][:9], w)] += 1; continue
        if not rel.startswith(tuple(R4_SITES)): why_not['site outside K3_SITE_DIRS'] += 1; continue
        batch.append((rel, i, v, e4, 'EXPR', t4, m4, j4)); continue
    if not r: why_not['row not written as GAME_*(F)'] += 1; continue
    if len(r) != 1: why_not['more than one row text'] += 1; continue
    if not (rel.startswith('own/') and r[0][0].startswith('own/')): why_not['site or row not in clean/own'] += 1; continue
    if r[0][0].endswith('.h'): why_not['row in a header'] += 1; continue
    if v in hooked: why_not['HOOKS.tsv'] += 1; continue
    w = owners.why_not(v, r[0][3], OWN_ROWS, OWN_BLOCKED)
    if w: why_not['owner: ' + re.sub(r' in .*|\d+ rows.*|the row on is .*', lambda m: m[0][:9], w)] += 1; continue
    if v not in leaf and not NOLEAF: why_not['game function not a leaf'] += 1; continue
    if '<' in r[0][2] or 'Method<' in r[0][2]: why_not['template F'] += 1; continue
    batch.append((rel, i, v, r[0][2], r[0][1], r[0][0]))
if B4: batch = [b for b in batch if b[0].startswith(tuple(R4_SITES))]   # sites only in the lanes' own folders
rep = ['K3 scan of %s (rows on with the B10.16 replace.ini: %d addresses; rows any: %d; leaf game functions %d)' % (TREE, len(ON), len(anyrow), len(leaf)),
       'call sites by constant address in our C++: %d; into C++ that is ON (C++ -> C++ through the dispatcher): %d sites, %d distinct targets' % (len(sites), len(cc), len({s[3] for s in cc})),
       'by form: %s' % dict(collections.Counter(s[4] for s in cc)),
       'batch 1 (game.h form, one row on, one row text in clean/own, leaf, not hooked): %d sites, %d targets, %d files' % (len(batch), len({b[2] for b in batch}), len({b[0] for b in batch})),
       'not batch 1: %s' % dict(why_not.most_common()), '', 'per module (C++ -> C++ sites: total game.h env slot):']
for mod, c in sorted(per.items(), key=lambda x: -sum(x[1].values())): rep.append('  %-40s %6d %6d %6d %6d' % (mod, sum(c.values()), c['game.h'], c['env'], c['slot']))
open(W + '/k3/k3scan%s.txt' % ('_b4' if B4 else '_b2' if NOLEAF else ''), 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep[:6]))
open(W + '/k3/batch%d.tsv' % (4 if B4 else 2 if NOLEAF else 1), 'w').write(''.join('\t'.join(['%s', '%d', '%08X'] + ['%s'] * (len(b) - 3)) % b + '\n' for b in sorted(batch)))
