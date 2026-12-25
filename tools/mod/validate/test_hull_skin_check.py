"""Self test of hull_skin_check on a synthetic hull (no game data): python -B test_hull_skin_check.py
A 40 x 10 x 6 m box hull, outward winding and normals. Planted defects must be caught, the clean box must pass."""
import os, sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hull_skin_check as H


def box(L=40.0, W=10.0, Hh=6.0, n=4):
    """closed box, each face n x n quads (2 tris each), every face its own vertices (like a stream), outward normals"""
    P, N, U, T = [], [], [], []
    faces = [(np.array([1.0, 0, 0]), 1), (np.array([-1.0, 0, 0]), 1), (np.array([0, 1.0, 0]), 1), (np.array([0, -1.0, 0]), 1), (np.array([0, 0, 1.0]), 1), (np.array([0, 0, -1.0]), 1)]
    ext = np.array([W / 2, Hh / 2, L / 2])
    for nrm, _ in faces:
        ax = int(np.argmax(np.abs(nrm)))
        a, b = [i for i in range(3) if i != ax]
        base = len(P)
        for i in range(n + 1):
            for j in range(n + 1):
                p = np.zeros(3)
                p[ax] = nrm[ax] * ext[ax]
                p[a] = (i / n * 2 - 1) * ext[a]
                p[b] = (j / n * 2 - 1) * ext[b]
                P.append(p); N.append(nrm); U.append([i / n * 0.5 + 0.25, j / n * 0.5 + 0.25])
        for i in range(n):
            for j in range(n):
                v = [base + i * (n + 1) + j, base + (i + 1) * (n + 1) + j, base + (i + 1) * (n + 1) + j + 1, base + i * (n + 1) + j + 1]
                for tri in ((v[0], v[1], v[2]), (v[0], v[2], v[3])):
                    p = [P[k] for k in tri]
                    if np.dot(np.cross(p[1] - p[0], p[2] - p[0]), nrm) < 0:
                        tri = (tri[0], tri[2], tri[1])
                    T.append(tri)
    return np.array(P), np.array(N), np.array(U), np.array(T)


def skin(P, N, U, T):
    return H.Skin(P, N, U, T, np.zeros(len(T), int), None)


def soup(S):
    p = S.P[S.T]
    return p[:, 0], p[:, 1] - p[:, 0], p[:, 2] - p[:, 0]


def main():
    P, N, U, T = box()
    S = skin(P, N, U, T)
    assert not H.find_holes(S), "clean box has no hole"
    assert not len(H.find_flipped(S, soup(S))), "clean box has no flipped face"
    assert H.find_coplanar(S)[0] < 2.0, "clean box has no coplanar overlap"
    # 1. missing triangle in a long side (the Kongo wedge)
    side = [t for t in range(len(T)) if abs(np.cross(P[T[t][1]] - P[T[t][0]], P[T[t][2]] - P[T[t][0]])[0]) > 1 and P[T[t]][:, 0].min() > 4]
    t = side[3]
    keep = np.ones(len(T), bool); keep[t] = False
    S1 = skin(P, N, U, T[keep])
    hs = H.find_holes(S1)
    assert len(hs) == 1 and hs[0]["planar"], hs
    assert H.ray_escapes(hs[0]["centre"], hs[0]["ref"], *soup(S1)) is np.True_ or H.ray_escapes(hs[0]["centre"], hs[0]["ref"], *soup(S1)), "hole is open to outside"
    # 2. flipped triangle: winding reversed, vertex normals stay outward
    T2 = T.copy(); T2[side[5]] = T2[side[5]][[0, 2, 1]]
    S2 = skin(P, N, U, T2)
    assert len(H.find_flipped(S2, soup(S2))) == 1
    # 3. duplicated triangle (z-fight)
    T3 = np.concatenate([T, T[[side[0], side[1], side[2]]]])
    S3 = skin(P, N, U, T3)
    assert H.find_coplanar(S3)[0] >= 2.0
    # 4. the fill: triangulate the hole polygon, winding follows the neighbours
    tr = H.triangulate(S1.Pw[hs[0]["verts"]], hs[0]["normal"])
    assert len(tr) == 1
    print("PASS hull_skin_check self test (hole, flipped, coplanar, fill)")


if __name__ == "__main__":
    main()
