// dyn_fast.cpp - xem dyn_fast.h. Bien dich KHONG gop FMA o phan double (MSVC /fp:precise; gcc -ffp-contract=off) de
// narrowphase ra cung gia tri voi dync; solver SIMD float khong can khop bit.
#include "dyn_fast.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>
#if defined(_M_X64) || defined(__x86_64__) || defined(_M_IX86) || defined(__i386__) || defined(__SSE2__)
#include <immintrin.h>
#define DYNF_SSE 1
#endif
#if defined(_MSC_VER)
#include <intrin.h>
#endif

namespace dynf {
using dync::Body;
using dync::Manifold;
using dync::Options;
using dync::Scene;
using dync::Shape;
using dync::Stats;
using dync::V3;
using dync::Xf;
using dync::cross;
using dync::dot;
using dync::len2;
using dync::normalize;
using dync::store;
using dync::v3;

namespace {
using clk = std::chrono::steady_clock;
double us_since(clk::time_point t) { return std::chrono::duration<double, std::micro>(clk::now() - t).count(); }

inline int ctz32(unsigned m) {
#if defined(_MSC_VER) && !defined(__clang__)
    unsigned long i;
    _BitScanForward(&i, m);
    return int(i);
#else
    return __builtin_ctz(m);
#endif
}

// ------------------------------------------------------------------ pool luong (tat dinh: dau ra danh chi so)
class Pool {
public:
    explicit Pool(int n) { for (int i = 1; i < n; ++i) th_.emplace_back([this] { loop(); }); }
    ~Pool() {
        { std::lock_guard<std::mutex> l(m_); stop_ = true; ++gen_; }
        cv_.notify_all();
        for (auto& t : th_) t.join();
    }
    int size() const { return int(th_.size()) + 1; }
    void run(int n, int chunk, const std::function<void(int, int)>& f) {
        if (n <= 0) return;
        if (th_.empty() || n <= chunk) { f(0, n); return; }
        {
            std::lock_guard<std::mutex> l(m_);
            f_ = &f; n_ = n; chunk_ = chunk; next_.store(0); busy_ = int(th_.size()); ++gen_;
        }
        cv_.notify_all();
        work();
        std::unique_lock<std::mutex> l(m_);
        done_.wait(l, [this] { return busy_ == 0; });
        f_ = nullptr;
    }
private:
    void work() {
        for (;;) {
            const int b = next_.fetch_add(chunk_);
            if (b >= n_) break;
            (*f_)(b, std::min(n_, b + chunk_));
        }
    }
    void loop() {
        int seen = 0;
        for (;;) {
            {
                std::unique_lock<std::mutex> l(m_);
                cv_.wait(l, [&] { return gen_ != seen; });
                seen = gen_;
                if (stop_) return;
            }
            work();
            { std::lock_guard<std::mutex> l(m_); if (--busy_ == 0) done_.notify_one(); }
        }
    }
    std::vector<std::thread> th_;
    std::mutex m_;
    std::condition_variable cv_, done_;
    const std::function<void(int, int)>* f_ = nullptr;
    std::atomic<int> next_{0};
    int n_ = 0, chunk_ = 1, busy_ = 0, gen_ = 0;
    bool stop_ = false;
};

// ------------------------------------------------------------------ support tren dinh SoA (double, cung phep tinh dync)
// k = (x*dx + y*dy) + z*dz; chon chi so NHO NHAT dat max (nhu vong "if (k > bd)" cua dync).
int argmax_soa(const double* X, const double* Y, const double* Z, uint32_t n, uint32_t np, V3 d) {
#if defined(__AVX__)
    const __m256d dx = _mm256_set1_pd(d.x), dy = _mm256_set1_pd(d.y), dz = _mm256_set1_pd(d.z);
    __m256d best = _mm256_set1_pd(-1e300), bidx = _mm256_set1_pd(-1.0), idx = _mm256_setr_pd(0, 1, 2, 3);
    const __m256d four = _mm256_set1_pd(4.0);
    for (uint32_t i = 0; i < np; i += 4) {
        const __m256d k = _mm256_add_pd(_mm256_add_pd(_mm256_mul_pd(_mm256_loadu_pd(X + i), dx), _mm256_mul_pd(_mm256_loadu_pd(Y + i), dy)),
                                        _mm256_mul_pd(_mm256_loadu_pd(Z + i), dz));
        const __m256d m = _mm256_cmp_pd(k, best, _CMP_GT_OQ);
        best = _mm256_blendv_pd(best, k, m);
        bidx = _mm256_blendv_pd(bidx, idx, m);
        idx = _mm256_add_pd(idx, four);
    }
    alignas(32) double bv[4], bi[4];
    _mm256_store_pd(bv, best); _mm256_store_pd(bi, bidx);
    constexpr int L = 4;
#elif defined(DYNF_SSE)
    const __m128d dx = _mm_set1_pd(d.x), dy = _mm_set1_pd(d.y), dz = _mm_set1_pd(d.z);
    __m128d best = _mm_set1_pd(-1e300), bidx = _mm_set1_pd(-1.0), idx = _mm_setr_pd(0, 1);
    const __m128d two = _mm_set1_pd(2.0);
    for (uint32_t i = 0; i < np; i += 2) {
        const __m128d k = _mm_add_pd(_mm_add_pd(_mm_mul_pd(_mm_loadu_pd(X + i), dx), _mm_mul_pd(_mm_loadu_pd(Y + i), dy)),
                                     _mm_mul_pd(_mm_loadu_pd(Z + i), dz));
        const __m128d m = _mm_cmpgt_pd(k, best);
        best = _mm_or_pd(_mm_and_pd(m, k), _mm_andnot_pd(m, best));
        bidx = _mm_or_pd(_mm_and_pd(m, idx), _mm_andnot_pd(m, bidx));
        idx = _mm_add_pd(idx, two);
    }
    alignas(16) double bv[2], bi[2];
    _mm_store_pd(bv, best); _mm_store_pd(bi, bidx);
    constexpr int L = 2;
#else
    double bv[1] = {-1e300}, bi[1] = {-1.0};
    for (uint32_t i = 0; i < n; ++i) {
        const double k = X[i] * d.x + Y[i] * d.y + Z[i] * d.z;
        if (k > bv[0]) { bv[0] = k; bi[0] = double(i); }
    }
    constexpr int L = 1;
    (void)np;
#endif
    (void)n;
    int r = -1; double rv = 0;
    for (int l = 0; l < L; ++l) {
        if (bi[l] < 0) continue;
        const int ii = int(bi[l]);
        if (r < 0 || bv[l] > rv || (bv[l] == rv && ii < r)) { r = ii; rv = bv[l]; }
    }
    return r;
}

// max va min cua k = (x*dx + y*dy) + z*dz (gia tri giong dot(support(d), d) cua dync).
void minmax_soa(const double* X, const double* Y, const double* Z, uint32_t np, V3 d, double& mx, double& mn) {
#if defined(__AVX__)
    const __m256d dx = _mm256_set1_pd(d.x), dy = _mm256_set1_pd(d.y), dz = _mm256_set1_pd(d.z);
    __m256d hi = _mm256_set1_pd(-1e300), lo = _mm256_set1_pd(1e300);
    for (uint32_t i = 0; i < np; i += 4) {
        const __m256d k = _mm256_add_pd(_mm256_add_pd(_mm256_mul_pd(_mm256_loadu_pd(X + i), dx), _mm256_mul_pd(_mm256_loadu_pd(Y + i), dy)),
                                        _mm256_mul_pd(_mm256_loadu_pd(Z + i), dz));
        hi = _mm256_max_pd(hi, k); lo = _mm256_min_pd(lo, k);
    }
    alignas(32) double h[4], l[4];
    _mm256_store_pd(h, hi); _mm256_store_pd(l, lo);
    mx = std::max(std::max(h[0], h[1]), std::max(h[2], h[3]));
    mn = std::min(std::min(l[0], l[1]), std::min(l[2], l[3]));
#elif defined(DYNF_SSE)
    const __m128d dx = _mm_set1_pd(d.x), dy = _mm_set1_pd(d.y), dz = _mm_set1_pd(d.z);
    __m128d hi = _mm_set1_pd(-1e300), lo = _mm_set1_pd(1e300);
    for (uint32_t i = 0; i < np; i += 2) {
        const __m128d k = _mm_add_pd(_mm_add_pd(_mm_mul_pd(_mm_loadu_pd(X + i), dx), _mm_mul_pd(_mm_loadu_pd(Y + i), dy)),
                                     _mm_mul_pd(_mm_loadu_pd(Z + i), dz));
        hi = _mm_max_pd(hi, k); lo = _mm_min_pd(lo, k);
    }
    alignas(16) double h[2], l[2];
    _mm_store_pd(h, hi); _mm_store_pd(l, lo);
    mx = std::max(h[0], h[1]); mn = std::min(l[0], l[1]);
#else
    mx = -1e300; mn = 1e300;
    for (uint32_t i = 0; i < np; ++i) {
        const double k = X[i] * d.x + Y[i] * d.y + Z[i] * d.z;
        mx = std::max(mx, k); mn = std::min(mn, k);
    }
#endif
}

#if defined(__AVX__)
constexpr uint32_t kPad = 4;
#elif defined(DYNF_SSE)
constexpr uint32_t kPad = 2;
#else
constexpr uint32_t kPad = 1;
#endif

// ------------------------------------------------------------------ cache shape moi buoc
struct FShape {
    const Shape* s = nullptr;
    Xf x;                    // shape -> the gioi (Xf::from(s.xf).then(body))
    V3 c;                    // tam (nhu shape_world cua dync)
    Xf inv;                  // nghich dao x (chi dia hinh)
    uint32_t vo = 0, nv = 0, np = 0;   // dinh the gioi SoA (convex): offset, so dinh, so dinh da dem
    uint32_t lo = 0, nl = 0;           // danh sach "vertices()" (hop 8 goc, cau 1 diem) AoS
    int body = -1;
    bool ready = false;
    bool obb = false;        // co hop bao co huong (cau / hop / convex co dinh)
    V3 oc, oe[3];            // tam va 3 vec-to nua canh (the gioi) cua hop bao chua tron shape
};

// 26 truc rieng cua shape (S->x.dir({i,j,k}) chuan hoa, cung thu tu dync) + max/min chieu dinh hull len truc: tinh mot lan
// moi buoc cho moi shape (bieng, luong dau tien chiem co tinh; luong khac tu tinh tai cho - gia tri giong het).
struct AxCache { V3 ax[26]; double amx[26], amn[26]; };

struct Geo {                // du lieu chi doc cho narrowphase cua mot buoc
    const Scene* s;
    const std::vector<Xf>* bx;
    const std::vector<Xf>* binv;
    const std::vector<FShape>* fs;
    const double *X, *Y, *Z;
    const V3* VL;
    AxCache* axc;
    std::atomic<uint8_t>* axs;   // 0 chua co, 1 dang tinh, 2 xong
};

V3 support(const Geo& g, const FShape& f, V3 d) {
    switch (f.s->c.kind) {
    case DC_KIND_SPHERE: return f.c + normalize(d) * double(f.s->c.p[0]);
    case DC_KIND_BOX: {
        V3 p = f.x.t;
        for (int i = 0; i < 3; ++i) p = p + f.x.r[i] * ((dot(f.x.r[i], d) >= 0 ? 1.0 : -1.0) * double(f.s->c.p[i]));
        return p;
    }
    case DC_KIND_CONVEX: {
        if (!f.nv) return f.x.t;
        const int i = argmax_soa(g.X + f.vo, g.Y + f.vo, g.Z + f.vo, f.nv, f.np, d);
        if (i < 0) return f.x.t;
        return V3{g.X[f.vo + i], g.Y[f.vo + i], g.Z[f.vo + i]};
    }
    }
    return f.c;
}

// dot(support(n), n) va dot(support(-n), n) cua dync
void supdots(const Geo& g, const FShape& f, V3 n, double& hi, double& lo, bool needHi, bool needLo) {
    if (f.s->c.kind == DC_KIND_CONVEX && f.nv) {
        minmax_soa(g.X + f.vo, g.Y + f.vo, g.Z + f.vo, f.np, n, hi, lo);
        return;
    }
    if (needHi) hi = dot(support(g, f, n), n);
    if (needLo) lo = dot(support(g, f, -n), n);
}

// ---- GJK (ban sao dync, support tren cache)
V3 closest_seg(const V3* s, int& n, V3* keep) {
    const V3 a = s[0], b = s[1], ab = b - a;
    const double d = len2(ab), t = d > 0 ? std::clamp(-dot(a, ab) / d, 0.0, 1.0) : 0.0;
    if (t <= 0) { keep[0] = a; n = 1; return a; }
    if (t >= 1) { keep[0] = b; n = 1; return b; }
    keep[0] = a; keep[1] = b; n = 2; return a + ab * t;
}
V3 closest_tri(const V3* s, int& n, V3* keep) {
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
        if (so * sd >= 0 && sd != 0) continue;
        inside = false;
        const V3 tri[3] = {a, b, c}; V3 k[3]; int m = 0;
        const V3 p = closest_tri(tri, m, k);
        if (len2(p) < best) { best = len2(p); bp = p; bn = m; for (int i = 0; i < m; ++i) bk[i] = k[i]; }
    }
    if (inside) return V3{};
    n = bn; for (int i = 0; i < bn; ++i) keep[i] = bk[i];
    return bp;
}

constexpr double kExeShiftX = 0.01;   // nhu dync: 0xC5328D cong 0.01 vao tinh tien x cua shape A (cua manifold) truoc GJK

double gjk_distance(const Geo& g, const FShape& A, const FShape& B, V3 D, V3* pa = nullptr, V3* pb = nullptr) {
    V3 s[4], keep[4], sa[4], sb[4];                                    // sa/sb: diem support tren A, B (chua dich) cua dinh simplex
    const auto sup = [&](V3 d, int i) { sa[i] = support(g, A, d); sb[i] = support(g, B, -d); s[i] = sa[i] - sb[i] + D; };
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

struct Cand { V3 la, lb, n; };

// Thu tach nhanh (SAT 15 truc tren hai hop bao co huong). Chi tra true khi khe ho chieu > margin + 1 mm tren mot truc:
// khoang cach that giua hai shape (nam trong hop) > margin, nen GJK cua dync (tra khoang cach >= that, hoac 0 chi khi
// goc nam trong tu dien) cung > margin -> bo cap y nhu dync. Kiem bang fast_cmp (roi rac phai trung).
bool obb_separated(const FShape& A, const FShape& B, double margin) {
    if (!A.obb || !B.obb) return false;
    const V3 d = B.oc - A.oc;
    const double gapMin = margin + kExeShiftX + 1e-3;   // (du ca khi khong dich)   // dich A/B 0.01 cua exe chi rut ngan khe toi da 0.01
    auto sep = [&](V3 L) {
        const double l2 = len2(L);
        if (l2 < 1e-12) return false;
        const double ra = std::fabs(dot(A.oe[0], L)) + std::fabs(dot(A.oe[1], L)) + std::fabs(dot(A.oe[2], L));
        const double rb = std::fabs(dot(B.oe[0], L)) + std::fabs(dot(B.oe[1], L)) + std::fabs(dot(B.oe[2], L));
        return std::fabs(dot(d, L)) - ra - rb > gapMin * std::sqrt(l2);
    };
    for (int i = 0; i < 3; ++i) if (sep(A.x.r[i]) || sep(B.x.r[i])) return true;
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) if (sep(cross(A.x.r[i], B.x.r[j]))) return true;
    return false;
}

void fill_axes(const Geo& g, const FShape& S, AxCache& c) {
    int q = 0;
    for (int i = -1; i <= 1; ++i)
        for (int j = -1; j <= 1; ++j)
            for (int k = -1; k <= 1; ++k) {
                if (!i && !j && !k) continue;
                c.ax[q] = normalize(S.x.dir({double(i), double(j), double(k)}));
                if (S.s->c.kind == DC_KIND_CONVEX && S.nv) minmax_soa(g.X + S.vo, g.Y + S.vo, g.Z + S.vo, S.np, c.ax[q], c.amx[q], c.amn[q]);
                ++q;
            }
}
const AxCache& get_axes(const Geo& g, const FShape& S, int si, AxCache& local) {
    std::atomic<uint8_t>& st = g.axs[si];
    if (st.load(std::memory_order_acquire) == 2) return g.axc[si];
    uint8_t z = 0;
    if (st.compare_exchange_strong(z, 1, std::memory_order_acq_rel)) {
        fill_axes(g, S, g.axc[si]);
        st.store(2, std::memory_order_release);
        return g.axc[si];
    }
    fill_axes(g, S, local);
    return local;
}

bool axis_search(const Geo& g, const FShape& A, const FShape& B, int sia, int sib, const Xf& ia, const Xf& ib, const V3* hint, double margin, Cand& out, bool shiftA, bool generic) {
    const V3 off{generic ? kExeShiftX : 0.0, 0, 0}, D = shiftA ? off : -off;   // nhu dync: chi cap co convex (bo GJK chung) moi dich
    V3 ga, gb;
    const double dist = gjk_distance(g, A, B, D, &ga, &gb);
    if (dist > margin) return false;
    if (generic && dist * dist > 1e-8) {                              // nhu dync: tach trong bien -> diem gan nhat GJK
        if (shiftA) ga = ga + off; else gb = gb + off;
        const V3 nab = gb - ga;
        out.la = ia.point(ga); out.lb = ib.point(gb); out.n = nab * (1.0 / std::sqrt(len2(nab)));
        return true;
    }
    const V3 dc = B.c - A.c;
    const uint32_t ka = A.s->c.kind, kb = B.s->c.kind;
    const bool cva = ka == DC_KIND_CONVEX && A.nv, cvb = kb == DC_KIND_CONVEX && B.nv;
    double best = 1e300; V3 bn;
    // own: 0 = truc chung, 1 = truc rieng thu k cua A, 2 = cua B (max/min co san trong cache, doi dau neu lat)
    auto consider = [&](V3 n, int own, const AxCache* c, int k) -> bool {
        if (len2(n) < 0.5) return true;
        const bool flip = dot(n, dc) < 0;
        if (flip) n = -n;
        double ah, bl, t;
        if (own == 1 && cva) ah = flip ? -c->amn[k] : c->amx[k];
        else if (cva) minmax_soa(g.X + A.vo, g.Y + A.vo, g.Z + A.vo, A.np, n, ah, t);
        else ah = dot(support(g, A, n), n);
        if (own == 2 && cvb) bl = flip ? -c->amx[k] : c->amn[k];
        else if (cvb) minmax_soa(g.X + B.vo, g.Y + B.vo, g.Z + B.vo, B.np, n, t, bl);
        else bl = dot(support(g, B, -n), n);
        const double ov = ah - bl + dot(D, n);
        if (ov < best) { best = ov; bn = n; }
        return !(best < -margin);
    };
    if (len2(dc) > 1e-12 && !consider(normalize(dc), 0, nullptr, 0)) return false;
    if (hint && !consider(*hint, 0, nullptr, 0)) return false;
    AxCache la, lb;
    const AxCache& CA = get_axes(g, A, sia, la);
    for (int k = 0; k < 26; ++k) if (!consider(CA.ax[k], 1, &CA, k)) return false;
    const AxCache& CB = get_axes(g, B, sib, lb);
    for (int k = 0; k < 26; ++k) if (!consider(CB.ax[k], 2, &CB, k)) return false;
    if (ka == DC_KIND_BOX && kb == DC_KIND_BOX)
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) { const V3 e = cross(A.x.r[i], B.x.r[j]); if (len2(e) > 1e-10 && !consider(normalize(e), 0, nullptr, 0)) return false; }
    if (kb == DC_KIND_SPHERE || ka == DC_KIND_SPHERE) {
        const FShape& S = kb == DC_KIND_SPHERE ? B : A;
        const FShape& O = kb == DC_KIND_SPHERE ? A : B;
        const V3 q = support(g, O, S.c - O.c);
        if (len2(S.c - q) > 1e-12 && !consider(normalize(&S == &B ? S.c - q : q - S.c), 0, nullptr, 0)) return false;
    }
    if (best < -margin) return false;
    if (generic) {   // 0xC53326..0xC535C3: sau quet, day B ra theo n (max(lun,0)+0.25, D7A348) -> GJK diem gan nhat; 2 lan
        const V3 offA = shiftA ? off : V3{}, offB = shiftA ? V3{} : off;
        V3 n = bn, pa, pb;
        double d = best;
        bool okp = false;
        for (int k = 0; k < 2; ++k) {
            const V3 S = n * ((d > 0 ? d : 0.0) + 0.25);
            V3 ga, gb;
            if (!(gjk_distance(g, A, B, D - S, &ga, &gb) > 0)) { okp = false; break; }   // van chong: giu ket qua quet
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
    V3 wa = support(g, A, bn), wb = support(g, B, -bn);
    if (shiftA) wa = wa + off; else wb = wb + off;
    out.la = ia.point(wa); out.lb = ib.point(wb); out.n = bn;
    return true;
}

int terrain_vs(const Geo& g, const FShape& T, const FShape& O, const Xf& ito, const Xf& itt, bool terrain_is_a, Cand* out) {
    const dync::Terrain* tr = T.s->terr;
    if (!tr) return -1;
    const float* p = T.s->c.p;
    const double sx = p[2], sz = p[3];
    if (sx <= 0 || sz <= 0) return 0;
    const Xf& inv = T.inv;
    const bool convex = O.s->c.kind == DC_KIND_CONVEX;
    const uint32_t nvert = convex ? O.nv : O.nl;
    int n = 0;
    for (uint32_t vi = 0; vi < nvert; ++vi) {
        if (n >= 8) break;
        const V3 wv = convex ? V3{g.X[O.vo + vi], g.Y[O.vo + vi], g.Z[O.vo + vi]} : g.VL[O.lo + vi];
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
        const V3 ns = normalize(T.x.dir(nl));
        const V3 ws = T.x.point({l.x, h, l.z});
        Cand c;
        if (terrain_is_a) { c.la = itt.point(ws); c.lb = ito.point(wv); c.n = ns; }
        else { c.la = ito.point(wv); c.lb = itt.point(ws); c.n = -ns; }
        out[n++] = c;
    }
    return n;
}

float combine_friction(float a, float b) {
    if (a < 0) return -a;
    if (b < 0) return -b;
    return a * b;
}

struct PairOut {
    Manifold m;
    int existing = -1;
    bool hit = false;
    int shape_tests = 0, hits = 0, unsupported = 0, pn = 0, pk = 0, red = 0;
};

void insert_point(const Xf& xa, const Xf& xb, Manifold& m, Cand c, PairOut& st) {
    const double nn = len2(c.n);
    if (std::fabs(1.0 - nn) > 0.05) return;
    Legacy32_DynCapPoint p = {};
    store(p.n, c.n); store(p.la, c.la); store(p.lb, c.lb);
    p.depth = float(dot(c.n, xa.point(c.la) - xb.point(c.lb)));
    int k = 0;
    for (; k < m.count; ++k)
        if (len2(v3(m.pt[k].la) - c.la) < 0.0025 || len2(v3(m.pt[k].lb) - c.lb) < 0.0025) break;
    if (k < m.count) {
        memcpy(m.pt[k].n, p.n, 12); memcpy(m.pt[k].la, p.la, 12); memcpy(m.pt[k].lb, p.lb, 12);
        m.pt[k].depth = p.depth;
        ++st.pk;
    } else if (m.count < 4) {
        m.pt[m.count++] = p;
        ++st.pn;
    } else {
        int w = 0;
        for (int i = 1; i < 4; ++i) if (m.pt[i].depth < m.pt[w].depth) w = i;
        if (p.depth > m.pt[w].depth) m.pt[w] = p;
        ++st.red;
    }
}

// ------------------------------------------------------------------ solver SIMD
struct alignas(32) SAcc { float vw[8]; float bvw[8]; };   // v.xyz 0 w.xyz 0 | pv 0 pw 0
struct alignas(32) SRow {
    float Ja[8], Jb[8], Ma[8], Mb[8];
    int ia, ib;
    float rhs, imp, rhsb, impb, eff, mu;
};
struct DRow {                                             // hang dung nhu dync (double -> float)
    float J[12], MJ[12];
    float rhs, imp, rhsb, impb, eff, mu;
};

void mat3(const float* m, V3 v, V3& o) {
    o = {m[0] * v.x + m[1] * v.y + m[2] * v.z, m[3] * v.x + m[4] * v.y + m[5] * v.z, m[6] * v.x + m[7] * v.y + m[8] * v.z};
}
void build_jac(DRow& r, V3 n, V3 rA, V3 rB, const Body& A, const Body& B) {
    const V3 ja = cross(rA, n) * -1.0, jb = cross(rB, n);
    store(r.J, -n); store(r.J + 3, ja); store(r.J + 6, n); store(r.J + 9, jb);
    V3 ia, ib;
    mat3(A.c.inv_i_world, v3(r.J + 3), ia); mat3(B.c.inv_i_world, v3(r.J + 9), ib);
    store(r.MJ, v3(r.J) * A.c.inv_mass); store(r.MJ + 3, ia); store(r.MJ + 6, v3(r.J + 6) * B.c.inv_mass); store(r.MJ + 9, ib);
    double k = 0;
    for (int i = 0; i < 12; ++i) k += double(r.J[i]) * r.MJ[i];
    r.eff = k != 0 ? float(1.0 / k) : 0.0f;
}
void pack(const DRow& d, int ia, int ib, SRow& s) {
    const float z = 0.0f;
    const float ja[8] = {d.J[0], d.J[1], d.J[2], z, d.J[3], d.J[4], d.J[5], z};
    const float jb[8] = {d.J[6], d.J[7], d.J[8], z, d.J[9], d.J[10], d.J[11], z};
    const float ma[8] = {d.MJ[0], d.MJ[1], d.MJ[2], z, d.MJ[3], d.MJ[4], d.MJ[5], z};
    const float mb[8] = {d.MJ[6], d.MJ[7], d.MJ[8], z, d.MJ[9], d.MJ[10], d.MJ[11], z};
    memcpy(s.Ja, ja, 32); memcpy(s.Jb, jb, 32); memcpy(s.Ma, ma, 32); memcpy(s.Mb, mb, 32);
    s.ia = ia; s.ib = ib;
    s.rhs = d.rhs; s.imp = d.imp; s.rhsb = d.rhsb; s.impb = d.impb; s.eff = d.eff; s.mu = d.mu;
}

#if defined(__AVX__)
inline float hsum8(__m256 x) {
    __m128 s = _mm_add_ps(_mm256_castps256_ps128(x), _mm256_extractf128_ps(x, 1));
    s = _mm_add_ps(s, _mm_movehl_ps(s, s));
    s = _mm_add_ss(s, _mm_shuffle_ps(s, s, 1));
    return _mm_cvtss_f32(s);
}
inline float jdot(const SRow& r, const float* a, const float* b) {
    return hsum8(_mm256_add_ps(_mm256_mul_ps(_mm256_load_ps(r.Ja), _mm256_load_ps(a)), _mm256_mul_ps(_mm256_load_ps(r.Jb), _mm256_load_ps(b))));
}
inline void apply(const SRow& r, float d, float* a, float* b) {
    const __m256 dd = _mm256_set1_ps(d);
    _mm256_store_ps(a, _mm256_add_ps(_mm256_load_ps(a), _mm256_mul_ps(_mm256_load_ps(r.Ma), dd)));
    _mm256_store_ps(b, _mm256_add_ps(_mm256_load_ps(b), _mm256_mul_ps(_mm256_load_ps(r.Mb), dd)));
}
#elif defined(DYNF_SSE)
inline float hsum4(__m128 s) {
    s = _mm_add_ps(s, _mm_movehl_ps(s, s));
    s = _mm_add_ss(s, _mm_shuffle_ps(s, s, 1));
    return _mm_cvtss_f32(s);
}
inline float jdot(const SRow& r, const float* a, const float* b) {
    const __m128 x = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_load_ps(r.Ja), _mm_load_ps(a)), _mm_mul_ps(_mm_load_ps(r.Ja + 4), _mm_load_ps(a + 4))),
                                _mm_add_ps(_mm_mul_ps(_mm_load_ps(r.Jb), _mm_load_ps(b)), _mm_mul_ps(_mm_load_ps(r.Jb + 4), _mm_load_ps(b + 4))));
    return hsum4(x);
}
inline void apply(const SRow& r, float d, float* a, float* b) {
    const __m128 dd = _mm_set1_ps(d);
    _mm_store_ps(a, _mm_add_ps(_mm_load_ps(a), _mm_mul_ps(_mm_load_ps(r.Ma), dd)));
    _mm_store_ps(a + 4, _mm_add_ps(_mm_load_ps(a + 4), _mm_mul_ps(_mm_load_ps(r.Ma + 4), dd)));
    _mm_store_ps(b, _mm_add_ps(_mm_load_ps(b), _mm_mul_ps(_mm_load_ps(r.Mb), dd)));
    _mm_store_ps(b + 4, _mm_add_ps(_mm_load_ps(b + 4), _mm_mul_ps(_mm_load_ps(r.Mb + 4), dd)));
}
#else
inline float jdot(const SRow& r, const float* a, const float* b) {
    float s = 0;
    for (int i = 0; i < 8; ++i) s += r.Ja[i] * a[i] + r.Jb[i] * b[i];
    return s;
}
inline void apply(const SRow& r, float d, float* a, float* b) {
    for (int i = 0; i < 8; ++i) { a[i] += r.Ma[i] * d; b[i] += r.Mb[i] * d; }
}
#endif

