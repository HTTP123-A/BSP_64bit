// ff_kernel.h - SoA kernel of PlaneDynamics_IntegrateStep 0x7D8470 (fast variant), one template for SSE2 (4 lanes) and
// AVX2 (8 lanes). Included by flight_fast.cpp (SSE2) and ff_avx2.cpp (/arch:AVX2). Per lane every float op is the op
// of bsp_integrate_7d8470 (harness\ref\bsp_phys_ref.cpp, PC24 port) in the same association order; `if`s are masks
// (both sides computed, then a blend). Comparisons are ordered (NaN -> false) like COMISS/FCOMI + JBE in the exe.
// No FMA anywhere (the TU must not be built with /fp:fast or -ffp-contract=fast).
#pragma once
#include <immintrin.h>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ff {

// float thresholds equal to the exe's `(double)f OP constant` tests (constants not representable as float)
struct Thr {
    float le_1e10;   // (double)s <= 1e-10  <=>  s <= le_1e10
    float lt_1e5;    // (double)a <  1e-05  <=>  a <  lt_1e5
};
inline Thr MakeThr() {
    Thr t;
    float c = static_cast<float>(1e-10);
    if (static_cast<double>(c) > 1e-10) c = std::nextafter(c, 0.0f);   // largest float <= 1e-10
    t.le_1e10 = c;
    float d = static_cast<float>(1e-05);
    if (static_cast<double>(d) < 1e-05) d = std::nextafter(d, 1.0f);   // smallest float >= 1e-05
    t.lt_1e5 = d;
    return t;
}

template <class T> struct Ops;

template <> struct Ops<__m128> {
    using T = __m128;
    using M = __m128;
    static constexpr int W = 4;
    static T set1(float x) { return _mm_set1_ps(x); }
    static T load(const float* p) { return _mm_load_ps(p); }
    static void store(float* p, T v) { _mm_store_ps(p, v); }
    static T add(T a, T b) { return _mm_add_ps(a, b); }
    static T sub(T a, T b) { return _mm_sub_ps(a, b); }
    static T mul(T a, T b) { return _mm_mul_ps(a, b); }
    static T div(T a, T b) { return _mm_div_ps(a, b); }
    static T sqrt(T a) { return _mm_sqrt_ps(a); }
    static T lt(T a, T b) { return _mm_cmplt_ps(a, b); }   // ordered
    static T le(T a, T b) { return _mm_cmple_ps(a, b); }   // ordered
    static T and_(T a, T b) { return _mm_and_ps(a, b); }
    static T or_(T a, T b) { return _mm_or_ps(a, b); }
    static T sel(T m, T a, T b) { return _mm_or_ps(_mm_and_ps(m, a), _mm_andnot_ps(m, b)); }
    static bool any(M m) { return _mm_movemask_ps(m) != 0; }
    static T absv(T a) { return _mm_and_ps(a, _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF))); }
    static T flag(T bits) {   // low byte of the dword != 0
        const __m128i low = _mm_and_si128(_mm_castps_si128(bits), _mm_set1_epi32(0xFF));
        const __m128i eq = _mm_cmpeq_epi32(low, _mm_setzero_si128());
        return _mm_castsi128_ps(_mm_xor_si128(eq, _mm_set1_epi32(-1)));
    }
    static T clrbyte(T bits) { return _mm_and_ps(bits, _mm_castsi128_ps(_mm_set1_epi32(int(0xFFFFFF00u)))); }
};


// scalar instance (one plane, plain float): masks are bool, `sel` a ternary. Same ops, same order as the SIMD lanes.
template <> struct Ops<float> {
    using T = float;
    using M = bool;
    static constexpr int W = 1;
    static T set1(float x) { return x; }
    static T load(const float* p) { return *p; }
    static void store(float* p, T v) { *p = v; }
    static T add(T a, T b) { return a + b; }
    static T sub(T a, T b) { return a - b; }
    static T mul(T a, T b) { return a * b; }
    static T div(T a, T b) { return a / b; }
    static T sqrt(T a) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(a))); }
    static M lt(T a, T b) { return a < b; }
    static M le(T a, T b) { return a <= b; }
    static M and_(M a, M b) { return a && b; }
    static M or_(M a, M b) { return a || b; }
    static T sel(M m, T a, T b) { return m ? a : b; }
    static bool any(M m) { return m; }
    static T absv(T a) { return std::fabs(a); }
    static uint32_t bits(T a) { uint32_t u; std::memcpy(&u, &a, 4); return u; }
    static M flag(T b) { return (bits(b) & 0xFFu) != 0; }
    static T clrbyte(T b) { const uint32_t u = bits(b) & 0xFFFFFF00u; float f; std::memcpy(&f, &u, 4); return f; }
};

