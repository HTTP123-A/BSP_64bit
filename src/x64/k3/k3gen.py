# k3gen.py - K3 batch 1 (step10_fast.md lane A, round 3): C++ -> C++ calls by address bound at build time instead of through the dispatcher.
#   python -B k3/k3gen.py [k3/batch1.tsv] [--skip k3/skip.txt]       (from the worktree root; edits clean/own in THIS worktree only)
# For every target A of the batch (one row on, ONE row text {0xA, "m", "n", GAME_X(F)} in clean/own, the game's function is a leaf, no HOOKS.tsv line):
#   - the row file gets, after the rows table that holds the row:  extern "C" void k3_A(x32::Cpu& c) { (GAME_X(F))(c); }
#     = the SAME adapter the row registers (same TU, same template instance), so the direct call runs exactly what the dispatcher runs when the row is on;
#   - every site  call<R>(0xA, ...) / callRegisters / callFloat / callFloatRegisters  becomes  callDirect<R, k3_A>(0xA, ...) (...Direct): same guest-stack
#     marshalling, call_check kept, only  x32::call(c, A) -> g_dir[A]  is replaced by the direct call k3_A(c);
#   - clean/own/shared/k3_direct.h: the extern "C" declarations + the *Direct templates; clean/own/shared/k3_direct.cpp (module k3_direct): the address
#     list and x32::k3_check(), which replace_install() calls after all rows/hooks are in: "K3_BYPASS <A>" in the log when the dispatcher would run
#     something else (switch off, other row, hook, wrap_fn), "K3: n direct, m bypass" once.
# --skip FILE: addresses (8 hex digits) left out (e.g. after a compile error).  Writes k3/k3gen.txt.
import collections, json, os, re, sys
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/'); C = W + '/clean'
B = next((a for a in sys.argv[1:] if a.endswith('.tsv')), W + '/k3/batch1.tsv')
skip = {l.strip().upper() for l in open(sys.argv[sys.argv.index('--skip') + 1])} if '--skip' in sys.argv else set()
rows = [l.rstrip('\n').split('\t') for l in open(B) if l.strip()]
rows = [r for r in rows if r[2] not in skip]
if '--header-only' in sys.argv:                  # only rewrite k3_direct.h/.cpp for the targets that have a thunk now (dropped ones stay dropped)
    _now = set(re.findall(r'^void k3_([0-9A-F]{8})\(', open(C + '/own/shared/k3_direct.h').read(), re.M)); rows = [r for r in rows if r[2] in _now]
sys.path.insert(0, W + '/k3'); import owners                      # refuse any target that something else owns at run time
_R, _B = owners.load(os.environ.get('K3_TREE', W))
sys.path.insert(0, C); import exe_rows; ROWN = exe_rows.names(C)        # row keys: 0x... or EXE_ROW(fn::name)
_mod = lambda rowf, a: re.search(r'\{\s*%s\s*,\s*"(\w+)"' % exe_rows.key_of(int(a, 16), ROWN), open(C + '/' + rowf, encoding='latin1').read())
_bad = {r[2]: owners.why_not(int(r[2], 16), r[4] if r[4] in ('WRAP', 'OLD', 'TU') else r[6] if len(r) > 7 else (_mod(r[5], r[2]) or [None, '?'])[1], _R, _B) for r in rows}   # batch 5: WRAP = a port.py wrap adapter (K3_WINNERS)   # batch 4: column 7 = the module of a row-macro row
_bad = {a: w for a, w in _bad.items() if w}
if _bad: sys.exit('k3gen: %d targets are owned by something else at run time, e.g. %s' % (len(_bad), list(_bad.items())[:5]))
EXE_FN = {f[2]: int(f[1], 16) for f in (l.rstrip('\n').split('\t') for l in open(os.path.dirname(W) + '/game/exe/exe.tsv', encoding='utf-8')) if f[0] == 'fn' and len(f) > 2}   # 16/12 names: game::exe::fn::X of tools/build/name_generated.py = the address of row X
INC = '#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)'
def read(p): return open(C + '/' + p, encoding='latin1', newline='').read()
def write(p, t): open(C + '/' + p, 'w', encoding='latin1', newline='').write(t)
def add_include(t):
    if INC in t: return t
    L = t.split('\n'); k = next((i for i, l in enumerate(L) if l.startswith('#include') or l.startswith('#pragma once')), 0)
    L.insert(k + 1, INC); return '\n'.join(L)
