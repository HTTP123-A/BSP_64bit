r"""GLB (game\<unit>\*_LOD0/1/2.glb) -> game MMOD, by re-using a stock template MMOD of the same role.
The template keeps its hierarchy (node names + Notes the game classes look for), AnimationChannels, Aux points, GeomMesh and
ConvexObject; Mesh resources are rebuilt from the GLB nodes; points/hulls are mapped from the template box onto the new box.
python -B conv.py cfg\<unit>.json        (game frame: left-handed, x right, y up, z nose; glTF x is mirrored)"""
import sys, os, json, struct, copy, re
import numpy as np
import mmodio, glb, paths
from mmodio import Chunk

ROOT, GAME = paths.PACK, paths.GAME   # GLB source, stock game data (paths.py: environment variables)
OUT = paths.OUT   # converted output root (mmod/<unit>/..., sheets/)
_s = lambda x: struct.pack('<I', len(x)) + x.encode('cp1252')
MESHES = ('mesh', 'matrixindexedmesh')


# ------------------------------------------------------------------ vertex streams / meshes
def enc_stream(fmt, P, N, UV, B=None):
    """UV: [n, 2] for every texture coordinate of the format, or [n, 4] = first and second (light map / camouflage) pair"""
    nu = 0; UV4 = np.asarray(UV)
    n = len(P); ms, dt = mmodio.stream_layout(fmt); raw = np.zeros(n, dt); cv = np.zeros((len(ms), 2, 4), '<f4'); cv[:, 0] = 1
    q = lambda a, s, o: np.clip(np.round((a - o) / s * 32767), -32767, 32767).astype('<i2')
    for i, m in enumerate(ms):
        e = 'e%d' % i; k, kind, nc = m[1], m[2] or 'c', int(m[3] or 4)
        if k == 'p':
            lo, hi = P.min(0), P.max(0); c = (lo + hi) / 2; h = np.maximum((hi - lo) / 2, 1e-3) * 1.0005
            cv[i, 0] = [*h, 0]; cv[i, 1] = [*c, 1]; raw[e] = np.c_[q(P, h, c), np.zeros(n, '<i2')]
        elif k == 'n':
            Nn = N / np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
            if kind == 'ubn': cv[i, 0] = [2, 2, 2, 0]; cv[i, 1] = [-1, -1, -1, 1]; raw[e] = np.c_[np.round((Nn + 1) / 2 * 255), np.zeros(n)].astype('u1')
            else: cv[i, 0] = [1, 1, 1, 0]; cv[i, 1] = [0, 0, 0, 1]; raw[e] = np.c_[Nn, np.zeros(n)][:, :nc].astype(dt[e].base)
        elif k == 'u':
            UV = UV4[:, 2 * nu:2 * nu + 2] if UV4.shape[1] >= 2 * nu + 2 else UV4[:, :2]; nu += 1
            lo, hi = UV.min(0), UV.max(0); c = (lo + hi) / 2; h = np.maximum((hi - lo) / 2, 1e-3) * 1.0005
            if kind == 'ssn': cv[i, 0] = [*h, 1, 1]; cv[i, 1] = [*c, 0, 0]; raw[e] = q(UV, h, c)
            else: raw[e] = UV[:, :nc].astype(dt[e].base)
        elif k == 'c': raw[e] = 255
        elif k == 'i': raw[e] = np.zeros((n, nc)) if B is None else np.c_[np.asarray(B, float).reshape(-1, 1), np.zeros((n, nc - 1))]
        else: raise ValueError('element %s not supported' % m[0])
    return [Chunk('VertexStream', data=struct.pack('<I', n) + _s(fmt) + raw.tobytes()), Chunk('CompressedVertexFormatData', data=cv.tobytes())]


def sphere(P):
    lo, hi = P.min(0), P.max(0); c = (lo + hi) / 2; return np.r_[c, np.linalg.norm(P - c, axis=1).max()].astype('<f4').tobytes()


