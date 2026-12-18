// dyn_collide.cpp - xem dyn_collide.h. Toan bo tinh toan trung gian o double (Dyn worker chay x87 PC53).
#include "dyn_collide.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>

namespace dync {

V3 normalize(V3 a) {
    const double l = std::sqrt(len2(a));
    return l > 0 ? a * (1.0 / l) : a;
}

Xf Xf::from(const float* f) {
    Xf x;
    x.r[0] = v3(f); x.r[1] = v3(f + 3); x.r[2] = v3(f + 6); x.t = v3(f + 9);
    return x;
}
Xf Xf::then(const Xf& o) const {
    Xf x;
    for (int i = 0; i < 3; ++i) x.r[i] = o.dir(r[i]);
    x.t = o.point(t);
    return x;
}
Xf Xf::inverse() const {
    // M hang r[i]; p' = M^T p + t  (p cot)  =>  p = (M^T)^-1 (p' - t)
    const double a = r[0].x, b = r[1].x, c = r[2].x, d = r[0].y, e = r[1].y, f = r[2].y, g = r[0].z, h = r[1].z,
                 k = r[2].z;   // A = M^T
    const double det = a * (e * k - f * h) - b * (d * k - f * g) + c * (d * h - e * g);
    const double id = det != 0 ? 1.0 / det : 0.0;
    // inv(A) theo hang
    const double i00 = (e * k - f * h) * id, i01 = (c * h - b * k) * id, i02 = (b * f - c * e) * id;
    const double i10 = (f * g - d * k) * id, i11 = (a * k - c * g) * id, i12 = (c * d - a * f) * id;
    const double i20 = (d * h - e * g) * id, i21 = (b * g - a * h) * id, i22 = (a * e - b * d) * id;
    // p = inv(A) p' + (-inv(A) t); doi ve dang hang: q' = qx*R0 + qy*R1 + qz*R2 + T voi Ri = cot i cua inv(A)
    Xf x;
    x.r[0] = {i00, i10, i20}; x.r[1] = {i01, i11, i21}; x.r[2] = {i02, i12, i22};
    x.t = -(x.r[0] * t.x + x.r[1] * t.y + x.r[2] * t.z);
    return x;
}

bool Terrain::sample(int i, int j, float mult, float bias, double& h) const {
    if (i < 0 || j < 0 || uint32_t(i) >= dump_cols || uint32_t(j) >= dump_rows) return false;
    const size_t k = size_t(j) * dump_cols + size_t(i);
    if ((k + 1) * elem > data.size()) return false;
    if (mode == 0 && elem == 4) { float v; memcpy(&v, &data[k * 4], 4); h = v; return true; }
    if (mode == 1 && elem == 2) {
        uint16_t u; memcpy(&u, &data[k * 2], 2);
        h = u == 0xFFFF ? -1000.0 : double(float(float(u) * mult) + bias);
        return true;
    }
    h = 0;
    return true;
}

void Scene::relink() {
    for (auto& b : bodies) b.man.clear();
    for (int m = 0; m < int(man.size()); ++m) {
        if (man[m].a >= 0) bodies[man[m].a].man.push_back(m);
        if (man[m].b >= 0 && man[m].b != man[m].a) bodies[man[m].b].man.push_back(m);
    }
}

// ------------------------------------------------------------------ file
namespace {
template <class T> bool rd(FILE* f, T& v) { return fread(&v, sizeof v, 1, f) == 1; }
template <class T> void wr(FILE* f, const T& v) { fwrite(&v, sizeof v, 1, f); }
}  // namespace

bool read_capture(const char* path, std::vector<Frame>& frames, Library& lib, std::string& err) {
    FILE* f = fopen(path, "rb");
    if (!f) { err = "khong mo duoc file"; return false; }
    Legacy32_DynCapFileHeader h;
    if (!rd(f, h) || h.magic != DYNCAP_MAGIC || h.version != DYNCAP_VERSION ||
        h.sizeof_body != sizeof(Legacy32_DynCapBody) || h.sizeof_shape != sizeof(Legacy32_DynCapShape) ||
        h.sizeof_manifold != sizeof(Legacy32_DynCapManifold)) {
        err = "header sai (magic/version/kich thuoc struct)"; fclose(f); return false;
    }
    Legacy32_DynCapChunk c;
    while (rd(f, c)) {
        const long start = ftell(f);
        if (c.type == DC_FRAME) {
            Frame fr;
            if (!rd(f, fr.w)) break;
            if (fr.w.n_body > 100000 || fr.w.n_shape > 400000 || fr.w.n_manifold > 400000) { err = "frame qua lon"; break; }
            fr.bodies.resize(fr.w.n_body); fr.shapes.resize(fr.w.n_shape); fr.man.resize(fr.w.n_manifold);
            if (fr.w.n_body && fread(fr.bodies.data(), sizeof(Legacy32_DynCapBody), fr.w.n_body, f) != fr.w.n_body) break;
            if (fr.w.n_shape && fread(fr.shapes.data(), sizeof(Legacy32_DynCapShape), fr.w.n_shape, f) != fr.w.n_shape) break;
            if (fr.w.n_manifold && fread(fr.man.data(), sizeof(Legacy32_DynCapManifold), fr.w.n_manifold, f) != fr.w.n_manifold) break;
            frames.push_back(std::move(fr));
        } else if (c.type == DC_HULL) {
            Legacy32_DynCapHull hh;
            if (!rd(f, hh) || hh.n_vert > 1000000) break;
            Hull& H = lib.hulls[hh.key];
            memcpy(H.box, hh.box, sizeof H.box);
            H.v.resize(hh.n_vert);
            for (auto& v : H.v) { float q[4]; if (fread(q, 16, 1, f) != 1) break; v = {q[0], q[1], q[2]}; }
        } else if (c.type == DC_TERRAIN) {
            Legacy32_DynCapTerrain th;
            if (!rd(f, th)) break;
            Terrain& T = lib.terrains[th.key];
            T.cols = th.cols; T.rows = th.rows; T.mode = th.mode; T.elem = th.elem_bytes;
            T.dump_cols = th.dump_cols; T.dump_rows = th.dump_rows;
            T.data.resize(size_t(c.bytes) - sizeof th);
            if (!T.data.empty() && fread(T.data.data(), T.data.size(), 1, f) != 1) break;
        }
        fseek(f, start + long(c.bytes), SEEK_SET);   // bo qua chunk la / phan du
    }
    fclose(f);
    return true;
}

bool write_header(FILE* f) {
    Legacy32_DynCapFileHeader h = {DYNCAP_MAGIC, DYNCAP_VERSION, sizeof(Legacy32_DynCapBody), sizeof(Legacy32_DynCapShape),
                                   sizeof(Legacy32_DynCapManifold), {0, 0, 0}};
    return fwrite(&h, sizeof h, 1, f) == 1;
}
void write_frame(FILE* f, const Frame& fr) {
    Legacy32_DynCapWorld w = fr.w;
    w.n_body = uint32_t(fr.bodies.size()); w.n_shape = uint32_t(fr.shapes.size()); w.n_manifold = uint32_t(fr.man.size());
    Legacy32_DynCapChunk c = {DC_FRAME, uint32_t(sizeof w + w.n_body * sizeof(Legacy32_DynCapBody) +
                                                 w.n_shape * sizeof(Legacy32_DynCapShape) + w.n_manifold * sizeof(Legacy32_DynCapManifold))};
    wr(f, c); wr(f, w);
    if (w.n_body) fwrite(fr.bodies.data(), sizeof(Legacy32_DynCapBody), w.n_body, f);
    if (w.n_shape) fwrite(fr.shapes.data(), sizeof(Legacy32_DynCapShape), w.n_shape, f);
    if (w.n_manifold) fwrite(fr.man.data(), sizeof(Legacy32_DynCapManifold), w.n_manifold, f);
}
void write_hull(FILE* f, uint32_t key, const Hull& h) {
    Legacy32_DynCapHull hh = {key, uint32_t(h.v.size()), {}};
    memcpy(hh.box, h.box, sizeof hh.box);
    Legacy32_DynCapChunk c = {DC_HULL, uint32_t(sizeof hh + 16 * h.v.size())};
    wr(f, c); wr(f, hh);
    for (auto& v : h.v) { float q[4] = {float(v.x), float(v.y), float(v.z), 0}; fwrite(q, 16, 1, f); }
}
void write_terrain(FILE* f, uint32_t key, const Terrain& t) {
    Legacy32_DynCapTerrain th = {key, t.cols, t.rows, t.mode, t.elem, t.dump_cols, t.dump_rows};
    Legacy32_DynCapChunk c = {DC_TERRAIN, uint32_t(sizeof th + t.data.size())};
    wr(f, c); wr(f, th);
    if (!t.data.empty()) fwrite(t.data.data(), t.data.size(), 1, f);
}

Scene make_scene(const Frame& fr, const Library& lib) {
    Scene s;
    s.w = fr.w;
    s.bodies.resize(fr.bodies.size());
    for (size_t i = 0; i < fr.bodies.size(); ++i) {
        s.bodies[i].c = fr.bodies[i];
        s.index[fr.bodies[i].key] = int(i);
    }
    s.shapes.resize(fr.shapes.size());
    for (size_t i = 0; i < fr.shapes.size(); ++i) {
        Shape& sh = s.shapes[i];
        sh.c = fr.shapes[i];
        if (sh.c.kind == DC_KIND_CONVEX) { auto it = lib.hulls.find(sh.c.data_key); if (it != lib.hulls.end()) sh.hull = &it->second; }
        if (sh.c.kind == DC_KIND_TERRAIN) { auto it = lib.terrains.find(sh.c.data_key); if (it != lib.terrains.end()) sh.terr = &it->second; }
        const int b = s.find(sh.c.body_key);
        if (b >= 0) s.bodies[b].shapes.push_back(int(i));
    }
    for (auto& m : fr.man) {
        Manifold M;
        M.a = s.find(m.a_key); M.b = s.find(m.b_key);
        M.friction = m.friction; M.restitution = m.restitution;
        M.count = std::min(std::max(m.count, 0), 4); M.mark = m.mark;
        memcpy(M.pt, m.pt, sizeof M.pt);
        if (M.a >= 0 && M.b >= 0) s.man.push_back(M);
    }
    s.relink();
    return s;
}

Frame to_frame(const Scene& s, uint32_t phase) {
    Frame fr;
    fr.w = s.w; fr.w.phase = phase;
    for (auto& b : s.bodies) fr.bodies.push_back(b.c);
    for (auto& sh : s.shapes) fr.shapes.push_back(sh.c);
    for (auto& m : s.man) {
        Legacy32_DynCapManifold o = {};
        o.a_key = s.bodies[m.a].c.key; o.b_key = s.bodies[m.b].c.key;
        o.friction = m.friction; o.restitution = m.restitution; o.count = m.count; o.mark = int16_t(m.mark);
        memcpy(o.pt, m.pt, sizeof o.pt);
        fr.man.push_back(o);
    }
    return fr;
}

namespace {
using clk = std::chrono::steady_clock;
double us_since(clk::time_point t) { return std::chrono::duration<double, std::micro>(clk::now() - t).count(); }

Xf body_xf(const Body& b) { return Xf::from(b.c.xf); }

void remove_point(Manifold& m, int i) {   // 0xC4BB4E: diem cuoi chep de len diem i
    --m.count;
    if (i != m.count) m.pt[i] = m.pt[m.count];
}
}  // namespace

// ------------------------------------------------------------------ ManifoldUpdate 0xC549D0 / 0xC4B9B0
void manifold_update(Scene& s, Stats& st) {
    const auto t0 = clk::now();
    for (auto& m : s.man) {
        const Body& A = s.bodies[m.a];
        const Body& B = s.bodies[m.b];
        if ((A.c.flags & B.c.flags & 0x10) != 0) continue;     // ca hai ngu: giu nguyen
        const Xf xa = body_xf(A), xb = body_xf(B);
        for (int i = 0; i < m.count;) {
            Legacy32_DynCapPoint& p = m.pt[i];
            const V3 wb = xb.point(v3(p.lb)), wa = xa.point(v3(p.la));
            const V3 d = {float(wa.x - wb.x), float(wa.y - wb.y), float(wa.z - wb.z)};
            const V3 n = v3(p.n);
            const float depth = float(dot(n, d));
            p.depth = depth;
            if (-0.02f > depth) { remove_point(m, i); ++st.points_dropped; continue; }   // 0xD7A320 = -0.02f
            const V3 t = d - n * double(depth);
            if (!(0.0025f > float(len2(t)))) { remove_point(m, i); ++st.points_dropped; continue; }   // 0xD7A2D8
            ++i;
        }
    }
    s.man.erase(std::remove_if(s.man.begin(), s.man.end(), [](const Manifold& m) { return m.count == 0; }), s.man.end());
    s.relink();
    st.us_update += us_since(t0);
}

// ------------------------------------------------------------------ broadphase
void broadphase(Scene& s, std::vector<std::pair<int, int>>& pairs, Stats& st, const Options& o) {
    const auto t0 = clk::now();
    struct E { double lo; int b; };
    std::vector<E> ends;
    std::vector<V3> mn(s.bodies.size()), mx(s.bodies.size());
    for (int i = 0; i < int(s.bodies.size()); ++i) {
        Body& b = s.bodies[i];
        if (!(b.c.flags & 8) || b.shapes.empty()) continue;   // khong co proxy
        if ((b.c.flags & 0x10) && o.use_proxy_for_sleeping) {   // ngu: giu AABB cu cua proxy
            mn[i] = v3(b.c.proxy); mx[i] = v3(b.c.proxy + 3);
        } else {                                               // 0xC5715C: hop local quay bao thu
            const Xf x = body_xf(b);
            const V3 lo = v3(b.c.box), hi = v3(b.c.box + 3);
            const V3 c = (lo + hi) * 0.5, h = (hi - lo) * 0.5;
            const V3 wc = x.point(c);
            const V3 wh = {std::fabs(x.r[0].x) * h.x + std::fabs(x.r[1].x) * h.y + std::fabs(x.r[2].x) * h.z,
                           std::fabs(x.r[0].y) * h.x + std::fabs(x.r[1].y) * h.y + std::fabs(x.r[2].y) * h.z,
                           std::fabs(x.r[0].z) * h.x + std::fabs(x.r[1].z) * h.y + std::fabs(x.r[2].z) * h.z};
            store(b.c.proxy, wc - wh); store(b.c.proxy + 3, wc + wh);   // proxy luu float (0xC57404)
            mn[i] = v3(b.c.proxy); mx[i] = v3(b.c.proxy + 3);
        }
        ends.push_back({mn[i].x, i});
    }
    std::sort(ends.begin(), ends.end(), [](const E& a, const E& b) { return a.lo < b.lo || (a.lo == b.lo && a.b < b.b); });
    pairs.clear();
    for (size_t i = 0; i < ends.size(); ++i) {
        const int a = ends[i].b;
        for (size_t j = i + 1; j < ends.size() && ends[j].lo <= mx[a].x; ++j) {
            const int b = ends[j].b;
            if (mn[b].y > mx[a].y || mn[a].y > mx[b].y || mn[b].z > mx[a].z || mn[a].z > mx[b].z) continue;
            const Body &A = s.bodies[a], &B = s.bodies[b];
            if (A.is_static() && B.is_static()) continue;               // SAP: chi cap co it nhat mot dong
            if ((A.c.flags & B.c.flags & 0x10) != 0) continue;           // 0xC576E0: ca hai ngu bi bo
            pairs.push_back({std::min(a, b), std::max(a, b)});
        }
    }
    std::sort(pairs.begin(), pairs.end());
    st.pairs += int(pairs.size());
    st.us_broad += us_since(t0);
}

// ------------------------------------------------------------------ narrowphase
namespace {
struct Cand { V3 la, lb, n; };   // diem local tren body A, body B, phap tuyen the gioi (A -> B)

struct ShapeW {                  // shape trong toa do the gioi
    const Shape* s;
    Xf x;                        // shape -> the gioi
    V3 c;                        // tam
    V3 support(V3 d) const {
        switch (s->c.kind) {
        case DC_KIND_SPHERE: return c + normalize(d) * double(s->c.p[0]);
        case DC_KIND_BOX: {
            V3 p = x.t;
            for (int i = 0; i < 3; ++i) p = p + x.r[i] * ((dot(x.r[i], d) >= 0 ? 1.0 : -1.0) * double(s->c.p[i]));
            return p;
        }
        case DC_KIND_CONVEX: {
            V3 best = x.t; double bd = -1e300;
            if (s->hull)
                for (auto& v : s->hull->v) { const V3 w = x.point(v); const double k = dot(w, d); if (k > bd) { bd = k; best = w; } }
            return best;
        }
        }
        return c;
    }
    void vertices(std::vector<V3>& out) const {
        out.clear();
        if (s->c.kind == DC_KIND_CONVEX && s->hull) for (auto& v : s->hull->v) out.push_back(x.point(v));
        if (s->c.kind == DC_KIND_BOX)
            for (int k = 0; k < 8; ++k)
                out.push_back(x.point({(k & 1 ? 1.0 : -1.0) * s->c.p[0], (k & 2 ? 1.0 : -1.0) * s->c.p[1], (k & 4 ? 1.0 : -1.0) * s->c.p[2]}));
        if (s->c.kind == DC_KIND_SPHERE) out.push_back(c + V3{0, -double(s->c.p[0]), 0});
    }
};

constexpr double kExeShiftX = 0.01;   // 0xC5328D: fld [esi+30h]; fadd qword [D7A358h] (0.01) - tinh tien x the gioi cua shape A

ShapeW shape_world(const Shape& s, const Xf& bx) {
    ShapeW w;
    w.s = &s;
    w.x = Xf::from(s.c.xf).then(bx);
    w.c = w.x.t;
    if (s.c.kind == DC_KIND_CONVEX && s.hull)
        w.c = w.x.point(V3{(s.hull->box[0] + s.hull->box[3]) * 0.5, (s.hull->box[1] + s.hull->box[4]) * 0.5, (s.hull->box[2] + s.hull->box[5]) * 0.5});
    return w;
}

// GJK khoang cach tren A - B (nhu 0xC51EF0 tra 0 = tach): tra khoang cach (0 neu chong lan).
// Tap truc co dinh cua axis_search khong du cho hull xien (lang tru lech IJN01 3326C998 -> lun gia 500 m).
namespace {
V3 closest_seg(const V3* s, int& n, V3* keep) {          // diem gan goc nhat tren doan s0 s1
    const V3 a = s[0], b = s[1], ab = b - a;
    const double d = len2(ab), t = d > 0 ? std::clamp(-dot(a, ab) / d, 0.0, 1.0) : 0.0;
    if (t <= 0) { keep[0] = a; n = 1; return a; }
    if (t >= 1) { keep[0] = b; n = 1; return b; }
    keep[0] = a; keep[1] = b; n = 2; return a + ab * t;
}
V3 closest_tri(const V3* s, int& n, V3* keep) {          // Ericson 5.1.5, P = goc
    const V3 a = s[0], b = s[1], c = s[2], ab = b - a, ac = c - a, ap = -a;
    const double d1 = dot(ab, ap), d2 = dot(ac, ap);
    if (d1 <= 0 && d2 <= 0) { keep[0] = a; n = 1; return a; }
    const V3 bp = -b; const double d3 = dot(ab, bp), d4 = dot(ac, bp);
    if (d3 >= 0 && d4 <= d3) { keep[0] = b; n = 1; return b; }
    const double vc = d1 * d4 - d3 * d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) { keep[0] = a; keep[1] = b; n = 2; return a + ab * (d1 / (d1 - d3)); }
    const V3 cp = -c; const double d5 = dot(ab, cp), d6 = dot(ac, cp);
    if (d6 >= 0 && d5 <= d6) { keep[0] = c; n = 1; return c; }
    const double vb = d5 * d2 - d1 * d6;
    if (vb <= 0 && d2 >= 0 && d6 <= 0) { keep[0] = a; keep[1] = c; n = 2; return a + ac * (d2 / (d2 - d6)); }
    const double va = d3 * d6 - d5 * d4;
    if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) {
        keep[0] = b; keep[1] = c; n = 2; return b + (c - b) * ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
    }
    const double den = 1.0 / (va + vb + vc);
    keep[0] = a; keep[1] = b; keep[2] = c; n = 3;
    return a + ab * (vb * den) + ac * (vc * den);
}
V3 closest_tet(const V3* s, int& n, V3* keep, bool& inside) {
    static const int F[4][4] = {{0, 1, 2, 3}, {0, 2, 3, 1}, {0, 3, 1, 2}, {1, 3, 2, 0}};
    inside = true;
    double best = 1e300; V3 bp; int bn = 0; V3 bk[3];
    for (auto& f : F) {
        const V3 a = s[f[0]], b = s[f[1]], c = s[f[2]], d = s[f[3]];
        const V3 nrm = cross(b - a, c - a);
        const double so = dot(-a, nrm), sd = dot(d - a, nrm);
        if (so * sd >= 0 && sd != 0) continue;           // goc cung phia dinh con lai voi mat nay
        inside = false;
        const V3 tri[3] = {a, b, c}; V3 k[3]; int m = 0;
        const V3 p = closest_tri(tri, m, k);
        if (len2(p) < best) { best = len2(p); bp = p; bn = m; for (int i = 0; i < m; ++i) bk[i] = k[i]; }
    }
    if (inside) return V3{};
    n = bn; for (int i = 0; i < bn; ++i) keep[i] = bk[i];
    return bp;
}
}   // namespace

