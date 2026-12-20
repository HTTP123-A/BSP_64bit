# 2026-12-06 PERF: report for a perf_sampler.cs run.  Usage: py perf_report.py <run dir>   -> <run dir>\report.md
# Function names: decompile repo ledger (config\names\*.jsonl, provisional names), exports of the DLLs, our .ultra/.ultra2 patches.
import sys, os, struct, json, glob, bisect, csv, collections

RUN = sys.argv[1]
EXE = r'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe'
LEDGER = r'D:\GAMES\BSP\Externals\battlestations-pacific-decompile-main\battlestations-pacific-decompile-main\config\names'
REC = 16 + 256
ULTRA = [(0x122F100, 0x122F300, 'RUDDER_LAG'), (0x122F300, 0x122F3CA, 'RADAR3'), (0x122F3D0, 0x122F3EC, 'SPLASH_CAP'),
         (0x122F3F0, 0x122F4A0, 'PARTICLE_CAP'), (0x122F4A0, 0x122F760, 'LUASLOT_C'), (0x122F760, 0x122F926, 'ALTHUD'),
         (0x122F940, 0x122FCF7, 'AFTERBURN2'), (0x1251000, 0x1251800, 'WPNCYCLE6'), (0x1251800, 0x125185D, 'AAMAIM'),
         (0x1251900, 0x1251940, 'CEILJET'), (0x1251940, 0x12519E0, 'WINGSWEEP')]

def rd_csv(name):
    p = os.path.join(RUN, name)
    return list(csv.DictReader(open(p, newline=''))) if os.path.exists(p) else []

# ---------- modules + exports
mods = []
for r in rd_csv('modules.csv'):
    mods.append((int(r['base'], 16), int(r['size'], 16), r['path']))
mods.sort()
def pe_exports(path):
    cand = [path]
    low = path.lower()
    if '\\system32\\' in low: cand.insert(0, path[:low.index('\\system32\\')] + '\\SysWOW64\\' + path[low.index('\\system32\\') + 10:])
    for p in cand:
        try: b = open(p, 'rb').read()
        except OSError: continue
        pe = struct.unpack_from('<I', b, 0x3C)[0]
        if struct.unpack_from('<H', b, pe + 4)[0] != 0x14C: continue          # want the 32-bit file
        oh = pe + 24; ns = struct.unpack_from('<H', b, pe + 6)[0]; osz = struct.unpack_from('<H', b, pe + 20)[0]
        secs = [struct.unpack_from('<IIII', b, pe + 24 + osz + 40 * i + 8) for i in range(ns)]
        def off(rva):
            for vs, va, rs, ra in secs:
                if va <= rva < va + max(vs, rs): return ra + rva - va
            return None
        erva = struct.unpack_from('<I', b, oh + 96)[0]
        if not erva: return []
        o = off(erva); nf, nn, af, anames, aord = struct.unpack_from('<IIIII', b, o + 20)
        funcs = [struct.unpack_from('<I', b, off(af) + 4 * i)[0] for i in range(nf)]
        out = []
        for i in range(nn):
            nr = struct.unpack_from('<I', b, off(anames) + 4 * i)[0]; od = struct.unpack_from('<H', b, off(aord) + 2 * i)[0]
            s = off(nr); name = b[s:b.index(b'\0', s)].decode('latin1'); out.append((funcs[od], name))
        return sorted(out)
    return []
exports = {}
def module_of(a):
    i = bisect.bisect_right(mods, (a, 1 << 40, '')) - 1
    if i >= 0 and mods[i][0] <= a < mods[i][0] + mods[i][1]: return mods[i]
    return None

# ---------- exe names
names = {}
for f in glob.glob(os.path.join(LEDGER, '*.jsonl')):
    for line in open(f, encoding='utf-8', errors='replace'):
        try: j = json.loads(line); names[int(j['address'], 16)] = j['name']
        except Exception: pass
starts = sorted(names)
x = open(EXE, 'rb').read()
pe = struct.unpack_from('<I', x, 0x3C)[0]; nsx = struct.unpack_from('<H', x, pe + 6)[0]; osx = struct.unpack_from('<H', x, pe + 20)[0]; ib = struct.unpack_from('<I', x, pe + 52)[0]
xsecs = [struct.unpack_from('<IIII', x, pe + 24 + osx + 40 * i + 8) for i in range(nsx)]
def xoff(va):
    for vs, v, rs, r in xsecs:
        if ib + v <= va < ib + v + rs: return r + va - ib - v
    return None
TEXT_LO, TEXT_HI = 0x401000, 0xCE2137
def in_code(a): return TEXT_LO <= a < TEXT_HI or 0x122F000 <= a < 0x1230000 or 0x1251000 <= a < 0x1255000
def is_ret(a):
    if not in_code(a): return False
    o = xoff(a)
    if o is None or o < 7: return False
    if x[o - 5] == 0xE8: return True
    if x[o - 6] == 0xFF and (x[o - 5] & 0x38) == 0x10: return True        # call [mem32] / [reg+disp32]
    if x[o - 3] == 0xFF and (x[o - 2] & 0x38) == 0x10 and (x[o - 2] >> 6) == 1: return True   # call [reg+disp8]
    if x[o - 2] == 0xFF and (x[o - 1] & 0x38) == 0x10 and (x[o - 1] >> 6) in (0, 3): return True  # call reg / [reg]
    if x[o - 7] == 0xFF and (x[o - 6] & 0x38) == 0x10: return True        # call [reg*s+disp32] (SIB)
    return False
