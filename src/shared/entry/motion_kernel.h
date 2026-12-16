// motion_kernel.h - the two integrators of the exe's Dyn physics as plain C++ (claude_sub world_motion, 14/12/2026). CHUA THU in game.
//   Vel = 0xC41550 Dyn_World_IntegrateVelocities (forces, gravity, damping, world inertia of one body)
//   Pos = 0xC5B1B0 Dyn_World_IntegratePositions  (position, rotation, damping, speed limits, falling asleep of one body)
// One source for x64 BSP.exe and the x86 DLL (its fallback when BSP.exe does not answer in time): the same bits on both sides.
// Reference = what the game runs today, dp_lifted_g1.h l_c41550 / l_c5b1b0 <PC24> (tests\world\world_motion32.cpp compares every word).
// x87 at PC24: every operation rounds to 24 bits but keeps a wide exponent. Here: the operation in double, then R() to 24 bits. Double has
// 53 >= 2*24+2 bits, so rounding twice gives the same result for + - * / sqrt of 24-bit values. fsin / fcos are the CPU's own x87
// instructions on both sides, stored as double and then as float, as the game's C++ does now. NaN: not handled, the batch is refused.
#pragma once
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

namespace motk {

struct World {                              // one batch
    float dt, gravity[3];                   // world +04h..+0Ch
    float sleepV, sleepW;                   // +3Ch, +40h
    uint32_t sleepSteps;                    // +44h
    float scale, eps, sleepDamp;            // exe constants [D7A220] (double 100), [D7A310] (1e-5f), [D7A390] (double 0.9f): must fit a float
};
struct VelIn {                              // B = body, M = [B+4]
    uint32_t key, mkey, flags, noInertia;   // B, M, B+50h, byte M+B4h
    float rot[9], v[3], w[3], force[3], torque[3], invMass, invI[3], dampV, dampW, pad;   // B+08h; M+00, +0C, +38, +44, +50, +54, +B8, +BC
};
struct VelOut { float v[3], w[3], t[9]; };  // M+00, M+0C, M+60h..80h
struct PosIn {
    uint32_t key, mkey, flags, counter;     // B, M, B+50h, B+54h
    float pose[12], v[3], w[3], pv[3], pw[3], maxV, maxW, dampV, dampW;   // B+08h..34h; M+00, +0C, +20, +2C, +18, +1C, +B8, +BC
};
struct PosOut { float pose[12], v[3], w[3]; uint32_t flags, counter; };
static_assert(sizeof(VelIn) == 128 && sizeof(PosIn) == 128 && sizeof(VelOut) == 60 && sizeof(PosOut) == 80, "motion records");

#if 0   // x64: the machine code below
inline double FSin(float a) { double r; r = x32::asm_sin(a);

 return r; }
inline double FCos(float a) { double r; r = x32::asm_cos(a);

 return r; }
#elif defined(_MSC_VER)
#pragma section(".x87t", read, execute)
//                                                        fld [rcx]   fsin        fstp qword [rdx]  ret
__declspec(allocate(".x87t")) __declspec(selectany) extern const uint8_t kFSin[] = {0xD9, 0x01, 0xD9, 0xFE, 0xDD, 0x1A, 0xC3, 0xCC};
__declspec(allocate(".x87t")) __declspec(selectany) extern const uint8_t kFCos[] = {0xD9, 0x01, 0xD9, 0xFF, 0xDD, 0x1A, 0xC3, 0xCC};
using TrigFn = void (*)(const float*, double*);
inline double Trig(const uint8_t* code, float a) { double r; reinterpret_cast<TrigFn>(reinterpret_cast<uintptr_t>(code))(&a, &r); return r; }
inline double FSin(float a) { return Trig(kFSin, a); }
inline double FCos(float a) { return Trig(kFCos, a); }
#elif defined(__GNUC__) && defined(__x86_64__)
// gcc/clang x64: the same bytes as kFSin / kFCos above, as naked functions with the Microsoft convention (rcx, rdx): the same instructions
__attribute__((naked, ms_abi)) inline void TrigSin(const float*, double*) { __asm__(".byte 0xD9, 0x01, 0xD9, 0xFE, 0xDD, 0x1A, 0xC3"); }
__attribute__((naked, ms_abi)) inline void TrigCos(const float*, double*) { __asm__(".byte 0xD9, 0x01, 0xD9, 0xFF, 0xDD, 0x1A, 0xC3"); }
inline double FSin(float a) { double r; TrigSin(&a, &r); return r; }
inline double FCos(float a) { double r; TrigCos(&a, &r); return r; }
#else
// no x87 (ARM, ...): the C library; may differ from fsin in the last bits (tolerance tests, not bit-equal)
inline double FSin(float a) { return sin(static_cast<double>(a)); }
inline double FCos(float a) { return cos(static_cast<double>(a)); }
#endif

__declspec(noinline) inline double RSlow(double x) {   // outside float's normal range: 24 bits, double's exponent
    uint64_t u; memcpy(&u, &x, 8);
    if ((u & 0x7FF0000000000000ull) == 0x7FF0000000000000ull) return x;
    const uint64_t low = u & 0x1FFFFFFFull, half = 0x10000000ull;
    u &= ~0x1FFFFFFFull;
    if (low > half || (low == half && (u & 0x20000000ull))) u += 0x20000000ull;
    memcpy(&x, &u, 8);
    return x;
}
__forceinline double R(double x) {
    const double d = static_cast<double>(static_cast<float>(x)), m = fabs(d);
    return (m >= FLT_MIN && m <= FLT_MAX) ? d : x == 0.0 ? x : RSlow(x);
}
__forceinline double Add(double a, double b) { return R(a + b); }
__forceinline double Sub(double a, double b) { return R(a - b); }
__forceinline double Mul(double a, double b) { return R(a * b); }
__forceinline double Div(double a, double b) { return R(a / b); }
__forceinline float S(double x) { return static_cast<float>(x); }       // fstp dword of a value that went through R
__forceinline float Sqrt(float x) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x))); }
__forceinline float Len2(const float* a) { return S(Add(Add(Mul(a[0], a[0]), Mul(a[1], a[1])), Mul(a[2], a[2]))); }
__forceinline float Keep(float damp, float dt) { const float k = S(Sub(1.0, Mul(damp, dt))); return k > 0.0f ? k : 0.0f; }