// D = dich cua A tru dich cua B (0xC5328D: exe cong 0.01 vao tinh tien x cua shape A truoc GJK 0xC51EF0)
// pa/pb (co the null): diem gan nhat tren A, B chua dich khi tach (khoang cach > 0).
double gjk_distance(const ShapeW& A, const ShapeW& B, V3 D = V3{}, V3* pa = nullptr, V3* pb = nullptr) {
    V3 s[4], keep[4], sa[4], sb[4];                                    // sa/sb: diem support tren A, B (chua dich) cua dinh simplex
    const auto sup = [&](V3 d, int i) { sa[i] = A.support(d); sb[i] = B.support(-d); s[i] = sa[i] - sb[i] + D; };
    // diem gan nhat tren A, B = to hop trong tam cua dinh simplex s[0..k-1] cho v (0xC51EF0 tra 1: tach, co diem gan nhat)
    const auto closest = [&](int k, V3 v) {
        if (!pa) return;
        double w[3] = {1, 0, 0};
        if (k == 2) {
            const V3 e = s[1] - s[0]; const double l = len2(e);
            const double t = l > 0 ? std::clamp(dot(v - s[0], e) / l, 0.0, 1.0) : 0.0;
            w[0] = 1 - t; w[1] = t;
        } else if (k >= 3) {
            const V3 e0 = s[1] - s[0], e1 = s[2] - s[0], e2 = v - s[0];
            const double d00 = dot(e0, e0), d01 = dot(e0, e1), d11 = dot(e1, e1), d20 = dot(e2, e0), d21 = dot(e2, e1);
            const double den = d00 * d11 - d01 * d01;
            if (den != 0) { w[1] = (d11 * d20 - d01 * d21) / den; w[2] = (d00 * d21 - d01 * d20) / den; w[0] = 1 - w[1] - w[2]; }
            k = 3;
        }
        V3 a{}, b{};
        for (int i = 0; i < k; ++i) { a = a + sa[i] * w[i]; b = b + sb[i] * w[i]; }
        *pa = a; *pb = b;
    };
    int n = 1;
    V3 d = B.c - A.c;
    if (len2(d) < 1e-12) d = V3{1, 0, 0};
    sup(d, 0);
    V3 v = s[0];
    for (int it = 0; it < 64; ++it) {
        const double vv = len2(v);
        if (vv < 1e-12) return 0.0;
        sup(-v, n);
        const V3 w = s[n];
        if (vv - dot(v, w) <= 1e-9 * vv + 1e-12) { closest(n, v); return std::sqrt(vv); }   // khong tien them
        ++n;
        int m = 0; bool inside = false;
        V3 p;
        if (n == 2) p = closest_seg(s, m, keep);
        else if (n == 3) p = closest_tri(s, m, keep);
        else { p = closest_tet(s, m, keep, inside); if (inside) return 0.0; }
        if (len2(p) >= vv) { closest(n - 1, v); return std::sqrt(vv); }                       // so hoc: dung
        V3 ka[4], kb[4];
        for (int i = 0; i < m; ++i) {                                  // keep la ban chep cua s[j]: tim j de giu sa/sb
            int j = 0;
            while (j < n - 1 && !(s[j].x == keep[i].x && s[j].y == keep[i].y && s[j].z == keep[i].z)) ++j;
            ka[i] = sa[j]; kb[i] = sb[j];
        }
        for (int i = 0; i < m; ++i) { s[i] = keep[i]; sa[i] = ka[i]; sb[i] = kb[i]; }
        n = m; v = p;
    }
    closest(n, v);
    return std::sqrt(len2(v));
}