// ---- che do "exact": SIMD nhung giu dung thu tu lam tron cua dync (jdot: 4 tong rieng float(r + double(J)*x), cong double;
// apply: float(x + double(MJ)*d)) -> xung / van toc trung tung bit voi dync. Bo dem body xen ke v0 w0 v1 w1 v2 w2 0 0.
struct alignas(32) XAcc { float vw[8]; float bvw[8]; };
struct alignas(32) XRow {
    double Jt[3][4];        // Jt[i] = {J[i], J[3+i], J[6+i], J[9+i]} (lan = 4 tong rieng cua jdot dync)
    double Ma[8], Mb[8];    // MJ xen ke theo bo dem body
    int ia, ib;
    float rhs, imp, rhsb, impb, eff, mu;
};
void xpack(const DRow& d, int ia, int ib, XRow& x) {
    for (int i = 0; i < 3; ++i) { x.Jt[i][0] = d.J[i]; x.Jt[i][1] = d.J[3 + i]; x.Jt[i][2] = d.J[6 + i]; x.Jt[i][3] = d.J[9 + i]; }
    for (int i = 0; i < 3; ++i) {
        x.Ma[2 * i] = d.MJ[i]; x.Ma[2 * i + 1] = d.MJ[3 + i];
        x.Mb[2 * i] = d.MJ[6 + i]; x.Mb[2 * i + 1] = d.MJ[9 + i];
    }
    x.Ma[6] = x.Ma[7] = x.Mb[6] = x.Mb[7] = 0;
    x.ia = ia; x.ib = ib;
    x.rhs = d.rhs; x.imp = d.imp; x.rhsb = d.rhsb; x.impb = d.impb; x.eff = d.eff; x.mu = d.mu;
}
inline double xjdot(const XRow& r, const float* a, const float* b) {
#if defined(__AVX__)
    __m256d acc = _mm256_setzero_pd();
    for (int i = 0; i < 3; ++i) {
        const __m128 x4 = _mm_loadh_pi(_mm_loadl_pi(_mm_setzero_ps(), reinterpret_cast<const __m64*>(a + 2 * i)), reinterpret_cast<const __m64*>(b + 2 * i));
        acc = _mm256_cvtps_pd(_mm256_cvtpd_ps(_mm256_add_pd(acc, _mm256_mul_pd(_mm256_load_pd(r.Jt[i]), _mm256_cvtps_pd(x4)))));
    }
    alignas(32) double t[4];
    _mm256_store_pd(t, acc);
    return ((t[0] + t[1]) + t[2]) + t[3];
#else
    float q[4] = {0, 0, 0, 0};
    for (int i = 0; i < 3; ++i) {
        const float x[4] = {a[2 * i], a[2 * i + 1], b[2 * i], b[2 * i + 1]};
        for (int l = 0; l < 4; ++l) q[l] = float(q[l] + r.Jt[i][l] * x[l]);
    }
    return ((double(q[0]) + q[1]) + q[2]) + q[3];
#endif
}
inline void xapply(const XRow& r, double d, float* a, float* b) {
#if defined(__AVX__)
    const __m256d dd = _mm256_set1_pd(d);
    _mm_store_ps(a, _mm256_cvtpd_ps(_mm256_add_pd(_mm256_cvtps_pd(_mm_load_ps(a)), _mm256_mul_pd(_mm256_load_pd(r.Ma), dd))));
    _mm_store_ps(a + 4, _mm256_cvtpd_ps(_mm256_add_pd(_mm256_cvtps_pd(_mm_load_ps(a + 4)), _mm256_mul_pd(_mm256_load_pd(r.Ma + 4), dd))));
    _mm_store_ps(b, _mm256_cvtpd_ps(_mm256_add_pd(_mm256_cvtps_pd(_mm_load_ps(b)), _mm256_mul_pd(_mm256_load_pd(r.Mb), dd))));
    _mm_store_ps(b + 4, _mm256_cvtpd_ps(_mm256_add_pd(_mm256_cvtps_pd(_mm_load_ps(b + 4)), _mm256_mul_pd(_mm256_load_pd(r.Mb + 4), dd))));
#else
    for (int i = 0; i < 6; ++i) { a[i] = float(a[i] + r.Ma[i] * d); b[i] = float(b[i] + r.Mb[i] * d); }
#endif
}

