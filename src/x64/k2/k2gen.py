# k2gen.py - K2 (BSP_Source docs/proposals/_done/step10_fast.md lane A, round 2): really delete the translated functions nobody calls.
#
#   python -B k2/k2gen.py [--strict-tables]          (run from the worktree root; reads only, writes only k2/gen and k2/*.txt)
#
# Dead set = step10/unreachable_lifted.txt  -  K1 hits (obj/k1_hits.txt, 475)  -  everything a kept function, a C++ text or a live table can reach:
#   kept   = every translated function NOT in the candidate list (reachable ones, the 24.5k with C++ that stay as fallback/core_fn, K1 hits,
#            the function holding a K1 hit that is no function start), the 30 landing owners, entry 00BFD2BD;
#   roots  = every 8-digit hex address named in our C++ text (clean/own incl. legacy/islands.cpp, clean/gen_src, clean/*.cpp|h|inc, runtime, eh, imports,
#            d3d9, patches, boot: covers the 4 islands, the 24 core_fn sites, call<>/GuestFn/enter by address, argcount tables);
#   tables = pointer blocks in the guest image (bsp_guest.exe of G17): every .data/.ultra2 block is live; an .rdata block (vtable + RTTI locator, pointer
#            table) is live once a kept body or our C++ names an address inside it; --strict-tables: every .rdata block is live.
#   closure over: s_XXXXXXXX slots and constant function addresses in the bodies, and blocks named by their data constants.
# Output: k2/gen = the lifted sources with the dead bodies cut out (files left empty are dropped -> fewer objects in game_core.lib),
#         k2/gen/g_k2dead.cpp = ONE shared stub x32::k2_dead_call + a one-line entry per deleted address (keeps f_XXXXXXXX for exe_table/s_ slots,
#         retired network rows leave the table entirely; a kept caller's call of one becomes retired_call, a STOP naming the site of retired_network_sites.tsv); k2/dead.txt (addr lines), k2/kept.txt (candidate kept + why), k2/k2gen.txt (counts).
import bisect, collections, ctypes, glob, os, re, struct, sys
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)            # idle
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')                   # worktree root
SUB = os.path.dirname(W)
E = lambda k, d: os.environ.get(k, d).replace('\\', '/')     # BSP_Source tools/build/core_c.py sets these (all inputs inside the repository)
LEAD_GEN = E('K2_LEAD_GEN', SUB + '/guest64/game_core/gen')                    # the lead's lift (14.12) = game_core.lib of B10.11 ...
G900 = E('K2_G900', SUB + '/autotrain_x/core/game_core/gen/g_900.cpp')         # ... with g_900 of autotrain_x/core (class 42 entries)
IMAGE = E('K2_IMAGE', SUB + '/autotrain/obj/trains/G17/freeze/bsp_guest.exe')
UNREACH = E('K2_UNREACH', 'C:/BSP/BSP_Source/docs/proposals/step10/unreachable_lifted.txt')
HITS = E('K2_HITS', SUB + '/autotrain/obj/k1_hits.txt')                       # copy: k2/k1_hits.txt
OUT = E('K2_OUT', W + '/k2/gen')
REP = E('K2_REPORT', W + '/k2')                                                # dead.txt, kept.txt, k2gen.txt
FIXED = os.environ.get('K2_DEAD')                                              # a dead list to apply as it is (the B10.16 decision, k2/dead.txt); the computed one is reported beside it
STRICT = '--strict-tables' in sys.argv
CPP_ROOT = os.environ.get('K2_CPP_ROOT', W).replace('\\', '/')   # B10.16: the tree whose C++ is linked (gunbot_c holds the generated gen_src/wrap)
CPP_DIRS = ['clean', 'runtime', 'eh', 'imports', 'd3d9', 'patches', 'boot']
CPP_SKIP = ('/clean/tests/', '/clean/changes/', '/.git/')
# 24.12 (train 2): a clean/gen_src in the SOURCE tree is a leftover of a port.py overlay run without port.lay() (port.py: generated, never in src/x64; the
# build lays and compiles its own in the staged tree). Its text is src/game's, which tools/checks/guest_off.py R7 judges (N1 6d second-lift rule). Read
# here it made the cut depend on a stray ignored folder: 17 cascade funclets 'named in C++' only through it, K2 STOP. B10.16 (K2_CPP_ROOT = gunbot_c,
# a tree whose gen_src IS the linked overlay) still reads it.
if os.path.normcase(os.path.abspath(CPP_ROOT)) == os.path.normcase(os.path.abspath(W)):
    CPP_SKIP += ('/clean/gen_src/',)
    if os.path.isdir(CPP_ROOT + '/clean/gen_src'): print('K2 note: %s/clean/gen_src is a stray port.py overlay (ignored, not linked): not read' % CPP_ROOT)

