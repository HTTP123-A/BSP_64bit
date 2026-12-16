# k3_names_check.py : every K3 direct call callVia*(k3_A, X, ..) must name the same address A as X (a hex constant, or a name of src/game/exe/exe.tsv).
# 16/12 (lane B): a merge put k3_006485A0 on the 0x645060 call of a line with two calls; this check would have stopped that build. Exit 1 on a mismatch.
import glob, os, re, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
fn = {p[2]: int(p[1], 16) for p in (l.split('\t') for l in open(R + '/src/game/exe/exe.tsv', encoding='utf-8')) if len(p) > 2 and p[0] == 'fn'}
bad = n = 0
for f in glob.glob(R + '/src/x64/clean/own/**/*.*', recursive=True):
    if not f.endswith(('.cpp', '.h', '.inl')): continue
    for i, l in enumerate(open(f, encoding='latin1')):
        for m in re.finditer(r'Via(?:<[^>(]*>)?\(\s*k3_([0-9A-F]{8})\s*,\s*([^,]+?)\s*,', l):
            a, e = int(m.group(1), 16), m.group(2); n += 1
            v = int(e, 16) if e.startswith('0x') else (fn.get(re.search(r'fn::([\w:]+)$', e).group(1)) if re.search(r'fn::([\w:]+)$', e) else None)
            if v is not None and v != a: bad += 1; print('K3 MISMATCH %s:%d k3_%08X but %s = %08X' % (os.path.relpath(f, R), i + 1, a, e, v))
print('k3_names_check: %d direct calls, %d mismatches' % (n, bad)); sys.exit(1 if bad else 0)
