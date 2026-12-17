# k3audit.py : every target in own/shared/k3_direct.cpp checked against owners.py (run-time ownership). Writes k3/audit_bad.txt (addresses + reason). Read only otherwise.
import os, re, sys, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); C = W + '/clean'; sys.path.insert(0, W + '/k3'); import owners
R, B = owners.load(W)
sys.path.insert(0, C); import exe_rows; ROWN = exe_rows.names(C)        # row keys: 0x... or EXE_ROW(fn::name)
T = re.findall(r'&k3a_([0-9A-F]{8})\}', open(C + '/own/shared/k3_direct.cpp').read())
rowf = {}
for rb in sorted(f for f in os.listdir(W + '/k3') if f.startswith('rebind') and f.endswith('.tsv')):   # thunks moved to the row that wins: rebind5 (va, file), rebind_e2/_a10 (va, old, new)
    for l in open(W + '/k3/' + rb):
        if l.strip() and not l.startswith('#'): rowf[l.split('\t')[0]] = l.rstrip('\n').split('\t')[-1]
mod4 = {}
BATCHES = ['k3/batch1_applied.tsv'] + ['k3/batch%d.tsv' % n for n in sorted(int(f[5:-4]) for f in os.listdir(W + '/k3') if re.fullmatch(r'batch\d+\.tsv', f) and f != 'batch1.tsv')]
for b in BATCHES:
    if not os.path.exists(W + '/' + b): continue
    for l in open(W + '/' + b):
        p = l.rstrip('\n').split('\t'); rowf.setdefault(p[2], p[5])
        if len(p) > 7: mod4[p[2]] = p[6]          # batch 4: module of a row-macro row (k3rows.py)
TU6 = {l.split('\t')[2] for b in BATCHES[1:] if int(b[8:-4]) >= 6 for l in open(W + '/' + b) if l.split('\t')[4] == 'TU'}
B1 = {l.split('\t')[2] for l in open(W + '/k3/batch1_applied.tsv')}
bad = {}
for a in T:
    if rowf[a].startswith('wrap/'): mod4[a] = 'WRAP'
    elif a in TU6: mod4[a] = 'TU'           # batch 5: a port.py wrap adapter (owners.py K3_WINNERS)
    m = None if a in mod4 else re.search(r'\{\s*%s\s*,\s*"(\w+)"' % exe_rows.key_of(int(a, 16), ROWN), open(C + '/' + rowf[a], encoding='latin1').read())
    if not m and a not in mod4:                 # REPLACE(0xVA, module, name) rows of the runtime units (k3/rebind_rt.tsv)
        m = re.search(r'^REPLACE\(0x0*%s,\s*(\w+),' % a.lstrip('0'), open(C + '/' + rowf[a], encoding='latin1').read(), re.M | re.I)
    if not m and a not in mod4:                 # ROW(VA, ...) macro rows: the module is in the file's #define ROW(...) {VA, "module", ...}
        m = re.search(r'#define ROW\([^)]*\)\s*\{\s*\w+\s*,\s*"(\w+)"', open(C + '/' + rowf[a], encoding='latin1').read())
    w = owners.why_not(int(a, 16), mod4.get(a) or (m[1] if m else '?'), R, B)
    if w: bad[a] = w
open(W + '/k3/audit_bad.txt', 'w').write(''.join('%s %s\n' % (a, w) for a, w in sorted(bad.items())))
print('targets %d, refused %d (batch 1: %d)' % (len(T), len(bad), len([a for a in bad if a in B1])))
print(collections.Counter(re.sub(r' in .*', '', re.sub(r'the row on is \w+, our text is \w+', 'other row on', w)) for w in bad.values()).most_common())
