// guns_fast_kernels.cpp - than cac kernel SoA (guns_fast.h). x64: build voi GUNS_FAST_AVX + /arch:AVX2 (8 lan/buoc);
// x86 (DLL): build /arch:SSE2 khong GUNS_FAST_AVX (1 lan/buoc, cung ma). Khong FMA (MSVC /fp:precise khong gop).
#include "guns_fast.h"
#if defined(_MSC_VER)
#include <intrin.h>
#endif

namespace guns_fast {

extern "C" volatile int guns_fast_enable = 0;
extern "C" volatile int guns_fast_test_nofb = 0;   // CHI de kiem harness: 1 = tat duong roi ve (phai thay lech roi rac)

extern "C" int guns_fast_cpu_ok() {
#if defined(GUNS_FAST_AVX) && defined(_MSC_VER)
    int r[4];
    __cpuid(r, 1);
    const bool osx = (r[2] & (1 << 27)) != 0, avx = (r[2] & (1 << 28)) != 0;
    if (!osx || !avx) return 0;
    if ((_xgetbv(0) & 6) != 6) return 0;
    __cpuidex(r, 7, 0);
    return (r[1] & (1 << 5)) ? 1 : 0;      // AVX2
#elif defined(GUNS_FAST_AVX)
    return __builtin_cpu_supports("avx2") ? 1 : 0;
#else
    return 1;                              // ban SSE2 1 lan
#endif
}

// ------------------------------------------------------------------ goc
void wrap_angle_n(float* a, int n) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        st(a, i, vwrap(ld<V>(a, i)));
    });
}
void sub_wrapped_n(const float* a, const float* b, float* out, int n) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        st(out, i, sub_wrapped_v(ld<V>(a, i), ld<V>(b, i)));
    });
}
void add_wrapped_n(const float* a, const float* b, float* out, int n) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        st(out, i, add_wrapped_v(ld<V>(a, i), ld<V>(b, i)));
    });
}
void interp_clamped_n(const float* x0, const float* y0, const float* x1, const float* y1, const float* x, float* out,
                      int n, int mode) {
    if (mode == PC53) {
        for (int i = 0; i < n; ++i) out[i] = interp_clamped_419010_t<double>(x0[i], y0[i], x1[i], y1[i], x[i]);
        return;
    }
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        st(out, i, interp_clamped_v(ld<V>(x0, i), ld<V>(y0, i), ld<V>(x1, i), ld<V>(y1, i), ld<V>(x, i)));
    });
}

// ------------------------------------------------------------------ fn 30/31
static inline unsigned popc(int m) {   // khong dung lenh POPCNT (DLL x86 chi gia dinh SSE2)
    unsigned v = (unsigned)m, c = 0;
    while (v) { v &= v - 1; ++c; }
    return c;
}
constexpr u32 kSentinel = 0x7FC0DEADu;   // NaN danh dau "exe khong ghi o nay"

void intercept_time_n(const ItimeSoA& d, int n, int mode, FastStats* stt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        const V o1 = ld<V>(d.t1, i), o2 = ld<V>(d.t2, i);
        float old1[V::W], old2[V::W];
        o1.store(old1);
        o2.store(old2);
        ItimeR<V> r = itime_v(ld<V>(d.p1x, i), ld<V>(d.p1y, i), ld<V>(d.p1z, i), ld<V>(d.p2x, i), ld<V>(d.p2y, i),
                              ld<V>(d.p2z, i), ld<V>(d.s, i), ld<V>(d.vx, i), ld<V>(d.vy, i), ld<V>(d.vz, i));
        st(d.t1, i, sel(r.w1, r.t1, o1));
        st(d.t2, i, sel(r.w2, r.t2, o2));
        st_u8_from_f(d.ret, i, r.ret);
        const V wv = sel(r.w1, V::set(1.0f), V::set(0.0f)) + sel(r.w2, V::set(2.0f), V::set(0.0f));
        st_u8_from_f(d.wr, i, wv);
        const int fbm = guns_fast_test_nofb ? 0 : bits(r.fb);
        if (stt) { stt->lanes += V::W; stt->fallback += popc(fbm); }
        each_bit(fbm, [&](int k) {
            const int j = i + k;
            const float p1[3] = {d.p1x[j], d.p1y[j], d.p1z[j]}, p2[3] = {d.p2x[j], d.p2y[j], d.p2z[j]};
            const float v[3] = {d.vx[j], d.vy[j], d.vz[j]};
            float t1 = fbits(kSentinel), t2 = fbits(kSentinel);
            d.ret[j] = (u8)itime_exact_lane(mode, p1, p2, d.s[j], v, t1, t2);
            const bool w1 = bitsf(t1) != kSentinel, w2 = bitsf(t2) != kSentinel;
            d.t1[j] = w1 ? t1 : old1[k];
            d.t2[j] = w2 ? t2 : old2[k];
            d.wr[j] = (u8)((w1 ? 1 : 0) | (w2 ? 2 : 0));
        });
    });
}

