#!/usr/bin/env python3
# rows_parity.py WIN_ROWS LIN_ROWS [--known FILE] - L20.11 (owner: Linux and Windows match in everything): the rows that run on Windows (boot.exe,
# G64_ROWS_LIST = logs\rows_list.txt of a tools/win4060 hidden_run.ps1 flight) against the rows of the Linux boot of the same tree and replace.ini
# (<lane>/x64/runr/boot_rows.txt of lane_build.sh). Both lists come from the one clean/replace.cpp + rep_rules.h, so a difference is a unit that
# one build has and the other not (linux/left_out.txt, a unit rows.mk could not compile) or a row whose address the Linux translation lacks.
# --known FILE: "ADDRESS<TAB>why" lines, a difference named there is listed but not counted (each one needs a reason).
# A plant is always run: one row taken out of the Linux list must be found ("PARITY PLANT CAUGHT").
# Last line: "ROWS PARITY SAME n" / "ROWS PARITY DIFFER n" (exit 1) and, before it, the plant line (exit 1 when missed).
import sys, collections

def load(p):
    d = {}
    for line in open(p, encoding='utf-8', errors='replace'):
        a = line.split()
        if len(a) >= 2:
            try: d[int(a[0], 16)] = a[1]
            except ValueError: pass
    return d

def differ(w, l, known):
    only_w = sorted(v for v in set(w) - set(l) if v not in known)
    only_l = sorted(v for v in set(l) - set(w) if v not in known)
    return only_w, only_l

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) < 2: sys.exit(__doc__ if __doc__ else 'rows_parity.py WIN_ROWS LIN_ROWS [--known FILE]')
    w, l = load(args[0]), load(args[1])
    known = {}
    if '--known' in sys.argv:
        for line in open(sys.argv[sys.argv.index('--known') + 1], encoding='utf-8'):
            if line.strip() and not line.startswith('#'):
                a, _, why = line.rstrip('\n').partition('\t'); known[int(a, 16)] = why
    print('rows: Windows %d, Linux %d' % (len(w), len(l)))
    only_w, only_l = differ(w, l, known)
    by = lambda vs, d: collections.Counter(d[v] for v in vs).most_common(10)
    if only_w: print('  on Windows only: %d, by module %s, first %s' % (len(only_w), by(only_w, w), ' '.join('%08X' % v for v in only_w[:12])))
    if only_l: print('  on Linux only: %d, by module %s, first %s' % (len(only_l), by(only_l, l), ' '.join('%08X' % v for v in only_l[:12])))
    gone = sorted(v for v in known if (v in w) != (v in l))
    if gone: print('  known differences (not counted): %d' % len(gone))
    # plant: one row of both lists taken out of the Linux side must show as a difference
    both = sorted(set(w) & set(l) - set(known))
    caught = False
    if both:
        pl = dict(l); pl.pop(both[len(both) // 2])
        caught = bool(differ(w, pl, known)[0])
    print('PARITY PLANT %s' % ('CAUGHT' if caught else 'MISSED'))
    n = len(only_w) + len(only_l)
    print('ROWS PARITY %s %d' % ('SAME' if not n else 'DIFFER', n))
    return 0 if caught and not n else 1

if __name__ == '__main__':
    sys.exit(main())
