"""cpp_globals.py TREE JUDGE_LIST [ROWS] > gfile.txt  (faultsim 17.12 evening, asked by the coordinator)

The flight capture keeps the objects the call's registers and stack reach. A global that only OUR C++ of a row reads (the exe's row never touches it)
is not in the record, so the replay gives the C++ the file's bytes (0 for .bss) and it faults where the game would not (B10.70 gate: missileKeys 5484F0
and HudUnitView 651800 read the input object through a global, fault at 3478). This lists, per row, the image globals its C++ module names:
  - hex literals in the image data (0xE08000 .. 0x10A0000) in the module's .cpp and the own/ headers it includes (one level),
  - names from own/exe/*.h ("constexpr uint32_t name = 0x..;") whose value lies there and that the module spells.
Output: "ROW ADDRESS LENGTH" lines (hex) for capture_calls.txt "gfile=PATH". capture_calls.cpp keeps those words with every call of the row and
follows their pointers (depth / objects of the capture), so the replay has what our C++ reaches through them. Over-approximates on purpose (module level).

TREE = src/x64/clean; JUDGE_LIST = 'judge list' output (VA<TAB>module<TAB>name); ROWS = optional file of VAs (default: every row of the list).
RECIPES=path (env): also the globals the EXE's row and its callees read (recipes globals column, 2 levels, <= 150 functions; as a5/snap2cap.py):
a load-path replay runs the exe's whole reader (particle readSystem asks the pool singleton 419CC0 through a global; without it the exe faults at 8).
"""
import os, re, sys

LO, HI = 0xE08000, 0x10A0000
MAXPER = 48

tree, listing = sys.argv[1], sys.argv[2]
rows = None
if len(sys.argv) > 3:
    rows = set(l.split()[0].split('#')[0].split('@')[0].upper().zfill(8) for l in open(sys.argv[3]) if l.strip())

names = {}
exed = os.path.join(tree, 'own', 'exe')
if os.path.isdir(exed):
    for fn in os.listdir(exed):
        if not fn.endswith('.h'): continue
        for m in re.finditer(r'constexpr\s+(?:std::)?u?int32_t\s+(\w+)\s*=\s*0x([0-9A-Fa-f]+)', open(os.path.join(exed, fn), encoding='utf-8', errors='replace').read()):
            v = int(m.group(2), 16)
            if LO <= v < HI: names.setdefault(m.group(1), set()).add(v)

files = {}
for d, _, fs in os.walk(os.path.join(tree, 'own')):
    for f in fs:
        if f.endswith('.cpp'): files.setdefault(f[:-4], []).append(os.path.join(d, f))

cache = {}
def globals_of(module):
    if module in cache: return cache[module]
    out = set()
    for p in files.get(module, []):
        texts = [open(p, encoding='utf-8', errors='replace').read()]
        for inc in re.findall(r'#include\s+"([^"]+)"', texts[0]):
            q = os.path.normpath(os.path.join(os.path.dirname(p), inc))
            if os.path.isfile(q) and os.sep + 'own' + os.sep in q and not q.endswith(os.path.join('exe', 'addresses.h')):
                texts.append(open(q, encoding='utf-8', errors='replace').read())
        for t in texts:
            for m in re.finditer(r'0x([0-9A-Fa-f]{6,8})\b', t):
                v = int(m.group(1), 16)
                if LO <= v < HI: out.add(v & ~3)
            for w in set(re.findall(r'\b([A-Za-z_]\w*)\b', t)) & names.keys():
                out |= {v & ~3 for v in names[w]}
    cache[module] = sorted(out)[:MAXPER]
    return cache[module]

REC = {}
if os.environ.get('RECIPES'):
    for l in open(os.environ['RECIPES'], encoding='latin1'):
        if l.startswith('F '):
            q = l.split(' ')
            try: REC[int(q[1], 16)] = q
            except ValueError: pass
def exe_globals(va):
    G = set(); w = [(va, 0)]; seen = {va}
    for f, dd in w:
        q = REC.get(f)
        if not q or len(q) < 15: continue
        if q[13] != '-':
            for part in q[13].split(';'):
                try: G.add(int(part.split(':')[0], 16) & ~3)
                except ValueError: pass
        if dd < 2 and q[14] != '-':
            for c in q[14].split(','):
                try: c = int(c, 16)
                except ValueError: continue
                if c not in seen and len(seen) < 150: seen.add(c); w.append((c, dd + 1))
    return sorted(g for g in G if LO <= g < HI)[:MAXPER]

n = 0
for l in open(listing):
    p = l.rstrip('\n').split('\t')
    if len(p) < 2 or not re.match(r'^[0-9A-F]{8}', p[0]): continue
    va = p[0][:8]
    if rows is not None and va not in rows: continue
    for g in sorted(set(globals_of(p[1])) | set(exe_globals(int(va, 16)) if REC else set())):
        print('%s %08X 4' % (va, g)); n += 1
print('cpp_globals: %d lines' % n, file=sys.stderr)