void intercept_point_n(const IpointSoA& d, int n, int mode, FastStats* stt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        const V p2x = ld<V>(d.p2x, i), p2y = ld<V>(d.p2y, i), p2z = ld<V>(d.p2z, i);
        const V vx = ld<V>(d.vx, i), vy = ld<V>(d.vy, i), vz = ld<V>(d.vz, i), s = ld<V>(d.s, i);
        const V qx = ld<V>(d.ox, i), qy = ld<V>(d.oy, i), qz = ld<V>(d.oz, i);
        float old[3][V::W];
        qx.store(old[0]); qy.store(old[1]); qz.store(old[2]);
        ItimeR<V> r = itime_v(ld<V>(d.p1x, i), ld<V>(d.p1y, i), ld<V>(d.p1z, i), p2x, p2y, p2z, s, vx, vy, vz);
        const auto ok = r.w1 & gt(r.ret, V::set(0.0f));
        const V t = sel(eq(r.ret, V::set(2.0f)), r.t2, r.t1);
        const V x = vx * t, y = vy * t, z = t * vz;
        st(d.ox, i, sel(ok, p2x + x, qx));
        st(d.oy, i, sel(ok, p2y + y, qy));
        st(d.oz, i, sel(ok, p2z + z, qz));
        mstore_u8(ok, d.ok + i);
        const int fbm = guns_fast_test_nofb ? 0 : bits(r.fb);
        if (stt) { stt->lanes += V::W; stt->fallback += popc(fbm); }
        each_bit(fbm, [&](int k) {
            const int j = i + k;
            static thread_local LaneMem m;
            LaneEnv e = m.env(nullptr, nullptr);
            const u32 B = LaneMem::kBase;
            e.wv3(B + 0x00, d.p1x[j], d.p1y[j], d.p1z[j]);
            e.wv3(B + 0x10, d.p2x[j], d.p2y[j], d.p2z[j]);
            e.wv3(B + 0x20, d.vx[j], d.vy[j], d.vz[j]);
            e.wv3(B + 0x30, old[0][k], old[1][k], old[2][k]);
            PcScope ps(mode);
            const bool okx = solve_intercept_point_8fbb00(e, B, B + 0x10, d.s[j], B + 0x20, B + 0x30);
            d.ok[j] = okx ? 1 : 0;
            d.ox[j] = e.rf(B + 0x30); d.oy[j] = e.rf(B + 0x34); d.oz[j] = e.rf(B + 0x38);
        });
    });
}