def mk_subset(tmpl, shader, tex, sid, T, P):
    kids = [Chunk('Texture', data=_s(t) + struct.pack('<I', i)) for i, t in enumerate(tex)]; out = []; done = False
    for k in tmpl.kids:
        n = k.name.lower()
        if n == 'texture':
            if not done: out += kids; done = True
        elif n == 'vertexstreamindex': out.append(Chunk(k.name, data=struct.pack('<I', sid)))
        elif n == 'boundingsphere': out.append(Chunk(k.name, data=sphere(P)))
        else: out.append(Chunk(k.name, data=k.data, head=k.head, kids=k.kids))
    if not done and kids:
        out = out[:1] + kids + out[1:]
    if not any(k.name.lower() == 'vertexstreamindex' for k in out): out.insert(0, Chunk('VertexStreamIndex', data=struct.pack('<I', sid)))
    u = np.unique(T)
    return Chunk('Subset', head=struct.pack('<5I', 5, int(u[0]), int(u[-1] - u[0] + 1), 0, len(T)) + _s(shader), kids=out)


def mk_mesh(tmpl, streams, subs, phases, wm=None):
    """streams: list of (fmt, P, N, UV, B); subs: list of (tmplSubset, shader, tex, sid, T[k,3] abs index into stream sid);
    phases: [(from, to, first, last)] or None."""
    kids = []; allp = []
    for fmt, P, N, UV, B in streams:
        assert len(P) <= 65535, 'stream has %d vertices' % len(P); kids += enc_stream(fmt, P, N, UV, B); allp.append(P)
    idx = []; i0 = 0; ss = []
    for tsub, sh, tex, sid, T in subs:
        T = np.asarray(T, int).reshape(-1, 3); P = streams[sid][1]
        c = mk_subset(tsub, sh, tex, sid, T, P[np.unique(T)])
        c.head = c.head[:12] + struct.pack('<I', i0) + c.head[16:]; ss.append(c); idx.append(T.ravel()); i0 += T.size
    I = np.concatenate(idx); assert I.max() < 65536
    A = np.vstack(allp)
    kids.append(Chunk('Indices', data=struct.pack('<II', len(I), 101) + I.astype('<u2').tobytes()))
    kids.append(Chunk('BoundingSphere', data=sphere(A)))
    kids.append(Chunk('BoundingBox', data=np.r_[A.min(0), A.max(0)].astype('<f4').tobytes()))
    kids += ss
    if phases: kids.append(Chunk('LODPhases', data=struct.pack('<I', len(phases)) + b''.join(struct.pack('<ffII', *p) for p in phases)))
    if wm is not None: kids.append(Chunk('WeightMapNames', data=b''.join(_s(w) for w in wm)))
    return Chunk(tmpl.name, head=tmpl.head, kids=kids)


# ------------------------------------------------------------------ model editing
class Edit:
    def __init__(self, path):
        self.m = mmodio.Model(path); self.res = self.m.root.one('Resource').kids; self.hier = self.m.root.one('Hierarchy').kids

    def item(self, name):
        i = self.m.byname.get(name)
        if i is None: raise KeyError('template has no item %r: %s' % (name, [d['name'] for d in self.m.items]))
        return i

    def res_of(self, i, kind=None):
        return [r for r in self.m.items[i]['res'] if kind is None or self.res[r].name.lower() in kind]

    def set_matrix(self, i, M):
        it = self.m.items[i]; c = it['chunk'].one('Matrix'); c.data = np.asarray(M, '<f4').tobytes(); it['m'] = np.asarray(M, 'f8')
        self.rebuild_world()

    def rebuild_world(self):
        for d in self.m.items:
            p = d['parent']; d['w'] = d['m'] @ self.m.items[p]['w'] if p >= 0 else d['m']

    def set_res(self, i, lst):
        it = self.m.items[i]; ch = it['chunk']
        old = [k for k in ch.kids if k.name.lower() == 'resource']
        new = [Chunk(old[0].name if old else 'Resource', data=struct.pack('<i', r)) for r in lst]
        kids = []; done = False
        for k in ch.kids:
            if k.name.lower() == 'resource':
                if not done: kids += new; done = True
            else: kids.append(k)
        if not done: kids += new
        ch.kids = kids; it['res'] = list(lst)

    def add_res(self, chunk):
        self.res.append(chunk); return len(self.res) - 1

    def gc(self):
        """drop resources no item uses; renumber."""
        used = sorted({r for d in self.m.items for r in d['res']}); mp = {o: n for n, o in enumerate(used)}
        self.m.root.one('Resource').kids[:] = [self.res[o] for o in used]; self.res = self.m.root.one('Resource').kids
        for i, d in enumerate(self.m.items): self.set_res(i, [mp[r] for r in d['res']])

    def save(self, path):
        fit_spheres(self.m.root, path); os.makedirs(os.path.dirname(path), exist_ok=True); mmodio.save(path, self.m.root)