# ---- 1. the lifted bodies: (file, start line, end line) per f_/b_
fn_re = re.compile(r'^(static )?void ([fb])_([0-9A-F]{8})\(Cpu& c')
files = sorted(f.replace('\\', '/') for f in glob.glob(LEAD_GEN + '/g_*.cpp') if not f.endswith(('g_900.cpp', 'g_table.cpp'))) + [G900]
text, spans = {}, collections.defaultdict(list)      # va -> [(file, a, b, kind)]
for f in files:
    L = open(f, encoding='latin1', newline='').read().split('\n'); text[f] = L; i = 0
    while i < len(L):
        m = fn_re.match(L[i])
        if not m: i += 1; continue
        a = i
        if L[i].rstrip().endswith('}') and L[i].count('{') == L[i].count('}'): b = i
        else:
            b = i + 1
            while L[b] != '}': b += 1
        spans[int(m[3], 16)].append((f, a, b, m[2])); i = b + 1
F = {v for v, s in spans.items() if any(k == 'f' for *_, k in s)}
starts = sorted(F)
slot_re, k_re = re.compile(r'\bs_([0-9A-F]{8})\b'), re.compile(r'0x([0-9A-Fa-f]{6,8})u')
edges, dk, size = {}, {}, {}
for v, ss in spans.items():
    e, d, n = set(), set(), 0
    for f, a, b, _ in ss:
        for line in text[f][a:b + 1]:
            n += 1
            for x in slot_re.findall(line): e.add(int(x, 16))
            for x in k_re.findall(line):
                w = int(x, 16)
                if w in F and w != v: e.add(w)
                elif 0xCE2000 <= w < 0x1270000: d.add(w)
    edges[v], dk[v], size[v] = e, d, n
print('lifted bodies', len(F), 'in', len(files), 'files')

# ---- 2. pointer blocks of the guest image (as step10/reach_refine.py)
d = open(IMAGE, 'rb').read(); o = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, o + 6)[0]; so = o + 24 + struct.unpack_from('<H', d, o + 20)[0]
blocks = []
for i in range(n):
    s = d[so + 40 * i:so + 40 * i + 40]; name = s[:8].rstrip(b'\0').decode(); va = 0x400000 + struct.unpack_from('<I', s, 12)[0]; rs = struct.unpack_from('<I', s, 16)[0]; ra = struct.unpack_from('<I', s, 20)[0]
    if name not in ('.rdata', '.data', '.ultra2'): continue
    blob = d[ra:ra + rs]; k = 0
    while k + 4 <= len(blob):
        v = struct.unpack_from('<I', blob, k)[0]
        if 0x400000 <= v < 0x1270000:
            st = k; fns = []
            while k + 4 <= len(blob):
                v = struct.unpack_from('<I', blob, k)[0]
                if not (0x400000 <= v < 0x1270000): break
                if v in F: fns.append(v)
                k += 4
            if fns: blocks.append((va + st, va + k, fns, name))
        else: k += 4
bstart = [b[0] for b in blocks]
def blocks_hit(consts):
    out = set()
    for v in consts:
        j = bisect.bisect_right(bstart, v) - 1
        if j >= 0 and blocks[j][0] <= v < blocks[j][1] + 4: out.add(j)
    return out
in_table = {v for b in blocks for v in b[2]}

# ---- 3. C++ text: every 8-digit address our code names
cpp = set(); hexw = re.compile(r'(?:0x|_)([0-9A-Fa-f]{6,8})\b')
for top in CPP_DIRS:
    for dp, _, fs in os.walk(CPP_ROOT + '/' + top):
        p0 = dp.replace('\\', '/') + '/'
        if any(x in p0 for x in CPP_SKIP): continue
        for fn in fs:
            if fn.endswith(('.cpp', '.h', '.hpp', '.inc', '.inl', '.asm')):
                for x in hexw.findall(open(p0 + fn, encoding='latin1').read()):
                    w = int(x, 16)
                    if 0x400000 <= w < 0x1270000: cpp.add(w)