// ------------------------------------------------------------------ fn 32
namespace {
constexpr u32 kT_GetVel = 0xFEED0034u, kT_IsKind = 0xFEED005Cu;
constexpr u32 kL_P = 0x000, kL_OWN = 0x010, kL_OUT = 0x020, kL_OUTD = 0x030, kL_TIM = 0x040, kL_TGT = 0x800,
              kL_VT = 0x1400;
u32 isec_hook(void* user, LaneEnv& e, u32 target, u32 ecx, u32 edx, const u32* a, int n, int kind, double* st0) {
    (void)n; (void)kind;
    IsecLane& L = *static_cast<IsecLane*>(user);
    switch (target) {
    case kT_GetVel: e.wv3(a[0], L.V[0], L.V[1], L.V[2]); return 0;
    case kT_IsKind: return a[0] == 0xFu ? L.rot : (a[0] == 6u ? L.ground : 0u);
    case X_Vec3Length: *st0 = vec3len_pc(e.rf(ecx), e.rf(ecx + 4), e.rf(ecx + 8)); return 0;
    case X_MatRotByAngVel: return 0;
    case X_VecMulMat: e.wv3(a[0], L.VR[0], L.VR[1], L.VR[2]); return 0;
    case X_ClampInPlace: e.wf(ecx, clamp_415690(e.rf(ecx), e.rf(edx), e.rf(a[0]))); return 0;
    case X_GameTiming: return LaneMem::kBase + kL_TIM;
    case X_EntityRefreshPos: return 0;
    default: if (!e.fault) e.fault = target; return 0;
    }
}
}  // namespace

void isec_exact_lane(int mode, IsecLane& L) {
    static thread_local LaneMem m;
    LaneEnv e = m.env(isec_hook, &L);
    const u32 B = LaneMem::kBase;
    e.wv3(B + kL_P, L.p[0], L.p[1], L.p[2]);
    e.wv3(B + kL_OWN, L.own[0], L.own[1], L.own[2]);
    e.wf(B + kL_TIM + 0x758, L.g758);
    e.wf(B + kL_TIM + 0x75C, L.g75c);
    const u32 T = B + kL_TGT;
    e.w32(T, B + kL_VT);
    e.w32(B + kL_VT + 0x34, kT_GetVel);
    e.w32(B + kL_VT + 0x5C, kT_IsKind);
    e.w8(T + 0xC8, 1);
    e.wv3(T + 0xFC, L.P[0], L.P[1], L.P[2]);
    e.wv3(T + 0xAF8, L.rot ? 1.0f : 0.0f, 0.0f, 0.0f);
    PcScope ps(mode);
    intercept_solution_901c20(e, B + kL_P, T, L.speed, B + kL_OWN, B + kL_OUT, B + kL_OUTD);
    L.out[0] = e.rf(B + kL_OUT);
    L.out[1] = e.rf(B + kL_OUT + 4);
    L.out[2] = e.rf(B + kL_OUT + 8);
    L.out[3] = e.rf(B + kL_OUTD);
}