def fit_spheres(root, path):
    """pw_polish 23.12: the engine hides a part at the screen edge, picks its LOD and fades it by the BoundingSphere of its hierarchy node
    (scene_walk.cpp drawOwnMesh). The template's spheres stayed (Vampire:Bow 13 m for an 83 m hull), so a node whose sphere does not hold its new
    mesh gets the mesh's own ball; groups grow round their children. Rule = tools/mod/bounds/node_bounds.py (game_validate.py checks it)."""
    for d in ('bounds', 'validate'):
        q = paths.REPO + 'tools/mod/' + d
        if q not in sys.path: sys.path.append(q)
    import node_bounds, hierarchy
    rel = path.replace('\\', '/').lower().split('/models/')[-1]; nodes = root.one('Hierarchy').kids; res = root.one('Resource').kids; done = []
    for i, nm, a, b, kind in node_bounds.measure_nodes(root, rel)[0]:   # own ball: centre of the mesh box (rigid meshes; skinned ones only grow)
        ms = [res[struct.unpack('<I', x.data)[0]] for x in nodes[i].find('Resource')]
        ms = [c for c in ms if c.name.lower() in MESHES]
        if kind != 'mesh' or any(c.name.lower() != 'mesh' for c in ms): continue
        A = np.vstack([p for c in ms for _, p in hierarchy.vertices(c, [])]); c0 = (A.min(0) + A.max(0)) / 2
        nodes[i].one('BoundingSphere').data = struct.pack('<4f', *c0, 0.0)
    for _ in range(8):
        rows = node_bounds.measure_nodes(root, rel)[0]
        if not rows: return done
        for i, nm, a, b, kind in rows:
            s = nodes[i].one('BoundingSphere'); s.data = s.data[:12] + struct.pack('<f', b); done.append((nm, a, b))
    raise SystemExit('fit_spheres: %s does not settle: %s' % (path, rows[:3]))


def anim_shift(c, delta):
    """AnimationChannels: add delta to every Position.X/Y/Z key value. Layout: chunks; ChannelAnimation payload =
    string channel, u32 a, u32 b, then AnimationKey chunks (f32 time, f32 value, ...)."""
    b = bytearray(c.data)

    def chunks(o, e):
        while o + 4 <= e:
            n = struct.unpack_from('<I', b, o)[0]; nm = bytes(b[o + 4:o + 4 + n]).decode('latin1'); sz = struct.unpack_from('<I', b, o + 4 + n)[0]
            yield nm, o + 8 + n, o + 8 + n + sz; o = o + 8 + n + sz
    for nm, p, e in chunks(0, len(b)):
        if nm != 'ChannelAnimation': continue
        n = struct.unpack_from('<I', b, p)[0]; ch = bytes(b[p + 4:p + 4 + n]).decode('latin1'); q = p + 4 + n + 8
        if not ch.startswith('Position.'): continue
        ax = 'XYZ'.index(ch[-1])
        for kn, kp, ke in chunks(q, e):
            if kn == 'AnimationKey': v = struct.unpack_from('<f', b, kp + 4)[0]; struct.pack_into('<f', b, kp + 4, v + delta[ax])
    c.data = bytes(b)


def map_geom(c, f, version):
    """GeomMesh: map vertex positions with f."""
    b = bytearray(c.data); o = 0; ne = struct.unpack_from('<I', b, o)[0]; o += 4
    for _ in range(ne): n = struct.unpack_from('<I', b, o)[0]; o += 8 + n
    nv = struct.unpack_from('<I', b, o)[0]; o += 4
    P = np.frombuffer(bytes(b[o:o + 12 * nv]), '<f4').reshape(-1, 3).astype('f8'); b[o:o + 12 * nv] = f(P).astype('<f4').tobytes(); c.data = bytes(b)