#if defined(FF_WITH_AVX2)
template <> struct Ops<__m256> {
    using T = __m256;
    using M = __m256;
    static constexpr int W = 8;
    static T set1(float x) { return _mm256_set1_ps(x); }
    static T load(const float* p) { return _mm256_load_ps(p); }
    static void store(float* p, T v) { _mm256_store_ps(p, v); }
    static T add(T a, T b) { return _mm256_add_ps(a, b); }
    static T sub(T a, T b) { return _mm256_sub_ps(a, b); }
    static T mul(T a, T b) { return _mm256_mul_ps(a, b); }
    static T div(T a, T b) { return _mm256_div_ps(a, b); }
    static T sqrt(T a) { return _mm256_sqrt_ps(a); }
    static T lt(T a, T b) { return _mm256_cmp_ps(a, b, _CMP_LT_OQ); }
    static T le(T a, T b) { return _mm256_cmp_ps(a, b, _CMP_LE_OQ); }
    static T and_(T a, T b) { return _mm256_and_ps(a, b); }
    static T or_(T a, T b) { return _mm256_or_ps(a, b); }
    static T sel(T m, T a, T b) { return _mm256_blendv_ps(b, a, m); }
    static bool any(M m) { return _mm256_movemask_ps(m) != 0; }
    static T absv(T a) { return _mm256_and_ps(a, _mm256_castsi256_ps(_mm256_set1_epi32(0x7FFFFFFF))); }
    static T flag(T bits) {
        const __m256i low = _mm256_and_si256(_mm256_castps_si256(bits), _mm256_set1_epi32(0xFF));
        const __m256i eq = _mm256_cmpeq_epi32(low, _mm256_setzero_si256());
        return _mm256_castsi256_ps(_mm256_xor_si256(eq, _mm256_set1_epi32(-1)));
    }
    static T clrbyte(T bits) { return _mm256_and_ps(bits, _mm256_castsi256_ps(_mm256_set1_epi32(int(0xFFFFFF00u)))); }
};
#endif

template <class T>
struct K {
    using O = Ops<T>;
    // 0x42D0D0 flag 0 order. m = {m0 m1 m2 m4 m5 m6 m8 m9 m10}
    static void Rot(T x, T y, T z, const T* m, T& o0, T& o1, T& o2) {
        const T r0 = O::add(O::add(O::mul(y, m[3]), O::mul(x, m[0])), O::mul(z, m[6]));
        const T r1 = O::add(O::add(O::mul(m[1], x), O::mul(m[4], y)), O::mul(m[7], z));
        const T r2 = O::add(O::add(O::mul(m[2], x), O::mul(m[5], y)), O::mul(m[8], z));
        o0 = r0; o1 = r1; o2 = r2;
    }
    static T Len2(T x, T y, T z) { return O::add(O::add(O::mul(y, y), O::mul(x, x)), O::mul(z, z)); }   // 0x419440 order
    static T InvLen(T s) {
        const T l = O::sqrt(s);
        return O::sel(O::le(l, O::set1(0.0f)), O::set1(0.0f), O::div(O::set1(1.0f), l));
    }
    static T Clamp(T x, float eps) { return O::sel(O::lt(O::absv(x), O::set1(eps)), O::set1(0.0f), x); }