struct SolveScratch {
    std::vector<int> solverBody;
    std::vector<DRow> drows;
    std::vector<SRow> rows;
    std::vector<SAcc> acc;
    std::vector<XRow> xrows;
    std::vector<XAcc> xacc;
};
}  // namespace

// ------------------------------------------------------------------ Impl
struct Engine::Impl {
    Config cfg;
    Pool pool;
    // cache moi buoc
    std::vector<Xf> bx, binv;
    std::vector<FShape> fs;
    std::vector<AxCache> axc;
    std::unique_ptr<std::atomic<uint8_t>[]> axs;
    size_t axcN = 0;
    std::vector<double> X, Y, Z;
    std::vector<V3> VL;
    std::vector<uint8_t> needBody;
    std::vector<std::pair<int, int>> pairs;
    std::vector<PairOut> po;
    // broadphase
    struct End { float lo; int b; };
    std::vector<End> ends;
    std::vector<float> mnx, mxx, mny, mxy, mnz, mxz;
    std::vector<uint8_t> fl;
    std::vector<int> bid;
    std::vector<std::vector<std::pair<int, int>>> tpairs;
    // solver
    std::vector<int> gstart, gman, sidx;
    std::vector<SolveScratch> scratch;

    explicit Impl(const Config& c) : cfg(c), pool(std::max(1, c.threads)) { scratch.resize(size_t(pool.size())); }

