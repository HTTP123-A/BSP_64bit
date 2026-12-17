# k5scan.py - K3 batch 5 (lane A): the C++ -> C++ sites batches 1-4 left, bound to the function the dispatcher REALLY runs there.
#   python -B k3/k5scan.py TREE REGDIR        TREE = this src/x64; REGDIR = a register test of the built tree (k3/regtest5.py: out_rows.txt,
#                                             out_registered.txt, out_fn.txt, regtest.map, run with config/game/replace.ini)
# Batches 1-4 took only addresses with ONE row on whose text we can read. What is left:
#   HOOKS.tsv : a dll\features hook (hooks_to_table -> reg_site) is the row that runs; its adapter is X64_ABI(cc, ::entry) of a port.py wrap module
#   2 rows on / other owner : replace_install() picks one ("clean C++ twice: A used X | not used Y" in the log); the register test runs the same code
# The register test says, per address, which Fn the dispatcher holds (out_fn.txt); regtest.map names it:
#   x32::FnT<..>::adapt<cc,&entry> from a wrap object  -> WRAP target: port.py writes k3a_A = that same X64_ABI adapter into the wrap file
#                                                           (clean/own/shared/k3_wrap.tsv), the site calls k3_A directly
#   anything else whose row text (module = the winner's switch) we can read in clean/own -> ROW target as batches 1-4 (thunk beside that row)
# Output: k3/batch5.tsv (k3gen format; macro WRAP for wrap targets), clean/own/shared/k3_wrap.tsv (va, wrap module, cc, entry), k3/winners5.tsv
#         (va, winner switch, winner name; owners.py reads it through K3_WINNERS), k3/k5scan.txt (counts), k3/losers5.tsv (rows on that never run).
import collections, ctypes, os, re, sys
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')
TREE = sys.argv[1].replace('\\', '/'); REG = sys.argv[2].replace('\\', '/'); C = TREE + '/clean'
WRAPDIR = os.environ.get('K5_WRAP', REG + '/wrap')         # the staged tree's clean/wrap (port.py output) the register test was linked from
sys.path.insert(0, C); import exe_rows; ROWN = exe_rows.names(C)
sys.path.insert(0, W + '/k3'); import k3rows
# 1. register test: rows, winners, Fn pointers
rows = collections.defaultdict(list)
for l in open(REG + '/out_rows.txt'):
    p = l.rstrip('\n').split('\t')
    if len(p) == 4: rows[int(p[0], 16)].append((p[1], p[2], p[3] == '1'))
