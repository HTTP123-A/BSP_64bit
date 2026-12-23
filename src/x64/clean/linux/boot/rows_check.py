# rows_check.py A B [--refused BOOT_LOG] [--expect-fail] - plan L1: two lists of the rows that run ("ADDRESS module" a line: G64_ROWS_LIST of bsp_boot_rows / boot.exe,
# ROWS_LIST of the Linux host), compared as sets of addresses. Prints the counts, a hash of each set and the first differences by module.
# "ROWS SAME" (exit 0) / "ROWS DIFFER" (exit 1); --expect-fail turns it round for a plant ("ROWS PLANT CAUGHT").
import sys, hashlib, collections
def load(p):
    d = {}
    for l in open(p, encoding='utf-8', errors='replace'):
        a = l.split()
        if len(a) >= 2: d[int(a[0], 16)] = a[1]
    return d
a, b = load(sys.argv[1]), load(sys.argv[2]); expect_fail = '--expect-fail' in sys.argv
# --refused <boot log>: rows the boot could not set because its translation has no function at that address (a translation older or newer than
# the rows' source) are shown on their own and not counted as a difference
if '--refused' in sys.argv:
    import re
    gone = {int(m.group(1), 16) for m in re.finditer(r'clean C\+\+: ([0-9A-F]{8}) .*the translation has no function there', open(sys.argv[sys.argv.index('--refused') + 1], encoding='utf-8', errors='replace').read())}
    known = sorted(v for v in gone if v in b and v not in a)
    if known: print('  refused by the translation (not counted): %d, by module %s' % (len(known), collections.Counter(b[v] for v in known).most_common(4)))
    for v in known: b.pop(v)
h = lambda d: hashlib.sha1(''.join('%08X\n' % v for v in sorted(d)).encode()).hexdigest()[:12]
print('rows: %s %d (hash %s), %s %d (hash %s)' % (sys.argv[1], len(a), h(a), sys.argv[2], len(b), h(b)))
only_a, only_b = sorted(set(a) - set(b)), sorted(set(b) - set(a))
by = lambda vs, d: collections.Counter(d[v] for v in vs).most_common(8)
if only_a: print('  only in the first: %d, by module %s, first %s' % (len(only_a), by(only_a, a), ' '.join('%08X' % v for v in only_a[:8])))
if only_b: print('  only in the second: %d, by module %s, first %s' % (len(only_b), by(only_b, b), ' '.join('%08X' % v for v in only_b[:8])))
same = not only_a and not only_b
if expect_fail: print('ROWS PLANT CAUGHT' if not same else 'ROWS PLANT MISSED'); sys.exit(0 if not same else 1)
print('ROWS SAME' if same else 'ROWS DIFFER'); sys.exit(0 if same else 1)