    void prep_bodies(Scene& s);
    void broadphase(Scene& s, Stats& st, const Options& o);
    void manifold_update(Scene& s, Stats& st);
    void prep_shapes(Scene& s);
    void narrow_pair(const Scene& s, const Geo& g, int ia, int ib, const Options& o, PairOut& out) const;
    void narrowphase(Scene& s, Stats& st, const Options& o);
    void solve(Scene& s, Stats& st);
    void solve_group(Scene& s, int g, SolveScratch& sc);
    void solve_exact(Scene& s, int g0, int g1, int nn, SolveScratch& sc);
};

void Engine::Impl::prep_bodies(Scene& s) {
    const int nb = int(s.bodies.size());
    bx.resize(size_t(nb)); binv.resize(size_t(nb));
    pool.run(nb, 2048, [&](int b0, int b1) {
        for (int i = b0; i < b1; ++i) { bx[size_t(i)] = Xf::from(s.bodies[size_t(i)].c.xf); binv[size_t(i)] = bx[size_t(i)].inverse(); }
    });
}

// ---- broadphase: proxy giong dync (double -> float), quet SAP tren SoA float
void Engine::Impl::broadphase(Scene& s, Stats& st, const Options& o) {
    const auto t0 = clk::now();
    const int nb = int(s.bodies.size());
    pool.run(nb, 2048, [&](int b0, int b1) {
        for (int i = b0; i < b1; ++i) {
            Body& b = s.bodies[size_t(i)];
            if (!(b.c.flags & 8) || b.shapes.empty()) continue;
            if ((b.c.flags & 0x10) && o.use_proxy_for_sleeping) continue;
            const Xf& x = bx[size_t(i)];
            const V3 lo = v3(b.c.box), hi = v3(b.c.box + 3);
            const V3 c = (lo + hi) * 0.5, h = (hi - lo) * 0.5;
            const V3 wc = x.point(c);
            const V3 wh = {std::fabs(x.r[0].x) * h.x + std::fabs(x.r[1].x) * h.y + std::fabs(x.r[2].x) * h.z,
                           std::fabs(x.r[0].y) * h.x + std::fabs(x.r[1].y) * h.y + std::fabs(x.r[2].y) * h.z,
                           std::fabs(x.r[0].z) * h.x + std::fabs(x.r[1].z) * h.y + std::fabs(x.r[2].z) * h.z};
            store(b.c.proxy, wc - wh); store(b.c.proxy + 3, wc + wh);
        }
    });
    ends.clear();
    for (int i = 0; i < nb; ++i) {
        const Body& b = s.bodies[size_t(i)];
        if (!(b.c.flags & 8) || b.shapes.empty()) continue;
        ends.push_back({b.c.proxy[0], i});
    }
    std::sort(ends.begin(), ends.end(), [](const End& a, const End& b) { return a.lo < b.lo || (a.lo == b.lo && a.b < b.b); });
    const int n = int(ends.size());
    const int padN = n + 8;
    // dem bang NaN (khong phai +inf): "NaN <= x" luon sai, ke ca khi proxy max x = +inf (voi +inf, lan dem lot qua -> cap
    // (-1, a) -> hong heap). review_fast_collide 09/12, test: edge_test inf.
    mnx.assign(size_t(padN), NAN); mxx.assign(size_t(padN), -INFINITY);
    mny.assign(size_t(padN), 0); mxy.assign(size_t(padN), 0); mnz.assign(size_t(padN), 0); mxz.assign(size_t(padN), 0);
    fl.assign(size_t(padN), 0); bid.assign(size_t(padN), -1);
    for (int k = 0; k < n; ++k) {
        const Body& b = s.bodies[size_t(ends[size_t(k)].b)];
        mnx[size_t(k)] = b.c.proxy[0]; mny[size_t(k)] = b.c.proxy[1]; mnz[size_t(k)] = b.c.proxy[2];
        mxx[size_t(k)] = b.c.proxy[3]; mxy[size_t(k)] = b.c.proxy[4]; mxz[size_t(k)] = b.c.proxy[5];
        fl[size_t(k)] = uint8_t((b.c.flags & 1) | ((b.c.flags & 0x10) ? 2 : 0));
        bid[size_t(k)] = ends[size_t(k)].b;
    }
    const int nt = pool.size();
    if (int(tpairs.size()) < nt * 4) tpairs.resize(size_t(nt) * 4);
    const int nchunks = std::min(int(tpairs.size()), std::max(1, (n + 511) / 512));
    for (int c = 0; c < nchunks; ++c) tpairs[size_t(c)].clear();
    pool.run(nchunks, 1, [&](int c0, int c1) {
        for (int c = c0; c < c1; ++c) {
            auto& out = tpairs[size_t(c)];
            const int i0 = int(int64_t(n) * c / nchunks), i1 = int(int64_t(n) * (c + 1) / nchunks);
            for (int i = i0; i < i1; ++i) {
                const float axx = mxx[size_t(i)], ay0 = mny[size_t(i)], ay1 = mxy[size_t(i)], az0 = mnz[size_t(i)], az1 = mxz[size_t(i)];
                const uint8_t fa = fl[size_t(i)];
                const int a = bid[size_t(i)];
                int j = i + 1;
#if defined(__AVX__)
                const __m256 vx = _mm256_set1_ps(axx), vy0 = _mm256_set1_ps(ay0), vy1 = _mm256_set1_ps(ay1), vz0 = _mm256_set1_ps(az0), vz1 = _mm256_set1_ps(az1);
                for (; j < n; j += 8) {
                    const int mx = _mm256_movemask_ps(_mm256_cmp_ps(_mm256_loadu_ps(&mnx[size_t(j)]), vx, _CMP_LE_OQ));
                    if (!mx) break;
                    const __m256 oy = _mm256_and_ps(_mm256_cmp_ps(_mm256_loadu_ps(&mny[size_t(j)]), vy1, _CMP_NGT_UQ), _mm256_cmp_ps(vy0, _mm256_loadu_ps(&mxy[size_t(j)]), _CMP_NGT_UQ));
                    const __m256 oz = _mm256_and_ps(_mm256_cmp_ps(_mm256_loadu_ps(&mnz[size_t(j)]), vz1, _CMP_NGT_UQ), _mm256_cmp_ps(vz0, _mm256_loadu_ps(&mxz[size_t(j)]), _CMP_NGT_UQ));
                    int m = mx & _mm256_movemask_ps(_mm256_and_ps(oy, oz));
                    while (m) {
                        const int l = ctz32(unsigned(m));
                        m &= m - 1;
                        const int k = j + l;
                        const uint8_t fb = fl[size_t(k)];
                        if ((fa & fb & 1) || (fa & fb & 2)) continue;
                        const int b = bid[size_t(k)];
                        out.push_back({std::min(a, b), std::max(a, b)});
                    }
                    if (mx != 0xFF) break;
                }
#elif defined(DYNF_SSE)
                const __m128 vx = _mm_set1_ps(axx), vy0 = _mm_set1_ps(ay0), vy1 = _mm_set1_ps(ay1), vz0 = _mm_set1_ps(az0), vz1 = _mm_set1_ps(az1);
                for (; j < n; j += 4) {
                    const int mx = _mm_movemask_ps(_mm_cmple_ps(_mm_loadu_ps(&mnx[size_t(j)]), vx));
                    if (!mx) break;
                    const __m128 oy = _mm_and_ps(_mm_cmpngt_ps(_mm_loadu_ps(&mny[size_t(j)]), vy1), _mm_cmpngt_ps(vy0, _mm_loadu_ps(&mxy[size_t(j)])));
                    const __m128 oz = _mm_and_ps(_mm_cmpngt_ps(_mm_loadu_ps(&mnz[size_t(j)]), vz1), _mm_cmpngt_ps(vz0, _mm_loadu_ps(&mxz[size_t(j)])));
                    int m = mx & _mm_movemask_ps(_mm_and_ps(oy, oz));
                    while (m) {
                        const int l = ctz32(unsigned(m));
                        m &= m - 1;
                        const int k = j + l;
                        const uint8_t fb = fl[size_t(k)];
                        if ((fa & fb & 1) || (fa & fb & 2)) continue;
                        const int b = bid[size_t(k)];
                        out.push_back({std::min(a, b), std::max(a, b)});
                    }
                    if (mx != 0xF) break;
                }
#else
                for (; j < n && mnx[size_t(j)] <= axx; ++j) {
                    if (mny[size_t(j)] > ay1 || ay0 > mxy[size_t(j)] || mnz[size_t(j)] > az1 || az0 > mxz[size_t(j)]) continue;
                    const uint8_t fb = fl[size_t(j)];
                    if ((fa & fb & 1) || (fa & fb & 2)) continue;
                    const int b = bid[size_t(j)];
                    out.push_back({std::min(a, b), std::max(a, b)});
                }
#endif
            }
        }
    });
    pairs.clear();
    for (int c = 0; c < nchunks; ++c) pairs.insert(pairs.end(), tpairs[size_t(c)].begin(), tpairs[size_t(c)].end());
    std::sort(pairs.begin(), pairs.end());
    st.pairs += int(pairs.size());
    st.us_broad += us_since(t0);
}