template <class V>
struct IsecR {
    V x, y, z, d;
    typename V::M fb;
};
template <class V>
inline IsecR<V> isec_v(V px, V py, V pz, V Px, V Py, V Pz, V speed, V Vx, V Vy, V Vz, V VRx, V VRy, V VRz, V ox,
                       V oy, V oz, typename V::M rot, typename V::M ground, V g758, V g75c) {
    typedef typename V::M M;
    const V zero = V::set(0.0f), half = V::set(0.5f), E = V::set(kEps24 * GK);
    const M low = gt(V::set(kIsecMinSpeed), speed);
    const V sVx = sel(rot, (VRx + Vx) * half, Vx);
    const V sVy = sel(rot, (VRy + Vy) * half, Vy);
    const V sVz = sel(rot, (Vz + VRz) * half, Vz);
    const V vx = sVx - ox, vz = sVz - oz;
    const V vy = sel(ground, zero, sVy - oy);
    const V dx = Px - px, dy = Py - py, dz = Pz - pz;
    const V len = vlen(dx, dy, dz);
    const M far = gt(len, V::set(1.0f));
    const V nx = dx / len, ny = dy / len, nz = dz / len;
    const V vr = (nx * vx + ny * vy) + nz * vz;
    const V v2 = (vy * vy + vx * vx) + vz * vz;
    const V vt2 = v2 - vr * vr;
    const M tang = gt(V::set(kIsecTanEps), vt2);
    const V den = speed - vr;
    V tlin = len / den;
    tlin = sel(gt(zero, tlin), zero, tlin);
    const V s2 = speed * speed;
    const M quad = gt(s2, v2 * V::set(1.5f));
    const V a = v2 - s2;
    const V b = (len + len) * vr;
    const V l2 = len * len;
    const V disc = b * b - (a * V::set(4.0f)) * l2;
    const M dok = ge(disc, zero);
    const V sq = vsqrt(vmax(disc, zero));
    const V nb = -b, a2 = a + a;
    const V t1 = sel(dok, (nb + sq) / a2, zero);
    const V t2 = sel(dok, (nb - sq) / a2, zero);
    const M t1neg = gt(zero, t1);
    const M t2ok = ge(t2, zero);
    V t = sel(t1neg, t2, sel(t2ok & gt(t1, t2), t2, t1));
    t = sel(gt(zero, t), zero, t);
    t = sel(quad, t, zero);
    t = sel(tang, tlin, t);
    t = sel(gt(zero, t), zero, sel(gt(t, V::set(kIsecMaxT)), V::set(kIsecMaxT), t));
    const V tt = g758 + t;
    const V T = g75c * (len / V::set(1000.0f)) + tt;
    const V fx = vx * T, fy = T * vy, fz = T * vz;
    const M use = andnot(low, far);
    IsecR<V> r;
    r.x = sel(use, fx + Px, Px);
    r.y = sel(use, fy + Py, Py);
    r.z = sel(use, fz + Pz, Pz);
    r.d = vlen(r.x - px, r.y - py, r.z - pz);
    // ---- can sai so -> roi ve
    const V av = vsqrt(v2);
    M fb = isnan_(len) | isnan_(r.x) | isnan_(r.y) | isnan_(r.z);
    fb = fb | le(vabs(len - V::set(1.0f)), E * V::set(4.0f) * len);
    const M fl = andnot(low, far);
    fb = fb | (fl & (isnan_(vr) | isnan_(v2)));
    const V dvt = E * V::set(4.0f) * (v2 + vr * vr + len * V::set(0.0f));
    fb = fb | (fl & le(vabs(vt2 - V::set(kIsecTanEps)), dvt));
    fb = fb | ((fl & tang) & le(vabs(den), E * V::set(4.0f) * (vabs(speed) + av)));
    const M fq = andnot(tang, fl);
    fb = fb | (fq & le(vabs(s2 - v2 * V::set(1.5f)), E * V::set(4.0f) * (s2 + v2)));
    const M fqq = fq & quad;
    const V ab = vabs(b), aa = vabs(a);
    const V Bv = (len + len) * av;
    const V ddisc = E * V::set(4.0f) * (((b * b + V::set(2.0f) * ab * Bv) + V::set(4.0f) * aa * l2) +
                                        V::set(4.0f) * l2 * (v2 + s2));
    fb = fb | (fqq & (isnan_(disc) | le(vabs(disc), ddisc)));
    const V db = E * Bv, da = E * (v2 + s2 + aa);
    const V dsq = ddisc * (vrcp(sq + V::set(1e-30f)) * V::set(1.001f)) + E * sq;
    const V dnum = (dsq + db) + E * (sq + ab);
    const V ia2 = vrcp(vabs(a2)) * V::set(1.001f);
    const V dt1 = (dnum + vabs(t1) * V::set(2.0f) * da) * ia2 + E * vabs(t1);
    const V dt2 = (dnum + vabs(t2) * V::set(2.0f) * da) * ia2 + E * vabs(t2);
    const M fd = fqq & dok;
    fb = fb | (fd & (le(vabs(t1), dt1) | le(vabs(t2), dt2) | le(vabs(t1 - t2), dt1 + dt2)));
    const V tsel = sel(t1neg, t2, sel(t2ok & gt(t1, t2), t2, t1));
    const V dts = sel(t1neg, dt2, sel(t2ok & gt(t1, t2), dt2, dt1));
    fb = fb | ((fd & gt(tsel, zero)) & gt(dts, V::set(kCondRel) * vabs(tsel)));
    r.fb = fb;
    return r;
}