# ---- 4. candidate and closure
cand = {int(l.split()[0], 16) for l in open(UNREACH) if l.strip()}
hits = {int(l.split()[0], 16) for l in open(HITS) if l.strip()}
why = {}
for h in hits:
    if h in cand: why[h] = 'K1 hit'
    elif h not in F:                                   # K1 hit in the middle of a function: keep the function around it
        j = bisect.bisect_right(starts, h) - 1
        if j >= 0 and starts[j] in cand: why[starts[j]] = 'K1 hit inside %08X' % h
cand_f = cand & F
not_lifted = cand - F
landing = {int(a, 16): int(b, 16) for a, b in re.findall(r'^\{0x([0-9A-F]{8})u, 0x([0-9A-F]{8})u, \d\},', open(LEAD_GEN + '/g_table.cpp').read(), re.M)}
keep0 = (F - cand_f) | {v for v in why} | (set(landing.values()) & F) | ({0x00BFD2BD} & F)
for v in set(landing.values()) & cand_f: why.setdefault(v, 'landing owner')
for v in cpp & cand_f: why.setdefault(v, 'named in C++')
keep0 |= cpp & F
live, live_blocks, stack = set(), set(), [(v, why.get(v, 'kept')) for v in keep0]
def add_block(j, reason):
    if j in live_blocks: return
    live_blocks.add(j)
    for w in blocks[j][2]: stack.append((w, reason))
for j in blocks_hit(cpp): add_block(j, 'table %08X named in C++' % blocks[j][0])
for j, b in enumerate(blocks):
    if b[3] != '.rdata' or STRICT: add_block(j, '%s table %08X' % (b[3], b[0]))
while stack:
    v, r = stack.pop()
    if v in live or v not in F: continue
    live.add(v)
    if v in cand_f: why.setdefault(v, r)
    for w in edges.get(v, ()):
        if w not in live: stack.append((w, 'called by %08X' % v))
    for j in blocks_hit(dk.get(v, ())): add_block(j, 'table %08X named by %08X' % (blocks[j][0], v))
dead = sorted(cand_f - live)
kept = sorted(cand_f & live)
if FIXED:
    fixed = sorted(int(l.split()[0], 16) for l in open(FIXED) if l.strip())
    print('K2_DEAD %s: %d functions; computed now: %d (only computed %d, only fixed %d)' % (FIXED, len(fixed), len(dead), len(set(dead) - set(fixed)), len(set(fixed) - set(dead))))
    missing = [v for v in fixed if v not in F]
    if missing: sys.exit('K2 STOP: %d functions of %s have no lifted body here, e.g. %08X' % (len(missing), FIXED, missing[0]))
    dead = fixed; kept = sorted(cand_f - set(dead))

# Retired owners have neither a fallback nor a dead-call stub.
manifest = W + '/../../tools/checks/retired_network.tsv'
with open(manifest, encoding='utf8') as stream:
    next(stream)
    retired = {int(line.split('\t')[0], 16) for line in stream}
if not retired <= F - set(dead):
    sys.exit('retired network: missing or already stubbed body')
if retired & (set(landing) | set(landing.values()) | hits):
    sys.exit('retired network: live landing or recorded execution')
# A kept body may still call a retired one only at a site of retired_network_sites.tsv; that call becomes a STOP naming the site.
with open(W + '/../../tools/checks/retired_network_sites.tsv', encoding='utf8') as stream:
    next(stream)
    sites = {}
    for line in stream:
        caller, site, target = (int(x, 16) for x in line.split('\t')[:3])
        sites.setdefault(caller, {})[site] = target
reached = {(caller, target) for caller in F - set(dead) - retired for target in edges[caller] & retired}
listed = {(caller, target) for caller, s in sites.items() for target in s.values()}
for caller, target in sorted(reached - listed):
    sys.exit('lifted %08X still reaches retired %08X' % (caller, target))
for caller, target in sorted(listed - reached):
    sys.exit('retired network: site list names %08X -> %08X, which the lifted code does not have' % (caller, target))