// ---- ManifoldUpdate (cung phep tinh dync, xf body tu cache)
void Engine::Impl::manifold_update(Scene& s, Stats& st) {
    const auto t0 = clk::now();
    const int nm = int(s.man.size());
    std::atomic<int> dropped{0};
    pool.run(nm, 4096, [&](int m0, int m1) {
        int dr = 0;
        for (int mi = m0; mi < m1; ++mi) {
            Manifold& m = s.man[size_t(mi)];
            const Body& A = s.bodies[size_t(m.a)];
            const Body& B = s.bodies[size_t(m.b)];
            if ((A.c.flags & B.c.flags & 0x10) != 0) continue;
            const Xf &xa = bx[size_t(m.a)], &xb = bx[size_t(m.b)];
            for (int i = 0; i < m.count;) {
                Legacy32_DynCapPoint& p = m.pt[i];
                const V3 wb = xb.point(v3(p.lb)), wa = xa.point(v3(p.la));
                const V3 d = {float(wa.x - wb.x), float(wa.y - wb.y), float(wa.z - wb.z)};
                const V3 n = v3(p.n);
                const float depth = float(dot(n, d));
                p.depth = depth;
                bool drop = -0.02f > depth;
                if (!drop) { const V3 t = d - n * double(depth); drop = !(0.0025f > float(len2(t))); }
                if (drop) { --m.count; if (i != m.count) m.pt[i] = m.pt[m.count]; ++dr; continue; }
                ++i;
            }
        }
        dropped += dr;
    });
    st.points_dropped += dropped.load();
    s.man.erase(std::remove_if(s.man.begin(), s.man.end(), [](const Manifold& m) { return m.count == 0; }), s.man.end());
    s.relink();
    st.us_update += us_since(t0);
}