// Tim truc lun nho nhat tren tap truc ung vien (thay GJK/simplex 0xC51EF0 + quet 26 huong 0xC51C20).
// Moi lan cham tra 1 diem (nhu 0xC48BE0); manifold gom toi da 4 diem qua nhieu buoc.
// generic: cap co convex -> bo GJK chung cua exe (0x109EA48, vtable D7A1A8 -> 0xC535E0 -> 0xC53010): dich +0.01 x
// va tach trong bien thi lay diem gan nhat GJK. Cau/hop thuan dung bo rieng (C518D0, C48330, C49A30): khong dich.
// shiftA: A cua cap la A cua manifold (exe dich A cua manifold +0.01 x, 0xC5328D); khong thi dich B.
bool axis_search(const ShapeW& A, const ShapeW& B, const Xf& xa, const Xf& xb, const V3* hint, double margin, Cand& out, bool shiftA = true, bool generic = true) {
    const V3 off{generic ? kExeShiftX : 0.0, 0, 0}, D = shiftA ? off : -off;
    V3 ga, gb;
    const double dist = gjk_distance(A, B, D, &ga, &gb);
    if (dist > margin) return false;                                   // 0xC532A2: GJK tra 0 -> khong cham
    if (generic && dist * dist > 1e-8) {                              // 0xC53314: tach trong bien -> diem gan nhat GJK (0xC535C3 -> 0xC48BE0)
        if (shiftA) ga = ga + off; else gb = gb + off;
        const V3 nab = gb - ga;                                        // A -> B
        const Xf ia = xa.inverse(), ib = xb.inverse();
        out.la = ia.point(ga); out.lb = ib.point(gb); out.n = nab * (1.0 / std::sqrt(len2(nab)));
        return true;
    }
    std::vector<V3> axes;
    const V3 dc = B.c - A.c;
    if (len2(dc) > 1e-12) axes.push_back(normalize(dc));
    if (hint) axes.push_back(*hint);
    for (const ShapeW* S : {&A, &B})
        for (int i = -1; i <= 1; ++i)
            for (int j = -1; j <= 1; ++j)
                for (int k = -1; k <= 1; ++k) {
                    if (!i && !j && !k) continue;
                    axes.push_back(normalize(S->x.dir({double(i), double(j), double(k)})));
                }
    if (A.s->c.kind == DC_KIND_BOX && B.s->c.kind == DC_KIND_BOX)
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) { const V3 e = cross(A.x.r[i], B.x.r[j]); if (len2(e) > 1e-10) axes.push_back(normalize(e)); }
    if (B.s->c.kind == DC_KIND_SPHERE || A.s->c.kind == DC_KIND_SPHERE) {   // huong tu diem gan nhat toi tam cau
        const ShapeW& S = B.s->c.kind == DC_KIND_SPHERE ? B : A;
        const ShapeW& O = B.s->c.kind == DC_KIND_SPHERE ? A : B;
        const V3 q = O.support(S.c - O.c);
        if (len2(S.c - q) > 1e-12) axes.push_back(normalize(&S == &B ? S.c - q : q - S.c));
    }
    double best = 1e300; V3 bn;
    for (V3 n : axes) {
        if (len2(n) < 0.5) continue;
        if (dot(n, dc) < 0) n = -n;                                    // phap tuyen tu A sang B
        const double ov = dot(A.support(n), n) - dot(B.support(-n), n) + dot(D, n);   // max_A - min_B (co dich)
        if (ov < best) { best = ov; bn = n; }
        if (best < -margin) return false;                             // tach
    }
    if (best < -margin) return false;
    const Xf ia = xa.inverse(), ib = xb.inverse();
    if (generic) {   // 0xC53326..0xC535C3: sau quet, day B ra theo n (max(lun,0)+0.25, D7A348) -> GJK diem gan nhat; 2 lan
        const V3 offA = shiftA ? off : V3{}, offB = shiftA ? V3{} : off;
        V3 n = bn, pa, pb;
        double d = best;
        bool okp = false;
        for (int k = 0; k < 2; ++k) {
            const V3 S = n * ((d > 0 ? d : 0.0) + 0.25);
            V3 ga, gb;
            if (!(gjk_distance(A, B, D - S, &ga, &gb) > 0)) { okp = false; break; }   // van chong: giu ket qua quet
            pa = ga + offA;
            const V3 pbs = gb + offB + S, nn = pbs - pa;               // [1D8h]-[1C0h] tren B da day
            pb = pbs - S;
            const double l = std::sqrt(len2(nn));
            if (!(l > 0)) { okp = false; break; }
            n = nn * (1.0 / l); okp = true;
            d = dot(pa - pb, n);
        }
        if (okp) { out.la = ia.point(pa); out.lb = ib.point(pb); out.n = n; return true; }
    }
    V3 wa = A.support(bn), wb = B.support(-bn);
    if (shiftA) wa = wa + off; else wb = wb + off;                    // diem tren shape da dich, doi ve local bang bien doi that
    out.la = ia.point(wa); out.lb = ib.point(wb); out.n = bn;
    return true;
}