# ---- 4b. G1 guest off (src/x64/k2/guest_off.tsv, checked by tools/checks/guest_off.py): the translated bodies of exe functions whose C++ row always runs
#      (rows of a native64 done range). Cut like the dead ones; the entry goes into guest_off_call (a STOP that names the address), never back to a body.
GUEST_OFF = os.environ.get('K2_GUEST_OFF')
# a K1 hit at a function start is the dispatcher running that address: our row, while it is on. One inside a function (no start) lands in its body: keep it.
hit_inside = {starts[bisect.bisect_right(starts, h) - 1] for h in hits if h not in F and bisect.bisect_right(starts, h)}
off = sorted({int(l.split('\t')[0], 16) for l in open(GUEST_OFF, encoding='utf-8') if l.strip() and not l.startswith('#')}) if GUEST_OFF else []
if off:
    bad = [('%08X' % v, w) for v, w in ((v, 'no lifted body' if v not in F else 'in the K2 dead list already' if v in set(dead) else 'a landing owner' if v in set(landing.values())
                                         else 'a K1 hit inside it' if v in hit_inside else 'the entry 00BFD2BD' if v == 0x00BFD2BD else None) for v in off) if w]
    if bad: sys.exit('K2 STOP: guest_off.tsv names %d functions that cannot lose their body, e.g. %s' % (len(bad), bad[:5]))
    print('K2_GUEST_OFF %s: %d translated functions cut (their rows always run)' % (GUEST_OFF, len(off)))

# ---- 4c. G1 cascade (src/x64/k2/guest_off_cascade.tsv): a translated body that only cut bodies call is unreachable once they are cut. Proven here
#      on the lifted graph (callers = every body naming its slot s_X or its address 0xXu), the C++ side (rows, fn:: names) by tools/checks/guest_off.py R7.
#      A cascade body may not sit in any pointer block of the image (live or not), be named by our C++ text, be a landing owner, a K1 hit (or hold one),
#      the entry, retired, dead or guest off. The tracked callers column must equal the graph: a new caller anywhere STOPs the build.
CASCADE = os.environ.get('K2_GUEST_CASCADE')
callers = collections.defaultdict(set)
for v, e in edges.items():
    for w in e:
        if w != v: callers[w].add(v)
hit_owner = hits | hit_inside
DS, OS, LS = set(dead), set(off), set(landing.values())
def cascade_bar(v):
    return ('no lifted body' if v not in F else 'in a pointer block of the image' if v in in_table else 'named in C++' if v in cpp
            else 'a landing owner' if v in LS else 'a K1 hit' if v in hits or v in hit_owner else 'the entry' if v == 0x00BFD2BD
            else 'retired' if v in retired else 'dead or guest off' if v in DS or v in OS else 'no caller' if not callers[v] else None)
cut0 = DS | OS | retired
# least fixpoint from the guest off and the retired network bodies (reported in REP/guest_off_cascade.txt to refresh the list): a body that only K2 dead
# ones call stays, because step10 found it reachable some other way (K2 keeps every non-candidate); one that a guest off, retired (N1 6c: tools/checks/
# retired_network.tsv) or cascade body calls lost its caller to G1 or to the retirement
lost = OS | retired
grow, more = set(), True
while more:
    more = False
    for v in sorted({w for c in lost | grow for w in edges.get(c, ())} - cut0 - grow):
        if cascade_bar(v) is None and callers[v] <= cut0 | grow: grow.add(v); more = True
# the bodies the grow would take but a bar keeps (REP/guest_off_cascade_barred.txt: address, bar, callers): what a cleanup could free next (N1 6d)
barred = {v: cascade_bar(v) for v in {w for c in lost | grow for w in edges.get(c, ())} - cut0 - grow
          if cascade_bar(v) not in (None, 'no lifted body') and callers[v] <= cut0 | grow}
casc = {}
if CASCADE and os.path.exists(CASCADE):
    for l in open(CASCADE, encoding='utf-8'):
        if l.strip() and not l.startswith('#'):
            f = l.rstrip('\n').split('\t'); casc[int(f[0], 16)] = {int(x, 16) for x in f[1].split()}
    bad = []
    for v, cs in sorted(casc.items()):
        w = cascade_bar(v)
        if w is None and callers[v] != cs: w = 'callers are %s, the list says %s' % (' '.join('%08X' % x for x in sorted(callers[v])), ' '.join('%08X' % x for x in sorted(cs)))
        if w is None and not callers[v] <= cut0 | set(casc): w = 'called by %s, which stays' % ' '.join('%08X' % x for x in sorted(callers[v] - cut0 - set(casc)))
        if w is None and not callers[v] & (lost | set(casc)): w = 'only K2 dead bodies call it (no G1 or retired caller)'
        if w: bad.append(('%08X' % v, w))
    if bad: sys.exit('K2 STOP: guest_off_cascade.tsv names %d functions that are not only called by cut bodies, e.g. %s' % (len(bad), bad[:5]))
    print('K2_GUEST_CASCADE %s: %d translated functions cut (only cut bodies call them); %d possible now' % (CASCADE, len(casc), len(grow)))