void intercept_solution_n(const IsecSoA& d, int n, int mode, FastStats* stt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        IsecR<V> r = isec_v(ld<V>(d.px, i), ld<V>(d.py, i), ld<V>(d.pz, i), ld<V>(d.Px, i), ld<V>(d.Py, i),
                            ld<V>(d.Pz, i), ld<V>(d.speed, i), ld<V>(d.Vx, i), ld<V>(d.Vy, i), ld<V>(d.Vz, i),
                            ld<V>(d.VRx, i), ld<V>(d.VRy, i), ld<V>(d.VRz, i), ld<V>(d.ox, i), ld<V>(d.oy, i),
                            ld<V>(d.oz, i), ldm<V>(d.rot, i), ldm<V>(d.ground, i), V::set(d.g758), V::set(d.g75c));
        st(d.outx, i, r.x);
        st(d.outy, i, r.y);
        st(d.outz, i, r.z);
        st(d.dist, i, r.d);
        const int fbm = guns_fast_test_nofb ? 0 : bits(r.fb);
        if (stt) { stt->lanes += V::W; stt->fallback += popc(fbm); }
        each_bit(fbm, [&](int k) {
            const int j = i + k;
            IsecLane L{{d.px[j], d.py[j], d.pz[j]}, {d.Px[j], d.Py[j], d.Pz[j]}, d.speed[j],
                       {d.Vx[j], d.Vy[j], d.Vz[j]}, {d.VRx[j], d.VRy[j], d.VRz[j]}, {d.ox[j], d.oy[j], d.oz[j]},
                       d.rot[j], d.ground[j], d.g758, d.g75c, {0, 0, 0, 0}};
            isec_exact_lane(mode, L);
            d.outx[j] = L.out[0];
            d.outy[j] = L.out[1];
            d.outz[j] = L.out[2];
            d.dist[j] = L.out[3];
        });
    });
}

// ------------------------------------------------------------------ fn 10
static void aim_prepare_exact_lane(const AimPrepSoA& d, int j) {
    // dung thu tu ma khop bit turning_gun_step_aim_85ad80 (phan dau), ham con khop bit
    static thread_local LaneMem m;
    LaneEnv e = m.env(nullptr, nullptr);
    const u32 B = LaneMem::kBase;
    e.wf(B + 0, d.tyaw[j]);
    e.wf(B + 4, d.tpitch[j]);
    float yaw = d.pyaw[j], pitch = d.ppitch[j];
    wrap_angle_605070(e, B + 0);
    wrap_angle_605070(e, B + 4);
    const float ty = e.rf(B + 0), tp = e.rf(B + 4);
    { const float r = d.ry[j]; if (!(0.0f < r || r != r)) yaw = ty; }
    { const float r = d.rp[j]; if (!(0.0f < r || r != r)) pitch = tp; }
    const float d1 = fabs_bits(sub_wrapped_438b10(ty, yaw));
    const float d2 = fabs_bits(sub_wrapped_438b10(tp, pitch));
    d.tyaw[j] = ty; d.tpitch[j] = tp; d.yaw[j] = yaw; d.pitch[j] = pitch; d.d1[j] = d1; d.d2[j] = d2;
    d.active[j] = (kAimEps > d1 && kAimEps > d2) ? 0 : 1;
}

