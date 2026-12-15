// guns_fast.h - bien the FAST cua phao/thap phao/flak/AA lead (09/12). KHONG khop bit, so theo
// migrate\FAST_MODE_TOLERANCE.md. Ban khop bit (..\src\guns_*.h) giu nguyen lam chuan so va lam duong roi ve.
//
// Kieu SoA: moi kernel nhan mang theo truong (x[], y[], ...) cua N nong/dan, chay 8 lan AVX moi buoc (F8), phan le
// chay 1 lan (F1). Cung ma template<V> dung cho goi tung nong trong DLL x86 (F1, SSE2).
//
// Duong roi ve (fallback): quyet dinh roi rac (so nghiem, chon nghiem, co ban, khoa muc tieu, ...) PHAI bang tuyet doi
// voi ban khop bit. Moi kernel tinh can sai so |fast - chuan| cua dai luong dem so sanh (theo eps float, nhan GK);
// lan nao nam trong dai can do (hoac co NaN, hoac nghiem kem dieu kien) thi tinh lai bang ma khop bit qua LaneEnv
// voi dung che do PC cua luong goi (mode = PC24 / PC53). So lan roi ve dem trong FastStats.
#pragma once
#include "simd.h"
#include "lane_env.h"
#if defined(_MSC_VER)
#include <intrin.h>
#endif

