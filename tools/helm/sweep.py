"""sweep.py BEFORE_DIR AFTER_DIR - the before / after table of check (c) (tools/helm/a40_sweep.sh fetch): per mission the last HELM STAT line of
each run (groundings, land contacts, bows under water, ships counted), totals, and the missions that got worse. Exit 0 when the after total of
groundings + land contacts is lower than before (or both 0), 1 when it is not, 2 without data. Logs that never reached MISSION RESULT are listed."""
import glob, os, re, sys

STAT = re.compile(r'HELM STAT t (\d+) ships (\d+) groundings (\d+) land (\d+) bowdown (\d+) guard turns (\d+) stops (\d+)')


def read(d):
    out = {}
    for p in sorted(glob.glob(os.path.join(d, '*.log'))):
        last, played = None, False
        for line in open(p, encoding='latin1', errors='replace'):
            m = STAT.search(line)
            if m: last = tuple(int(x) for x in m.groups())
            if 'MISSION RESULT' in line: played = True
        out[os.path.basename(p)[:-4]] = (last, played)
    return out


def main(a):
    if len(a) != 2: print(__doc__); return 2
    b, f = read(a[0]), read(a[1])
    if not b or not f: print('NO DATA'); return 2
    tot = {'b': [0] * 4, 'f': [0] * 4}
    worse, unplayed = [], []
    print('%-10s %28s   %28s' % ('mission', 'before: ground land bow ships', 'after: ground land bow ships'))
    for m in sorted(set(b) | set(f)):
        rb, rf = b.get(m, (None, False)), f.get(m, (None, False))
        if not (rb[1] and rf[1]): unplayed.append(m)
        vb = (rb[0][2], rb[0][3], rb[0][4], rb[0][1]) if rb[0] else None
        vf = (rf[0][2], rf[0][3], rf[0][4], rf[0][1]) if rf[0] else None
        if vb and vf:
            for i in range(4): tot['b'][i] += vb[i]; tot['f'][i] += vf[i]
            if vf[0] + vf[1] > vb[0] + vb[1]: worse.append(m)
        print('%-10s %28s   %28s' % (m, '%5d %5d %5d %5d' % vb if vb else '-', '%5d %5d %5d %5d' % vf if vf else '-'))
    print('TOTAL      before groundings %d land %d bowdown %d (ships %d) | after groundings %d land %d bowdown %d (ships %d)' % tuple(tot['b'] + tot['f']))
    print('worse after: %s' % (' '.join(worse) or 'none'))
    print('not played to the end in both: %s' % (' '.join(unplayed) or 'none'))
    sb, sf = tot['b'][0] + tot['b'][1], tot['f'][0] + tot['f'][1]
    ok = sf < sb or (sb == 0 and sf == 0)
    print('%s sweep: groundings + land contacts %d -> %d' % ('PASS' if ok else 'FAIL', sb, sf))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
