# objsize.py OLD.map NEW.map : code bytes (section 0001) per object, from the distance to the next public symbol; biggest differences. Read only.
import re, sys, collections
def read(p):
    s = []
    for l in open(p, errors='replace'):
        m = re.match(r'\s*0001:([0-9a-f]{8})\s+(\S+)\s+[0-9a-f]{16}\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', l)
        if m: s.append((int(m[1], 16), m[3].split(':')[-1].lower(), m[2]))
    s.sort(); out = collections.Counter(); sym = {}
    for (a, o, n), (b, _, _) in zip(s, s[1:]): out[o] += b - a; sym[(o, n)] = b - a
    return out, sym
a, sa = read(sys.argv[1]); b, sb = read(sys.argv[2])
d = sorted(((b[o] - a[o], o) for o in set(a) | set(b)), reverse=True)
print('total', sum(a.values()), '->', sum(b.values()), sum(b.values()) - sum(a.values()))
for x, o in d[:15]: print('%+9d %s' % (x, o))
print('...'); [print('%+9d %s' % (x, o)) for x, o in d[-5:]]
kd = sum(v for (o, n), v in sb.items() if n.startswith('k3_')); print('k3_ thunks bytes', kd, 'count', sum(1 for (o, n) in sb if n.startswith('k3_')))