form = {'call': 'callVia', 'callRegisters': 'callRegistersVia', 'callFloat': 'callFloatVia', 'callFloatRegisters': 'callFloatRegistersVia'}
targets = {}; sites = collections.defaultdict(list)
for r in rows: f, line, a, F, mac, rowf = r[:6]; targets[a] = (F, mac, rowf, int(r[7]) if len(r) > 7 else None); sites[f].append((int(line), a))   # batch 4: column 8 = line of the table's "};"
HDR = '--header-only' in sys.argv
done_sites = 0; miss = []
# 1. sites (line numbers of the scan; rows inserted later only touch row files, which are edited after their sites)
for f, ss in ([] if HDR else sites.items()):
    L = read(f).split('\n')
    for n, a in ss:
        v = int(a, 16)
        names = ''.join('|' + re.escape('game::exe::fn::' + n) + r'(?![\w:])' for n, x in EXE_FN.items() if x == v)   # the target written by name
        pat = re.compile(r'(?<![\w.>])(call|callRegisters|callFloat|callFloatRegisters)\s*(<[^;()]*>)?\s*\(\s*(0x0*%X(?=u?\b)|0x0*%x(?=u?\b)%s)(u?)' % (v, v, names))
        def sub(m):
            name, ta = m[1], m[2]
            if name in ('callFloat', 'callFloatRegisters'): return '%s(k3_%s, %s%s' % (form[name], a, m[3], m[4])
            r = ta[1:-1].strip() if ta else 'u32'
            return '%s<%s>(k3_%s, %s%s' % (form[name], r, a, m[3], m[4])
        new, k = pat.subn(sub, L[n - 1], count=1) if n <= len(L) else ('', 0)
        if k: L[n - 1] = new; done_sites += 1; continue
        # the line moved (the batch was scanned on an older tree; tools/build/gen.py applies it later): the nearest not yet direct site of A in the file
        for i in sorted(range(len(L)), key=lambda i: abs(i - (n - 1))):
            new, k = pat.subn(sub, L[i], count=1)
            if k: L[i] = new; done_sites += 1; break
        else: miss.append((f, n, a))
    write(f, add_include('\n'.join(L)))
# 2. thunks after the rows table of each row
byfile = collections.defaultdict(list)
for a, (F, mac, rowf, _) in targets.items():
    if mac not in ('WRAP', 'OLD', 'TU'): byfile[rowf].append(a)           # OLD: the thunk of an earlier batch                     # batch 5 WRAP: port.py writes the thunk into the wrap file (clean/own/shared/k3_wrap.tsv)
row_re = lambda a: re.compile(r'\{\s*%s\s*,' % exe_rows.key_of(int(a, 16), ROWN))
for rowf, aa in ([] if HDR else byfile.items()):
    L = read(rowf).split('\n'); ins = collections.defaultdict(list)
    for a in aa:
        if 'void k3_%s(x32::Cpu& c) {' % a in '\n'.join(L): continue      # thunk from an earlier batch
        if targets[a][3] and targets[a][3] <= len(L) and re.match(r'\s*\};', L[targets[a][3] - 1]): j = targets[a][3] - 1     # row-macro row (k3rows.py): the table end is given
        elif targets[a][3]:                                                # lines moved since the scan: the table end after the row macro that names A
            key = r'\b0x0*(?:%s|%s)u?\b' % (a.lstrip('0'), a.lstrip('0').lower()) + ''.join(r'|\bfn::%s(?![\w:])' % re.escape(n) for n, x in EXE_FN.items() if x == int(a, 16))
            i = next(i for i in range(len(L) - 1, -1, -1) if re.search(key, L[i]))    # from the end: the row tables close the file, call sites come before
            j = next(j for j in range(i, len(L)) if re.match(r'\s*\};', L[j]))
        else:
            i = next(i for i, l in enumerate(L) if row_re(a).search(l))
            j = next(j for j in range(i, len(L)) if re.match(r'\s*\};', L[j]))
        F, mac, _, _ = targets[a]; mac = '' if mac == 'EXPR' else mac; ins[j].append('extern "C" const x32::Fn k3a_%s = %s(%s); extern "C" void k3_%s(x32::Cpu& c) { k3a_%s(c); }   // K3 direct target' % (a, mac, F, a, a))
    for j in sorted(ins, reverse=True): L[j + 1:j + 1] = sorted(ins[j])
    write(rowf, add_include('\n'.join(L)))