def map_convex(c, f, fn, version):
    b = bytearray(c.data); o = 4 if version >= 12 else 0

    def lst(o): n = struct.unpack_from('<I', b, o)[0]; return o + 4 + 4 * n
    nv = struct.unpack_from('<I', b, o)[0]; o += 4
    for _ in range(nv):
        p = np.frombuffer(bytes(b[o:o + 12]), '<f4').astype('f8')[None]; b[o:o + 12] = f(p).astype('<f4').tobytes(); o += 12
        o = lst(lst(lst(o)))
    nf = struct.unpack_from('<I', b, o)[0]; o += 4
    for _ in range(nf):
        p = np.frombuffer(bytes(b[o:o + 12]), '<f4').astype('f8')[None]; b[o:o + 12] = fn(p).astype('<f4').tobytes(); o += 12
        o = lst(lst(o))
    ne = struct.unpack_from('<I', b, o)[0]; o += 4 + 20 * ne
    nd = struct.unpack_from('<I', b, o)[0]; o += 4
    D = np.frombuffer(bytes(b[o:o + 12 * nd]), '<f4').reshape(-1, 3).astype('f8'); b[o:o + 12 * nd] = fn(D).astype('<f4').tobytes()
    c.data = bytes(b)


def map_aux(c, f):
    p = c.one('Points'); P = np.frombuffer(p.data, '<f4').reshape(-1, 3).astype('f8'); p.data = f(P).astype('<f4').tobytes()


def aux_kind(c):
    return mmodio._str(c.one('Identifier').data, 0)[0]


# ------------------------------------------------------------------ unit data
def load_unit(tag, drop=()):
    L = []
    for l in range(3):
        # pw_polish 23.12: the pack's LOD2 GLBs were rebuilt watertight (lod2fix, scripts/lod2.py, boundary + 6-view coverage checked),
        # so the far LOD comes from game/<unit>/<unit>_LOD2.glb again; the old _lod/ collapse-from-LOD1 fallback is only used with PW_LOD2_FALLBACK=1
        alt = ROOT + 'mmod/%s/_lod/%s_LOD%d.glb' % (tag, tag, l)
        use_alt = os.environ.get('PW_LOD2_FALLBACK') == '1' and os.path.exists(alt)
        # pw_polish 23.12 (helper D): Codex's watertight LOD2s cost MORE than LOD1 (8-26k tris); tools/lod2_far.py rebuilds the far LOD
        # within 0.6 x LOD1 (open edges never grow, 6-view coverage >= 98 %) into PW_LOD2_DIR; used when present (lod_check.py checks the MMOD)
        far = paths.LOD2 + '%s_LOD2.glb' % tag
        if l == 2 and not use_alt and os.path.exists(far): alt, use_alt = far, True
        o, J = glb.load(alt if use_alt else ROOT + 'game/%s/%s_LOD%d.glb' % (tag, tag, l))
        L.append({re.sub(r'_LOD\d$', '', k): glb.to_game(v) for k, v in o.items() if re.sub(r'_LOD\d$', '', k) not in drop})
    return L


def sub_tris(d, mask):
    """part of node d with the triangles in mask; compact vertices."""
    T = d['T'][mask]; u, inv = np.unique(T, return_inverse=True)
    return dict(P=d['P'][u], N=d['N'][u], UV=d['UV'][u], T=inv.reshape(-1, 3), origin=d['origin'])


def cat(parts):
    P, N, U, T, o = [], [], [], [], 0
    for d in parts:
        if d is None or len(d['T']) == 0: continue
        P.append(d['P']); N.append(d['N']); U.append(d['UV']); T.append(d['T'] + o); o += len(d['P'])
    if not P: return None
    return dict(P=np.vstack(P), N=np.vstack(N), UV=np.vstack(U), T=np.vstack(T))


