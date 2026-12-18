// n3_scene_cull.cpp - see n3_scene_cull.h. CHUA THU trong game (offline: tests/test_scene_cull.cpp vs the exe under Unicorn).
// Build with /fp:precise (no FMA contraction): every rounding point below is a real x87 rounding point.
#include "n3_scene_cull.h"
#include <cmath>
#include <cstring>

namespace n64::n3::scene_cull {
namespace {
inline float F(double v) { return (float)v; }

template <class X> float Len3(float x, float y, float z) {   // 00419440
    const float xx = F((X)x * x);              // fmulp, FSTP [esp+8]
    const float yy = F((X)y * y);              // fmulp, FSTP [esp+8]
    const X s1 = (X)xx + yy;                   // faddp (register)
    const float zz = F((X)z * z);              // fmul st0, FSTP [esp+8]
    const float s = F(s1 + zz);                // fadd, FSTP
    return F(std::sqrt((X)s));                 // 00BF7030 _CIsqrt (FSQRT), FSTP
}
template <class X> void Normalize(Plane& p) {   // 00B650B0
    const float l = Len3<X>(p.n[0], p.n[1], p.n[2]);
    const float inv = l > 0.0f ? F((X)1 / (X)l) : 0.0f;   // FCOMI / JBE: unordered -> 0
    p.n[0] = F((X)p.n[0] * inv); p.n[1] = F((X)p.n[1] * inv); p.n[2] = F((X)p.n[2] * inv); p.d = F((X)p.d * inv);
}
template <class X> void Extract(const float* m, Frustum& f) {   // 00B653F0: m row-major (m[r*4+c])
    auto set = [](Plane& p, float a, float b, float c, float d) { p.n[0] = a; p.n[1] = b; p.n[2] = c; p.d = d; };
    set(f.p[0], F((X)m[0] + m[3]), F((X)m[7] + m[4]), F((X)m[11] + m[8]), F((X)m[15] + m[12]));
    set(f.p[1], F((X)m[3] - m[0]), F((X)m[7] - m[4]), F((X)m[11] - m[8]), F((X)m[15] - m[12]));
    set(f.p[2], F((X)m[3] - m[1]), F((X)m[7] - m[5]), F((X)m[11] - m[9]), F((X)m[15] - m[13]));
    set(f.p[3], F((X)m[1] + m[3]), F((X)m[7] + m[5]), F((X)m[11] + m[9]), F((X)m[15] + m[13]));
    set(f.p[4], F((X)m[2] + m[2]), F((X)m[6] + m[6]), F((X)m[10] + m[10]), F((X)m[14] + m[14]));
    set(f.p[5], F((X)m[3] - m[2]), F((X)m[7] - m[6]), F((X)m[11] - m[10]), F((X)m[15] - m[14]));
    for (int i = 0; i < 6; i++) f.p[i].d = -0.0f - f.p[i].d;   // SUBSS from [00D7A208] = -0.0
    for (int i = 0; i < 6; i++) Normalize<X>(f.p[i]);
    f.count = 6;   // 00B658E0 copies the six records (flags 7); 00B659D0 set the count
}
template <class X> uint32_t Test(const Frustum& f, const Sphere& s, uint32_t flags) {   // 00B651E0
    const float nr = -0.0f - s.r;
    for (int i = 0; i < f.count; i++) {
        const Plane& p = f.p[i];
        const float dot = F(((X)p.n[0] * s.x + (X)p.n[1] * s.y) + (X)p.n[2] * s.z);   // FSTP [esp+24h]
        const float dist = F((X)dot - p.d);                                          // FSUB, FSTP
        if (nr > dist) return kOutside;                 // FCOMI / JA
        if (dist > s.r) flags |= 1u << (2 * i);         // FCOMIP / JBE (unordered: no bit)
    }
    return flags;
}
template <class X> void Point(const float p[3], const float* m, float o[3]) {   // 004142E0 (affine, no w)
    const float x = p[0], y = p[1], z = p[2];
    o[0] = F(((((X)m[0] * x + (X)m[4] * y)) + (X)m[8] * z) + m[12]);
    o[1] = F(((((X)m[1] * x + (X)m[5] * y)) + (X)m[9] * z) + m[13]);
    o[2] = F(((((X)m[2] * x + (X)m[6] * y)) + (X)m[10] * z) + m[14]);
}
template <class X> float RowScale2(const float* m) {   // 007BB620
    float s[3];
    for (int r = 0; r < 3; r++) { const float* q = m + 4 * r; s[r] = F(((X)q[0] * q[0] + (X)q[1] * q[1]) + (X)q[2] * q[2]); }
    if (s[0] >= s[1]) return s[0] >= s[2] ? s[0] : s[2];   // FCOMI / JB: unordered takes the second
    return s[1] >= s[2] ? s[1] : s[2];
}
template <class X> Sphere XfSphere(const Sphere& s, const float* m) {   // 007C1180
    const float sc = F(std::sqrt((X)RowScale2<X>(m)));     // 00BF7030, FSTP [esp+1Ch]
    const float r = F((X)sc * s.r);                         // FMUL [esi+0Ch], FSTP
    const float c[3] = {s.x, s.y, s.z}; float o[3]; Point<X>(c, m, o);
    return {o[0], o[1], o[2], r};
}
template <class X> float Lod(const Sphere& w, const float* vp, float scale) {   // 00B748E0 B74A1C..B74AB2
    const Sphere s = XfSphere<X>(w, vp);
    const double d = (double)s.r;                           // FSTP qword [esp+1Ch]
    const float q = s.z > 0.01f ? s.z : 0.01f;              // 00415550 max (FCOMIP / JBE: unordered -> 0.01)
    const float t = F((X)d / (X)q);                          // FDIVR qword, FSTP
    const float a = std::fabs(t);                            // AND 7FFFFFFFh
    const float u = F((X)1 - (X)scale * a);                  // FMUL, FLD1, FSUBRP, FSTP
    if (0.0f > u) return 0.0f;                               // 004155B0 clamp(u, 0, 1)
    if (u <= 1.0f || u != u) return u;
    return 1.0f;
}
template <class X> float Fade(const Phase* ph, int n, float v, float range) {   // 00B73770
    const float L = n ? ph[n - 1].farV : 0.995f;             // [00CE77DC]
    const float Fr = F((X)L * range);                        // FMUL, FSTP [esp+0Ch]
    const X x = (X)v - ((X)L - Fr);                          // FSUBP st3, FSUBRP st2
    const X r = (X)1 / (X)Fr;                                // FDIVRP st2
    const float res = F((X)1 - x * r);                       // FMULP, FSUBP, FSTP
    if (0.0f > res) return 0.0f;
    if (res > 1.0f) return 1.0f;                             // COMISS / JBE
    return res;
}
template <class X> float ClipF(const float* cam, const float* node, float clip, uint32_t mode) {   // 00B1DFF0 B1E044..B1E157
    const float d = Len3<X>(F((X)node[0] - cam[0]), F((X)node[1] - cam[1]), F((X)node[2] - cam[2]));
    if (!((1u << (mode & 31)) & 0x17u)) return 1.0f;
    const float t = F(((X)clip - d) / (X)200.0);            // FSUB, FDIV qword [00CE4D70], FSTP
    if (0.0f > t) return 0.0f;
    if (t > 1.0f) return 1.0f;                               // COMISS / JBE (unordered -> t)
    return t;
}
template <class X> float ItemA(float fade, float alpha, float clipFade, bool* keep) {   // B1E184..B1E1A6
    const float a = F(((X)fade * alpha) * clipFade);
    if (keep) *keep = !(0.03 > (double)a);                   // FLD qword [00CEB690], FCOMIP / JA
    return a;
}
}  // namespace

#define PCX(fn, ...) (pc == Precision::PC24 ? fn<float>(__VA_ARGS__) : fn<double>(__VA_ARGS__))
void ExtractFrustum(const float vp[16], Frustum& out, Precision pc) { if (pc == Precision::PC24) Extract<float>(vp, out); else Extract<double>(vp, out); }
uint32_t TestSphere(const Frustum& f, const Sphere& s, uint32_t flagsIn, Precision pc) { return PCX(Test, f, s, flagsIn); }
Sphere TransformSphere(const Sphere& s, const float m[16], Precision pc) { return PCX(XfSphere, s, m); }
float Length3(float x, float y, float z, Precision pc) { return PCX(Len3, x, y, z); }
float LodValue(const Sphere& w, const float vp[16], float scale, Precision pc) { return PCX(Lod, w, vp, scale); }
int PickPhase(const Phase* ph, int n, float v) {   // FCOMI / JB (v < near or unordered -> next), FCOMIP / JAE (far >= v)
    for (int i = 0; i < n; i++) if (v >= ph[i].nearV && ph[i].farV >= v) return i;
    return -1;
}
float LodFade(const Phase* ph, int n, float v, float range, Precision pc) { return PCX(Fade, ph, n, v, range); }
float ClipFade(const float cam[3], const float node[3], float clip, uint32_t mode, Precision pc) { return PCX(ClipF, cam, node, clip, mode); }
float ItemAlpha(float fade, float alpha, float clipFade, Precision pc, bool* keep) { return PCX(ItemA, fade, alpha, clipFade, keep); }

namespace {
struct Walk {
    const Scene& sc; const Camera &cull, &lod, &queue; Precision pc; std::vector<Item>& out; Stats& st;
    Frustum fr; bool frOk = false;
    std::vector<Sphere> ws; std::vector<char> wsOk;
    const Frustum& Fr() { if (!frOk) { ExtractFrustum(cull.viewProj, fr, pc); frOk = true; } return fr; }   // 00B70710 lazy (+2F0h bit 4)
    const Sphere& WorldSphere(int i) {   // vt+48h 00B6E8C0, cached (+138h bits 30h)
        if (!wsOk[i]) { ws[i] = TransformSphere(sc.nodes[i].localSphere, sc.nodes[i].world, pc); wsOk[i] = 1; }
        return ws[i];
    }
    void Emit(int ni, int mi, int si, int phase, float v, float alpha, uint32_t flags) {   // 00B51A20 + 00B1DFF0
        const Node& n = sc.nodes[ni]; const Subset& s = sc.meshes[mi].subsets[si]; float a = alpha;
        if (s.finalLodFadeOut) {
            const Mesh& m = sc.meshes[mi];
            const float lf = LodFade(m.phases.data(), (int)m.phases.size(), v, s.fadeRange, pc);
            const float cf = ClipFade(queue.pos, n.world + 12, queue.objectRenderClip, queue.mode, pc);
            bool keep = true; a = ItemAlpha(lf, alpha, cf, pc, &keep);
            if (!keep) { st.fadeDrop++; return; }
        }
        out.push_back({ni, mi, si, phase, v, a, flags}); st.items++;
    }
    void MeshRender(int ni, float v, float alpha, uint32_t flags) {   // 00B72F80
        const Node& n = sc.nodes[ni]; const Mesh& m = sc.meshes[n.mesh];
        if ((flags & kInside) != kInside && m.hasSphere) {
            const Sphere s = TransformSphere(m.sphere, n.world, pc);
            if (TestSphere(Fr(), s, 0, pc) == kOutside) { st.meshCull++; return; }
        }
        const int np = (int)m.phases.size(), ns = (int)m.subsets.size();
        if (np == 0) { for (int i = 0; i < ns; i++) if (m.subsets[i].valid) Emit(ni, n.mesh, i, -1, v, alpha, flags); return; }
        const int p = PickPhase(m.phases.data(), np, v);
        if (p < 0) { st.lodNone++; return; }
        for (int i = m.phases[p].first; i <= m.phases[p].last; i++)
            if (i < ns && i >= 0 && m.subsets[i].valid) Emit(ni, n.mesh, i, p, v, alpha, flags);
    }
    void Visit(int ni, float vin, float ain, uint32_t fin) {   // 00B748E0
        const Node& n = sc.nodes[ni]; st.nodes++;
        if (!(n.alpha > 0.0f)) { st.alphaSkip++; return; }   // COMISS / JBE
        if (cull.mode == 2) {
            const float d = Length3(F((double)n.world[12] - cull.pos[0]), F((double)n.world[13] - cull.pos[1]), F((double)n.world[14] - cull.pos[2]), pc);
            if (d > n.clip) { st.distCull++; return; }
        }
        uint32_t flags = fin;
        if ((fin & kInside) != kInside && (n.test & 3)) flags = TestSphere(Fr(), WorldSphere(ni), 0, pc);
        const float a = pc == Precision::PC24 ? F((float)n.alpha * ain) : F((double)n.alpha * ain);
        if (flags == kOutside) st.frustumCull++;
        else {
            float v = vin;
            if (!n.lodOwner) v = LodValue(WorldSphere(ni), lod.viewProj, lod.lodScale, pc);
            if (n.mesh >= 0) MeshRender(ni, v, a, flags);
        }
        for (int c : n.children) if (sc.nodes[c].renderMask & cull.mask) Visit(c, vin, a, fin);
    }
};
}  // namespace

void Traverse(const Scene& sc, const Camera& cull, const Camera& lod, const Camera& queue, Precision pc, std::vector<Item>& out, Stats* stats) {
    Stats local; Walk w{sc, cull, lod, queue, pc, out, stats ? *stats : local};
    w.ws.resize(sc.nodes.size()); w.wsOk.assign(sc.nodes.size(), 0);
    for (int r : sc.roots) if (sc.nodes[r].renderMask & cull.mask) w.Visit(r, sc.lodSeed, 1.0f, 0);   // 00B72190
}
void NodeRender(const Scene& sc, int node, const Camera& cull, const Camera& lod, const Camera& queue, float vin, float ain,
                uint32_t fin, Precision pc, std::vector<Item>& out, Stats* stats) {
    Stats local; Walk w{sc, cull, lod, queue, pc, out, stats ? *stats : local};
    w.ws.resize(sc.nodes.size()); w.wsOk.assign(sc.nodes.size(), 0);
    w.Visit(node, vin, ain, fin);
}
void MeshRender(const Scene& sc, int node, const Camera& cull, const Camera& queue, float v, float alpha, uint32_t flags,
                Precision pc, std::vector<Item>& out, Stats* stats) {
    Stats local; Walk w{sc, cull, cull, queue, pc, out, stats ? *stats : local};
    w.ws.resize(sc.nodes.size()); w.wsOk.assign(sc.nodes.size(), 0);
    w.MeshRender(node, v, alpha, flags);
}

}  // namespace n64::n3::scene_cull