void aim_prepare_n(const AimPrepSoA& d, int n, FastStats* stt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        const V t0 = ld<V>(d.tyaw, i), p0 = ld<V>(d.tpitch, i);
        const V ty = vwrap(t0), tp = vwrap(p0);
        const V zero = V::set(0.0f);
        const V yaw = sel(le(ld<V>(d.ry, i), zero), ty, ld<V>(d.pyaw, i));
        const V pitch = sel(le(ld<V>(d.rp, i), zero), tp, ld<V>(d.ppitch, i));
        const V d1 = vabs(sub_wrapped_v(ty, yaw)), d2 = vabs(sub_wrapped_v(tp, pitch));
        const V eps = V::set(kAimEps), g = V::set(1e-6f);
        const auto done = gt(eps, d1) & gt(eps, d2);
        const auto fb = isnan_(d1) | isnan_(d2) | le(vabs(d1 - eps), g) | le(vabs(d2 - eps), g) |
                        gt(vabs(t0), V::set(1e4f)) | gt(vabs(p0), V::set(1e4f));
        const int fbm = guns_fast_test_nofb ? 0 : bits(fb);
        // roi ve can gia tri goc truoc khi wrap
        float t0s[V::W], p0s[V::W];
        t0.store(t0s);
        p0.store(p0s);
        st(d.tyaw, i, ty); st(d.tpitch, i, tp); st(d.yaw, i, yaw); st(d.pitch, i, pitch);
        st(d.d1, i, d1); st(d.d2, i, d2);
        mstore_u8(~done, d.active + i);
        if (stt) { stt->lanes += V::W; stt->fallback += popc(fbm); }
        each_bit(fbm, [&](int k) {
            d.tyaw[i + k] = t0s[k];
            d.tpitch[i + k] = p0s[k];
            aim_prepare_exact_lane(d, i + k);
        });
    });
}

void aim_apply_n(const AimApplySoA& d, int n, float dt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        const V zero = V::set(0.0f), vdt = V::set(dt);
        auto clamp_step = [&](V dd, V rate) {
            const V lim = rate * vdt;
            const auto big = gt(vabs(dd), lim);
            const V s = sel(gt(zero, dd), V::set(-1.0f), sel(gt(dd, zero), V::set(1.0f), zero));
            return sel(big, (rate * s) * vdt, dd);
        };
        const auto slow = ldm<V>(d.slow, i);
        const V c0 = V::set(0.0f), c05 = V::set(0.5f), c10 = V::set(kAimSlowArc), c1 = V::set(1.0f);
        V s1 = clamp_step(ld<V>(d.dY, i), ld<V>(d.ry, i));
        s1 = sel(slow, interp_clamped_v(c0, c05, c10, c1, ld<V>(d.d1, i)) * s1, s1);
        const V oy = ld<V>(d.yaw, i);
        st(d.old_yaw, i, oy);
        st(d.yaw, i, vwrap(oy + s1));
        V s2 = clamp_step(ld<V>(d.dP, i), ld<V>(d.rp, i));
        s2 = sel(slow, interp_clamped_v(c0, c05, c10, c1, ld<V>(d.d2, i)) * s2, s2);
        st(d.pitch, i, vwrap(ld<V>(d.pitch, i) + s2));
    });
}

// ------------------------------------------------------------------ fn 33
static void lead_prepare_exact_lane(const LeadPrepSoA& d, int j, float dt, const float* pre) {
    // pre = {offx, offy, ratex, ratey, cool} truoc kernel. Thu tu dung ma khop bit lead_aim_tick_902920 (duoi).
    float off[2] = {pre[0], pre[1]}, rx = pre[2], ry = pre[3], cool = pre[4];
    const float sx = rx * dt, sy = dt * ry;
    off[0] = off[0] + sx;
    off[1] = sy + off[1];
    const float lim = 25.0f / d.dist[j];
    for (int k = 0; k < 2; ++k) {
        const float x = off[k];
        const float ax = (x > 0.0f) ? x : (-0.0f - x);
        if (ax > lim) {
            off[k] = clamp_415690(off[k], -0.0f - lim, lim);
            cool = 1.0f;
            rx = off[0] * -0.5f;
            ry = -0.5f * off[1];
        }
    }
    const float a0 = add_wrapped_438aa0(d.yaw[j], off[0]);
    float a1 = add_wrapped_438aa0(d.pitch[j], off[1]);
    if (0.0f > a1) a1 = a1 * 0.5f;
    d.offx[j] = off[0]; d.offy[j] = off[1]; d.ratex[j] = rx; d.ratey[j] = ry; d.cool[j] = cool;
    d.a0[j] = a0; d.a1[j] = a1; d.lim[j] = lim;
}