# 2b. batch 6 TU: the thunk at the end of the module's own file (the adapter is a template instance named there)
tu = collections.defaultdict(list)
for a, (F, mac, rowf, _) in targets.items():
    if mac == 'TU' and not HDR: tu[rowf].append(a)
for rowf, aa in tu.items():
    t = read(rowf); nl = '\r\n' if '\r\n' in t else '\n'
    add = [x for x in ('extern "C" const x32::Fn k3a_%s = %s; extern "C" void k3_%s(x32::Cpu& c) { k3a_%s(c); }   // K3 direct target (batch 6: adapter of this module)' % (a, targets[a][0], a, a) for a in sorted(aa)) if x.split(' = ')[0] not in t]
    if add: write(rowf, add_include(t.rstrip(nl) + nl + nl.join(add) + nl))
# 3. header + module
old = set(re.findall(r'^void k3_([0-9A-F]{8})\(', open(C + '/own/shared/k3_direct.h').read(), re.M)) if os.path.exists(C + '/own/shared/k3_direct.h') else set()
T = sorted(set(targets) | old)                  # batches add up: earlier batches stay declared and checked
h = ['// k3_direct.h - generated by k3/k3gen.py: K3 batch 1. C++ -> C++ calls by address that are bound at build time (no dispatcher lookup).',
     '// k3_A = the adapter of the ONE row of address A (defined beside that row); callDirect<R, k3_A>(A, self, {args}) = call<R>(A, self, {args}) without g_dir.',
     '// x32::k3_check() (k3_direct.cpp) logs K3_BYPASS A when the dispatcher would run something else at A (switch off, hook, wrap).',
     '#pragma once', '#include "game.h"', '#include "own/exe/addresses.h"   // batch 4 adapters name game addresses (::game::exe::fn::...)', 'namespace x32 { extern bool k3_counting; void k3_count(u32 va); using K3Hook = void (*)(Fn direct, u32 va, Cpu& c); inline K3Hook k3_hook = nullptr; }   // k3_hook: null unless boot\\count_calls.txt or boot\\capture_calls.txt is on (k3_direct.cpp k3_hooked)', 'extern "C" {'] + ['void k3_%s(x32::Cpu& c); extern const x32::Fn k3a_%s;' % (a, a) for a in T] + ['}', 'namespace game {',
     '// one body per result type R, shared by every target (as callRegisters): the target comes in as a constant argument; no template per target',
     '// (first version callDirect<R, k3_A> made one copy of the marshalling per target and TU: +0.7 MB, see k2_status 16.12).',
     'template <class R = u32> R callRegistersVia(x32::Fn direct, u32 function, Word self, Word second, std::initializer_list<Word> arguments = {}) {',
     '    if (x32::call_check) [[unlikely]] x32::call_check(function, self, static_cast<int>(arguments.size()));',
     '    Cpu& c = cpu();', '    const u32 stack = c.esp;', '    c.esp -= 4 + 4 * static_cast<u32>(arguments.size());', '    x32::m32(c.esp) = 0xC0DE;',
     '    u32 at = c.esp;', '    for (const Word& argument : arguments) x32::m32(at += 4) = argument.value;', '    c.ecx = self;', '    c.edx = second;',
     '    if (x32::k3_hook) [[unlikely]] x32::k3_hook(direct, function, c);   // count_calls / capture_calls on: the same counter and the same record as the thunk at the dispatcher',
     '#ifdef K3_VIA_DISPATCHER                                             // Linux tests: through the dispatcher so their stubs catch the call', '    else x32::call(c, function);', '#else', '    else direct(c);                                                  // was x32::call(c, function): no g_dir lookup', '#endif', '    c.esp = stack;', '    return resultOf<R>(c.eax);', '}',
     'inline float callFloatRegistersVia(x32::Fn direct, u32 function, Word self, Word second, std::initializer_list<Word> arguments = {}) {',
     '    Cpu& c = cpu();', '    callRegistersVia<u32>(direct, function, self, second, arguments);', '    const double result = c.st[c.top & 7];', '    c.top = (c.top + 1) & 7;', '    return static_cast<float>(result);', '}',
     'template <class R = u32> R callVia(x32::Fn direct, u32 function, Word self, std::initializer_list<Word> arguments = {}) { return callRegistersVia<R>(direct, function, self, 0, arguments); }',
     'inline float callFloatVia(x32::Fn direct, u32 function, Word self, std::initializer_list<Word> arguments = {}) { return callFloatRegistersVia(direct, function, self, 0, arguments); }',
     '}  // namespace game', '']