// dia hinh (kind 5) vs shape co dinh (0xC54530..): moi dinh duoi mat dia hinh -> 1 diem, toi da 8
int terrain_vs(const ShapeW& T, const ShapeW& O, const Xf& xt_body, const Xf& xo_body, bool terrain_is_a, Cand* out) {
    const Terrain* tr = T.s->terr;
    if (!tr) return -1;
    const float* p = T.s->c.p;   // cols rows sx sz mult bias mode
    const double sx = p[2], sz = p[3];
    if (sx <= 0 || sz <= 0) return 0;
    const Xf inv = T.x.inverse();
    const Xf ito = xo_body.inverse(), itt = xt_body.inverse();
    std::vector<V3> verts;
    O.vertices(verts);
    int n = 0;
    for (const V3& wv : verts) {
        if (n >= 8) break;
        const V3 l = inv.point(wv);
        const double gx = l.x / sx, gz = l.z / sz;
        if (!(gx >= 0) || !(gz >= 0) || gx > double(tr->cols) - 1 || gz > double(tr->rows) - 1) continue;
        const int i = int(gx), j = int(gz);
        double h00, h10, h01, h11;
        if (!tr->sample(i, j, p[4], p[5], h00) || !tr->sample(i + 1, j, p[4], p[5], h10) ||
            !tr->sample(i, j + 1, p[4], p[5], h01) || !tr->sample(i + 1, j + 1, p[4], p[5], h11)) continue;
        const double fx = gx - i, fz = gz - j;
        const double h = (h00 * (1 - fx) + h10 * fx) * (1 - fz) + (h01 * (1 - fx) + h11 * fx) * fz;
        if (l.y > h) continue;
        const double dhx = ((h10 - h00) * (1 - fz) + (h11 - h01) * fz) / sx;
        const double dhz = ((h01 - h00) * (1 - fx) + (h11 - h10) * fx) / sz;
        const V3 nl = normalize({-dhx, 1.0, -dhz});
        const V3 ns = normalize(T.x.dir(nl));                      // phap tuyen mat, huong len
        const V3 ws = T.x.point({l.x, h, l.z});
        Cand c;
        if (terrain_is_a) { c.la = itt.point(ws); c.lb = ito.point(wv); c.n = ns; }        // A = dia hinh: A -> B = huong len
        else { c.la = ito.point(wv); c.lb = itt.point(ws); c.n = -ns; }
        out[n++] = c;
    }
    return n;
}