// ---- cache shape cho moi body co trong cap
void Engine::Impl::prep_shapes(Scene& s) {
    const int nb = int(s.bodies.size()), ns = int(s.shapes.size());
    needBody.assign(size_t(nb), 0);
    for (auto& p : pairs) { needBody[size_t(p.first)] = 1; needBody[size_t(p.second)] = 1; }
    fs.resize(size_t(ns));
    uint32_t vo = 0, lo = 0;
    for (int i = 0; i < ns; ++i) fs[size_t(i)].ready = false;
    for (int b = 0; b < nb; ++b) {
        if (!needBody[size_t(b)]) continue;
        for (int si : s.bodies[size_t(b)].shapes) {
            FShape& f = fs[size_t(si)];
            const Shape& S = s.shapes[size_t(si)];
            f.s = &S; f.body = b; f.ready = true; f.nv = f.np = f.nl = 0; f.vo = vo; f.lo = lo;
            if (S.c.kind == DC_KIND_CONVEX && S.hull) {
                f.nv = uint32_t(S.hull->v.size());
                f.np = f.nv ? (f.nv + kPad - 1) / kPad * kPad : 0;
                vo += f.np;
            } else if (S.c.kind == DC_KIND_BOX) { f.nl = 8; lo += 8; }
            else if (S.c.kind == DC_KIND_SPHERE) { f.nl = 1; lo += 1; }
        }
    }
    X.resize(vo); Y.resize(vo); Z.resize(vo); VL.resize(lo);
    pool.run(nb, 512, [&](int b0, int b1) {
        for (int b = b0; b < b1; ++b) {
            if (!needBody[size_t(b)]) continue;
            for (int si : s.bodies[size_t(b)].shapes) {
                FShape& f = fs[size_t(si)];
                const Shape& S = *f.s;
                f.x = Xf::from(S.c.xf).then(bx[size_t(b)]);
                f.c = f.x.t;
                if (S.c.kind == DC_KIND_CONVEX && S.hull)
                    f.c = f.x.point(V3{(S.hull->box[0] + S.hull->box[3]) * 0.5, (S.hull->box[1] + S.hull->box[4]) * 0.5, (S.hull->box[2] + S.hull->box[5]) * 0.5});
                if (S.c.kind == DC_KIND_TERRAIN) f.inv = f.x.inverse();
                f.obb = false;
                if (S.c.kind == DC_KIND_BOX || S.c.kind == DC_KIND_SPHERE || (S.c.kind == DC_KIND_CONVEX && S.hull && !S.hull->v.empty())) {
                    double lo[3], hi[3];
                    if (S.c.kind == DC_KIND_CONVEX) {
                        for (int k = 0; k < 3; ++k) { lo[k] = 1e300; hi[k] = -1e300; }
                        for (const V3& v : S.hull->v) {
                            lo[0] = std::min(lo[0], v.x); lo[1] = std::min(lo[1], v.y); lo[2] = std::min(lo[2], v.z);
                            hi[0] = std::max(hi[0], v.x); hi[1] = std::max(hi[1], v.y); hi[2] = std::max(hi[2], v.z);
                        }
                    } else {
                        for (int k = 0; k < 3; ++k) { const double h = std::fabs(double(S.c.p[S.c.kind == DC_KIND_BOX ? k : 0])); lo[k] = -h; hi[k] = h; }
                    }
                    f.oc = f.x.point({(lo[0] + hi[0]) * 0.5, (lo[1] + hi[1]) * 0.5, (lo[2] + hi[2]) * 0.5});
                    for (int k = 0; k < 3; ++k) f.oe[k] = f.x.r[k] * ((hi[k] - lo[k]) * 0.5);
                    f.obb = std::isfinite(f.oc.x) && std::isfinite(f.oc.y) && std::isfinite(f.oc.z);
                }
                if (f.nv) {
                    const auto& hv = S.hull->v;
                    for (uint32_t k = 0; k < f.np; ++k) {
                        const V3 w = f.x.point(hv[k < f.nv ? k : 0]);
                        X[f.vo + k] = w.x; Y[f.vo + k] = w.y; Z[f.vo + k] = w.z;
                    }
                }
                if (S.c.kind == DC_KIND_BOX)
                    for (int k = 0; k < 8; ++k)
                        VL[f.lo + uint32_t(k)] = f.x.point({(k & 1 ? 1.0 : -1.0) * S.c.p[0], (k & 2 ? 1.0 : -1.0) * S.c.p[1], (k & 4 ? 1.0 : -1.0) * S.c.p[2]});
                if (S.c.kind == DC_KIND_SPHERE) VL[f.lo] = f.c + V3{0, -double(S.c.p[0]), 0};
            }
        }
    });
}