def exe_name(a):
    for lo, hi, n in ULTRA:
        if lo <= a < hi: return 'ULTRA:' + n
    if 0x122F000 <= a < 0x1260000: return 'ULTRA:%X' % a
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and a - starts[i] < 0x3000: return '%08X %s' % (starts[i], names[starts[i]])
    return '%08X ?' % (a & ~0xF)
def func_key(a):
    m = module_of(a)
    if in_code(a) or (m and m[2].lower().endswith('battlestationspacific.exe')): return exe_name(a)
    if not m: return '?%08X' % (a & ~0xFFF)
    mn = os.path.basename(m[2])
    if m[2] not in exports: exports[m[2]] = pe_exports(m[2])
    ex = exports[m[2]]; rva = a - m[0]
    i = bisect.bisect_right(ex, (rva, '\xff')) - 1
    if i >= 0 and rva - ex[i][0] < 0x2000: return '%s!%s' % (mn, ex[i][1])
    return '%s+%X' % (mn, rva & ~0xFFF)
def mod_name(a):
    if in_code(a): return 'battlestationspacific.exe' if a < 0x122F000 else 'ULTRA patches'
    m = module_of(a); return os.path.basename(m[2]) if m else '?'

# ---------- threads, counters
threads = {int(r['tid']): r for r in rd_csv('threads.csv')}
cnt = rd_csv('counters.csv'); vmem = rd_csv('vmem.csv')
# ---------- samples
raw = open(os.path.join(RUN, 'samples.bin'), 'rb').read()
n = len(raw) // REC
per_tid = collections.Counter()
for i in range(n): per_tid[struct.unpack_from('<i', raw, i * REC + 4)[0]] += 1
def main_tid():
    best = None
    for t, c in per_tid.most_common():
        st = int(threads.get(t, {}).get('start', '0') or '0', 16)
        if TEXT_LO <= st < TEXT_HI: return t
        best = best or t
    return best
MT = main_tid()