inline void Vel(const World& g, const VelIn& i, VelOut& o) {
    const float fdt = S(Mul(i.invMass, g.dt));
    for (int k = 0; k < 3; k++) o.v[k] = S(Add(i.v[k], S(Mul(i.force[k], fdt))));
    if (!(i.flags & 4)) for (int k = 0; k < 3; k++) o.v[k] = S(Add(o.v[k], S(Mul(g.gravity[k], g.dt))));
    const float kv = Keep(i.dampV, g.dt);
    for (int k = 0; k < 3; k++) o.v[k] = S(Mul(o.v[k], kv));
    const float* r = i.rot;
    float s[9]; double mid[9];                                             // s = rows scaled by 1/I
    for (int a = 0; a < 3; a++) for (int j = 0; j < 3; j++) s[3 * a + j] = S(Mul(r[3 * a + j], i.invI[a]));
    for (int k = 0; k < 3; k++) for (int j = 0; j < 3; j++) {              // world inertia = R^T diag(1/I) R
        mid[3 * k + j] = Mul(s[3 + j], r[3 + k]);
        o.t[3 * k + j] = S(Add(Add(mid[3 * k + j], Mul(s[j], r[k])), Mul(s[6 + j], r[6 + k])));
    }
    const float kw = Keep(i.dampW, g.dt);
    for (int j = 0; j < 3; j++) {
        const float acc = S(Add(Add(Mul(o.t[3 + j], i.torque[1]), Mul(o.t[j], i.torque[0])), Mul(o.t[6 + j], i.torque[2])));
        o.w[j] = S(Mul(kw, S(Add(i.w[j], S(Mul(acc, g.dt))))));
    }
    if (i.noInertia)                                                       // M+B4h: only the middle row counts (the exe adds the others * 0)
        for (int k = 0; k < 3; k++) for (int j = 0; j < 3; j++)
            o.t[3 * k + j] = S(Add(Add(mid[3 * k + j], Mul(r[k], 0.0)), Mul(r[6 + k], 0.0)));
}

// rotates the row r by the angle with sine / cosine sn / cs around the unit axis n
__forceinline void TurnRow(float* r, const float* n, float sn, float cs) {
    const float d = S(Add(Add(Mul(r[0], n[0]), Mul(r[1], n[1])), Mul(r[2], n[2])));
    float p[3], e[3], x[3];
    for (int k = 0; k < 3; k++) { p[k] = S(Mul(d, n[k])); e[k] = S(Sub(r[k], p[k])); }
    x[0] = S(Sub(Mul(e[2], n[1]), Mul(e[1], n[2])));
    x[1] = S(Sub(Mul(n[2], e[0]), Mul(e[2], n[0])));
    x[2] = S(Sub(Mul(n[0], e[1]), Mul(e[0], n[1])));
    for (int k = 0; k < 3; k++) r[k] = S(Add(S(Add(S(Mul(cs, e[k])), S(Mul(x[k], sn)))), p[k]));
}
__forceinline void Cross(const float* a, const float* b, float* o) {
    const float x = S(Sub(Mul(a[1], b[2]), Mul(a[2], b[1]))), y = S(Sub(Mul(b[0], a[2]), Mul(b[2], a[0]))), z = S(Sub(Mul(a[0], b[1]), Mul(a[1], b[0])));
    o[0] = x; o[1] = y; o[2] = z;
}