    // P(k) = pointer to field k (FF_* numbering) of the W planes handled by this call
    template <class Acc>
    static void Step(const Acc& P, const Thr& th) {
        auto L = [&](int k) { return O::load(P(k)); };
        const T zero = O::set1(0.0f);
        T m[9], mi[9];
        for (int k = 0; k < 9; ++k) { m[k] = L(FF_M + k); mi[k] = L(FF_MI + k); }
        const T dt = L(FF_DT);
        // field indices (offset / 4)
        enum { TQ = 1, TQL = 4, FA = 7, FL = 10, FRL = 13, FR = 16, WV = 19, WA = 22, BV = 25, PV = 28, BA = 31,
               BIAS = 34, GT = 37, GN = 38, ONG = 41, WVC = 42, WANT = 45, ALN = 48, CAP = 49, MING = 50, MINV = 51 };
        T fa[3], tq[3], fr[3], v[3];
        // accumulators: local inputs rotated by Minv (0x7D8470 start)
        Rot(L(FL), L(FL + 1), L(FL + 2), mi, v[0], v[1], v[2]);
        for (int k = 0; k < 3; ++k) fa[k] = O::add(v[k], L(FA + k));
        Rot(L(TQL), L(TQL + 1), L(TQL + 2), mi, v[0], v[1], v[2]);
        for (int k = 0; k < 3; ++k) tq[k] = O::add(v[k], L(TQ + k));
        Rot(L(FRL), L(FRL + 1), L(FRL + 2), mi, v[0], v[1], v[2]);
        for (int k = 0; k < 3; ++k) fr[k] = O::add(L(FR + k), v[k]);
        for (int k = 0; k < 3; ++k) { fa[k] = Clamp(fa[k], 0.001f); tq[k] = Clamp(tq[k], 0.001f); fr[k] = Clamp(fr[k], 0.001f); }
        T prev[3], vel[3];
        for (int k = 0; k < 3; ++k) prev[k] = L(BV + k);
        for (int k = 0; k < 3; ++k) {
            const T x = O::add(O::mul(fa[k], dt), prev[k]);
            const T t = O::mul(tq[k], dt);
            T f = fr[k];
            f = O::sel(O::lt(zero, f), f, O::sub(zero, f));
            const T frdt = O::mul(f, dt);
            const T add = O::sel(O::le(zero, t), t, zero);
            T xa = O::add(O::add(add, x), frdt);
            xa = O::sel(O::lt(zero, xa), zero, xa);
            const T tb = O::sel(O::lt(zero, t), zero, t);
            T xb = O::sub(O::add(tb, x), frdt);
            xb = O::sel(O::lt(xb, zero), zero, xb);
            vel[k] = O::sel(O::lt(x, zero), xa, xb);
        }
        for (int k = 0; k < 3; ++k) vel[k] = Clamp(O::add(vel[k], L(BIAS + k)), 0.01f);
        const T ming = L(MING), minv = L(MINV);
        vel[2] = O::sel(O::and_(O::lt(zero, ming), O::lt(vel[2], minv)), minv, vel[2]);
        const T ongBits = L(ONG);
        const auto ground = O::or_(O::flag(ongBits), O::lt(zero, L(GT)));
        {
            T a = vel[2];
            a = O::sel(O::le(a, zero), O::sub(O::set1(-0.0f), a), a);
            vel[1] = O::sel(O::and_(ground, O::lt(a, O::set1(th.lt_1e5))), zero, vel[1]);
        }
        T wc[3];
        Rot(vel[0], vel[1], vel[2], m, wc[0], wc[1], wc[2]);
        const T aln = L(ALN);
        const auto alnOn = O::lt(zero, aln);
        if (O::any(alnOn)) {   // turn toward the wanted direction (B4) over the align time (skipped when no lane has it)
            const T s = Len2(vel[0], vel[1], vel[2]);
            const T speed = O::sel(O::le(s, O::set1(th.le_1e10)), zero, O::sqrt(s));
            T w[3];
            Rot(L(WANT), L(WANT + 1), L(WANT + 2), mi, w[0], w[1], w[2]);
            const T iw = InvLen(Len2(w[0], w[1], w[2]));
            const T wx = O::mul(iw, w[0]), wy = O::mul(w[1], iw), wz = O::mul(iw, w[2]);
            const T iv = InvLen(Len2(vel[0], vel[1], vel[2]));
            const T n0 = O::mul(iv, vel[0]), n1 = O::mul(vel[1], iv), n2 = O::mul(iv, vel[2]);
            const T k1 = O::sub(O::set1(1.0f), aln);
            const T b0 = O::add(O::mul(k1, n0), O::mul(aln, wx));
            const T b1 = O::add(O::mul(n1, k1), O::mul(wy, aln));
            const T b2 = O::add(O::mul(k1, n2), O::mul(aln, wz));
            const T ib = InvLen(Len2(b0, b1, b2));
            const T r0 = O::mul(speed, O::mul(ib, b0));
            const T r1 = O::mul(O::mul(b1, ib), speed);
            const T r2 = O::mul(speed, O::mul(ib, b2));
            vel[0] = O::sel(alnOn, Clamp(r0, 0.01f), vel[0]);
            vel[1] = O::sel(alnOn, Clamp(r1, 0.01f), vel[1]);
            vel[2] = O::sel(alnOn, Clamp(r2, 0.01f), vel[2]);
        }
        T wv[3];
        Rot(vel[0], vel[1], vel[2], m, wv[0], wv[1], wv[2]);
        const auto capOn = O::and_(O::flag(L(CAP)), O::le(O::set1(-0.001f), wv[1]));
        if (O::any(capOn)) {   // climbing cap
            const T s = Len2(vel[0], vel[1], vel[2]);
            const T sp = O::sqrt(s);
            const auto on = O::and_(O::and_(capOn, O::lt(O::set1(th.le_1e10), s)), O::lt(O::set1(3.0f), sp));
            const T y1 = O::sub(vel[1], O::mul(sp, O::set1(0.1f)));
            const T iv = InvLen(Len2(vel[0], y1, vel[2]));
            const T r0 = Clamp(O::mul(sp, O::mul(iv, vel[0])), 0.01f);
            const T r1 = Clamp(O::mul(O::mul(y1, iv), sp), 0.01f);
            const T r2 = Clamp(O::mul(sp, O::mul(iv, vel[2])), 0.01f);
            T w0, w1, w2;
            Rot(r0, r1, r2, m, w0, w1, w2);
            vel[0] = O::sel(on, r0, vel[0]); vel[1] = O::sel(on, r1, vel[1]); vel[2] = O::sel(on, r2, vel[2]);
            wv[0] = O::sel(on, w0, wv[0]); wv[1] = O::sel(on, w1, wv[1]); wv[2] = O::sel(on, w2, wv[2]);
        }
        T ongOut = ongBits;
        if (O::any(ground)) {   // on the ground: remove the part of the world velocity going into the ground
            const auto on = O::and_(ground, O::lt(zero, Len2(wv[0], wv[1], wv[2])));
            const T g0 = L(GN), g1 = L(GN + 1), g2 = L(GN + 2);
            const T n = O::add(O::add(O::mul(g1, wv[1]), O::mul(wv[0], g0)), O::mul(g2, wv[2]));
            const auto into = O::lt(n, zero);
            const T u0 = O::sel(into, O::sub(wv[0], O::mul(g0, n)), wv[0]);
            const T u1 = O::sel(into, O::sub(wv[1], O::mul(g1, n)), wv[1]);
            const T u2 = O::sel(into, O::sub(wv[2], O::mul(n, g2)), wv[2]);
            T b0, b1, b2;
            Rot(u0, u1, u2, mi, b0, b1, b2);
            wv[0] = O::sel(on, u0, wv[0]); wv[1] = O::sel(on, u1, wv[1]); wv[2] = O::sel(on, u2, wv[2]);
            vel[0] = O::sel(on, b0, vel[0]); vel[1] = O::sel(on, b1, vel[1]); vel[2] = O::sel(on, b2, vel[2]);
            ongOut = O::sel(on, O::clrbyte(ongBits), ongBits);
        }
        T ba[3], wa[3];
        for (int k = 0; k < 3; ++k) ba[k] = O::div(O::sub(vel[k], prev[k]), dt);
        Rot(ba[0], ba[1], ba[2], m, wa[0], wa[1], wa[2]);
        {
            const T t = O::sub(aln, dt);
            O::store(P(ALN), O::sel(alnOn, O::sel(O::le(zero, t), t, zero), aln));
        }
        for (int k = 0; k < 3; ++k) {
            O::store(P(TQ + k), tq[k]); O::store(P(FA + k), fa[k]); O::store(P(FR + k), fr[k]);
            O::store(P(WV + k), wv[k]); O::store(P(WA + k), wa[k]); O::store(P(BV + k), vel[k]);
            O::store(P(PV + k), prev[k]); O::store(P(BA + k), ba[k]); O::store(P(WVC + k), wc[k]);
        }
        O::store(P(ONG), ongOut);
    }
};

}  // namespace ff