void lead_prepare_n(const LeadPrepSoA& d, int n, float dt, FastStats* stt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        const V vdt = V::set(dt), zero = V::set(0.0f), mh = V::set(-0.5f);
        V offx = ld<V>(d.offx, i), offy = ld<V>(d.offy, i), rx = ld<V>(d.ratex, i), ry = ld<V>(d.ratey, i);
        V cool = ld<V>(d.cool, i);
        float pre[5][V::W];
        offx.store(pre[0]); offy.store(pre[1]); rx.store(pre[2]); ry.store(pre[3]); cool.store(pre[4]);
        offx = offx + rx * vdt;
        offy = vdt * ry + offy;
        const V lim = V::set(25.0f) / ld<V>(d.dist, i);
        const V lo = -lim;
        const auto c0 = gt(vabs(offx), lim);
        offx = sel(c0, sel(gt(lo, offx), lo, sel(gt(offx, lim), lim, offx)), offx);
        rx = sel(c0, offx * mh, rx);
        ry = sel(c0, mh * offy, ry);
        const auto c1 = gt(vabs(offy), lim);
        offy = sel(c1, sel(gt(lo, offy), lo, sel(gt(offy, lim), lim, offy)), offy);
        rx = sel(c1, offx * mh, rx);
        ry = sel(c1, mh * offy, ry);
        cool = sel(c0 | c1, V::set(1.0f), cool);
        const V a0 = add_wrapped_v(ld<V>(d.yaw, i), offx);
        V a1 = add_wrapped_v(ld<V>(d.pitch, i), offy);
        a1 = sel(gt(zero, a1), a1 * V::set(0.5f), a1);
        st(d.offx, i, offx); st(d.offy, i, offy); st(d.ratex, i, rx); st(d.ratey, i, ry); st(d.cool, i, cool);
        st(d.a0, i, a0); st(d.a1, i, a1); st(d.lim, i, lim);
        const auto fb = isnan_(offx) | isnan_(offy) | isnan_(lim) | isnan_(a0) | isnan_(a1);
        const int fbm = guns_fast_test_nofb ? 0 : bits(fb);
        if (stt) { stt->lanes += V::W; stt->fallback += popc(fbm); }
        each_bit(fbm, [&](int k) {
            const float p[5] = {pre[0][k], pre[1][k], pre[2][k], pre[3][k], pre[4][k]};
            lead_prepare_exact_lane(d, i + k, dt, p);
        });
    });
}

void lead_decide_n(const LeadDecideSoA& d, int n, int mode, FastStats* stt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        const V a0 = ld<V>(d.a0, i), a1 = ld<V>(d.a1, i);
        const V d0 = vabs(sub_wrapped_v(ld<V>(d.g480, i), a0));
        const V d1 = vabs(sub_wrapped_v(ld<V>(d.g484, i), a1));
        const V arc = V::set(kFireArc);
        const V sum = d1 + d0;
        const auto rok = gt(ld<V>(d.rk, i), ld<V>(d.dist, i));
        const auto fire = ((ldm<V>(d.aim_ok, i) & rok) & gt(arc, sum)) & ~ldm<V>(d.cap, i);
        mstore_u8(fire, d.fire + i);
        const auto fb = (ldm<V>(d.aim_ok, i) & rok) &
                        (isnan_(sum) | le(vabs(arc - sum), V::set(kEps24 * GK * 4.0f) * (arc + sum)));
        const int fbm = guns_fast_test_nofb ? 0 : bits(fb);
        if (stt) { stt->lanes += V::W; stt->fallback += popc(fbm); }
        each_bit(fbm, [&](int k) {
            const int j = i + k;
            const float e0 = fabs_bits(sub_wrapped_438b10(d.g480[j], d.a0[j]));
            const float e1 = fabs_bits(sub_wrapped_438b10(d.g484[j], d.a1[j]));
            const bool ok = mode == PC53 ? ((double)kFireArc > (double)e1 + (double)e0) : (kFireArc > e1 + e0);
            d.fire[j] = (ok && !d.cap[j]) ? 1 : 0;
        });
    });
}