inline void Pos(const World& g, const PosIn& i, PosOut& o) {
    memcpy(o.pose, i.pose, sizeof o.pose);
    float* r0 = o.pose; float* r1 = r0 + 3; float* r2 = r0 + 6; float* pos = r0 + 9;
    float q[3];
    for (int k = 0; k < 3; k++) pos[k] = S(Add(pos[k], S(Mul(S(Add(i.v[k], i.pv[k])), g.dt))));
    for (int k = 0; k < 3; k++) q[k] = S(Mul(S(Add(i.pw[k], i.w[k])), g.scale));
    const float len = Sqrt(Len2(q));
    if (len > g.eps) {
        for (int k = 0; k < 3; k++) q[k] = S(Div(q[k], len));
        const float angle = S(Div(Mul(len, g.dt), g.scale));
        const float sn = S(FSin(angle)), cs = S(FCos(angle));
        TurnRow(r2, q, sn, cs);
        TurnRow(r1, q, sn, cs);
        float l = Sqrt(Len2(r2));
        for (int k = 0; k < 3; k++) r2[k] = S(Div(r2[k], l));
        Cross(r1, r2, r0);
        l = Sqrt(Len2(r0));
        for (int k = 0; k < 3; k++) r0[k] = S(Div(r0[k], l));
        Cross(r2, r0, r1);
    }
    const float kw = Keep(i.dampW, g.dt), kv = Keep(i.dampV, g.dt);
    for (int k = 0; k < 3; k++) { o.w[k] = S(Mul(kw, i.w[k])); o.v[k] = S(Mul(i.v[k], kv)); }
    const float w2 = Len2(o.w), v2 = Len2(o.v);
    if (v2 > Mul(i.maxV, i.maxV)) { const float l = Sqrt(v2); for (int k = 0; k < 3; k++) o.v[k] = S(Mul(S(Div(o.v[k], l)), i.maxV)); }
    if (w2 > Mul(i.maxW, i.maxW)) { const float l = Sqrt(w2); for (int k = 0; k < 3; k++) o.w[k] = S(Mul(i.maxW, S(Div(o.w[k], l)))); }
    o.flags = i.flags;
    if (Len2(o.w) > Mul(g.sleepW, g.sleepW) || Len2(o.v) > Mul(g.sleepV, g.sleepV)) {
        o.flags &= 0xFFFFFFEDu; o.counter = g.sleepSteps;
    } else {
        o.counter = i.counter - 1;
        if (o.counter & 0x80000000u) {
            for (int k = 0; k < 3; k++) { o.v[k] = S(Mul(o.v[k], g.sleepDamp)); o.w[k] = S(Mul(o.w[k], g.sleepDamp)); }
            o.flags |= 2u;
        }
    }
}

inline bool AnyNan(const float* p, size_t n) {
    uint32_t bad = 0;
    for (size_t k = 0; k < n; k++) { uint32_t b; memcpy(&b, p + k, 4); bad |= (b & 0x7FFFFFFFu) > 0x7F800000u; }
    return bad != 0;
}
struct CsrScope { unsigned old = _mm_getcsr(); CsrScope() { _mm_setcsr(0x1F80); } ~CsrScope() { _mm_setcsr(old); } };   // nearest, no FTZ / DAZ
// false = a NaN somewhere (in or out): the caller must use the old way for this batch. bad = its index
inline bool RunVel(const World& g, const VelIn* i, VelOut* o, uint32_t n, uint32_t& bad) {
    CsrScope c;
    for (bad = 0; bad < n; bad++) { Vel(g, i[bad], o[bad]); if (AnyNan(i[bad].rot, 27) || AnyNan(o[bad].v, 15)) return false; }
    return true;
}
inline bool RunPos(const World& g, const PosIn* i, PosOut* o, uint32_t n, uint32_t& bad) {
    CsrScope c;
    for (bad = 0; bad < n; bad++) { Pos(g, i[bad], o[bad]); if (AnyNan(i[bad].pose, 28) || AnyNan(o[bad].pose, 18)) return false; }
    return true;
}

}  // namespace motk