void Engine::Impl::narrow_pair(const Scene& s, const Geo& g, int ia, int ib, const Options& o, PairOut& out) const {
    const Body& A = s.bodies[size_t(ia)];
    const Body& B = s.bodies[size_t(ib)];
    out.existing = -1; out.hit = false;
    out.shape_tests = out.hits = out.unsupported = out.pn = out.pk = out.red = 0;
    for (int m : A.man) {
        const Manifold& M = s.man[size_t(m)];
        if ((M.a == ia && M.b == ib) || (M.a == ib && M.b == ia)) { out.existing = m; break; }
    }
    if (out.existing >= 0) out.m = s.man[size_t(out.existing)];
    else { out.m = Manifold{}; out.m.a = ia; out.m.b = ib; }
    const Xf &ina = binv[size_t(ia)], &inb = binv[size_t(ib)];
    Cand cand[8];
    for (int sa : A.shapes)
        for (int sb : B.shapes) {
            const Shape &SA = s.shapes[size_t(sa)], &SB = s.shapes[size_t(sb)];
            if (!((SB.c.mask & SA.c.group) || (SA.c.mask & SB.c.group))) continue;
            ++out.shape_tests;
            const FShape &wa = fs[size_t(sa)], &wb = fs[size_t(sb)];
            int n = 0;
            const bool ta = SA.c.kind == DC_KIND_TERRAIN, tb = SB.c.kind == DC_KIND_TERRAIN;
            const auto known = [](uint32_t k) { return k == DC_KIND_SPHERE || k == DC_KIND_BOX || k == DC_KIND_CONVEX; };
            if ((ta && (SB.c.kind == DC_KIND_SPHERE || SB.c.kind == DC_KIND_BOX)) || (tb && (SA.c.kind == DC_KIND_SPHERE || SA.c.kind == DC_KIND_BOX))) n = 0;   // nhu dync: bang exe khong co
            else if (ta && !tb && known(SB.c.kind)) n = terrain_vs(g, wa, wb, inb, ina, true, cand);
            else if (tb && !ta && known(SA.c.kind)) n = terrain_vs(g, wb, wa, ina, inb, false, cand);
            else if (known(SA.c.kind) && known(SB.c.kind)) {
                if ((SA.c.kind == DC_KIND_CONVEX && !SA.hull) || (SB.c.kind == DC_KIND_CONVEX && !SB.hull)) n = -1;
                else if (cfg.sat_pretest && obb_separated(wa, wb, o.hit_margin)) n = 0;
                else {
                    V3 hint, *ph = nullptr;
                    if ((out.existing >= 0 || out.hit) && out.m.count > 0) {
                        hint = v3(out.m.pt[0].n);
                        if (out.m.a != ia) hint = -hint;
                        ph = &hint;
                    }
                    n = axis_search(g, wa, wb, sa, sb, ina, inb, ph, o.hit_margin, cand[0], out.m.a == ia,
                                    SA.c.kind == DC_KIND_CONVEX || SB.c.kind == DC_KIND_CONVEX) ? 1 : 0;
                }
            } else n = -1;
            if (n < 0) { ++out.unsupported; continue; }
            if (n == 0) continue;
            ++out.hits;
            out.hit = true;
            Manifold& m = out.m;
            m.friction = combine_friction(SA.c.friction, SB.c.friction);
            m.restitution = float((double(SB.c.restitution) + double(SA.c.restitution)) * 0.5);
            const Xf &ma = bx[size_t(m.a)], &mb = bx[size_t(m.b)];
            for (int k = 0; k < n; ++k) {
                Cand c = cand[k];
                if (m.a != ia) { std::swap(c.la, c.lb); c.n = -c.n; }
                insert_point(ma, mb, m, c, out);
            }
        }
}

void Engine::Impl::narrowphase(Scene& s, Stats& st, const Options& o) {
    const auto t0 = clk::now();
    prep_shapes(s);
    if (axcN < s.shapes.size()) { axcN = s.shapes.size() + s.shapes.size() / 2; axs.reset(new std::atomic<uint8_t>[axcN]); }
    axc.resize(s.shapes.size());
    for (size_t i = 0; i < s.shapes.size(); ++i) axs[i].store(0, std::memory_order_relaxed);
    Geo g{&s, &bx, &binv, &fs, X.data(), Y.data(), Z.data(), VL.data(), axc.data(), axs.get()};
    const int np = int(pairs.size());
    po.resize(size_t(np));
    pool.run(np, np < 256 ? np : 16, [&](int p0, int p1) {
        for (int p = p0; p < p1; ++p) narrow_pair(s, g, pairs[size_t(p)].first, pairs[size_t(p)].second, o, po[size_t(p)]);
    });
    for (int p = 0; p < np; ++p) {                       // gop tuan tu theo thu tu cap (giong dync)
        PairOut& r = po[size_t(p)];
        st.shape_tests += r.shape_tests; st.hits += r.hits; st.unsupported += r.unsupported;
        st.points_new += r.pn; st.points_kept += r.pk; st.reduced += r.red;
        if (r.existing >= 0) { if (r.hit) s.man[size_t(r.existing)] = r.m; }
        else if (r.hit) {
            s.man.push_back(r.m);
            const int mi = int(s.man.size()) - 1;
            s.bodies[size_t(r.m.a)].man.push_back(mi);
            if (r.m.b != r.m.a) s.bodies[size_t(r.m.b)].man.push_back(mi);
        }
    }
    st.us_narrow += us_since(t0);
}

// ---- solver
void Engine::Impl::solve_group(Scene& s, int gi, SolveScratch& sc) {
    const int g0 = gstart[size_t(gi)], g1 = gstart[size_t(gi) + 1];
    sc.solverBody.assign(1, -1);
    int nn = 0;
    for (int k = g0; k < g1; ++k) nn += s.man[size_t(gman[size_t(k)])].count;
    const bool exact = cfg.exact_solver;
    sc.drows.resize(size_t(nn) * 2);
    if (exact) sc.xrows.resize(size_t(nn) * 2); else sc.rows.resize(size_t(nn) * 2);
    const float dt = s.w.dt;
    int k = 0;
    for (int q = g0; q < g1; ++q) {
        Manifold& m = s.man[size_t(gman[size_t(q)])];
        Body& A = s.bodies[size_t(m.a)];
        Body& B = s.bodies[size_t(m.b)];
        int ib[2];
        const int bodiesAB[2] = {m.a, m.b};
        for (int t = 0; t < 2; ++t) {
            Body& b = s.bodies[size_t(bodiesAB[t])];
            if (b.is_static()) ib[t] = 0;
            else {
                int& si = sidx[size_t(bodiesAB[t])];
                if (si < 0) { si = int(sc.solverBody.size()); sc.solverBody.push_back(bodiesAB[t]); }
                ib[t] = si;
            }
        }
        const Xf &xa = bx[size_t(m.a)], &xb = bx[size_t(m.b)];
        const V3 va = v3(A.c.v), wa = v3(A.c.w), vb = v3(B.c.v), wb = v3(B.c.w);
        for (int p = 0; p < m.count; ++p, ++k) {
            Legacy32_DynCapPoint& P = m.pt[p];
            const V3 n = v3(P.n);
            const V3 rA = xa.point(v3(P.la)) - xa.t, rB = xb.point(v3(P.lb)) - xb.t;
            DRow& r = sc.drows[size_t(k)];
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
            DRow& f = sc.drows[size_t(k + nn)];
            const double ax = std::fabs(n.x), ay = std::fabs(n.y), az = std::fabs(n.z);
            int axis = ax < ay ? 1 : 0;
            if ((axis ? ay : ax) < az) axis = 2;
            const int other = (1 << axis) & 3;
            double pc[3] = {0, 0, 0};
            const double nc[3] = {n.x, n.y, n.z};
            pc[axis] = -nc[other]; pc[other] = nc[axis];
            const V3 pp = normalize({pc[0], pc[1], pc[2]});
            const V3 qq = cross(pp, n);
            const V3 ut = pp * dot(u, pp) + qq * dot(u, qq);
            const V3 t = len2(ut) > 1.0e-6 ? normalize(ut) : pp;
            build_jac(f, t, rA, rB, A, B);
            const double jvf = dot(v3(f.J), va) + dot(v3(f.J + 3), wa) + dot(v3(f.J + 6), vb) + dot(v3(f.J + 9), wb);
            f.rhs = float(-jvf);
            f.imp = 0; f.impb = 0; f.rhsb = 0; f.mu = 0;
            if (exact) { xpack(r, ib[0], ib[1], sc.xrows[size_t(k)]); xpack(f, ib[0], ib[1], sc.xrows[size_t(k + nn)]); }
            else { pack(r, ib[0], ib[1], sc.rows[size_t(k)]); pack(f, ib[0], ib[1], sc.rows[size_t(k + nn)]); }
        }
    }
    if (exact) { solve_exact(s, g0, g1, nn, sc); return; }
    sc.acc.assign(sc.solverBody.size(), SAcc{});
    SRow* R = sc.rows.data();
    SAcc* acc = sc.acc.data();
    for (int i = 0; i < nn; ++i) {                          // warm start
        apply(R[i], R[i].imp, acc[R[i].ia].vw, acc[R[i].ib].vw);
        apply(R[i], R[i].impb, acc[R[i].ia].bvw, acc[R[i].ib].bvw);
    }
    for (int it = 0; it < s.w.iterations; ++it) {
        for (int i = 0; i < nn; ++i) {
            SRow& r = R[i];
            SAcc &a = acc[r.ia], &b = acc[r.ib];
            float l = (r.rhs - jdot(r, a.vw, b.vw)) * r.eff + r.imp;
            if (l < 0) l = 0;
            float d = l - r.imp; r.imp = l;
            apply(r, d, a.vw, b.vw);
            l = (r.rhsb - jdot(r, a.bvw, b.bvw)) * r.eff + r.impb;
            if (l < 0) l = 0;
            d = l - r.impb; r.impb = l;
            apply(r, d, a.bvw, b.bvw);
        }
        for (int i = 0; i < nn; ++i) {
            SRow& f = R[nn + i];
            SAcc &a = acc[f.ia], &b = acc[f.ib];
            const float lim = R[i].mu * R[i].imp;
            float l = (f.rhs - jdot(f, a.vw, b.vw)) * f.eff + f.imp;
            if (l < -lim) l = -lim; else if (lim < l) l = lim;
            const float d = l - f.imp; f.imp = l;
            apply(f, d, a.vw, b.vw);
        }
    }
    for (size_t i = 1; i < sc.solverBody.size(); ++i) {
        Body& b = s.bodies[size_t(sc.solverBody[i])];
        for (int c = 0; c < 3; ++c) {
            b.c.v[c] = float(b.c.v[c] + acc[i].vw[c]); b.c.w[c] = float(b.c.w[c] + acc[i].vw[4 + c]);
            b.c.pv[c] = float(b.c.pv[c] + acc[i].bvw[c]); b.c.pw[c] = float(b.c.pw[c] + acc[i].bvw[4 + c]);
        }
        sidx[size_t(sc.solverBody[i])] = -1;
    }
    k = 0;
    for (int q = g0; q < g1; ++q) {
        Manifold& m = s.man[size_t(gman[size_t(q)])];
        for (int p = 0; p < m.count; ++p, ++k) { m.pt[p].impulse = R[k].imp; m.pt[p].bias_impulse = R[k].impb; }
    }
}

