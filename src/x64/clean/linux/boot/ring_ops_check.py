# ring_ops_check.py WINDOWS LINUX [--plant OP] - L20.1 ring parity: the packet OPs the game sent to its renderer during the same mission
# (d3d9.ini ops_file=, d3d9/ring.cpp: "op 0x1B2 N" lines while the mission clock ran 0..ops_until) on Windows and on Linux must be the same SET.
# Counts differ (frame rate, timing) and are only shown. An OP only one side sends = a feature one platform lacks (wake, sea scene, weather,
# particles ...): RING OPS DIFFER, exit 1. --plant OP drops that OP from the Linux list first: the check must then say RING OPS PLANT CAUGHT.
# Last line: "RING OPS SAME (N kinds)" / "RING OPS DIFFER ..." / "RING OPS PLANT CAUGHT|MISSED".
import re, sys
NAMES = {0x1A0: 'frame packet range', 0x1A1: 'frame packet frame', 0x1A2: 'frame packet cascade', 0x1B0: 'particle def', 0x1B1: 'particle quads',
         0x1B2: 'ship wake', 0x1B4: 'splash foam', 0x1B5: 'sea scene', 0x1B6: 'island life', 0x1B8: 'weather fx', 0x1BA: 'hull decals',
         0x1BC: 'night light', 0x1BD: 'flag instances', 0x1BE: 'flag texture', 0x180: 'ocean spectrum', 0x181: 'ocean time', 0x182: 'ocean drop'}


def load(p):
    ops, end = {}, None
    for l in open(p, encoding='utf-8', errors='replace'):
        m = re.match(r'op 0x([0-9A-Fa-f]+) (\d+)', l)
        if m: ops[int(m[1], 16)] = int(m[2])
        elif l.startswith('ops end'): end = l.strip()
    if end is None: sys.exit('RING OPS INFRA: %s has no "ops end" line (the mission did not reach ops_until, or no ops_file)' % p)
    return ops, end


def name(op): return '0x%03X%s' % (op, ' (%s)' % NAMES[op] if op in NAMES else '')


def main(a):
    w, we = load(a[0]); l, le = load(a[1]); plant = None
    if '--plant' in a:
        plant = int(a[a.index('--plant') + 1], 16); l.pop(plant, None); print('plant: OP %s dropped from the Linux list' % name(plant))
    print('windows: %d kinds (%s)\nlinux:   %d kinds (%s)' % (len(w), we, len(l), le))
    only_w, only_l = sorted(set(w) - set(l)), sorted(set(l) - set(w))
    for op in sorted(set(w) | set(l)):
        print('  %-32s windows %9s  linux %9s%s' % (name(op), w.get(op, '-'), l.get(op, '-'), '   <- only ' + ('Windows' if op in only_w else 'Linux') if op in only_w or op in only_l else ''))
    same = not only_w and not only_l
    if plant is not None:
        print('RING OPS PLANT ' + ('CAUGHT' if not same else 'MISSED')); return 0 if not same else 1
    if same: print('RING OPS SAME (%d kinds)' % len(w)); return 0
    print('RING OPS DIFFER: only Windows %s; only Linux %s' % (' '.join(map(name, only_w)) or '-', ' '.join(map(name, only_l)) or '-')); return 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