float combine_friction(float a, float b) {   // 0xC44154: am thi thang (lay do lon), khong thi nhan
    if (a < 0) return -a;
    if (b < 0) return -b;
    return a * b;
}

int find_manifold(Scene& s, int a, int b) {
    for (int m : s.bodies[a].man)
        if ((s.man[m].a == a && s.man[m].b == b) || (s.man[m].a == b && s.man[m].b == a)) return m;
    Manifold M;
    M.a = a; M.b = b;
    s.man.push_back(M);
    const int m = int(s.man.size()) - 1;
    s.bodies[a].man.push_back(m);
    if (b != a) s.bodies[b].man.push_back(m);
    return m;
}

// 0xC3F760
void insert_point(Scene& s, Manifold& m, Cand c, Stats& st) {
    // manifold luu A/B theo thu tu luc tao; ung vien co the nguoc
    const double nn = len2(c.n);
    if (std::fabs(1.0 - nn) > 0.05) return;
    const Xf xa = body_xf(s.bodies[m.a]), xb = body_xf(s.bodies[m.b]);
    Legacy32_DynCapPoint p = {};
    store(p.n, c.n); store(p.la, c.la); store(p.lb, c.lb);
    p.depth = float(dot(c.n, xa.point(c.la) - xb.point(c.lb)));
    int k = 0;
    for (; k < m.count; ++k)                                 // 0xC3F650: gan trong 0.05 tren A hoac B
        if (len2(v3(m.pt[k].la) - c.la) < 0.0025 || len2(v3(m.pt[k].lb) - c.lb) < 0.0025) break;
    if (k < m.count) {
        memcpy(m.pt[k].n, p.n, 12); memcpy(m.pt[k].la, p.la, 12); memcpy(m.pt[k].lb, p.lb, 12);
        m.pt[k].depth = p.depth;
        ++st.points_kept;
    } else if (m.count < 4) {
        m.pt[m.count++] = p;
        ++st.points_new;
    } else {                                                  // 0xC3FA46 chua doc: thay diem nong nhat
        int w = 0;
        for (int i = 1; i < 4; ++i) if (m.pt[i].depth < m.pt[w].depth) w = i;
        if (p.depth > m.pt[w].depth) m.pt[w] = p;
        ++st.reduced;
    }
}
}  // namespace

