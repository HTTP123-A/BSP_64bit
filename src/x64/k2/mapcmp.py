# mapcmp.py OLD.map NEW.map : objects of two boot.map files (public symbols per object, counted), sections and the image size. Read only.
import collections, re, sys
def read(p):
    objs, secs, f = collections.Counter(), {}, 0
    for l in open(p, errors='replace'):
        m = re.match(r'\s*(\w{4}):(\w{8})\s+(\w{8})H\s+(\S+)\s+(CODE|DATA)', l)
        if m: secs[m[4]] = secs.get(m[4], 0) + int(m[3], 16); continue
        m = re.match(r'\s*\w{4}:\w{8}\s+\S+\s+[0-9a-f]{16}\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', l)
        if m: objs[m[1].lower()] += 1
    return objs, secs
a, sa = read(sys.argv[1]); b, sb = read(sys.argv[2])
print('objects with symbols: old %d, new %d' % (len(a), len(b)))
print('only old:', sorted(set(a) - set(b))[:40]); print('only new:', sorted(set(b) - set(a))[:40])
ch = [(o, a[o], b[o]) for o in sorted(set(a) & set(b)) if a[o] != b[o]]
print('same object, other symbol count: %d' % len(ch)); [print('  %s %d -> %d' % x) for x in ch[:40]]
print('symbols: old %d new %d' % (sum(a.values()), sum(b.values())))
for s in sorted(set(sa) | set(sb), key=lambda s: -max(sa.get(s, 0), sb.get(s, 0)))[:12]: print('  %-22s %12d -> %12d  %+d' % (s, sa.get(s, 0), sb.get(s, 0), sb.get(s, 0) - sa.get(s, 0)))
