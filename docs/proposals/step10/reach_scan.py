# reach.py - read-only measurement for step 10: which lifted functions can still run. Single thread, idle priority.
import ctypes, glob, hashlib, os, re, struct, sys, collections, json
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)
SRC = 'C:/BSP/BSP_Source'; MOD = 'C:/BSP/Battlestation Pacifics/MOD/agents/sub'; CLEAN = MOD + '/autotrain_x/clean'
OUT = sys.argv[1]
# A. lifted functions
L = {}; tab = open(SRC + '/out/gen/g_table.cpp').read()
for m in re.finditer(r'\{0x([0-9A-F]{8})u, f_', tab): L[int(m.group(1), 16)] = 'exe'
more = open(SRC + '/out/gen/g_900.cpp').read()
for m in re.finditer(r'\{0x([0-9A-F]{8})u, f_', more): L.setdefault(int(m.group(1), 16), 'more')
landing = {int(a, 16): int(b, 16) for a, b in re.findall(r'\{0x([0-9A-F]{8})u, 0x([0-9A-F]{8})u, \d\}', tab)}
print('lifted', len(L), collections.Counter(L.values()))
# B. lifted graph
edges = collections.defaultdict(set); calli = collections.Counter(); size = collections.Counter()
fn_re = re.compile(r'^(?:static )?void f_([0-9A-F]{8})\(Cpu& c'); site_re = re.compile(r'\b(CALL[FDI]|TAIL[FDI])\(0x[0-9A-F]{8}u,'); s_re = re.compile(r'\bs_([0-9A-F]{8})\b'); k_re = re.compile(r'0x([0-9A-F]{8})u')
for f in sorted(glob.glob(SRC + '/out/gen/g_[0-9]*.cpp')):
    cur = None
    for line in open(f, errors='replace'):
        m = fn_re.match(line)
        if m: cur = int(m.group(1), 16); continue
        if cur is None: continue
        size[cur] += 1
        if 'CALLI(' in line or 'TAILI(' in line: calli[cur] += 1
        line2 = site_re.sub(r'\1(', line)
        for x in s_re.findall(line2): edges[cur].add(int(x, 16))
        for x in k_re.findall(line2):
            v = int(x, 16)
            if v in L and v != cur: edges[cur].add(v)
print('graph', len(size), sum(len(e) for e in edges.values()), 'CALLI sites', sum(calli.values()), 'in', len(calli))
# C. replaced (C++ on) = calls.txt of the newest B10.11 run
calls = {}
for line in open(MOD + '/autotrain/obj/tour/G17_plain/calls.txt'):
    a, n = line.split(); calls[int(a, 16)] = int(n)
R = set(calls)
print('C++ on (calls.txt)', len(R), 'in L', len(R & set(L)), 'called>0', sum(1 for v in calls.values() if v))
# D. guest image data pointers
d = open(SRC + '/out/bsp_guest.exe', 'rb').read(); o = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, o + 6)[0]; so = o + 24 + struct.unpack_from('<H', d, o + 20)[0]
dataref = collections.Counter(); dataref_sec = collections.defaultdict(collections.Counter)
for i in range(n):
    s = d[so + 40 * i:so + 40 * i + 40]; name = s[:8].rstrip(b'\0').decode(); va = struct.unpack_from('<I', s, 12)[0]; rs = struct.unpack_from('<I', s, 16)[0]; ra = struct.unpack_from('<I', s, 20)[0]
    if name in ('.text', '.rsrc'): continue
    blob = d[ra:ra + rs]
    for k in range(0, len(blob) - 3, 4):
        v = struct.unpack_from('<I', blob, k)[0]
        if v in L: dataref[v] += 1; dataref_sec[name][v] += 1