void narrowphase(Scene& s, const std::vector<std::pair<int, int>>& pairs, Stats& st, const Options& o) {
    const auto t0 = clk::now();
    Cand cand[8];
    for (auto [ia, ib] : pairs) {
        Body& A = s.bodies[ia];
        Body& B = s.bodies[ib];
        const Xf xa = body_xf(A), xb = body_xf(B);
        for (int sa : A.shapes)
            for (int sb : B.shapes) {
                const Shape &SA = s.shapes[sa], &SB = s.shapes[sb];
                if (!((SB.c.mask & SA.c.group) || (SA.c.mask & SB.c.group))) continue;   // 0xC44104
                ++st.shape_tests;
                const ShapeW wa = shape_world(SA, xa), wb = shape_world(SB, xb);
                int n = 0;
                const bool ta = SA.c.kind == DC_KIND_TERRAIN, tb = SB.c.kind == DC_KIND_TERRAIN;
                const auto known = [](uint32_t k) { return k == DC_KIND_SPHERE || k == DC_KIND_BOX || k == DC_KIND_CONVEX; };
                // bang 6x6 cua scene (0xC38070): dia hinh chi co convex (E17438 o 4x5 va 5x4); cau/hop x dia hinh de rong -> khong cham
                if ((ta && (SB.c.kind == DC_KIND_SPHERE || SB.c.kind == DC_KIND_BOX)) || (tb && (SA.c.kind == DC_KIND_SPHERE || SA.c.kind == DC_KIND_BOX))) n = 0;
                else if (ta && !tb && known(SB.c.kind)) n = terrain_vs(wa, wb, xa, xb, true, cand);
                else if (tb && !ta && known(SA.c.kind)) n = terrain_vs(wb, wa, xb, xa, false, cand);
                else if (known(SA.c.kind) && known(SB.c.kind)) {
                    if ((SA.c.kind == DC_KIND_CONVEX && !SA.hull) || (SB.c.kind == DC_KIND_CONVEX && !SB.hull)) n = -1;
                    else {
                        // goi y: phap tuyen cua manifold dang co (A -> B)
                        V3 hint, *ph = nullptr;
                        bool shiftA = true;                                   // manifold moi: A cua cap thanh A cua manifold
                        for (int m : A.man)
                            if ((s.man[m].a == ia && s.man[m].b == ib) || (s.man[m].a == ib && s.man[m].b == ia)) {
                                shiftA = s.man[m].a == ia;
                                if (s.man[m].count > 0) {
                                    hint = v3(s.man[m].pt[0].n);
                                    if (s.man[m].a != ia) hint = -hint;
                                    ph = &hint;
                                }
                                break;
                            }
                        const bool generic = SA.c.kind == DC_KIND_CONVEX || SB.c.kind == DC_KIND_CONVEX;
                        n = axis_search(wa, wb, xa, xb, ph, o.hit_margin, cand[0], shiftA, generic) ? 1 : 0;
                    }
                } else n = -1;
                if (n < 0) { ++st.unsupported; continue; }
                if (n == 0) continue;
                ++st.hits;
                const int mi = find_manifold(s, ia, ib);
                Manifold& m = s.man[mi];
                m.friction = combine_friction(SA.c.friction, SB.c.friction);
                m.restitution = float((double(SB.c.restitution) + double(SA.c.restitution)) * 0.5);
                for (int k = 0; k < n; ++k) {
                    Cand c = cand[k];
                    if (m.a != ia) { std::swap(c.la, c.lb); c.n = -c.n; }
                    insert_point(s, m, c, st);
                }
            }
    }
    st.us_narrow += us_since(t0);
}

