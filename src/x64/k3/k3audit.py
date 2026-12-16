# k3audit.py : every target in own/shared/k3_direct.cpp checked against owners.py (run-time ownership). Writes k3/audit_bad.txt (addresses + reason). Read only otherwise.
import os, re, sys, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); C = W + '/clean'; sys.path.insert(0, W + '/k3'); import owners
R, B = owners.load(W)
sys.path.insert(0, C); import exe_rows; ROWN = exe_rows.names(C)        # row keys: 0x... or EXE_ROW(fn::name)
T = re.findall(r'0x([0-9A-F]{8})u,', open(C + '/own/shared/k3_direct.cpp').read())
rowf = {}
mod4 = {}
for b in ('k3/batch1_applied.tsv', 'k3/batch2.tsv', 'k3/batch3.tsv', 'k3/batch4.tsv'):
    if not os.path.exists(W + '/' + b): continue
    for l in open(W + '/' + b):
        p = l.rstrip('\n').split('\t'); rowf.setdefault(p[2], p[5])
        if len(p) > 7: mod4[p[2]] = p[6]          # batch 4: module of a row-macro row (k3rows.py)
B1 = {l.split('\t')[2] for l in open(W + '/k3/batch1_applied.tsv')}
bad = {}
for a in T:
    m = re.search(r'\{\s*%s\s*,\s*"(\w+)"' % exe_rows.key_of(int(a, 16), ROWN), open(C + '/' + rowf[a], encoding='latin1').read())
    w = owners.why_not(int(a, 16), mod4.get(a) or (m[1] if m else '?'), R, B)
    if w: bad[a] = w
open(W + '/k3/audit_bad.txt', 'w').write(''.join('%s %s\n' % (a, w) for a, w in sorted(bad.items())))
print('targets %d, refused %d (batch 1: %d)' % (len(T), len(bad), len([a for a in bad if a in B1])))
print(collections.Counter(re.sub(r' in .*', '', re.sub(r'the row on is \w+, our text is \w+', 'other row on', w)) for w in bad.values()).most_common())