print('data pointers', sum(dataref.values()), 'distinct', len(dataref), {k: len(v) for k, v in dataref_sec.items()})
# E. C++ sources: references to lifted addresses
CALLPAT = re.compile(r'\b(call|callRegisters|callFast|callStd|callThis|gcall|GuestFn|fn_cast|core_fn|call_any|CALLF|CALLD|TAILF|TAILD|wrap_fn|guestCall|callGuest)\b|\bs_[0-9A-F]{8}\b')
REG = re.compile(r'\{\s*0x[0-9A-Fa-f]+u?\s*,\s*"|\bREP\w*\(|\bROW\w*\(|set_fn\(')
hexre = re.compile(r'\b0x0*([0-9A-Fa-f]{6,8})u?\b'); sre = re.compile(r'\bs_([0-9A-F]{8})\b')
seen = set(); cpp_call = collections.Counter(); cpp_core = collections.Counter(); cpp_other = collections.Counter(); per_tree = collections.Counter(); vcalls = 0; core_sites = []; files = 0
roots_cpp = set(); other_file = collections.Counter(); cpp_allk = set()
trees = [(CLEAN, 'clean'), (SRC + '/src', 'src')]
for root, tag in trees:
    for dp, dn, fn in os.walk(root):
        if '/obj' in dp.replace('\\', '/') or '\\obj' in dp: continue
        for f in fn:
            if not f.endswith(('.cpp', '.h', '.inc', '.c')): continue
            p = os.path.join(dp, f); b = open(p, 'rb').read(); h = hashlib.md5(b).hexdigest()
            if h in seen: continue
            seen.add(h); files += 1
            for line in b.decode('utf-8', 'replace').splitlines():
                if line.lstrip().startswith('//'): continue
                vcalls += line.count('callVirtual')
                for x in hexre.findall(line):
                    vv = int(x, 16)
                    if 0x400000 <= vv < 0x1270000: cpp_allk.add(vv)
                cands = {int(x, 16) for x in hexre.findall(line)} | {int(x, 16) for x in sre.findall(line)}
                cands &= L.keys()
                if not cands: continue
                if 'core_fn' in line:
                    for v in cands: cpp_core[v] += 1; core_sites.append((p.replace(root, tag), v))
                    roots_cpp |= cands
                elif CALLPAT.search(line) and not REG.search(line):
                    for v in cands: cpp_call[v] += 1
                    per_tree[tag] += len(cands); roots_cpp |= cands
                elif REG.search(line): pass
                else:
                    for v in cands: cpp_other[v] += 1
                    other_file[p.replace(root, tag)] += len(cands)
                    roots_cpp |= cands   # data tables / constants: conservative
print('C++ files', files, 'call sites', sum(cpp_call.values()), 'distinct', len(cpp_call), 'core_fn', sum(cpp_core.values()), 'other const', sum(cpp_other.values()), 'distinct', len(cpp_other), 'callVirtual', vcalls)
print('top other-const files', other_file.most_common(12))
import pickle; pickle.dump(dict(L=L, edges=edges, R=R, dataref=dataref, roots_cpp=roots_cpp, cpp_allk=cpp_allk, size=size, calli=calli, calls=calls, cpp_call=cpp_call, cpp_core=cpp_core, cpp_other=cpp_other, landing=landing), open(OUT + '.pkl', 'wb'))
# F. reachability
entry = 0x00BFD2BD
roots = {entry} | set(dataref) | roots_cpp | (set(landing.values()))
live = set(); stack = list(roots & L.keys());
while stack:
    v = stack.pop()
    if v in live: continue
    live.add(v)
    if v in R: continue                         # C++ runs here; its own references are in roots_cpp
    for w in edges.get(v, ()):
        if w in L and w not in live: stack.append(w)
LR = set(L) - R
live_lift = live & LR; dead_unrep = LR - live
print('unreplaced lifted', len(LR), 'reachable', len(live_lift), 'unreachable', len(dead_unrep))
# why reachable: first-level classification
by = collections.Counter()
for v in live_lift:
    by['data ptr' if v in dataref else 'C++ call' if v in cpp_call else 'C++ core_fn' if v in cpp_core else 'C++ const' if v in cpp_other else 'entry' if v == entry else 'only from lifted'] += 1
print('reach reason', dict(by))
# replaced functions: is the lifted body referenced except through its slot?
rep_core = {v for v in cpp_core if v in R}
print('replaced with core_fn use', len(rep_core))
json.dump({'L': len(L), 'R': len(R & set(L)), 'LR': len(LR), 'live_lift': sorted(live_lift), 'dead_unrep': sorted(dead_unrep), 'cpp_call_lifted': sum(c for v, c in cpp_call.items() if v in LR),
           'cpp_call_lifted_distinct': len([v for v in cpp_call if v in LR]), 'cpp_call_rep': sum(c for v, c in cpp_call.items() if v in R), 'core_sites': core_sites[:400],
           'data_lifted': len([v for v in dataref if v in LR]), 'data_rep': len([v for v in dataref if v in R]), 'calli_live': sum(calli[v] for v in live_lift),
           'size_live': sum(size[v] for v in live_lift), 'size_dead': sum(size[v] for v in dead_unrep), 'size_rep': sum(size[v] for v in R if v in L), 'size_all': sum(size.values()),
           'live_called_zero_cpp': sum(1 for v in R if calls.get(v) == 0), 'reason': dict(by), 'cpp_other_lifted': len([v for v in cpp_other if v in LR])}, open(OUT, 'w'))
