# nanread.py r4_ipc.h trace.rec : draws whose bound shader READS a constant register that holds NaN (CTAB of the trace's own bytecode)
# Run on Linux: python3 nanread.py src/x64/d3d9/r4_ipc.h traces/trace.rec  (16/12 trace 20261213_105440_f6518: 0 of 189,775 draws read a NaN register)
import re, struct, sys, hashlib, math, collections
h = open(sys.argv[1]).read(); body = h[h.index('enum Op : uint16_t {'):]; body = body[:body.index('};')]
ops = {}; n = None
for l in body.split('\n'):
    m = re.match(r'\s*(OP_\w+)\s*(?:=\s*(\d+))?\s*,', l)
    if m: n = int(m.group(2)) if m.group(2) else n + 1; ops[m.group(1)] = n
O = {v: k for k, v in ops.items()}
def ctab(b):
    i = 4
    while i < len(b):
        tok = struct.unpack_from('<I', b, i)[0]
        if tok & 0xFFFF == 0xFFFE:
            n = tok >> 16; data = b[i + 4:i + 4 + n * 4]
            if data[:4] == b'CTAB':
                c = data[4:]; _, _, _, cnt, info = struct.unpack_from('<5I', c, 0); out = []
                for k in range(cnt):
                    name, rs, ri, rc, _, _, _ = struct.unpack_from('<IHHHHII', c, info + 20 * k)
                    if rs == 2: out.append((ri, rc, c[name:c.index(b'\0', name)].decode()))
                return out
            i += 4 + n * 4
        else: break
    return []
d = open(sys.argv[2], 'rb').read(); p = 0; vs = ps = 0; frame = 0; reads = {}; nm = {}; nanv = set(); nanp = set(); bad = collections.Counter(); ex = {}
DRAW = {'OP_DRAW', 'OP_DRAW_IDX', 'OP_DRAW_UP', 'OP_DRAW_IDX_UP'}; ndraw = 0
while p + 8 <= len(d):
    op, fl, size = struct.unpack_from('<HHI', d, p)
    if size < 8: break
    name = O.get(op, '?'); b = p + 8
    if name == 'OP_CREATE_SHADER':
        sid, st, nb, _ = struct.unpack_from('<4I', d, b); bc = d[b + 16:b + 16 + nb]; reads[sid] = ctab(bc); nm[sid] = hashlib.sha1(bc).hexdigest()[:12]
    elif name == 'OP_SET_VS': vs = struct.unpack_from('<I', d, b)[0]
    elif name == 'OP_SET_PS': ps = struct.unpack_from('<I', d, b)[0]
    elif name == 'OP_FRAME_END': frame += 1
    elif name in ('OP_SET_VSC', 'OP_SET_PSC'):
        start, cnt = struct.unpack_from('<2I', d, b); S = nanv if name == 'OP_SET_VSC' else nanp
        for i in range(cnt):
            f = struct.unpack_from('<4f', d, b + 8 + 16 * i)
            (S.add if any(math.isnan(x) for x in f) else S.discard)(start + i)
    elif name in DRAW:
        ndraw += 1
        for sid, S, st in ((vs, nanv, 'vs'), (ps, nanp, 'ps')):
            for ri, rc, pn in reads.get(sid, []):
                hit = [r for r in range(ri, ri + rc) if r in S]
                if hit: k = (st, nm.get(sid), pn, tuple(hit)); bad[k] += 1; ex.setdefault(k, frame)
    p += (size + 7) & ~7
print('frames', frame, 'draws', ndraw, 'draws reading NaN:', sum(bad.values()))
for k, c in bad.most_common(30): print(c, k, 'first frame', ex[k])