// ------------------------------------------------------------------ fn 40 quet flak
// Vector theo DAN (8 dan/lan), duyet ung vien dung thu tu danh sach -> "best > d2" giu dung ung vien dau tien khi bang nhau.
// Mo ho (roi ve): co ung vien khac trong dai |d2 - best| <= g, hoac d2 sat nguong lim (g = 32 eps * do lon).
void flak_scan_n(const FlakScanSoA& d, int M, int mode, FastStats* stt) {
    const int K = d.K;
    drive(M, [&](auto tag, int i) {
        using V = decltype(tag);
        const V mx = ld<V>(d.mx, i), my = ld<V>(d.my, i), mz = ld<V>(d.mz, i), r2 = ld<V>(d.r2, i);
        const V cap = V::set(kFlakMaxR2);
        const V lim = sel(gt(cap, r2), r2, cap);                 // NaN r2 -> 300^2 (nhu COMISS JBE)
        const V gb = V::set(kEps24 * GK * 4.0f);
        const V glim = gb * lim;
        V best = V::set(kFltMax), idx = V::set(-1.0f);
        auto amb = mfalse(best);
        for (int k = 0; k < K; ++k) {
            const V qx = V::set(d.ex[k]) - mx, qy = V::set(d.ey[k]) - my, qz = V::set(d.ez[k]) - mz;
            const V d2 = (qx * qx + qy * qy) + qz * qz;
            const V g = gb * d2;
            amb = amb | (le(vabs(d2 - best), g + gb * best) & le(d2, lim + g + glim));
            amb = amb | (le(vabs(d2 - lim), g + glim) & le(d2, best + g + gb * best));
            const auto c = gt(lim, d2) & gt(best, d2);
            best = sel(c, d2, best);
            idx = sel(c, V::set((float)k), idx);
        }
        st(d.best_d2, i, best);
        float fi[V::W];
        idx.store(fi);
        for (int k = 0; k < V::W; ++k) d.best_idx[i + k] = (int)fi[k];
        const int fbm = guns_fast_test_nofb ? 0 : bits(amb);
        if (stt) { stt->lanes += V::W; stt->fallback += popc(fbm); }
        each_bit(fbm, [&](int k) {
            const int j = i + k;
            float b2;
            d.best_idx[j] = flak_scan_exact_lane(mode, d.mx[j], d.my[j], d.mz[j], d.r2[j], d.ex, d.ey, d.ez, K, b2);
            d.best_d2[j] = b2;
        });
    });
}

// ------------------------------------------------------------------ fn 20
void fire_dir_n(const FireDirSoA& d, int n) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        V sA, cA;
        vsincos(ld<V>(d.A, i), sA, cA);
        const V B = ld<V>(d.B, i);
        const V y0 = ld<V>(d.m1x, i) * cA, y1 = ld<V>(d.m1y, i) * cA, y2 = cA * ld<V>(d.m1z, i);
        V Dx = (y0 * B) + ld<V>(d.Dx, i), Dy = (y1 * B) + ld<V>(d.Dy, i), Dz = (B * y2) + ld<V>(d.Dz, i);
        const V x0 = ld<V>(d.m0x, i) * sA, x1 = ld<V>(d.m0y, i) * sA, x2 = sA * ld<V>(d.m0z, i);
        Dx = (x0 * B) + Dx;
        Dy = (x1 * B) + Dy;
        Dz = (B * x2) + Dz;
        st(d.Dx, i, Dx); st(d.Dy, i, Dy); st(d.Dz, i, Dz);
    });
}

// ------------------------------------------------------------------ fn 4/5
void reload_countdown_n(const float* timer, float* out, uint8_t* set, int n, float dt) {
    drive(n, [&](auto tag, int i) {
        using V = decltype(tag);
        const V t = ld<V>(timer, i);
        const auto s = ge(t, V::set(0.0f));
        st(out, i, sel(s, t - V::set(dt), t));
        mstore_u8(s, set + i);
    });
}

}  // namespace guns_fast
