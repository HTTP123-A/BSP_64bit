"""quick.py UNIT WORKDIR TEXDIR OUT.jpg [LOD] VIEW.. - rough picture without Blender: points strewn over the triangles, nearest wins, atlas colours, one light.  Back faces are drawn red (the game does not draw them).
VIEW = x,y,z,width,azimuth,elevation (azimuth 0 = seen from the bow, 90 = from starboard).  With the guns of ship.pkl on their slots (MOUNTS), a grey stand-in otherwise."""
import importlib, os, pickle, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
from PIL import Image
import kit
Image.MAX_IMAGE_PIXELS = None


def soup(unit, work, tex, L):
    m = importlib.import_module(unit); D = pickle.load(open(os.path.join(work, 'ship.pkl'), 'rb'))[L]; im = np.asarray(Image.open(os.path.join(tex, 'pw_%s_c.png' % unit)).convert('RGB')); P, N, C = [], [], []
    def put(q, W=None, own=True):
        a, n = q['P'], q['N']; a, n = (a @ W[0] + W[1], n @ W[0]) if W else (a, n); T = q['T']; P.append(a[T]); N.append(n[T].mean(1)); u = q['U0'][T].mean(1) % 1; C.append(im[(u[:, 1] * im.shape[0]).astype(int) % im.shape[0], (u[:, 0] * im.shape[1]).astype(int) % im.shape[1]] if own else np.full((len(T), 3), 112))
    [put(q) for q in D[0].values()]; [put(q, own=False) for q in D[1].values()]
    for n, (g, y) in m.MOUNTS.items(): [put(q, (kit.rot(y), kit.V(*m.SLOTS[n]))) for q in D[2][g][0].values()]
    return np.vstack(P), np.vstack(N), np.vstack(C).astype(float)


def picture(P, N, C, v, W=950, H=540, per=2.2):
    x, y, z, w, az, el = v; a, e = np.radians(az), np.radians(el); d = np.array([np.sin(a) * np.cos(e), np.sin(e), np.cos(a) * np.cos(e)]); r = np.cross(d, (0, 1, 0)); r /= np.linalg.norm(r); r = r if True else -r; u = np.cross(r, d); u = u if u[1] > 0 else -u; s = W / w
    Q = np.stack([(P - (x, y, z)) @ r * s + W / 2, H / 2 - (P - (x, y, z)) @ u * s, (P - (x, y, z)) @ d], -1); k = (Q[..., 0].max(1) > 0) & (Q[..., 0].min(1) < W) & (Q[..., 1].max(1) > 0) & (Q[..., 1].min(1) < H); Q, n, c, G = Q[k], N[k], C[k], P[k]
    ar = .5 * np.abs((Q[:, 1, 0] - Q[:, 0, 0]) * (Q[:, 2, 1] - Q[:, 0, 1]) - (Q[:, 1, 1] - Q[:, 0, 1]) * (Q[:, 2, 0] - Q[:, 0, 0])); el_ = np.linalg.norm(Q[:, 1, :2] - Q[:, 0, :2], axis=1) + np.linalg.norm(Q[:, 2, :2] - Q[:, 0, :2], axis=1); num = np.minimum(np.ceil(ar * per * 2 + el_ * 1.5 + 1), 400000).astype(int); i = np.repeat(np.arange(len(Q)), num); R = np.random.RandomState(1).rand(len(i), 2).astype('f4'); f = R.sum(1) > 1; R[f] = 1 - R[f]
    p = Q[i, 0] + (Q[i, 1] - Q[i, 0]) * R[:, :1] + (Q[i, 2] - Q[i, 0]) * R[:, 1:]; X, Y = p[:, 0].astype(int), p[:, 1].astype(int); ok = (X >= 0) & (X < W) & (Y >= 0) & (Y < H); X, Y, z_, i = X[ok], Y[ok], p[ok, 2], i[ok]
    fn = np.cross(G[:, 1] - G[:, 0], G[:, 2] - G[:, 0]); back = fn @ d < 0; L = np.array((.45, .8, .35)); L /= np.linalg.norm(L); sh = .42 + .75 * np.clip(n @ L, 0, 1); col = np.where(back[:, None], (225, 30, 30), np.clip(c * sh[:, None] * 1.15, 0, 255)); o = np.argsort(z_, kind='stable'); im = np.full((H, W, 3), (165, 180, 196), 'u1'); im[Y[o], X[o]] = col[i[o]]; return im


if __name__ == '__main__':
    a = sys.argv[1:]; L = int(a.pop(4)) if len(a) > 4 and ',' not in a[4] else 0; S = soup(a[0], a[1], a[2], L); I = [picture(*S, tuple(map(float, v.split(',')))) for v in a[4:]]; I += [np.zeros_like(I[0])] * (len(I) % 2); Image.fromarray(np.vstack([np.hstack(I[i:i + 2]) for i in range(0, len(I), 2)])).save(a[3], quality=88)