namespace guns_fast {

constexpr float kEps24 = 5.9604644775390625e-8f;   // 2^-24
constexpr float GK = 8.0f;                          // he so an toan tren can sai so
constexpr float kCondRel = GK * 4.0e-6f;            // can sai so tuong doi cua nghiem (da nhan GK) > GK*4e-6 (~67 eps) -> roi ve

struct FastStats {
    uint64_t lanes = 0;
    uint64_t fallback = 0;
};

template <class Body>
inline void drive(int n, Body&& body) {
    int i = 0;
#if defined(GUNS_FAST_AVX)
    for (; i + 8 <= n; i += 8) body(F8{}, i);
#endif
    for (; i < n; ++i) body(F1{}, i);
}

template <class V>
inline V ld(const float* p, int i) { return V::load(p + i); }
template <class V>
inline void st(float* p, int i, V v) { v.store(p + i); }
template <class V>
inline auto ldm(const uint8_t* p, int i) { return mload_u8(V{}, p + i); }
template <class V>
inline void st_u8_from_f(uint8_t* p, int i, V v) {
    float t[V::W];
    v.store(t);
    for (int k = 0; k < V::W; ++k) p[i + k] = (uint8_t)t[k];
}
template <class Fn>
inline void each_bit(int m, Fn&& f) {
    while (m) {
        unsigned long k;
#if defined(_MSC_VER)
        _BitScanForward(&k, (unsigned long)m);
#else
        k = (unsigned long)__builtin_ctz((unsigned)m);
#endif
        f((int)k);
        m &= m - 1;
    }
}

// ================================================================== goc
// wrap (-pi, pi]: Cody-Waite (vwrap, simd.h). Voi |x| < 2^15 * 2pi: k*C1 va k*C2 chinh xac -> bang fmod roi lam tron 1 lan.
// add/sub wrapped: exe lap +-2pi tung vong (moi vong lam tron float). Ban fast lam 2 vong khong nhanh (dung bang exe khi
// |v| < 5pi); lan co |v| > 15 chay tiep vong lap nhu exe. (Review 09/12: ban truoc dung vwrap cho |v| > 15, lech exe toi
// ~2e-4 rad o |v| ~ 500 -> FASTCHK fn 2/34 bao bad.) |v| >= 1e5 (rac; exe lap rat lau hoac khong dung) van dung vwrap.
// 1 lan: vong lap exe, co nhanh
inline F1 vwrap_loop(F1 a) {
    float v = a.v;
    if (std::fabs(v) >= 1e5f) return vwrap(a);
    const float pi = 3.1415927410125732f, tp = 6.2831854820251465f;
    if (v <= -pi) { do { v = v + tp; } while (v <= -pi); }
    else { while (v > pi) v = v - tp; }
    return F1{v};
}
template <class V>
inline V vwrap_loop(V v) {
    const V pi = V::set(3.1415927410125732f), npi = V::set(-3.1415927410125732f), tp = V::set(6.2831854820251465f);
    const int big = bits(gt(vabs(v), V::set(15.0f)));
    const auto lo1 = le(v, npi);
    V r = sel(lo1, v + tp, sel(gt(v, pi), v - tp, v));
    const auto lo2 = lo1 & le(r, npi);
    const auto hi2 = andnot(lo1, gt(r, pi));
    r = sel(lo2, r + tp, sel(hi2, r - tp, r));
    if (big) {
        float in[V::W], out[V::W];
        v.store(in);
        r.store(out);
        each_bit(big, [&](int k) { out[k] = vwrap_loop(F1{in[k]}).v; });
        r = V::load(out);
    }
    return r;
}
template <class V>
inline V sub_wrapped_v(V a, V b) { return vwrap_loop(a - b); }
template <class V>
inline V add_wrapped_v(V a, V b) { return vwrap_loop(a + b); }

void wrap_angle_n(float* a, int n);
void sub_wrapped_n(const float* a, const float* b, float* out, int n);
void add_wrapped_n(const float* a, const float* b, float* out, int n);

// 0x419010 InterpClamped (x1 != x0 nhanh chinh). Exe: t = (x-x0)/(x1-x0); v = (y1-y0)*t + y0; kep [lo, hi].
template <class V>
inline V interp_clamped_v(V x0, V y0, V x1, V y1, V x) {
    const V t = (x - x0) / (x1 - x0);
    const V v = (y1 - y0) * t + y0;
    const V hi = sel(gt(y0, y1), y0, y1);
    const V lo = sel(gt(y1, y0), y0, y1);
    V r = sel(gt(lo, v), lo, sel(gt(v, hi), hi, v));
    return sel(eq(x1, x0), y0, r);
}
// mode = PC cua luong goi. PC24: vector float (bang bit ban goc PC24). PC53: tung lan bang double nhu exe - float lech
// qua luat khi (y1-y0)*t + y0 triet tieu (game 09/12 LG: InterpClamped(0.4 -> 100, 1.0 -> 0, x ~ 0.99), FASTCHK fn=3).
void interp_clamped_n(const float* x0, const float* y0, const float* x1, const float* y1, const float* x, float* out,
                      int n, int mode = PC24);

// Vec3Length 0x42B2F0
template <class V>
inline V vlen(V x, V y, V z) {
    const V s = (y * y + x * x) + z * z;
    return sel(gt(s, V::set(1e-10f)), vsqrt(s), V::set(0.0f));
}

// ================================================================== fn 30/31 SolveInterceptTime / Point
struct ItimeSoA {
    const float *p1x, *p1y, *p1z, *p2x, *p2y, *p2z, *s, *vx, *vy, *vz;
    float *t1, *t2;          // vao/ra: chi ghi khi exe ghi (wr bit0 / bit1), con lai giu gia tri cu
    uint8_t* ret;            // 0/1/2
    uint8_t* wr;             // bit0 = ghi t1, bit1 = ghi t2
};
// Ban khop bit 1 lan (roi ve + chuan so)
inline u32 itime_exact_lane(int mode, const float* p1, const float* p2, float s, const float* v, float& t1, float& t2) {
    static thread_local LaneMem m;
    LaneEnv e = m.env(nullptr, nullptr);
    const u32 B = LaneMem::kBase;
    e.wv3(B + 0x00, p1[0], p1[1], p1[2]);
    e.wv3(B + 0x10, p2[0], p2[1], p2[2]);
    e.wv3(B + 0x20, v[0], v[1], v[2]);
    e.wf(B + 0x30, t1);
    e.wf(B + 0x34, t2);
    PcScope ps(mode);
    const u32 r = solve_intercept_time_8fb8d0(e, B, B + 0x10, s, B + 0x20, B + 0x30, B + 0x34);
    t1 = e.rf(B + 0x30);
    t2 = e.rf(B + 0x34);
    return r;
}

template <class V>
struct ItimeR {
    V t1, t2, ret;
    typename V::M w1, w2, fb;
};
template <class V>
inline ItimeR<V> itime_v(V p1x, V p1y, V p1z, V p2x, V p2y, V p2z, V s, V vx, V vy, V vz) {
    typedef typename V::M M;
    const V zero = V::set(0.0f), E = V::set(kEps24 * GK);
    const V dx = p1x - p2x, dy = p1y - p2y, dz = p1z - p2z;
    const V v2 = (vy * vy + vx * vx) + vz * vz;
    const V s2 = s * s;
    const V a = v2 - s2;
    const V b = (vy * dy + vx * dx) + vz * dz;
    const V c = (dy * dy + dx * dx) + dz * dz;
    const V Bv = (vabs(vy * dy) + vabs(vx * dx)) + vabs(vz * dz);
    const V aa = vabs(a), ab = vabs(b);
    const V eps = V::set(kLeadEps);
    const V da = E * ((v2 + s2) + aa);
    const V db = E * Bv;
    M fb = isnan_(a) | isnan_(b) | isnan_(c) | isnan_(s2);
    fb = fb | (le(aa, eps + da) & ge(aa, eps - da));
    const M lin = lt(aa, eps);
    // bac 1
    const M bz = lt(ab, eps);
    fb = fb | (lin & le(vabs(ab - eps), db));
    const V tl = c / b;
    const V tl0 = sel(gt(zero, tl), zero, tl);
    {
        const V dtl = (E * c + vabs(tl) * db) * (vrcp(ab) * V::set(1.001f)) + E * vabs(tl);
        fb = fb | (lin & ~bz & gt(dtl, V::set(kCondRel) * vabs(tl)));
    }
    // bac 2
    const V disc = b * b - (a * V::set(4.0f)) * c;
    const V ddisc = E * (((b * b + V::set(2.0f) * ab * Bv) + V::set(8.0f) * aa * c) + V::set(4.0f) * c * (v2 + s2));
    const M neg = gt(zero, disc);
    const V sq = vsqrt(vmax(disc, zero));
    const V two_a = a + a;
    const M apos = gt(a, zero);
    const V t1 = sel(apos, sq + b, b - sq) / two_a;
    const V t2 = sel(apos, b - sq, b + sq) / two_a;
    const V dsq = ddisc * (vrcp(sq + V::set(1e-30f)) * V::set(1.001f)) + E * sq;   // >= ddisc/(sq+sqrt(ddisc))
    const V dnum = (dsq + db) + E * (sq + ab);
    const V iata = vrcp(vabs(two_a)) * V::set(1.001f);       // can sai so: nghich dao gan dung + 0.1%
    const V dt1 = (dnum + vabs(t1) * V::set(2.0f) * da) * iata + E * vabs(t1);
    const V dt2 = (dnum + vabs(t2) * V::set(2.0f) * da) * iata + E * vabs(t2);
    const M q = ~lin;
    fb = fb | (q & le(vabs(disc), ddisc));
    const M qok = q & ~neg;
    fb = fb | (qok & (le(vabs(t1), dt1) | gt(dt1, V::set(kCondRel) * vabs(t1))));
    const M t1neg = gt(zero, t1);
    fb = fb | ((qok & ~t1neg) & (le(vabs(t2), dt2) | gt(dt2, V::set(kCondRel) * vabs(t2))));
    ItimeR<V> r;
    r.fb = fb;
    // lin: ghi t1 khi !bz, ret = bz ? 0 : 1.  quad: neg -> 0; ghi t1; t1 < 0 -> 0; ghi t2; t2 < 0 -> 1 : 2
    r.w1 = (lin & ~bz) | qok;
    r.w2 = qok & ~t1neg;
    r.t1 = sel(lin, tl0, t1);
    r.t2 = t2;
    const V one = V::set(1.0f), two = V::set(2.0f);
    const V rq = sel(r.w2, sel(gt(zero, t2), one, two), zero);
    r.ret = sel(lin, sel(bz, zero, one), rq);
    return r;
}
void intercept_time_n(const ItimeSoA& d, int n, int mode, FastStats* st = nullptr);

struct IpointSoA {
    const float *p1x, *p1y, *p1z, *p2x, *p2y, *p2z, *s, *vx, *vy, *vz;
    float *ox, *oy, *oz;     // vao/ra: chi ghi khi ok
    uint8_t* ok;
};
void intercept_point_n(const IpointSoA& d, int n, int mode, FastStats* st = nullptr);

// ================================================================== fn 32 GunBot_InterceptSolution (phan tinh)
// Phan goi ham (vt34 van toc, vt5C loai, xoay theo van toc goc 85E4D0 + 4142E0, GameTiming) do nguoi goi gom truoc
// (gather) cho tung nong; kernel lam phan con lai: doi van toc, bac 1/bac 2, kep t, diem don, khoang cach.
struct IsecSoA {
    const float *px, *py, *pz;      // vi tri sung (ECX)
    const float *Px, *Py, *Pz;      // vi tri muc tieu (tgt+FCh)
    const float* speed;
    const float *Vx, *Vy, *Vz;      // van toc muc tieu (vt34)
    const float *VRx, *VRy, *VRz;   // V * R(w) (chi doc khi rot = 1)
    const float *ox, *oy, *oz;      // own_vel
    const uint8_t* rot;             // kind 0xF va |w|^2 > 0.001 (gather tinh bang ma exe)
    const uint8_t* ground;          // vt5C(6)
    float g758, g75c;               // GameTiming +758h/+75Ch
    float *outx, *outy, *outz, *dist;
};
struct IsecLane {
    float p[3], P[3], speed, V[3], VR[3], own[3];
    u8 rot, ground;
    float g758, g75c;
    float out[4];
};
void isec_exact_lane(int mode, IsecLane& L);
void intercept_solution_n(const IsecSoA& d, int n, int mode, FastStats* st = nullptr);

// ================================================================== fn 10 TurningGun_StepAim (2 kernel + goi exe o giua)
// prepare: yaw/pitch = goc frame truoc, wrap goc dich, toc do <= 0 thi nhay, d1/d2 = |sub_wrapped|, active.
// (nguoi goi: ArcRoutedStepDeltas cho lan active -> dY, dP; vt5C(23h) -> slow)
// apply: kep buoc theo toc do*dt, cham lai gan dich (slow = vt5C(23h) tra 0), cong + wrap. Tra old_yaw.
// (nguoi goi: FindTraverseWindow -> 0 thi yaw = old_yaw)
struct AimPrepSoA {
    const float *pyaw, *ppitch;     // +178h/+17Ch
    float *tyaw, *tpitch;           // +184h/+188h vao/ra (wrap tai cho)
    const float *ry, *rp;           // class +88h/+8Ch
    float *yaw, *pitch, *d1, *d2;   // ra
    uint8_t* active;                // ra
};
void aim_prepare_n(const AimPrepSoA& d, int n, FastStats* st = nullptr);
struct AimApplySoA {
    float *yaw, *pitch;             // vao/ra
    const float *dY, *dP, *ry, *rp, *d1, *d2;
    const uint8_t* slow;
    float* old_yaw;                 // ra
};
void aim_apply_n(const AimApplySoA& d, int n, float dt);

// ================================================================== fn 33 GunBot_LeadAimTick (duoi: lech ngam + quyet ban)
struct LeadPrepSoA {
    float *offx, *offy, *ratex, *ratey, *cool;   // +64h/+68h/+6Ch/+70h/+60h vao/ra
    const float *dist, *yaw, *pitch;             // dist (InterceptSolution), goc (AimAngles)
    float *a0, *a1, *lim;                        // ra
};
void lead_prepare_n(const LeadPrepSoA& d, int n, float dt, FastStats* st = nullptr);
struct LeadDecideSoA {
    const uint8_t* aim_ok;         // holder && ammo && GunAimTo(a0, a1)
    const float *rk, *dist;        // ammo+60h * 0.9, dist
    const float *g480, *g484;      // goc hien tai cua sung (doc SAU GunAimTo)
    const float *a0, *a1;
    const uint8_t* cap;            // unit+634h bit0
    uint8_t* fire;                 // ra
};
void lead_decide_n(const LeadDecideSoA& d, int n, int mode, FastStats* st = nullptr);

// ================================================================== fn 40 flak: quet ngoi no gan (M dan x K muc tieu)
// Ung vien (da loc loai 5 va 0Fh|0Eh|0Ch bang vt5C o gather) theo DUNG thu tu danh sach mgr+DE8h. Moi dan: trung diem
// doan bay m, r2 = (len*0.5 + 2*c70)^2 (gather tinh bang ma exe). Tra chi so ung vien gan nhat thoa d2 < min(r2, 300^2)
// (bang nhau: cai dau tien, nhu vong lap exe), -1 neu khong co; best = d2 cua no (FLT_MAX neu khong co).
struct FlakScanSoA {
    const float *mx, *my, *mz, *r2;   // M dan
    const float *ex, *ey, *ez;        // K ung vien (chung cho moi dan)
    int K;
    int* best_idx;                    // M
    float* best_d2;                   // M
};
void flak_scan_n(const FlakScanSoA& d, int M, int mode, FastStats* st = nullptr);
// ban khop bit 1 dan (vong lap exe 0x70C5xx, chi phan so sanh)
inline int flak_scan_exact_lane(int mode, float mx, float my, float mz, float r2, const float* ex, const float* ey,
                                const float* ez, int K, float& best) {
    best = kFltMax;
    int bi = -1;
    for (int k = 0; k < K; ++k) {
        const float qx = ex[k] - mx, qy = ey[k] - my, qz = ez[k] - mz;
        const float d2 = mode == PC53 ? (float)(((double)qx * qx + (double)qy * qy) + (double)qz * qz)
                                      : (float)((qx * qx + qy * qy) + qz * qz);
        const float lim = (kFlakMaxR2 > r2) ? r2 : kFlakMaxR2;
        if (!(lim > d2)) continue;
        if (!(best > d2)) continue;
        best = d2;
        bi = k;
    }
    return bi;
}

// ================================================================== fn 20 Gun_Fire: huong ban lech (spread)
// D += B*cos(A)*row1(M) + B*sin(A)*row0(M)  (exe: FCOS/FSIN x87; fast: vsincos)
struct FireDirSoA {
    const float *A, *B;                 // goc lech, do lech (da nhan powerup)
    const float *m0x, *m0y, *m0z;       // hang 0 ma tran nong (truc X)
    const float *m1x, *m1y, *m1z;       // hang 1 (truc Y)
    float *Dx, *Dy, *Dz;                // vao/ra
};
void fire_dir_n(const FireDirSoA& d, int n);

// ================================================================== fn 4/5 dem nguoc thoi gian nap tung nong
// timer >= 0 (khong NaN) -> timer - dt (exe goi SetBarrelReloadTimer(i, t - dt)); tra mat na nong co dat lai.
void reload_countdown_n(const float* timer, float* out, uint8_t* set, int n, float dt);

// ================================================================== API C (cho native-logic / host 64-bit)
extern "C" {
extern volatile int guns_fast_enable;     // [guns] fast=1 (mac dinh 0). 0 = moi duong goi ban khop bit.
extern volatile int guns_fast_test_nofb;  // chi harness: tat roi ve de chung minh harness bat duoc lech roi rac
int guns_fast_cpu_ok();                   // 1 neu CPU co AVX2 (+OS luu YMM); kernel F8 chi chay khi = 1
}

}  // namespace guns_fast