def to_dds(png, out, size=2048, unit=None):
    """png -> DXT1 DDS with full mips. pw_polish 23.12 (helper C): per-unit tone from cfg\\tone.json (tone.py) applied first, so the
    used texels match the stock units' linear brightness; unit = from the out path (mmod/<unit>/models/textures/...) unless given."""
    import io
    from PIL import Image
    import tone
    im = Image.open(png).convert('RGB')
    if im.size[0] > size: im = im.resize((size, size * im.size[1] // im.size[0]), Image.LANCZOS)
    im, te = tone.apply_unit(im, unit or tone.unit_from_out(out))
    if te: print('  tone', unit or tone.unit_from_out(out), 'gain %.4g gamma %.4g' % (te.get('gain', 1), te.get('gamma', 1)))
    w, h = im.size; lv, data = 0, []
    def dxt1(i): bb = io.BytesIO(); i.convert('RGBA').save(bb, 'DDS', pixel_format='DXT1'); return bb.getvalue()[128:]
    while True:
        lw, lh = max(w >> lv, 1), max(h >> lv, 1); l = im if lv == 0 else im.resize((lw, lh), Image.LANCZOS)
        data.append(dxt1(l.resize((max(lw, 4), max(lh, 4))) if lw < 4 or lh < 4 else l)); lv += 1
        if lw == 1 and lh == 1: break
    hdr = bytearray(128); hdr[0:4] = b'DDS '
    struct.pack_into('<7I', hdr, 4, 124, 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000 | 0x80000, h, w, len(data[0]), 0, lv)
    struct.pack_into('<2I4s', hdr, 76, 32, 0x4, b'DXT1'); struct.pack_into('<I', hdr, 108, 0x1000 | 0x8 | 0x400000)
    os.makedirs(os.path.dirname(out), exist_ok=True); open(out, 'wb').write(bytes(hdr) + b''.join(data))


def template_box(E, skip=('crew',)):
    lo = np.full(3, 1e9); hi = -lo
    for i, d in enumerate(E.m.items):
        for r in d['res']:
            c = E.res[r]
            if c.name.lower() not in MESHES: continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            for s in subs:
                if s['shader'].startswith(('soldiers', 'rotoralpha')) or (lods and s is not None and False): continue
                if lods and not (lods[0][2] <= subs.index(s) <= lods[0][3]): continue
                _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)
                if len(T) == 0: continue
                P = mmodio.xf(a['p'][np.unique(T), :3], d['w'])[:, :3]; lo = np.minimum(lo, P.min(0)); hi = np.maximum(hi, P.max(0))
    return lo, hi


def boxmap(lo_t, hi_t, lo_n, hi_n):
    s = (hi_n - lo_n) / np.maximum(hi_t - lo_t, 1e-6)
    return (lambda P: lo_n + (P - lo_t) * s), (lambda Nn: (lambda r: r / np.maximum(np.linalg.norm(r, axis=1, keepdims=True), 1e-9))(Nn / s)), s


def components(d):
    from scipy.sparse import coo_matrix
    from scipy.sparse.csgraph import connected_components
    P, T = d['P'], d['T']; w = np.unique(np.round(P * 1000).astype(int), axis=0, return_inverse=True)[1].ravel(); TT = w[T]; n = w.max() + 1
    e = np.r_[TT[:, [0, 1]], TT[:, [1, 2]]]
    return connected_components(coo_matrix((np.ones(len(e)), (e[:, 0], e[:, 1])), (n, n)), directed=False)[1][TT[:, 0]]


def merge_wide(L, node, into='body', min_span=0.6):
    """move the connected pieces of `node` that span >= min_span in x (wing panels cut by a store box) into `into`; drop the rest."""
    for Ld in L:
        if node not in Ld: continue
        d = Ld.pop(node); lab = components(d); keep = np.zeros(len(d['T']), bool)
        for l in np.unique(lab):
            q = d['P'][d['T'][lab == l]].reshape(-1, 3)
            if np.ptp(q[:, 0]) >= min_span: keep |= lab == l
        if keep.any(): Ld[into] = cat([Ld[into], sub_tris(d, keep)]) | {'origin': Ld[into]['origin']}