# ---- 5. write k2/gen
os.makedirs(OUT, exist_ok=True)
for f in glob.glob(OUT + '/*.cpp'): os.remove(f)
D = set(dead); cut = collections.defaultdict(list)
call_re = re.compile(r'(\s*)CALLF\(0x([0-9A-F]{8})u, s_([0-9A-F]{8}), 0x[0-9A-F]{8}u, \d+, \d+\);(\s*)$')   # a call of a listed site
done_sites = set()
for v in sorted(D | retired | set(off) | set(casc)):
    for f, a, b, _ in spans[v]: cut[f].append((a, b))
written = dropped = 0; dead_lines = 0
for f in files:
    L = text[f]; rm = sorted(cut.get(f, []))
    if rm:
        out, i = [], 0
        for a, b in rm:
            out += L[i:a]; i = b + 1; dead_lines += b - a + 1
        out += L[i:]
    else: out = L
    out = [l for l in out if not (l.startswith('extern Fn s_') and int(slot_re.search(l)[1], 16) in retired)]
    owner = None
    for n, l in enumerate(out):
        if (m := fn_re.match(l)):
            owner = int(m[3], 16)
        elif owner in sites and (m := call_re.match(l)) and int(m[2], 16) in sites[owner]:
            site, target = int(m[2], 16), int(m[3], 16)
            if sites[owner][site] != target:
                sys.exit('retired network: %08X calls %08X at %08X, the site list says %08X' % (owner, target, site, sites[owner][site]))
            out[n] = m[1] + '::x32::retired_call(c, 0x%08Xu);' % site + m[4]
            done_sites.add((owner, site))
        if owner in sites and 'retired_call(' not in out[n] and {int(x, 16) for x in slot_re.findall(l) + k_re.findall(l)} & retired:
            sys.exit('retired network: %08X names a retired body outside its listed sites: %s' % (owner, l.strip()))
    if any('::x32::retired_call(' in l for l in out):   # declared once at namespace scope (a block-scope declaration lands in the global namespace)
        out.insert(next(i for i, l in enumerate(out) if l.startswith('#include')) + 1, 'namespace x32 { [[noreturn]] void retired_call(Cpu& c, u32 site); }')
    body = [l for l in out if fn_re.match(l)]
    name = os.path.basename(f)
    if not body: dropped += 1; continue                     # nothing left but externs: no object at all
    open(OUT + '/' + name, 'w', encoding='latin1', newline='').write('\n'.join(out)); written += 1
missed = {(o, x) for o, xs in sites.items() for x in xs} - done_sites
if missed: sys.exit('retired network: listed sites not found in the lifted calls: %s' % ' '.join('%08X@%08X' % m for m in sorted(missed)))
with open(LEAD_GEN + '/g_table.cpp') as stream:
    table = stream.readlines()
symbol = re.compile(r'\b[fs]_([0-9A-F]{8})\b')
kept_table = [line for line in table if not ((m := symbol.search(line)) and int(m[1], 16) in retired)]
if len(table) - len(kept_table) != 3 * len(retired):
    sys.exit('retired network: expected a declaration, slot and dispatch entry per body')
table_text = re.sub(r'(exe_table_n = )(\d+)', lambda m: m[1] + str(int(m[2]) - len(retired)), ''.join(kept_table))
with open(OUT + '/g_table.cpp', 'w', newline='\n') as stream:
    stream.write(table_text)
