"""zero_case.py RES.tsv [RES.tsv ...] [--waive FILE] : rows a REAL-mode judge run did not test.

A unit may only count as judged equal when the judge ran it with real callees and compared cases. A row whose real-mode verdict is
'nocase' (0 cases ran) or 'equal' with 0 cases was proven only by --calls (made-up callees) or not at all: 9A71E0 dogfightTick was
taken as done that way and passed a garbage argument to SetDirectionFromHeadingPitch in the game (lane E-b 18.12).

RES.tsv = judge verdict lines from REAL mode (no --calls): VA, module, name, verdict, cases, details (as 'judge test VA --n 40' prints).
Prints the untested rows (va, module, name, verdict, cases) and exits 1 when there is one that is not in the waive file
(one VA a line, '#' comments; a waived row needs a reason on its line). Exit 2 when no verdict line was read (empty or wrong input).
Run it on the real-mode lines of the units of a tip before posting it (lane E 'before each tip')."""
import re, sys

def rows(paths):
    for path in paths:
        for line in open(path, encoding='utf-8', errors='replace'):
            p = line.rstrip('\n').split('\t')
            if len(p) >= 5 and re.fullmatch(r'[0-9A-F]{8}', p[0]):
                yield p

def real_cases(p):   # cases a verdict line ran with real callees: 0 for nocase and for 'equal' with 0 cases (taken as nocase), else the count
    if len(p) < 5 or p[3] == 'nocase': return 0
    return int(p[4]) if p[4].strip().isdigit() else 0

def zero_rows(lines, waive=()):
    """zerocase1219 19.12 (gate step U3z, report only): every row that has verdict lines in this gate (U3 sweep, U5 captures, U6 hot run) but NO line with a real case.
    A row with one line of cases > 0 anywhere (equal, diff, crash, abi) is tested; timeout / died / nobody lines alone say nothing and are left out (no verdict, not zero).
    Returns (rows, waived): rows = sorted [(va, module, name, verdicts seen)] not in waive, waived = the same for the waived ones."""
    seen = {}
    for l in lines:
        p = l.rstrip('\n').split('\t') if isinstance(l, str) else list(l)
        if len(p) < 5 or not re.fullmatch(r'[0-9A-F]{8}', p[0]) or p[3] not in ('nocase', 'equal', 'diff', 'crash', 'abi'): continue
        s = seen.setdefault(p[0], [p[1], p[2], 0, set()]); s[2] += real_cases(p); s[3].add(p[3] if real_cases(p) or p[3] == 'nocase' else 'equal0')
        if '|invalid-input' in '\t'.join(p[5:]): s[3].add('invalid-input')   # s2a_s1: twin row cases whose shell holds a pointer into no known block (counted, never real cases)
    zero = [(va, s[0], s[1], '/'.join(sorted(s[3]))) for va, s in sorted(seen.items()) if s[2] == 0]
    return [z for z in zero if z[0] not in waive], [z for z in zero if z[0] in waive]

def load_waive(path):
    import os
    if not os.path.exists(path): return set()
    return {l.split()[0].upper().zfill(8) for l in open(path, encoding='utf-8') if l.strip() and l[0] != '#'}

def selftest():
    # planted: an 'equal' row with 0 cases (the 9A71E0 shape) and a nocase row are zero; the same nocase row with an equal capture line is tested; a diff with cases is tested;
    # a timeout line alone is not a verdict; a waived row moves to the second list
    L = ['00AAAAAA\tm\tf_eq0\tequal\t0\t', '00BBBBBB\tm\tf_noc\tnocase\t0\t160 exe faults', '00CCCCCC\tm\tf_cap\tnocase\t0\t', '00CCCCCC\tm\tf_cap\tequal\t12\tcapture',
         '00DDDDDD\tm\tf_diff\tdiff\t3\t', '00EEEEEE\tm\tf_to\ttimeout\t0\t', '00FFFFFF\tm\tf_w\tnocase\t0\t']
    z, w = zero_rows(L, {'00FFFFFF'})
    assert [x[0] for x in z] == ['00AAAAAA', '00BBBBBB'], z
    assert [x[0] for x in w] == ['00FFFFFF'], w
    assert z[0][3] == 'equal0', 'an equal with 0 cases is never equal'
    # s2a_s1: a twin row whose every case was INVALID-INPUT is a zero-case row (nocase), tagged; its invalid cases never count as real ones
    z2, _ = zero_rows(['00ABCDEF\tm\tf_tw\tnocase\t0\t |twin T |invalid-input 40 (first case 0: oldMade +10 = 3F800000 points into no block the judge knows)'])
    assert z2 and z2[0][3] == 'invalid-input/nocase', z2
    z3, _ = zero_rows(['00ABCDEF\tm\tf_tw\tequal\t12\t |twin T |invalid-input 28 (first ...)'])
    assert not z3, 'a twin row with 12 compared cases is tested; its 28 invalid-input cases do not change that'
    print('zero_case selftest ok: planted equal-0 and nocase rows listed, capture-equal / diff / timeout rows not, waived row apart')

def main(argv):
    if argv == ['selftest']: selftest(); return 0
    waive = set()
    if '--waive' in argv:
        i = argv.index('--waive')
        waive = {l.split()[0].upper().zfill(8) for l in open(argv[i + 1], encoding='utf-8') if l.strip() and l[0] != '#'}
        del argv[i:i + 2]
    if not argv:
        print(__doc__)
        return 2
    seen, bad = 0, []
    for p in rows(argv):
        seen += 1
        verdict, cases = p[3], int(p[4]) if p[4].isdigit() else 0
        if verdict == 'nocase' or (verdict == 'equal' and cases == 0):
            bad.append((p[0], p[1], p[2], verdict, cases))
    if seen == 0:
        print('zero_case: no verdict lines read')
        return 2
    open_rows = [b for b in bad if b[0] not in waive]
    for b in bad:
        print('%s\t%s\t%s\t%s\t%d%s' % (*b, '\twaived' if b[0] in waive else ''))
    print('zero_case: %d rows read, %d not tested in real mode, %d of them not waived' % (seen, len(bad), len(open_rows)))
    return 1 if open_rows else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