void collide(Scene& s, Stats& st, const Options& o) {
    std::vector<std::pair<int, int>> pairs;
    broadphase(s, pairs, st, o);
    manifold_update(s, st);
    narrowphase(s, pairs, st, o);
}

// ------------------------------------------------------------------ CreateGroups 0xC4B610 + LCPSolverTask 0x403720
namespace {
struct Acc { float v[3], w[3], bv[3], bw[3]; };
struct Row {
    float J[12], MJ[12];
    int ia, ib;            // chi so solver
    float rhs, imp, rhsb, impb, eff, mu;
};

void mat3(const float* m, V3 v, V3& o) {   // ma tran the gioi M+60h (doi xung)
    o = {m[0] * v.x + m[1] * v.y + m[2] * v.z, m[3] * v.x + m[4] * v.y + m[5] * v.z, m[6] * v.x + m[7] * v.y + m[8] * v.z};
}
double jdot(const float* J, const Acc& a, const Acc& b, bool bias) {
    const float* la = bias ? a.bv : a.v; const float* aa = bias ? a.bw : a.w;
    const float* lb = bias ? b.bv : b.v; const float* ab = bias ? b.bw : b.w;
    float r = 0;
    for (int i = 0; i < 3; ++i) r = float(r + double(J[i]) * la[i]);
    float r2 = 0;
    for (int i = 0; i < 3; ++i) r2 = float(r2 + double(J[3 + i]) * aa[i]);
    float r3 = 0;
    for (int i = 0; i < 3; ++i) r3 = float(r3 + double(J[6 + i]) * lb[i]);
    float r4 = 0;
    for (int i = 0; i < 3; ++i) r4 = float(r4 + double(J[9 + i]) * ab[i]);
    return double(r) + r2 + r3 + r4;
}
void apply(const float* MJ, double d, Acc& a, Acc& b, bool bias) {
    float* la = bias ? a.bv : a.v; float* aa = bias ? a.bw : a.w;
    float* lb = bias ? b.bv : b.v; float* ab = bias ? b.bw : b.w;
    for (int i = 0; i < 3; ++i) {
        la[i] = float(la[i] + MJ[i] * d); aa[i] = float(aa[i] + MJ[3 + i] * d);
        lb[i] = float(lb[i] + MJ[6 + i] * d); ab[i] = float(ab[i] + MJ[9 + i] * d);
    }
}
void build_jac(Row& r, V3 n, V3 rA, V3 rB, const Body& A, const Body& B) {
    const V3 ja = cross(rA, n) * -1.0, jb = cross(rB, n);
    store(r.J, -n); store(r.J + 3, ja); store(r.J + 6, n); store(r.J + 9, jb);
    V3 ia, ib;
    mat3(A.c.inv_i_world, v3(r.J + 3), ia); mat3(B.c.inv_i_world, v3(r.J + 9), ib);
    store(r.MJ, v3(r.J) * A.c.inv_mass); store(r.MJ + 3, ia); store(r.MJ + 6, v3(r.J + 6) * B.c.inv_mass); store(r.MJ + 9, ib);
    double k = 0;
    for (int i = 0; i < 12; ++i) k += double(r.J[i]) * r.MJ[i];
    r.eff = k != 0 ? float(1.0 / k) : 0.0f;   // native khong chan (0xC4E7FA); o day tranh inf
}
}  // namespace

