# reach3.py - refined reachability: a pointer block of .rdata/.data counts only when live code names an address inside it (vtables: the constructor's
# "mov [ecx], offset vtable"). C++ constants are always live. argcount.inc (metadata) left out. Fixpoint.
import ctypes, glob, pickle, re, struct, sys, collections, json, bisect
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)
SRC = 'C:/BSP/BSP_Source'; P = pickle.load(open(sys.argv[1], 'rb'))
L, edges, R, cpp_allk = P['L'], P['edges'], P['R'], P['cpp_allk']
# constants of every lifted function that point into .rdata/.data/.ultra (data addresses)
fn_re = re.compile(r'^(?:static )?void f_([0-9A-F]{8})\(Cpu& c'); k_re = re.compile(r'0x([0-9A-F]{8})u')
dk = collections.defaultdict(set)
for f in sorted(glob.glob(SRC + '/out/gen/g_[0-9]*.cpp')):
    cur = None
    for line in open(f, errors='replace'):
        m = fn_re.match(line)
        if m: cur = int(m.group(1), 16); continue
        if cur is None: continue
        for x in k_re.findall(line):
            v = int(x, 16)
            if 0xCE2000 <= v < 0x1270000: dk[cur].add(v)
# argcount.inc constants are metadata: rebuild C++ constants without that file
import os, hashlib
argk = {int(x, 16) for x in re.findall(r'\{0x([0-9A-F]+),', open(SRC + '/src/game/replace/argcount.inc').read())}
# blocks: maximal runs of dwords pointing into the image, in .rdata/.data
d = open(SRC + '/out/bsp_guest.exe', 'rb').read(); o = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, o + 6)[0]; so = o + 24 + struct.unpack_from('<H', d, o + 20)[0]
blocks = []   # (start, end, [fn vas])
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
                if v in L: fns.append(v)
                k += 4
            if fns: blocks.append((va + st, va + k, fns))
        else: k += 4
starts = [b[0] for b in blocks]
print('pointer blocks with functions', len(blocks), 'functions in them', sum(len(b[2]) for b in blocks))
def blocks_hit(consts):
    out = set()
    for v in consts:
        j = bisect.bisect_right(starts, v) - 1
        if j >= 0 and blocks[j][0] <= v < blocks[j][1] + 4: out.add(j)
    return out
cpp_k = cpp_allk - argk
roots_code = (P['roots_cpp'] - argk) | {0x00BFD2BD} | set(P['landing'].values())
live = set(); live_blocks = set(); stack = list((roots_code & L.keys()))
for j in blocks_hit(cpp_k): live_blocks.add(j); stack += blocks[j][2]
# .data pointers (written at run time, e.g. callback slots) stay roots
for j, b in enumerate(blocks):
    if b[0] >= 0xE08000 and j not in live_blocks: live_blocks.add(j); stack += b[2]
while stack:
    v = stack.pop()
    if v in live: continue
    live.add(v)
    pass   # C++ bodies translate the same function: the original callees and tables stand for theirs
    for w in edges.get(v, ()):
        if w in L and w not in live: stack.append(w)
    for j in blocks_hit(dk.get(v, ())):
        if j not in live_blocks: live_blocks.add(j); stack += [w for w in blocks[j][2] if w not in live]
LR = set(L) - R
ll = live & LR
print('refined: unreplaced', len(LR), 'reachable', len(ll), 'unreachable', len(LR - ll), 'live blocks', len(live_blocks), 'of', len(blocks))
size = P['size']; calli = P['calli']
print('lines: reachable lifted', sum(size[v] for v in ll), 'unreachable', sum(size[v] for v in LR - ll), 'replaced', sum(size[v] for v in R & L.keys()), 'all', sum(size.values()))
print('CALLI sites in reachable lifted', sum(calli[v] for v in ll), 'functions with CALLI', sum(1 for v in ll if calli[v]))
# reached directly from C++ (call or constant) vs only through other lifted / data
cc = {v for v in ll if v in (P['roots_cpp'] - argk)}
print('reachable lifted named by C++ text', len(cc), 'call-site lines to them', sum(P['cpp_call'].get(v, 0) for v in ll), 'distinct called', sum(1 for v in ll if P['cpp_call'].get(v)))
# which subjects: use TRANSLATED-like buckets by address range? write lists
json.dump({"reachable": sorted(ll), "unreachable": sorted(LR - ll), "live": sorted(live)}, open(sys.argv[2], "w"))
calls = P["calls"]; hot = [v for v, n in calls.items() if n]
miss = [v for v in hot if v not in live]
print("soundness: C++ functions called at run time", len(hot), "not reached by the model", len(miss))
open("model_miss.txt", "w").write("\n".join("%08X %d" % (v, calls[v]) for v in miss))