fnp = {}
for l in open(REG + '/out_fn.txt'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 3: fnp[int(p[0], 16)] = (int(p[1], 16), p[2])
# the winner's switch: the row on whose name is the one set_fn got (replace_install: s == 2 once)
winner = {}
for va, (f, who) in fnp.items():
    m = [r for r in rows.get(va, []) if r[2] and r[1] == who]
    if len({r[0] for r in m}) == 1: winner[va] = (m[0][0], who)
# 2. regtest.map: address -> (decorated symbol, object)
sym = {}
in_pub = False
for l in open(REG + '/regtest.map', encoding='latin1'):
    if 'Publics by Value' in l: in_pub = True; continue
    if not in_pub: continue
    p = l.split()
    if len(p) >= 4 and re.fullmatch(r'[0-9a-f]{16}', p[2]): sym.setdefault(int(p[2], 16), (p[1], p[-1]))
und = ctypes.WinDLL('dbghelp.dll').UnDecorateSymbolName
def undec(s):
    b = ctypes.create_string_buffer(4000); und(s.encode("latin1"), b, 4000, 0x1000); return b.value.decode('latin1')
# 3. wrap modules: their X64_ABI entries
abi = collections.defaultdict(set)                       # entry (qualified, no leading ::) -> {(module, cc)}
for fn in os.listdir(WRAPDIR):
    if fn.endswith('.cpp'):
        for m in re.finditer(r'X64_ABI\((CC_\w+), ::([\w:]+)\)', open(WRAPDIR + '/' + fn, encoding='latin1').read()): abi[m[2]].add((fn[:-4], m[1]))
CCN = {'0': 'CC_CDECL', '1': 'CC_STDCALL', '2': 'CC_THISCALL', '3': 'CC_FASTCALL'}   # clean/entry.h enum Conv
def wrap_of(va):
    if va not in fnp or fnp[va][0] not in sym: return None, 'no symbol'
    d, obj = sym[fnp[va][0]]; u = undec(d)
    m = re.search(r'::adapt<(\w+),&([\w:]+)>$', u)
    if not m or 'FnT<' not in u: return None, 'not a wrap adapter'
    e = m[2].lstrip(':'); cands = {c for c in abi.get(e, set()) if c[1] == CCN.get(m[1])}
    if not cands: return None, 'entry in no wrap module'
    mod = obj.split(':')[-1].rsplit('.', 1)[0]
    pick = sorted(c for c in cands if c[0] == mod) or sorted(cands)
    return (pick[0][0], pick[0][1], e), None
# 3b. K5_TU=1 (batch 6): a winner that is a template adapter with a spelled-out name (x32::gui_entry<..>, lua64::api<..>, physport::Guest<N>, FnT::adapt
#     of a non-wrap entry) is bound in the module's own translation unit: k3a_A = &<that name> at the end of the module's file (own) or by port.py (wrap)
import json
MODS = json.load(open(C + '/modules.json')); TU = os.environ.get('K5_TU') in ('1', '2'); TU2 = os.environ.get('K5_TU') == '2'
def tu_of(va):
    if va not in fnp or fnp[va][0] not in sym: return None
    d, obj = sym[fnp[va][0]]; u = undec(d); mo = obj.split(':')[-1].rsplit('.', 1)[0]
    if TU2: u = re.sub(r"`anonymous namespace'::|\bA0x[0-9a-f]{8}::", '', u)   # MSVC spells an unnamed namespace either way        # batch 7: the thunk sits in the same TU, where an unnamed namespace's names are visible
    if mo not in MODS: return None
    if TU2 and u.startswith('x32::FnT<'):                            # batch 8: only the entry is written (decltype), the spelled type does not matter
        m = re.fullmatch(r'x32::FnT<.*?>::adapt<(\d),&([\w:]+(?:<[\w:,&<> ]+>)?) ?>', u)   # batch 9: nested template arguments (Pool<PoolBlock<16,64> >)
        return (mo, '&x32::FnT<decltype(&::%s)>::adapt<x32::%s, &::%s>' % (m[2], CCN[m[1]], m[2])) if m else None
    if '`' in u or 'anonymous' in u or '__ptr64' in u and 'FnT<' not in u: return None
    m = re.fullmatch(r'x32::FnT<.*>::adapt<(\d),&([\w:]+(?:<[\w:,&]+>)?) ?>', u)
    if m: return mo, '&x32::FnT<decltype(&::%s)>::adapt<x32::%s, &::%s>' % (m[2], CCN[m[1]], m[2])
    if re.fullmatch(r'(x32::gui_entry|lua64::api|ultra::physport::Guest)<[\w:&,]+>', u): return mo, '&::' + re.sub(r'^(x32::gui_entry<)(\d),', r'\1::x32::Conv(\2),', u)   # 17.12: the calling convention as Conv, not a bare number (MSVC takes 1 for an enum template argument, g++ does not)
    if TU2 and re.fullmatch(r'[\w:]+(<[\w:&,]+>)?', u) and not re.search(r'operator|<lambda', u): return mo, '&::' + u   # batch 7: any plain function name
    return None
# 4. sites: as k3scan (game.h form; batches 1-4 already rewrote theirs to call*Via)
EXE_FN = {f[2]: int(f[1], 16) for f in (l.rstrip('\n').split('\t') for l in open(os.path.dirname(W) + '/game/exe/exe.tsv', encoding='utf-8')) if f[0] == 'fn' and len(f) > 2}
site_game = re.compile(r'(?<![\w.>])(call|callRegisters|callFloat|callFloatRegisters)\s*(<[^;()]*>)?\s*\(\s*0x0*([0-9A-Fa-f]{5,8})u?\b|(?<![\w.>])(call|callRegisters|callFloat|callFloatRegisters)\s*(<[^;()]*>)?\s*\(\s*game::exe::fn::([\w:]+)')
row_re = re.compile(r'\{\s*(' + exe_rows.KEY + r')\s*,\s*"(\w+)"\s*,\s*"[^"]*"\s*,\s*(GAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL))\(\s*([^()]+?)\s*\)\s*\}')
rows_in = collections.defaultdict(list); sites = []
SITE_DIRS = tuple(d.strip() for d in os.environ.get('K3_SITE_DIRS', 'own/').split(',') if d.strip())
for dp, _, fs in os.walk(C + '/own'):
    for fn in fs:
        if not fn.endswith(('.cpp', '.h', '.inc', '.hpp', '.inl')): continue
        p = (dp + '/' + fn).replace('\\', '/'); rel = p[len(C) + 1:]
        for i, line in enumerate(open(p, encoding='latin1'), 1):
            if line.lstrip().startswith('//'): continue
            for m in row_re.finditer(line): rows_in[exe_rows.value(m, ROWN)].append((rel, m[5], m[6].strip(), m[4]))
            for m in site_game.finditer(line):
                v = int(m[3], 16) if m[3] else EXE_FN.get(m[6])
                if v is not None: sites.append((rel, i, v))
R4, _ = k3rows.load(C); R4N = {}
for n_, v_ in sorted(ROWN.items()): R4N.setdefault(v_, n_)
# 5. blocked at run time after replace_install (marks, set_fn/wrap_fn elsewhere, exclude.txt) - owners.py minus HOOKS.tsv / rows (the register test knows those)
os.environ['K3_ROWS'] = REG + '/out_rows.txt'; import owners
_, BLK = owners.load(TREE)
BLK = {v: w for v, w in BLK.items() if w != 'HOOKS.tsv'}
hooks = {int(l.split('\t')[2], 16) for l in open(TREE + '/patches/HOOKS.tsv') if re.match(r'done\t', l)}
batch, wraps, why = [], {}, collections.Counter(); kind = collections.Counter(); LEFT = []
OLD = {int(a, 16) for a in re.findall(r'^void k3_([0-9A-F]{8})\(', open(C + '/own/shared/k3_direct.h').read(), re.M)}
for rel, i, v in sites:
    if v not in fnp: (why.update(['no C++ on']), LEFT.append((rel, i, v, 'no C++ on'))); continue          # the dispatcher runs the translated original
    on = [r for r in rows.get(v, []) if r[2]]
    tag = 'HOOKS.tsv' if v in hooks else '2+ rows on' if len(on) > 1 else 'one row on'
    if v in BLK: (why.update(['blocked: ' + BLK[v].split(' in ')[0]]), LEFT.append((rel, i, v, 'blocked: ' + BLK[v].split(' in ')[0]))); continue
    if not rel.startswith(SITE_DIRS): (why.update(['site outside K3_SITE_DIRS']), LEFT.append((rel, i, v, 'site outside K3_SITE_DIRS'))); continue
    if v not in winner: (why.update(['winner switch unclear']), LEFT.append((rel, i, v, 'winner switch unclear'))); continue
    wmod = winner[v][0]
    if v in OLD:                                                    # a target of batches 1-4 (thunk and k3_check entry exist): only the site is new
        batch.append((rel, i, v, '-', 'OLD', 'old')); kind[tag + ' -> earlier thunk'] += 1; continue
    w, err = wrap_of(v)
    if w:
        wraps[v] = w; batch.append((rel, i, v, w[2], 'WRAP', 'wrap/' + w[0])); kind[tag + ' -> wrap'] += 1; continue
    r = [x for x in rows_in.get(v, []) if x[3] == wmod]
    if len(r) == 1 and not r[0][0].endswith('.h') and '<' not in r[0][2]:
        batch.append((rel, i, v, r[0][2], r[0][1], r[0][0])); kind[tag + ' -> row'] += 1; continue
    r4 = [x for x in R4.get(v, []) if x[1] == wmod]
    if len(r4) == 1:
        t4, m4, e4, j4, _ = r4[0]
        e4 = re.sub(r'\b0x0*([0-9A-Fa-f]{5,8})u?\b', lambda m: ('::game::exe::' + R4N[int(m[1], 16)]) if int(m[1], 16) in R4N else m[0], e4)
        if any(0x400000 <= int(x, 16) < 0x1270000 for x in re.findall(r'\b0x0*([0-9A-Fa-f]{5,8})u?\b', e4)):
            if not (TU2 and tu_of(v)): (why.update(['adapter names a game address with no exe.tsv name']), LEFT.append((rel, i, v, 'adapter names a game address with no exe.tsv name'))); continue
        else: batch.append((rel, i, v, e4, 'EXPR', t4, m4, j4)); kind[tag + ' -> row macro'] += 1; continue
    tu = tu_of(v) if TU else None
    if tu:
        mo, e = tu
        if 'own' in MODS[mo]: batch.append((rel, i, v, e, 'TU', 'own/' + MODS[mo]['own'])); kind[tag + ' -> module TU'] += 1; continue
        wraps[v] = (mo, 'EXPR', e); batch.append((rel, i, v, e, 'WRAP', 'wrap/' + mo)); kind[tag + ' -> wrap TU'] += 1; continue
    (why.update([tag + ': winner %s' % (err if err != 'not a wrap adapter' else 'row text not readable')]), LEFT.append((rel, i, v, tag + ': winner %s' % (err if err != 'not a wrap adapter' else 'row text not readable'))))
# losers: rows on that replace_install does not use (the winner is another row)
losers = [(v, r[0], r[1], winner[v][0]) for v in sorted(winner) for r in rows.get(v, []) if r[2] and r[0] != winner[v][0]]
open(W + '/k3/losers5.tsv', 'w').write(''.join('%08X\t%s\t%s\twinner %s\n' % x for x in losers))
open(W + '/k3/winners5.tsv', 'w').write(''.join('%08X\t%s\t%s\n' % (v, m, n) for v, (m, n) in sorted(winner.items())))
BNAME = os.environ.get('K5_BATCH', 'batch5')
if os.path.exists(C + '/own/shared/k3_wrap.tsv'):                 # earlier batches' wrap thunks stay
    for l in open(C + '/own/shared/k3_wrap.tsv'):
        if l.strip() and not l.startswith('#'): q = l.rstrip('\n').split('\t'); wraps.setdefault(int(q[0], 16), tuple(q[1:]))
open(W + '/k3/k5_left.tsv', 'w').write(''.join('%s\t%d\t%08X\t%s\n' % x for x in sorted(LEFT)))   # sites still through the dispatcher, with the reason
open(W + '/k3/%s.tsv' % BNAME, 'w').write(''.join('\t'.join(['%s', '%d', '%08X'] + ['%s'] * (len(b) - 3)) % b + '\n' for b in sorted(batch)))
open(C + '/own/shared/k3_wrap.tsv', 'w', newline='\n').write('# k3_wrap.tsv - generated by k3/k5scan.py (K3 batch 5): port.py writes k3a_<va> = X64_ABI(cc, ::entry) into wrap/<module>.cpp\n' +
    ''.join('%08X\t%s\t%s\t%s\n' % (v, *w) for v, w in sorted(wraps.items())))
rep = ['K3 batch 5 scan of %s with %s' % (TREE, REG), 'C++ sites still through the dispatcher (game.h form): %d' % len(sites),
       'batch 5: %d sites, %d targets (%d wrap targets)' % (len(batch), len({b[2] for b in batch}), len(wraps)), 'by kind: %s' % dict(kind.most_common()),
       'not batch 5: %s' % dict(why.most_common()), 'rows on that lose (losers5.tsv): %d' % len(losers)]
open(W + '/k3/k5scan%s.txt' % ('' if BNAME == 'batch5' else '_' + BNAME), 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep))