void solve(Scene& s, Stats& st) {
    const auto t0 = clk::now();
    s.relink();
    // 0xC4B610
    for (auto& b : s.bodies) b.mark = -1;
    for (auto& m : s.man) m.mark = -1;
    std::vector<std::vector<int>> groups;
    for (int mi = 0; mi < int(s.man.size()); ++mi) {
        Manifold& m0 = s.man[mi];
        if (m0.count == 0 || m0.mark != -1) continue;
        if ((s.bodies[m0.a].c.flags & 3) && (s.bodies[m0.b].c.flags & 3)) continue;
        groups.emplace_back();
        std::vector<int> stack{mi};
        m0.mark = 0;
        while (!stack.empty()) {
            const int n = stack.back(); stack.pop_back();
            groups.back().push_back(n);
            for (int bi : {s.man[n].a, s.man[n].b}) {
                Body& b = s.bodies[bi];
                if ((b.c.flags & 1) || b.mark != -1) continue;
                b.mark = 0;
                for (int c : b.man) {
                    Manifold& mc = s.man[c];
                    if (mc.count != 0 && mc.mark == -1) {
                        stack.push_back(c); mc.mark = 0;
                        s.bodies[mc.a].c.flags &= ~0x12u; s.bodies[mc.b].c.flags &= ~0x12u;
                    }
                }
            }
        }
    }
    st.groups += int(groups.size());
    if (s.w.mode != 0) { st.us_solve += us_since(t0); return; }   // mode 1 (LCPSolver2Task) khong dung trong game
    const float dt = s.w.dt;
    std::vector<int> solverBody;
    std::vector<Acc> acc;
    std::vector<Row> rows;
    for (auto& g : groups) {
        // 0xC4DE40: danh so body, dung hang
        solverBody.assign(1, -1);
        for (auto& b : s.bodies) b.solver = -1;
        int nn = 0;
        for (int mi : g) nn += s.man[mi].count;
        rows.assign(size_t(nn) * 2, Row{});
        int k = 0;
        for (int mi : g) {
            Manifold& m = s.man[mi];
            Body& A = s.bodies[m.a];
            Body& B = s.bodies[m.b];
            for (Body* b : {&A, &B}) {
                if (b->is_static()) b->solver = 0;
                else if (b->solver < 0) { b->solver = int(solverBody.size()); solverBody.push_back(int(b - s.bodies.data())); }
            }
            const Xf xa = body_xf(A), xb = body_xf(B);
            const V3 va = v3(A.c.v), wa = v3(A.c.w), vb = v3(B.c.v), wb = v3(B.c.w);
            for (int p = 0; p < m.count; ++p, ++k) {
                Legacy32_DynCapPoint& P = m.pt[p];
                const V3 n = v3(P.n);
                const V3 rA = xa.point(v3(P.la)) - xa.t, rB = xb.point(v3(P.lb)) - xb.t;
                Row& r = rows[k];
                r.ia = A.solver; r.ib = B.solver;
                r.imp = float(double(s.w.warm) * P.impulse);
                r.impb = P.bias_impulse;
                build_jac(r, n, rA, rB, A, B);
                const V3 u = (vb + cross(wb, rB)) - (va + cross(wa, rA));
                const double vn = dot(u, n);
                const double target = std::min(0.0, double(float(vn * m.restitution)) + 0.05);
                const double jv = dot(v3(r.J + 3), wa) + dot(v3(r.J), va) + dot(v3(r.J + 6), vb) + dot(v3(r.J + 9), wb);
                r.rhs = float(-target - jv);
                const double dep = std::min(std::max(double(P.depth), 0.0), double(s.w.max_depth));
                r.rhsb = float(double(s.w.bias_frac) * dep / dt);
                r.mu = m.friction;
                // hang ma sat: huong truot (0xC4E828)
                Row& f = rows[k + nn];
                f.ia = r.ia; f.ib = r.ib;
                const double ax = std::fabs(n.x), ay = std::fabs(n.y), az = std::fabs(n.z);
                int axis = ax < ay ? 1 : 0;                       // 0xC4E828: an0 < an1 -> 1; largest < |n2| -> 2
                if ((axis ? ay : ax) < az) axis = 2;
                const int other = (1 << axis) & 3;
                double pc[3] = {0, 0, 0};
                const double nc[3] = {n.x, n.y, n.z};
                pc[axis] = -nc[other]; pc[other] = nc[axis];   // 0xC4E88C: doi cho, dao dau phan tu o truc troi, 0 phan con lai
                const V3 pp = normalize({pc[0], pc[1], pc[2]});
                const V3 qq = cross(pp, n);
                const V3 ut = pp * dot(u, pp) + qq * dot(u, qq);
                const V3 t = len2(ut) > 1.0e-6 ? normalize(ut) : pp;
                build_jac(f, t, rA, rB, A, B);
                const double jvf = dot(v3(f.J), va) + dot(v3(f.J + 3), wa) + dot(v3(f.J + 6), vb) + dot(v3(f.J + 9), wb);
                f.rhs = float(-jvf);
                f.imp = 0;
            }
        }
        st.rows += 2 * nn;
        acc.assign(solverBody.size(), Acc{});
        for (int i = 0; i < nn; ++i) {                         // 0xC42BA0 warm start
            apply(rows[i].MJ, rows[i].imp, acc[rows[i].ia], acc[rows[i].ib], false);
            apply(rows[i].MJ, rows[i].impb, acc[rows[i].ia], acc[rows[i].ib], true);
        }
        for (int it = 0; it < s.w.iterations; ++it) {
            for (int i = 0; i < nn; ++i) {                     // 0xC42530
                Row& r = rows[i];
                Acc &a = acc[r.ia], &b = acc[r.ib];
                double l = (r.rhs - jdot(r.J, a, b, false)) * r.eff + r.imp;
                if (l < 0) l = 0;
                double d = float(l) - double(r.imp); r.imp = float(l);
                apply(r.MJ, d, a, b, false);
                l = (r.rhsb - jdot(r.J, a, b, true)) * r.eff + r.impb;
                if (l < 0) l = 0;
                d = float(l) - double(r.impb); r.impb = float(l);
                apply(r.MJ, d, a, b, true);
            }
            for (int i = 0; i < nn; ++i) {                     // 0xC42230
                Row& f = rows[nn + i];
                Acc &a = acc[f.ia], &b = acc[f.ib];
                const double lim = double(rows[i].mu) * rows[i].imp;
                double l = (f.rhs - jdot(f.J, a, b, false)) * f.eff + f.imp;
                if (l < -lim) l = -lim; else if (lim < l) l = lim;
                const double d = float(l) - double(f.imp); f.imp = float(l);
                apply(f.MJ, d, a, b, false);
            }
        }
        for (size_t i = 1; i < solverBody.size(); ++i) {       // 0xC37B50
            Body& b = s.bodies[solverBody[i]];
            for (int c = 0; c < 3; ++c) {
                b.c.v[c] = float(b.c.v[c] + acc[i].v[c]); b.c.w[c] = float(b.c.w[c] + acc[i].w[c]);
                b.c.pv[c] = float(b.c.pv[c] + acc[i].bv[c]); b.c.pw[c] = float(b.c.pw[c] + acc[i].bw[c]);
            }
            b.solver = -1;
        }
        k = 0;                                                 // 0xC35020
        for (int mi : g)
            for (int p = 0; p < s.man[mi].count; ++p, ++k) { s.man[mi].pt[p].impulse = rows[k].imp; s.man[mi].pt[p].bias_impulse = rows[k].impb; }
    }
    st.us_solve += us_since(t0);
}

}  // namespace dync