s = ['// generated by k2/k2gen.py: K2 - the %d translated functions nobody calls are deleted; each address keeps a one-line entry into ONE shared stub.' % len(dead),
     '#include "x32lift.h"', '#include <windows.h>', 'namespace x32 {', 'void glog(const char* fmt, ...); [[noreturn]] void gstop(Cpu* c, const char* fmt, ...);',
     '// a deleted function was called after all: say which, then end the game through the usual STOP path (exit 3 -> the launcher\'s error box shows the line)',
     '[[noreturn]] __declspec(noinline) void k2_dead_call(Cpu& c, u32 va) {',
     '    glog("K2_DEAD_CALL %08X", va); char b[96]; wsprintfA(b, "K2_DEAD_CALL %08X: a deleted translated function was called (K2 build)", va); OutputDebugStringA(b);',
     '    gstop(&c, "K2_DEAD_CALL %08X: a deleted translated function was called (K2 build, roll back to B10.11)", va);', '}']
s += ['void f_%08X(Cpu& c) { k2_dead_call(c, 0x%08Xu); }' % (v, v) for v in dead]
if off or casc:
    s += ['// G1 guest off: the C++ row of each of these always runs; reaching the entry means something asked for the translation (core_fn, a switch off)',
          '[[noreturn]] __declspec(noinline) void guest_off_call(Cpu& c, u32 va) {',
          '    glog("GUEST_OFF_CALL %08X", va); char b[96]; wsprintfA(b, "GUEST_OFF_CALL %08X: the translation of a native row was asked for", va); OutputDebugStringA(b);',
          '    gstop(&c, "GUEST_OFF_CALL %08X: the translation of a native row was asked for (src/x64/k2/guest_off.tsv)", va);', '}']
    s += ['void f_%08X(Cpu& c) { guest_off_call(c, 0x%08Xu); }' % (v, v) for v in sorted(set(off) | set(casc))]
s += ['// a lifted body reached a call of a retired network body (tools/checks/retired_network_sites.tsv): only a switched-off row or a failed startup allocation gets here',
      '[[noreturn]] __declspec(noinline) void retired_call(Cpu& c, u32 site) {',
      '    glog("RETIRED_CALL %08X", site); char b[96]; wsprintfA(b, "RETIRED_CALL %08X: a retired network body was called", site); OutputDebugStringA(b);',
      '    gstop(&c, "RETIRED_CALL %08X: a retired network body was called (tools/checks/retired_network_sites.tsv)", site);', '}']
s += ['}', '']
open(OUT + '/g_k2dead.cpp', 'w', newline='\n').write('\n'.join(s))
os.makedirs(REP, exist_ok=True); open(REP + '/dead.txt', 'w').write(''.join('%08X %d\n' % (v, size[v]) for v in dead))
open(REP + '/guest_off_cascade_barred.txt', 'w').write(''.join('%08X\t%s\t%s\n' % (v, barred[v], ' '.join('%08X' % x for x in sorted(callers[v]))) for v in sorted(barred)))
open(REP + '/guest_off_cascade.txt', 'w').write(''.join('%08X\t%s\n' % (v, ' '.join('%08X' % x for x in sorted(callers[v]))) for v in sorted(grow)))
open(REP + '/kept.txt', 'w').write(''.join('%08X %s\n' % (v, why.get(v, '?')) for v in kept))
kinds = collections.Counter(re.sub(r' [0-9A-F]{8}.*', '', why.get(v, '?')) for v in kept)
rep = ['K2 generator %s' % ('--strict-tables' if STRICT else '(live tables)'),
       'lifted bodies in game_core (B10.11): %d in %d files' % (len(F), len(files)),
       'candidates unreachable_lifted.txt: %d (%d of them no body in game_core)' % (len(cand), len(not_lifted)),
       'K1 hits: %d (%d in the candidate list)' % (len(hits), len(hits & cand)),
       'named by our C++ text: %d candidates' % len(cpp & cand_f),
       'pointer blocks: %d, live %d; candidates in any table: %d' % (len(blocks), len(live_blocks), len(cand_f & in_table)),
       'kept from the candidates: %d  %s' % (len(kept), dict(kinds.most_common())),
       'DELETED: %d functions + %d guest off + %d cascade (%d possible), %d generated lines (of %d)' % (len(dead), len(off), len(casc), len(grow), dead_lines, sum(size.values())),
       'deleted functions that still sit in some .rdata table (not named by live code): %d' % len(D & in_table),
       'k2/gen: %d files written, %d dropped (empty), + g_table.cpp (retired network entries removed) + g_k2dead.cpp' % (written, dropped)]
open(REP + '/k2gen.txt', 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep))
