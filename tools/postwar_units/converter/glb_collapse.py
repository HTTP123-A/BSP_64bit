"""Constrained endpoint collapse for beautify's static, packed Blender GLBs."""
import json, struct, shutil
from pathlib import Path
import numpy as np


def read(path):
    data = path.read_bytes()
    size = struct.unpack_from('<I', data, 12)[0]
    doc = json.loads(data[20:20+size])
    buf = data[28+size:]
    views = doc['bufferViews']
    blocks = [buf[v.get('byteOffset', 0):v.get('byteOffset', 0)+v['byteLength']] for v in views]
    arrays = []
    for a in doc['accessors']:
        i = a['bufferView']
        if a.get('byteOffset') or views[i].get('byteStride'):
            raise ValueError('Expected tightly packed Blender accessors')
        dtype = {5123:'<u2', 5125:'<u4', 5126:'<f4'}[a['componentType']]
        arrays.append(np.frombuffer(blocks[i], dtype).reshape(a['count'], -1))
    return doc, blocks, arrays


def write(path, doc, blocks, arrays):
    for a, x in zip(doc['accessors'], arrays):
        a['count'] = len(x)
        for k in ('min', 'max'):
            if k in a:
                a[k] = getattr(x, k)(axis=0).tolist()
        blocks[a['bufferView']] = x.tobytes()
    buf = bytearray()
    for v, block in zip(doc['bufferViews'], blocks):
        v.update(byteOffset=len(buf), byteLength=len(block))
        buf.extend(block)
        buf.extend(bytes(-len(buf) % 4))
    doc['buffers'][0]['byteLength'] = len(buf)
    header = json.dumps(doc, separators=(',', ':')).encode()
    header += b' ' * (-len(header) % 4)
    path.write_bytes(struct.pack('<4s4I', b'glTF', 2, 28+len(header)+len(buf), len(header), 0x4E4F534A)
                     + header + struct.pack('<I4s', len(buf), b'BIN\0') + buf)


def edges(f, n):
    e = np.sort(f[:, [0,1,1,2,2,0]].reshape(-1,2), axis=1)
    key, count = np.unique(e[:,0]*n+e[:,1], return_counts=True)
    return np.column_stack(divmod(key, n)), count


def normals(p):
    return np.cross(p[:,1]-p[:,0], p[:,2]-p[:,0])


def simplify(x, f, target, limit):
    # Never move either end of a non-two-face edge.
    n = len(x)
    locked = np.zeros(n, bool)
    radius = np.zeros(n)
    rows = np.arange(len(f))
    e, count = edges(f, n)
    locked[e[count != 2]] = True
    for _ in range(48):
        budget = (len(f)-target)//2
        if budget <= 0:
            break
        e, count = edges(f, n)
        locked[e[count != 2]] = True
        e = np.vstack((e, e[:,::-1]))
        a, b = e[~locked[e[:,0]]].T
        if not len(a):
            break
        # Rank by local plane error plus a small edge length penalty.
        normal = normals(x[f])
        normal /= np.maximum(np.linalg.norm(normal, axis=1, keepdims=True), 1e-30)
        q = np.zeros((n,3,3))
        for col in f.T:
            np.add.at(q, col, normal[:,:,None]*normal[:,None,:])
        d = x[a]-x[b]
        cost = np.einsum('ij,ijk,ik->i', d, q[a], d) + .015*(d*d).sum(1)
        distance = np.linalg.norm(d, axis=1)
        valid = distance + radius[a] <= limit
        a, b, cost = a[valid], b[valid], cost[valid]
        around = [[] for _ in range(n)]
        for i, face in enumerate(f.tolist()):
            for v in face:
                around[v].append(i)
        remap = np.arange(n)
        busy = np.zeros(n, bool)
        chosen = []
        for k in cost.argsort():
            u, v = a[k], b[k]
            if busy[u] or busy[v]:
                continue
            ring = set(f[around[u]].ravel())
            other = set(f[around[v]].ravel())
            # Link condition, including tetrahedra (no duplicate surviving face).
            if len(ring & other) != 4:
                continue
            if len(ring) == 4 and any(set(face) == ring-{u} for face in f[around[v]]):
                continue
            busy[list(ring)] = True
            remap[u] = v
            chosen.append(u)
            if len(chosen) == budget:
                break
        if not chosen:
            break
        g = remap[f]
        keep = (g[:,0]!=g[:,1]) & (g[:,1]!=g[:,2]) & (g[:,0]!=g[:,2])
        # Reject flips, severe folds and zero-area results in parallel.
        new = normals(x[g])
        bad = keep & ((normal*new).sum(1) <= .55*np.linalg.norm(new, axis=1))
        reject = np.unique(f[bad])
        reject = reject[remap[reject] != reject]
        remap[reject] = reject
        if len(reject) == len(chosen):
            break
        g = remap[f]
        keep = (g[:,0]!=g[:,1]) & (g[:,1]!=g[:,2]) & (g[:,0]!=g[:,2])
        moved = np.flatnonzero(remap != np.arange(n))
        to = remap[moved]
        radius[to] = np.maximum(radius[to], radius[moved]+np.linalg.norm(x[moved]-x[to], axis=1))
        f, rows = g[keep], rows[keep]
    return f, rows


