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

def main(argv):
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