open(C + '/own/shared/k3_direct.h', 'w', newline='\n').write('\n'.join(h))
_K3N = collections.defaultdict(list)
for _n, _v in ROWN.items(): _K3N[_v].append(_n)
def k3_key(a):                                  # 17/12: the game's name of the address (exe.tsv via own/exe/addresses.h), the number only if it has none
    n = sorted(_K3N.get(int(a, 16), []), key=lambda s: (not s.startswith('fn::'), s))
    return 'EXE_ROW(%s)' % n[0] if n else '0x%su' % a
cpp = ['// k3_direct.cpp - generated by k3/k3gen.py: the addresses of the K3 targets (by their exe.tsv names) and the check after replace_install().',
       '#include "k3_direct.h"', 'namespace x32 {',
       '// 17.12 fault sim: direct C++ -> C++ calls skip the thunk count_calls / capture_calls put at the exe entry; callRegistersVia calls k3_hook instead',
       '// (one predictable branch on a null pointer while both are off). k3_hooked counts (count_calls) and lets capture_calls record the call (it runs it then).',
       'bool (*k3_capture)(Fn direct, u32 va, Cpu& c) = nullptr;',
       'void k3_hooked(Fn direct, u32 va, Cpu& c) { if (k3_counting) k3_count(va); if (!k3_capture || !k3_capture(direct, va, c)) direct(c); }',
       'struct K3Target { u32 va; const Fn* adapter; };', 'static const K3Target k3_list[] = {'] + ['    {%s, &k3a_%s},' % (k3_key(a), a) for a in T] + ['};',
       'void k3_check() {',
       '    u32 bypass = 0;',
       '    for (const K3Target& t : k3_list)                                  // the dispatcher must run exactly the adapter our direct calls run',
       '        if (find(t.va) != *t.adapter) { ++bypass; glog("K3_BYPASS %08X: the dispatcher runs another function there (other row, switch off, hook or wrap) than the direct calls", t.va); }',
       '    glog("K3: %u C++ -> C++ targets called directly, %u bypass the dispatcher\'s choice", (u32)(sizeof k3_list / sizeof k3_list[0]), bypass);',
       '}', '}  // namespace x32', '']
open(C + '/own/shared/k3_direct.cpp', 'w', newline='\n').write('\n'.join(cpp))
M = json.load(open(C + '/modules.json'))
if 'k3_direct' not in M:
    t = open(C + '/modules.json', encoding='utf-8').read()
    t = t.replace(' "ship_wake": {"own": "fx/ship_wake.cpp", "tables": [], "inc": []},', ' "ship_wake": {"own": "fx/ship_wake.cpp", "tables": [], "inc": []},\n "k3_direct": {"own": "shared/k3_direct.cpp", "tables": [], "inc": []},', 1)
    open(C + '/modules.json', 'w', encoding='utf-8', newline='').write(t)
    assert 'k3_direct' in json.load(open(C + '/modules.json'))
rep = ['K3 batch 1 from %s: %d targets, %d sites edited in %d files, %d sites not found, thunks in %d row files' % (os.path.basename(B), len(T), done_sites, len(sites), len(miss), len(byfile))]
rep += ['  not found: %s:%d %s' % m for m in miss[:50]]
open(W + '/k3/k3gen.txt', 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep))