self_ = collections.defaultdict(collections.Counter)      # tid -> func -> samples
incl = collections.Counter(); dll_by_caller = collections.Counter(); mod_main = collections.Counter()
seg_self = collections.defaultdict(collections.Counter); times = []
wait_words = ('Wait', 'Delay', 'Sleep', 'RemoveIoCompletion', 'SignalAndWait', 'ReplyWaitReceive')
waiting = 0
for i in range(n):
    o = i * REC; t_ms, tid, eip, esp = struct.unpack_from('<iiII', raw, o)
    fk = func_key(eip); self_[tid][fk] += 1
    if tid != MT: continue
    times.append(t_ms); mn = mod_name(eip); mod_main[mn] += 1
    if any(w in fk for w in wait_words): waiting += 1
    stack = struct.unpack_from('<64I', raw, o + 16)
    seen = set(); first_exe = None
    if in_code(eip): seen.add(exe_name(eip))
    for v in stack:
        if is_ret(v):
            k = exe_name(v)
            if first_exe is None: first_exe = k
            seen.add(k)
    for k in seen: incl[k] += 1
    if not in_code(eip) and first_exe: dll_by_caller[(mn, first_exe)] += 1
    seg_self[t_ms // 1000][fk] += 1

# ---------- report
L = []; P = L.append
dur = (max(times) - min(times)) / 1000 if times else 0
P('# Perf report %s' % os.path.basename(RUN)); P('')
P('Samples: %d total, main thread %d (tid %s, %.0f s of samples, ~%.0f samples/s).' % (n, per_tid[MT], MT, dur, per_tid[MT] / max(1, dur)))
P('Main thread time in OS wait functions: %.1f %% of its samples (waiting for GPU/vsync/IO/locks).' % (100.0 * waiting / max(1, per_tid[MT]))); P('')
P('## Threads (CPU seconds)'); P('| tid | name | start | cpu s | samples |'); P('|---|---|---|---|---|')
for t, r in list(threads.items())[:25]:
    st = int(r['start'] or '0', 16); P('| %s%s | %s | %s | %s | %s |' % (t, ' (MAIN)' if t == MT else '', r['name'], func_key(st) if st else '', r['cpu_s'], r['samples']))
P(''); P('## Main thread by module'); P('| module | % |'); P('|---|---|')
for k, c in mod_main.most_common(15): P('| %s | %.1f |' % (k, 100.0 * c / max(1, per_tid[MT])))
P(''); P('## Main thread self time (top 50)'); P('| % | function |'); P('|---|---|')
for k, c in self_[MT].most_common(50): P('| %.2f | %s |' % (100.0 * c / max(1, per_tid[MT]), k))
P(''); P('## Main thread inclusive (function on the stack, top 60; approximate: stack scan of validated return addresses)'); P('| % | function |'); P('|---|---|')
for k, c in incl.most_common(60): P('| %.1f | %s |' % (100.0 * c / max(1, per_tid[MT]), k))
P(''); P('## Main thread time inside DLLs, by the exe function that called in (top 30)'); P('| % | dll | exe caller |'); P('|---|---|---|')
for (m, k), c in dll_by_caller.most_common(30): P('| %.2f | %s | %s |' % (100.0 * c / max(1, per_tid[MT]), m, k))
P('')
for t, c in per_tid.most_common(6):
    if t == MT: continue
    nm = threads.get(t, {}).get('name', '')
    P('## Thread %s %s: top 12 self' % (t, nm)); P('| % | function |'); P('|---|---|')
    for k, cc in self_[t].most_common(12): P('| %.1f | %s |' % (100.0 * cc / max(1, c), k))
    P('')
# time line, 30 s bins + bottleneck verdict
def f(r, k):
    try: return float(r[k])
    except Exception: return 0.0
P('## Timeline (30 s bins)'); P('Verdict: GPU = 3D engine >= 90 %; CPU-main = main thread >= 90 % of a core with GPU < 85 %; IO = reads >= 10 MB/s with main < 70 %; WAIT = none of these (vsync / frame cap / sync stalls).')
P('| t s | proc cpu % | main % | gpu 3D % | gpu copy % | read MB/s | pagefaults/s | private MB | gpu ded MB | verdict |'); P('|---|---|---|---|---|---|---|---|---|---|')
bins = collections.OrderedDict()
for r in cnt: bins.setdefault(int(f(r, 't_s') // 30), []).append(r)
verdicts = collections.Counter()
for b, rs in bins.items():
    av = lambda k: sum(f(r, k) for r in rs) / len(rs)
    main, g, rdm = av('top_thread_pct'), av('gpu_3d_pct'), av('read_mb_s')
    v = 'GPU' if g >= 90 else 'CPU-main' if main >= 90 and g < 85 else 'IO' if rdm >= 10 and main < 70 else 'WAIT'
    verdicts[v] += len(rs)
    P('| %d | %.0f | %.0f | %.0f | %.0f | %.1f | %.0f | %.0f | %.0f | %s |' % (b * 30, av('proc_cpu_pct'), main, g, av('gpu_copy_pct'), rdm, av('pagefaults_per_s'), max(f(r, 'private_mb') for r in rs), av('gpu_ded_mb'), v))
tot = max(1, sum(verdicts.values()))
P(''); P('Verdict share: ' + ', '.join('%s %.0f %%' % (k, 100.0 * c / tot) for k, c in verdicts.most_common()))
if vmem:
    P(''); P('## 32-bit address space (4 GB, LAA)')
    P('peak committed %d MB, peak reserved %d MB, min free %d MB, min largest free block %d MB' % (max(f(r, 'committed_mb') for r in vmem), max(f(r, 'reserved_mb') for r in vmem), min(f(r, 'free_mb') for r in vmem), min(f(r, 'largest_free_mb') for r in vmem)))
    P('peak private %d MB, peak GPU dedicated %d MB' % (max(f(r, 'private_mb') for r in cnt) if cnt else 0, max(f(r, 'gpu_ded_mb') for r in cnt) if cnt else 0))
# hot functions per busy segment (between loading phases)
P(''); P('## Hot functions per play segment (segments split at loading = reads >= 3 MB/s)')
segs = []; cur = None
for r in cnt:
    t = int(f(r, 't_s')); load = f(r, 'read_mb_s') >= 3
    if load:
        if cur and cur[1] - cur[0] >= 60: segs.append(cur)
        cur = None
    else: cur = [cur[0], t] if cur else [t, t]
if cur and cur[1] - cur[0] >= 60: segs.append(cur)
for a, b in segs:
    c = collections.Counter()
    for s in range(a, b + 1): c.update(seg_self.get(s, {}))
    tot = max(1, sum(c.values())); rs = [r for r in cnt if a <= f(r, 't_s') <= b]
    P(''); P('### %d..%d s (%d s): main %.0f %%, gpu %.0f %%' % (a, b, b - a, sum(f(r, 'top_thread_pct') for r in rs) / max(1, len(rs)), sum(f(r, 'gpu_3d_pct') for r in rs) / max(1, len(rs))))
    P('| % | function |'); P('|---|---|')
    for k, cc in c.most_common(20): P('| %.1f | %s |' % (100.0 * cc / tot, k))
P(''); P('Note: memory bandwidth is not measured directly (needs CPU performance-counter drivers); proxies = page faults, time in memcpy/memset-like functions, and wide-loop functions in the self list.')
open(os.path.join(RUN, 'report.md'), 'w', encoding='utf-8', newline='\r\n').write('\n'.join(L) + '\n')
print('report written: %s (%d samples)' % (os.path.join(RUN, 'report.md'), n))