void Engine::Impl::solve_exact(Scene& s, int g0, int g1, int nn, SolveScratch& sc) {
    sc.xacc.assign(sc.solverBody.size(), XAcc{});
    XRow* R = sc.xrows.data();
    XAcc* acc = sc.xacc.data();
    for (int i = 0; i < nn; ++i) {                          // 0xC42BA0 warm start
        xapply(R[i], R[i].imp, acc[R[i].ia].vw, acc[R[i].ib].vw);
        xapply(R[i], R[i].impb, acc[R[i].ia].bvw, acc[R[i].ib].bvw);
    }
    for (int it = 0; it < s.w.iterations; ++it) {
        for (int i = 0; i < nn; ++i) {                      // 0xC42530
            XRow& r = R[i];
            XAcc &a = acc[r.ia], &b = acc[r.ib];
            double l = (r.rhs - xjdot(r, a.vw, b.vw)) * r.eff + r.imp;
            if (l < 0) l = 0;
            double d = float(l) - double(r.imp); r.imp = float(l);
            xapply(r, d, a.vw, b.vw);
            l = (r.rhsb - xjdot(r, a.bvw, b.bvw)) * r.eff + r.impb;
            if (l < 0) l = 0;
            d = float(l) - double(r.impb); r.impb = float(l);
            xapply(r, d, a.bvw, b.bvw);
        }
        for (int i = 0; i < nn; ++i) {                      // 0xC42230
            XRow& f = R[nn + i];
            XAcc &a = acc[f.ia], &b = acc[f.ib];
            const double lim = double(R[i].mu) * R[i].imp;
            double l = (f.rhs - xjdot(f, a.vw, b.vw)) * f.eff + f.imp;
            if (l < -lim) l = -lim; else if (lim < l) l = lim;
            const double d = float(l) - double(f.imp); f.imp = float(l);
            xapply(f, d, a.vw, b.vw);
        }
    }
    for (size_t i = 1; i < sc.solverBody.size(); ++i) {     // 0xC37B50
        Body& b = s.bodies[size_t(sc.solverBody[i])];
        for (int c = 0; c < 3; ++c) {
            b.c.v[c] = float(b.c.v[c] + acc[i].vw[2 * c]); b.c.w[c] = float(b.c.w[c] + acc[i].vw[2 * c + 1]);
            b.c.pv[c] = float(b.c.pv[c] + acc[i].bvw[2 * c]); b.c.pw[c] = float(b.c.pw[c] + acc[i].bvw[2 * c + 1]);
        }
        sidx[size_t(sc.solverBody[i])] = -1;
    }
    int k = 0;                                              // 0xC35020
    for (int q = g0; q < g1; ++q) {
        Manifold& m = s.man[size_t(gman[size_t(q)])];
        for (int p = 0; p < m.count; ++p, ++k) { m.pt[p].impulse = R[k].imp; m.pt[p].bias_impulse = R[k].impb; }
    }
}

void Engine::Impl::solve(Scene& s, Stats& st) {
    const auto t0 = clk::now();
    s.relink();
    for (auto& b : s.bodies) b.mark = -1;
    for (auto& m : s.man) m.mark = -1;
    gstart.clear(); gman.clear();
    std::vector<int> stack;
    for (int mi = 0; mi < int(s.man.size()); ++mi) {        // CreateGroups 0xC4B610 (nhu dync)
        Manifold& m0 = s.man[size_t(mi)];
        if (m0.count == 0 || m0.mark != -1) continue;
        if ((s.bodies[size_t(m0.a)].c.flags & 3) && (s.bodies[size_t(m0.b)].c.flags & 3)) continue;
        gstart.push_back(int(gman.size()));
        stack.assign(1, mi);
        m0.mark = 0;
        while (!stack.empty()) {
            const int n = stack.back(); stack.pop_back();
            gman.push_back(n);
            for (int bi : {s.man[size_t(n)].a, s.man[size_t(n)].b}) {
                Body& b = s.bodies[size_t(bi)];
                if ((b.c.flags & 1) || b.mark != -1) continue;
                b.mark = 0;
                for (int c : b.man) {
                    Manifold& mc = s.man[size_t(c)];
                    if (mc.count != 0 && mc.mark == -1) {
                        stack.push_back(c); mc.mark = 0;
                        s.bodies[size_t(mc.a)].c.flags &= ~0x12u; s.bodies[size_t(mc.b)].c.flags &= ~0x12u;
                    }
                }
            }
        }
    }
    const int ng = int(gstart.size());
    gstart.push_back(int(gman.size()));
    st.groups += ng;
    if (s.w.mode != 0) { st.us_solve += us_since(t0); return; }
    // bien doi body theo Scene nay (solve co the goi rieng, khong qua collide)
    bx.resize(s.bodies.size());
    for (size_t i = 0; i < s.bodies.size(); ++i) bx[i] = Xf::from(s.bodies[i].c.xf);
    sidx.assign(s.bodies.size(), -1);
    int rows = 0;
    for (int k = 0; k < int(gman.size()); ++k) rows += 2 * s.man[size_t(gman[size_t(k)])].count;
    st.rows += rows;
    if (pool.size() > 1 && ng > 1 && rows >= 1024) {                     // nhom khong chung body dong -> song song, tat dinh
        pool.run(ng, 1, [&](int g0, int g1) {
            static thread_local SolveScratch tls;
            for (int gi = g0; gi < g1; ++gi) solve_group(s, gi, tls);
        });
    } else {
        for (int gi = 0; gi < ng; ++gi) solve_group(s, gi, scratch[0]);
    }
    st.us_solve += us_since(t0);
}

// ------------------------------------------------------------------ Engine
Engine::Engine(const Config& c) : p_(new Impl(c)) {}
Engine::~Engine() { delete p_; }
int Engine::threads() const { return p_->pool.size(); }
const char* Engine::isa() {
#if defined(__AVX2__)
    return "avx2";
#elif defined(__AVX__)
    return "avx";
#elif defined(DYNF_SSE)
    return "sse2";
#else
    return "scalar";
#endif
}

void Engine::collide(Scene& s, Stats& st, const Options& o) {
    const auto t0 = clk::now();
    p_->prep_bodies(s);
    st.us_broad += us_since(t0);       // bien doi + nghich dao body tinh vao broad
    p_->broadphase(s, st, o);
    p_->manifold_update(s, st);
    p_->narrowphase(s, st, o);
}

void Engine::solve(Scene& s, Stats& st) { p_->solve(s, st); }

}  // namespace dynf