def geometry(data):
    doc, _, arrays = data
    parts = {}
    for node in doc['nodes']:
        if set(node) - {'name','mesh','translation','extras'}:
            raise ValueError('Unsupported transform or hierarchy')
        for i, p in enumerate(doc['meshes'][node['mesh']]['primitives']):
            x = arrays[p['attributes']['POSITION']].astype(float)
            f = arrays[p['indices']].reshape(-1,3).astype(np.int64)
            parts[node['name'].removesuffix('_LOD2'), i] = (x + node.get('translation',[0,0,0]), f)
    return parts


def boundary(parts):
    result = {}
    for name, (x, f) in parts.items():
        x, ids = np.unique(x, axis=0, return_inverse=True)
        e, counts = edges(ids.ravel()[f], len(x))
        result[name] = x[e[counts == 1]]
    return result


def length(bounds):
    return float(sum(np.linalg.norm(e[:,0]-e[:,1], axis=1).sum() for e in bounds.values()))


def triangles(parts):
    return np.concatenate([x[f] for x,f in parts.values()])


def mask(t, size):
    # Intersect triangle edges with pixel-centre scanlines, fill paired spans.
    a = t.reshape(-1,2)
    b = t[:,[1,2,0]].reshape(-1,2)
    lo = np.clip(np.ceil(np.minimum(a[:,1], b[:,1])),0,size).astype(int)
    hi = np.clip(np.ceil(np.maximum(a[:,1], b[:,1])),0,size).astype(int)
    count = hi-lo
    idx = np.repeat(np.arange(len(a)), count)
    y = np.arange(len(idx)) + (lo-count.cumsum()+count)[idx]
    delta = b[idx]-a[idx]
    x = a[idx,0]+(y-a[idx,1])*delta[:,0]/delta[:,1]
    order = np.lexsort((x, y, idx//3))
    x = np.clip(np.ceil(x[order]),0,size).astype(int)
    diff = np.zeros((size,size+1), np.int32)
    np.add.at(diff, (y[order[::2]], x[::2]), 1)
    np.add.at(diff, (y[order[1::2]], x[1::2]), -1)
    return diff[:,:size].cumsum(1) != 0


def compare(ref, test, size=640):
    left, right = boundary(ref), boundary(test)
    same = left.keys() == right.keys() and all(np.array_equal(left[k],right[k]) for k in left)
    a, b = triangles(ref), triangles(test)
    views = {}
    pictures = []
    for label, axes in zip(('top','bottom','front','back','left','right'), [(0,2),(0,2),(0,1),(0,1),(2,1),(2,1)]):
        p = a[:,:,axes]
        low, high = p.min((0,1)), p.max((0,1))
        scale = (size-8)/(high-low).max()
        flip = [-1 if label in ('bottom','back','right') else 1,-1]
        def project(t):
            return mask((t[:,:,axes]-(low+high)/2)*scale*flip+(size-1)/2, size)
        m, n = project(a), project(b)
        views[label] = dict(coverage=float((m & n).sum()/m.sum()), iou=float((m & n).sum()/(m | n).sum()))
        pictures.append((m,n))
    ok = same and all(v['coverage'] >= .98 and v['iou'] >= .96 for v in views.values())
    return dict(ok=ok, boundary_identical=same, open_length=[length(left),length(right)],
                triangles=[len(a),len(b)], views=views), pictures


def build(src, dst, target, fraction=.008):
    src, dst = Path(src), Path(dst)
    doc, blocks, arrays = read(src)
    ref = geometry((doc, blocks, arrays))
    limit = np.ptp(triangles(ref).reshape(-1,3), axis=0).max()*fraction
    total = sum(len(f) for x,f in ref.values())
    tmp = dst.with_suffix('.candidate.glb')
    for node in doc['nodes']:
        node['name'] += '_LOD2'
    for mesh in doc['meshes']:
        for p in mesh['primitives']:
            i = p['indices']
            f = arrays[i].reshape(-1,3).astype(np.int64)
            x = arrays[p['attributes']['POSITION']].astype(float)
            # Collapse geometric vertices together across normal/atlas splits.
            # Keep the surviving face corners on their original UV islands.
            points, ids = np.unique(x, axis=0, return_inverse=True)
            g, rows = simplify(points, ids.ravel()[f], max(40, round(len(f)*target/total)), limit)
            used, inv = np.unique(f[rows], return_inverse=True)
            arrays[i] = inv.astype(arrays[i].dtype).reshape(-1,1)
            for j in p['attributes'].values():
                arrays[j] = arrays[j][used]
            arrays[p['attributes']['POSITION']][inv.reshape(-1,3)] = points[g]
    write(tmp, doc, blocks, arrays)
    check, pictures = compare(ref, geometry(read(tmp)))
    if not check['ok']:
        if fraction > .00025 and check["boundary_identical"]:
            return build(src, dst, target, fraction/2)
        raise ValueError(check)
    check['max_displacement'] = float(limit)
    check['vertices'] = sum(len(x) for x,f in geometry(read(tmp)).values())
    backup = dst.with_stem(dst.stem+'_1223b')
    if dst.exists() and not backup.exists():
        shutil.copy2(dst, backup)
    tmp.replace(dst)
    return check, pictures
