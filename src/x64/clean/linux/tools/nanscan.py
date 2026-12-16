# nanscan.py r4_ipc.h trace.rec : every constant upload holding NaN -> frame, register, stage, bound vs/ps (id + sha1 of bytecode), the values; summary by shader pair
import re, struct, sys, hashlib, math, collections
h = open(sys.argv[1]).read(); body = h[h.index('enum Op : uint16_t {'):]; body = body[:body.index('};')]
ops = {}; n = None
for l in body.split('\n'):
    m = re.match(r'\s*(OP_\w+)\s*(?:=\s*(\d+))?\s*,', l)
    if m: n = int(m.group(2)) if m.group(2) else n + 1; ops[m.group(1)] = n
O = {v: k for k, v in ops.items()}
d = open(sys.argv[2], 'rb').read(); p = 0; vs = ps = 0; frame = 0; sh = {}; stage = {}; hits = collections.Counter(); first = {}
while p + 8 <= len(d):
    op, fl, size = struct.unpack_from('<HHI', d, p)
    if size < 8: break
    name = O.get(op, '?'); b = p + 8
    if name == 'OP_CREATE_SHADER':
        sid, st, nb, _ = struct.unpack_from('<4I', d, b); sh[sid] = hashlib.sha1(d[b + 16:b + 16 + nb]).hexdigest()[:12]; stage[sid] = st
    elif name == 'OP_SET_VS': vs = struct.unpack_from('<I', d, b)[0]
    elif name == 'OP_SET_PS': ps = struct.unpack_from('<I', d, b)[0]
    elif name == 'OP_FRAME_END': frame += 1
    elif name in ('OP_SET_VSC', 'OP_SET_PSC'):
        start, cnt = struct.unpack_from('<2I', d, b)
        for i in range(cnt):
            f = struct.unpack_from('<4f', d, b + 8 + 16 * i)
            if any(math.isnan(x) for x in f):
                k = (name[-3:], start + i, sh.get(vs, '?%d' % vs), sh.get(ps, '?%d' % ps)); hits[k] += 1
                first.setdefault(k, (frame, start, cnt, f))
    p += (size + 7) & ~7
print('ops', len(ops), 'frames', frame)
for k, c in hits.most_common(40): print(c, k, 'first', first[k])
