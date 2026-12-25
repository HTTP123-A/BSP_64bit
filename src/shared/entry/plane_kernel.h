// plane_kernel.h - the flight law of planes as pure C++ (claude_sub world_motion, 14/12/2026). CHUA THU in game. Builds for x86 and x64.
// 0x7DB680 PlaneFlight_CoreLaw and everything it calls that is arithmetic: 7D81B0, 7D9C10, 7D8020, 85DEA0, 7DA710, 7DA380, 7D9A70, 7D7C00, 7D9050,
// 7D9140, 7D92B0, 419010, 438B10, 414C60, 7D8470, 7D9C80, 7D80C0. No pointer, no exe call: the answers of the game's objects are fields of
// Rec, filled by the gather (dll\features\plane_law.h). Reference = the exe's machine code (tests\world\plane_law32.cpp compares every byte).
// x87: the law runs on the job threads at 53 bits and sometimes on the game thread at 24 bits. X<PC> = a value in an x87 register:
// PC24 rounds every operation, PC53 does not (double); both round where the exe stores a dword (F()). fsin / fcos / the power sequence are the
// CPU's own x87 instructions on both sides. NaN: the sign / payload of a NaN is not guaranteed.
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "motion_kernel.h"   // motk::R (round to 24 bits)

namespace plk {

enum : uint32_t { kModeFree = 0 };
enum Flag : uint32_t {
    U_5D = 1, U_C36 = 2, U_C37 = 4, U_904 = 8, U_900IS6 = 16,       // plane +5D, +C36, +C37, +904, +900 == 6
    G_PARENT = 32,       // plane +3C (on a carrier): parentZ
    G_GATE = 64,         // [plane+72C] vt+38 (free flight?)
    G_PARKBOMBER = 128,  // 47B850, asked in mode 1 only
    G_ONSITE = 256,      // 7BBC50
    G_OWNER = 512,       // 6049F0 gives an object: ownerHeading (+88), ownerB4 (+B4)
    G_PHASE2 = 1024,     // game +1FE4 == 2
    F_PC24 = 2048,        // x87 of the calling thread
    G_ARREST = 4096,      // own/planes/arrest_core.h: a carrier's arresting wire holds the plane; tun518 = its deceleration (m/s^2) on top of the engine's pull, set by motion.cpp
};
struct Tuning { float g[0xA8]; };                 // exe F872E0..F8757F, the same for every plane of a batch
struct Rec {                                      // one plane; every field 4 bytes
    // state, in and out
    float ctl[64];                                // flight controller +00..+FF (pointers at +08..+10 are only carried)
    float dyn[52];                                // PlaneDynamics +00..+CF
    float bc4;                                    // plane +BC4
    // in
    uint32_t flags;
    float dt, a1, a2, a3[3];
    float m[16];                                  // plane +74
    float cls[44];                                // plane class +160..+20F
    float cls508, cls50c, cls604;
    float w100, wDC, wE0, wE4;                    // world height (+100), up row
    float u838, u908, u9f0, uacc, ubb0, ubb4, ubb8, ubbc, ubc0, ubfc, uc3c, uc64, uc68, ucc8;
    float parentZ;                                // carrier velocity in the plane's frame, z
    float bomb;                                   // 7C0F40
    float mod;                                    // 8E6430(6), 1 when not asked
    float ceiling;                                // F872F0, or the CEILJET value
    float heading, ownerHeading, ownerB4, tun518, tun51c;   // mode 1 only
};
static_assert(sizeof(Rec) == 4 * (64 + 52 + 1 + 7 + 16 + 44 + 3 + 4 + 14 + 9), "Rec: no padding");

// ---- x87
#if defined(_M_IX86)
inline float SinF(float a) { __asm { fld a
                                     fsin
                                     fstp a } return a; }
inline float CosF(float a) { __asm { fld a
                                     fcos
                                     fstp a } return a; }
inline float PowF(float b, float e, uint16_t cw) {
    uint16_t old;
    __asm {
        fnstcw old
        fldcw cw
        fld e
        fld b
        fyl2x
        fld st(0)
        frndint
        fsub st(1), st(0)
        fxch st(1)
        f2xm1
        fld1
        faddp st(1), st(0)
        fscale
        fstp st(1)
        fstp b
        fldcw old
    }
    return b;
}
#else
#ifndef BSP_X87T_ABI   // the bytes read their arguments from rcx, rdx, r8, r9 (Windows x64); g++ (the Linux host) calls them the same way
#if defined(__GNUC__)
#define BSP_X87T_ABI __attribute__((ms_abi))
#else
#define BSP_X87T_ABI
#endif
#endif
//                                                        fld [rcx]   fsin        fstp dword [rdx]  ret
__declspec(allocate(".x87t")) __declspec(selectany) extern const uint8_t kSinF[] = {0xD9, 0x01, 0xD9, 0xFE, 0xD9, 0x1A, 0xC3, 0xCC};
__declspec(allocate(".x87t")) __declspec(selectany) extern const uint8_t kCosF[] = {0xD9, 0x01, 0xD9, 0xFF, 0xD9, 0x1A, 0xC3, 0xCC};
// rcx = base, rdx = exponent, r8 = out, r9 = control word
__declspec(allocate(".x87t")) __declspec(selectany) extern const uint8_t kPowF[] = {
    0x50, 0xD9, 0x3C, 0x24, 0x41, 0xD9, 0x29, 0xD9, 0x02, 0xD9, 0x01, 0xD9, 0xF1, 0xD9, 0xC0, 0xD9, 0xFC, 0xDC, 0xE9, 0xD9, 0xC9, 0xD9, 0xF0,
    0xD9, 0xE8, 0xDE, 0xC1, 0xD9, 0xFD, 0xDD, 0xD9, 0x41, 0xD9, 0x18, 0xD9, 0x2C, 0x24, 0x58, 0xC3, 0xCC};
inline float SinF(float a) { float r; reinterpret_cast<void (BSP_X87T_ABI *)(const float*, float*)>(reinterpret_cast<uintptr_t>(kSinF))(&a, &r); return r; }
inline float CosF(float a) { float r; reinterpret_cast<void (BSP_X87T_ABI *)(const float*, float*)>(reinterpret_cast<uintptr_t>(kCosF))(&a, &r); return r; }
inline float PowF(float b, float e, uint16_t cw) {
    float r;
    reinterpret_cast<void (BSP_X87T_ABI *)(const float*, const float*, float*, const uint16_t*)>(reinterpret_cast<uintptr_t>(kPowF))(&b, &e, &r, &cw);
    return r;
}
#endif

template <int PC> struct X {                      // PC = 24 or 53
    double v;
    X(double a) : v(a) {}
    static X Op(double a) { return X(PC == 24 ? motk::R(a) : a); }
    friend X operator+(X a, X b) { return Op(a.v + b.v); }
    friend X operator-(X a, X b) { return Op(a.v - b.v); }
    friend X operator*(X a, X b) { return Op(a.v * b.v); }
    friend X operator/(X a, X b) { return Op(a.v / b.v); }
    X operator-() const { return X(-v); }
};
template <int PC> inline float F(X<PC> a) { return static_cast<float>(a.v); }   // fstp dword
inline float Neg(float a) { return -0.0f - a; }
inline float Abs(float a) { return a > 0.0f ? a : Neg(a); }                     // comiss a, 0 / jbe -> 0x80000000 - a
inline float Sqrt(float a) { return static_cast<float>(sqrt(static_cast<double>(a))); }   // BF7030 of a float, stored as float
inline float MaxOf(float a, float b) { return a > b ? a : b; }                  // 415550
inline float MinOf(float a, float b) { return b > a ? a : b; }                  // 415510
inline float ClampOf(float v, float lo, float hi) { return lo > v ? lo : v > hi ? hi : v; }   // 415620 / 415690

// 419010: line through (x0, y0) (x1, y1) at x, kept between y0 and y1
template <int PC> inline float Interp(float x0, float y0, float x1, float y1, float x) {
    using V = X<PC>;
    if (!(x0 < x1) && !(x0 > x1)) return y0;
    const float r = F((V(x) - x0) / (V(x1) - x0) * (V(y1) - y0) + y0);
    const float hi = y0 > y1 ? y0 : y1, lo = y1 > y0 ? y0 : y1;
    return lo > r ? lo : r > hi ? hi : r;
}
template <int PC> inline void Rot(const float* i, const float* m, float* o) {   // 42D0D0 without normalise: i * M (3x3)
    using V = X<PC>;
    const V x(i[0]), y(i[1]), z(i[2]);
    const float a = F((y * m[4] + x * m[0]) + z * m[8]), b = F((x * m[1] + y * m[5]) + z * m[9]), c = F((x * m[2] + y * m[6]) + z * m[10]);
    o[0] = a; o[1] = b; o[2] = c;
}
template <int PC> inline float Len2(const float* v) { using V = X<PC>; return F((V(v[1]) * v[1] + V(v[0]) * v[0]) + V(v[2]) * v[2]); }
template <int PC> inline float Len2S(const float* v) {                          // 419440: each product stored as a dword first
    const float xx = F(X<PC>(v[0]) * v[0]), yy = F(X<PC>(v[1]) * v[1]), zz = F(X<PC>(v[2]) * v[2]);
    return F((X<PC>(yy) + xx) + zz);
}

template <int PC> struct Law {
    using V = X<PC>;
    Rec& p;
    const Tuning& t;
    float throttle = 0, q0 = 0, speed = 0, dir[3] = {};
    float& C(uint32_t o) { return p.ctl[o >> 2]; }
    float& D(uint32_t o) { return p.dyn[o >> 2]; }
    float K(uint32_t o) const { return p.cls[(o - 0x160) >> 2]; }
    float G(uint32_t va) const { return t.g[(va - 0xF872E0) >> 2]; }
    bool Is(uint32_t f) const { return (p.flags & f) != 0; }
    uint32_t Mode() { uint32_t m; memcpy(&m, &C(0xFC), 4); return m; }
    uint8_t Byte(float* a, uint32_t o) const { return reinterpret_cast<const uint8_t*>(a)[o]; }
    void SetByte(float* a, uint32_t o, uint8_t v) { reinterpret_cast<uint8_t*>(a)[o] = v; }
    static void AddTo(float& f, float v) { f = F(V(f) + v); }
    static float In(float x0, float y0, float x1, float y1, float x) { return Interp<PC>(x0, y0, x1, y1, x); }
    float Pow(float b, float e) { return PowF(b, e, PC == 24 ? 0x007F : 0x027F); }

    float ForwardSpeed() {                        // 7D99C0
        const float z = C(0x44);
        if (!Is(G_PARENT)) return z;
        return F(V(p.parentZ) * (p.parentZ >= 0.0f ? 0.1f : 0.8f) + z);
    }
    void SpeedTerms() {                           // 7D8020
        const float s = Len2<PC>(&C(0x18));
        const float len = static_cast<double>(s) > 1e-10 ? Sqrt(s) : 0.0f;
        C(0x6C) = len;
        C(0xA8) = Neg(C(0x4C));
        C(0x70) = F(V(C(0x3C)) / len);
        C(0x74) = F(V(C(0x40)) / len);
        C(0xA4) = C(0x48);
        C(0xA0) = C(0x50);
    }
    void Timers() {                               // 7D81B0
        if (Is(G_PHASE2)) D(0xC0) = 0.0f;
        if (!(D(0xC8) > 0.0f)) return;
        D(0xC8) = F(V(D(0xC8)) - p.dt);
        if (!Is(G_GATE)) D(0xC8) = -1.0f;
    }
    void BodyFrame() {                            // 7D9C10 (with 85DEA0: the inverse of plane +74 -> ctl +B0)
        float* i = &C(0xB0); const float* m = p.m;
        const float at[3] = {m[12], m[13], m[14]};
        i[0] = m[0]; i[1] = m[4]; i[2] = m[8];  i[3] = m[3];
        i[4] = m[1]; i[5] = m[5]; i[6] = m[9];  i[7] = m[7];
        i[8] = m[2]; i[9] = m[6]; i[10] = m[10]; i[11] = m[11];
        i[12] = i[13] = i[14] = 0.0f; i[15] = m[15];
        float o[3];
        Rot<PC>(at, i, o);
        for (int k = 0; k < 3; ++k) i[12 + k] = Neg(o[k]);
        Rot<PC>(&C(0x18), i, &C(0x3C));
        Rot<PC>(&C(0x24), i, &C(0x48));
        SpeedTerms();
    }
    float Authority() {                           // 7D9A70
        const float top = In(3.0f, 0.0f, 6.0f, 0.25f, p.u908);
        const float q = F(V(ForwardSpeed()) / K(0x184));
        const float b = In(G(::game::exe::var::planes::authorityFrom), 0.0f, G(::game::exe::var::planes::authorityTo), 1.0f, q);
        const float c = F(V(D(0xC0)) * 0.6f + b);
        const float v = top > c ? top : c > 1.0f ? 1.0f : c;
        return F(V(p.bomb) * F(V(v) * v));
    }
    void ModeFactors(float& a, float& b, bool& air) {   // 7DA380
        const float auth = Authority();
        const uint32_t mode = Mode();
        air = mode == 0;
        if (mode == 0) { a = b = auth; return; }
        if (mode > 2) { a = b = 0.01f; return; }
        const float w = C(0x6C);
        if (mode == 2) {
            b = 1.0f;
            const float up = F((V(p.wDC) * 0.0 + p.wE0) + V(0.0) * p.wE4);
            a = In(G(::game::exe::var::planes::waterUpFrom), 1.0f, G(::game::exe::var::planes::waterUpTo), 0.0f, up);
            const float g8 = G(::game::exe::var::planes::waterFast), gc = G(::game::exe::var::planes::waterSlow), g0 = G(::game::exe::var::planes::waterYawShare);
            if (g8 > w) {
                if (!(p.u9f0 > 0.0f)) b = In(0.0f, 0.0f, F(V(gc) * 0.8f), 1.0f, w);
                else if (w > gc) b = In(F(V(gc) * 1.25f), g0, g8, 1.0f, w);
                else b = In(0.0f, 0.0f, F(V(gc) * 0.8f), g0, w);
            }
            a = F(V(a) * auth);
            b = F(V(b) * G(::game::exe::var::planes::waterYaw));
            return;
        }
        a = auth; b = 1.0f;
        if (!(G(::game::exe::var::planes::taxiTo) > w)) return;
        const float c = K(0x1B0), lo = F(V(0.8726646304130554) / c), hi = F(V(c) * G(::game::exe::var::planes::taxiTurn));
        float y = hi > lo ? hi : lo;
        if (Is(G_PARKBOMBER) && Is(U_904)) y = F(V(y) * 0.5f);
        b = In(G(::game::exe::var::planes::taxiFrom), y, G(::game::exe::var::planes::taxiTo), 1.0f, w);
        const float h = p.u9f0;
        const float r1 = F(V(In(0.01f, 15.0f, 0.1f, 6.0f, h)) / 3.6f);
        const float r2 = F(V(In(0.001f, 6.0f, 0.1f, 1.0f, h)) / 3.6f);
        b = F(V(In(r2, 0.0f, r1, 1.0f, w)) * b);
    }
    // one axis of 7DA710: turn rate w goes toward `want` by at most rate * dt
    float Toward(float w, float want, float diff, float rate) {
        const float hi = w > want ? w : want, lo = want > w ? w : want;
        const int s = 0.0f > diff ? -1 : diff > 0.0f ? 1 : 0;
        const float n = F((V(s) * rate) * p.dt + w);
        return lo > n ? lo : n > hi ? hi : n;
    }
    float Rate(float diff, float limit) {
        return F((((V(diff) * G(::game::exe::var::planes::gainSquare)) * diff + V(Abs(diff)) * G(::game::exe::var::planes::gainLinear)) + G(::game::exe::var::planes::gainConstant)) * Abs(limit));
    }
    static bool Against(float diff, float w) { return (diff >= 0.0f && w <= 0.0f) || (diff <= 0.0f && w >= 0.0f); }
    void ControlRates() {                         // 7DA710
        float a, b; bool air;
        ModeFactors(a, b, air);
        const float s = F(V(p.u838) + p.ubb8);
        float k = 1.0f;
        if (Is(U_900IS6)) k = In(0.0f, 1.0f, 0.10471975803375244f, -0.1f, Abs(p.uc68));
        float yaw = F(((V(K(0x1A8)) * a) * k) * s);
        if (Is(U_5D)) {
            yaw = F(V(In(0.0f, 1.0f, G(::game::exe::var::planes::wreckRollEnd), G(::game::exe::var::planes::wreckRollLeft), p.uc3c)) * yaw);
            if (Is(U_C36)) {
                const float q = F(V(p.uc3c) * 4.0f), q1 = 1.0f > q ? q : 1.0f;
                const V add = V(MaxOf(0.35f, K(0x1A8))) * (V(q1) * G(::game::exe::var::planes::wreckSpin));
                yaw = Is(U_C37) ? F(add + yaw) : F(V(yaw) - add);
            }
        }
        if (Mode() == 1) yaw = 0.0f;
        float roll = F((V(K(0x1AC)) * a) * p.ubb4);
        if (0.0f > p.ubb4) roll = F(V(K(0x1D8)) * roll);
        const float e = F((V(K(0x1B0)) * p.ubb0) * p.bc4);
        float pitch = F(V(e) * b);
        if (p.bc4 != 1.0f && p.dt > 0.0f) {
            float n;
            if (p.bc4 > 1.0f) { n = F(V(p.bc4) - V(p.dt) * 0.5f); if (1.0f > n) n = 1.0f; }
            else { n = F(V(p.dt) * 0.5f + p.bc4); if (n > 1.0f) n = 1.0f; }
            p.bc4 = n;
        }
        if (air) {
            const float sn = SinF(p.uc68), cs = CosF(p.uc64);
            pitch = F(V(pitch) - ((V(K(0x1B8)) * K(0x1B0)) * sn) * cs);
            yaw = F((V(e) * a) * K(0x1B4) + yaw);
        }
        const float np = Neg(pitch);
        const float lim0 = F(V(K(0x1C0)) * a), lim1 = F(V(K(0x1C4)) * -V(b)), lim2 = F(V(a) * K(0x1BC));
        const float q = F(V(ForwardSpeed()) / K(0x184));
        const float i1 = In(G(::game::exe::var::planes::steepFrom), 1.0f, G(::game::exe::var::planes::steepTo), 0.0f, p.uc64);
        const float fade = F(V(In(G(::game::exe::var::planes::stallFrom), 1.0f, G(::game::exe::var::planes::stallTo), 0.0f, q)) * i1);
        const float d0 = F(V(roll) - C(0x48)), d1 = F(V(np) - C(0x4C)), d2 = F(V(yaw) - C(0x50));
        float r = Rate(d0, lim0);
        if (!air) r = r > 0.6f ? r : 0.6f;
        else if (Against(d0, C(0x48))) { const float v = F((V(fabsf(C(0x48))) * 1.5f) * fade); if (!(r > v)) r = v; }
        C(0x48) = Toward(C(0x48), roll, d0, r);
        r = Rate(d1, lim1);
        if (!air) r = r > 0.6f ? r : 0.6f;
        else if (Against(d1, C(0x4C))) { const float v = F(V(fade) * fabsf(C(0x4C))); if (!(r > v)) r = v; }
        C(0x4C) = Toward(C(0x4C), np, d1, r);
        r = Rate(d2, lim2);
        if (!air) r = r > 0.6f ? r : 0.6f;
        C(0x50) = Toward(C(0x50), yaw, d2, r);
    }
    void BeginStep() {                            // 7D7C00; F87574 = the game's zero vector
        for (int i = 0; i < 3; ++i) {
            const uint32_t o = 4 * i;
            D(0x4C + o) = C(0x18 + o); D(0x64 + o) = C(0x3C + o);
            D(0x1C + o) = D(0x28 + o) = D(0x04 + o) = D(0x10 + o) = D(0x40 + o) = D(0x34 + o) = G(::game::exe::var::nowhere + o);
        }
        D(0x94) = 0.0f;
    }
    void Thrust() {                               // 7DB744, 7D9050
        throttle = p.ubbc;
        q0 = F(V(ForwardSpeed()) / K(0x184));
        if (!(throttle > 0.01f)) return;
        float f = F(V(K(0x164)) * throttle);
        if (Byte(p.ctl, 4)) f = F(V(G(::game::exe::var::planes::turboThrust)) * f);
        if (Byte(p.ctl, 5)) f = F(V(p.cls604) * f);
        if (0.0f > p.uc64) {
            const float s = SinF(In(G(::game::exe::var::planes::diveFrom), 0.0f, G(::game::exe::var::planes::diveTo), 1.5707963705062866f, Neg(p.uc64)));
            f = F(((V(G(::game::exe::var::planes::diveThrust)) - 1.0f) * s + 1.0f) * f);
        }
        f = 0.0f > f ? 0.0f : f > 100.0f ? 100.0f : f;
        f = F(V(p.ucc8) * f);
        AddTo(D(0x24), F(V(p.mod) * f));
    }
    void LiftAndGravity() {                       // 7DB80D, 7DB875, 7DB990
        const float ramp = C(0x90);
        if (Is(G_ONSITE)) C(0x90) = 3.0f;
        else if (3.0f > ramp) C(0x90) = F(V(ramp) + p.dt);
        else if (6.0f > ramp) C(0x90) = F(V(p.dt) * 3.0f + ramp);
        const float vz = C(0x44);
        const float aoa = 0.1f > Abs(vz) ? 0.0f : F(-V(C(0x40)) / vz);
        const float q = F(V(F(V(q0) / G(::game::exe::var::planes::liftSpeed))) * C(0x9C));
        const float qq = 1.0f > q ? F(V(q) * q) : 1.0f;
        const float coef = F((V(1.0f) + aoa) * qq);
        const float scaled = F(V(-2.0f > coef ? -2.0f : coef > 2.0f ? 2.0f : coef) * G(::game::exe::var::planes::weight));
        D(0x20) = F(V(scaled > C(0x90) ? C(0x90) : scaled) * 9.81f + D(0x20));
        D(0x2C) = F(V(D(0x2C)) - (V(G(::game::exe::var::planes::weight)) * 9.81f) * In(0.0f, 1.0f, G(::game::exe::var::data::data_F87344), G(::game::exe::var::data::data_F87348), p.uc3c));
        if (Byte(p.ctl, 0x94)) D(0x2C) = F(V(D(0x2C)) - V(In(1.0f, 0.0f, 2.5f, 3.0f, p.uc3c)) * 9.81f);
    }
    float DragAccel(float c64) {                  // 7D9140
        float u = F(V(1.0f) - p.u9f0);
        u = 0.0f > u ? 0.0f : u > 1.0f ? 1.0f : u;
        const float s0 = F((V(u) * u) * K(0x208));
        const float a = F((V(K(0x1D4)) * Abs(p.ubb4) + (V(s0) + 1.0f)) * p.cls50c);
        const float d = F(V(a) * (V(K(0x1DC)) * p.ubc0 + 1.0f));
        const float w = K(0x188);
        const float top = In(0.0f, F(V(w) * G(::game::exe::var::planes::dragFrom)), G(::game::exe::var::planes::dragSpeed), F(V(w) * G(::game::exe::var::planes::dragTo)), c64);
        const float z = top > speed ? top : speed;
        const int s = 0.0f > z ? 1 : z > 0.0f ? -1 : 0;
        return F(((V(s) * z) * z) * d);
    }
    void Drag() {                                 // 7DBA32, 7DBC77
        for (int i = 0; i < 3; ++i) dir[i] = C(0x18 + 4 * i);
        const float sq = Len2<PC>(dir);
        speed = 0.0f;
        if (!(static_cast<double>(sq) > 1e-10)) return;
        speed = Sqrt(sq);
        if (!(speed > 0.001f)) return;
        for (float& x : dir) x = F(V(x) / speed);
        const float late = In(0.0f, 1.0f, G(::game::exe::var::data::data_F87344), 0.0f, p.uc3c);
        const float factor = In(-0.3f, late, 0.1f, 1.0f, p.uc64);
        float mag = F(V(DragAccel(p.uc64)) * factor);
        if (0.0f > C(0x44)) mag = F(V(mag) * 5.0f);
        const float f[3] = {F(V(dir[0]) * mag), F(V(dir[1]) * mag), F(V(dir[2]) * mag)};
        for (int i = 0; i < 3; ++i) AddTo(D(0x10 + 4 * i), f[i]);
        if (C(0x98) > 1.0f) {
            const float ex = F(V(C(0x98)) - 1.0f), f1 = F(V(mag) * 0.0f);
            AddTo(D(0x10), F(V(f[0]) * ex)); AddTo(D(0x14), F(V(f1) * ex)); AddTo(D(0x18), F(V(ex) * f[2]));
        }
        if (!Byte(p.ctl, 0x94) || !(p.uc3c > 1.0f)) return;
        const float over = F(V(p.uc3c) - 1.0f);
        const V brake = V(ForwardSpeed()) * In(-8.0f, 10.0f, -1.0f, 1.0f, p.w100);
        D(0x0C) = F(V(D(0x0C)) - V(MinOf(1.0f, over)) * brake);
    }
    void Damping() {                              // 7DBD37, 7D92B0
        const float dx = F(V(K(0x174)) * -V(C(0x3C))), dy = F(-V(C(0x40)) * K(0x170));
        float c = In(G(::game::exe::var::planes::responseFrom), 0.0f, G(::game::exe::var::planes::responseTo), 1.0f, q0);
        c = c == 0.0f ? 0.0f : Pow(0.0f > c ? Neg(c) : c, G(::game::exe::var::planes::responsePower));
        D(0x04) = F(V(c) * dx + D(0x04));
        D(0x08) = F(V(c) * dy + D(0x08));
        const float lim = In(0.5f, 1.0f, 20.0f, 100.0f, p.u908), y = D(0x08);
        D(0x08) = -lim > y ? -lim : y > lim ? lim : y;
    }
    void Ceiling() {                              // 7DBE1C, mode 0
        const float force = F(V(F(V(p.w100) - p.ceiling)) * -V(G(::game::exe::var::data::data_F872F4)));
        if (!(0.0f > force)) return;
        AddTo(D(0x2C), force);
        D(0x0C) = F(V(In(1.5f, 1.0f, 0.5f, 0.0f, q0)) * force + D(0x0C));
    }
    static float WrapDiff(float a, float b) {     // 438B10
        float d = F(V(a) - b);
        const double pi = 3.1415927410125732, pi2 = 6.2831854820251465;
        if (d <= -pi) { while (-pi >= d) d = F(V(d) + pi2); }
        else while (d > pi) d = F(V(d) - pi2);
        return d;
    }
    bool Steer(float& ac) {                       // 7DBF16..7DC083: wheel steering grows; false = it is zeroed
        if (!(1.0471975803375244f > Abs(WrapDiff(p.heading, Is(G_OWNER) ? p.ownerHeading : p.heading)))) return false;
        const float sq = F(V(C(0x44)) * C(0x44) + V(C(0x3C)) * C(0x3C));   // 414C60
        const float len = static_cast<double>(sq) > 1e-10 ? Sqrt(sq) : 0.0f;
        if (!(len > 6.94444465637207f)) return false;
        ac = F((V(len) * p.dt) * p.tun518 + ac);
        ac = MinOf(p.tun51c, ac);
        if (Is(G_OWNER)) ac = F(V(In(160.0f, 1.4f, 250.0f, 1.0f, p.ownerB4)) * ac);
        return true;
    }
    void GroundRoll() {                           // 7DBEB3, mode 1
        const float t1 = F(V(0.6f) - V(throttle) * 26.0f);
        const float brake = F(V(K(0x1E0)) * (p.ubc0 > t1 ? p.ubc0 : t1));
        float& ac = C(0xAC);
        // the wire's deceleration, decided outside the law ([carrier] arrest); the exe's rule below never runs then. The wire holds the engine's pull,
        // too: the parking pilot keeps the throttle open for ParkVelocity (9B22C0) while the wire runs out, and dragged the plane to its spot (78..99 m)
        if (Is(G_ARREST)) ac = p.tun518 > 0.0f ? F(V(p.tun518) + MaxOf(0.0f, D(0x24))) : 0.0f;
        else if (!Is(U_904)) ac = 0.0f;
        else if (ac > 0.1f && !Steer(ac)) ac = 0.0f;
        float cl = ClampOf(C(0x68), G(::game::exe::var::data::data_F8737C), G(::game::exe::var::data::data_F87380));
        if (Is(G_PARENT)) {
            const float z = p.parentZ;
            cl = F(V(0.0f > z ? In(-5.555555820465088f, 0.35f, 0.0f, 1.0f, z) : In(1.388888955116272f, 1.0f, 6.94444465637207f, 1.3f, z)) * cl);
        }
        const float stall = K(0x184);
        cl = F(V(In(F(V(stall) * G(::game::exe::var::data::data_F87374)), G(::game::exe::var::data::data_F87370), F(V(stall) * G(::game::exe::var::data::data_F87378)), 0.0f, speed)) * cl);
        D(0x48) = F((V(cl) + brake) + D(0x48));
        if (ac > 0.0f) D(0x0C) = F(V(D(0x0C)) - ac);
        const float w = F(V(C(0x3C)) + C(0x3C));
        AddTo(D(0x40), Abs(w));
    }
    void Assist() {                               // 7DC205, modes 2 and up (on / above the water): force along a3
        const float k = F(V(1.0f) - V(p.uc3c) * 0.5f), kc = 0.0f > k ? 0.0f : k;
        const float a2 = p.a2, acc = p.uacc;
        float u2, f, push = 0.0f;
        if (a2 > 0.0f) {
            const float u = F(V(1.0f) + a2);
            u2 = ClampOf(u == 0.0f ? 0.0f : Pow(0.0f > u ? Neg(u) : u, G(::game::exe::var::data::data_F873B8)), 1.0f, G(::game::exe::var::data::data_F873BC));
            f = 1.0f;
        } else {
            const float m = MaxOf(0.0f, F(V(a2) / F(V(p.cls508) * G(::game::exe::var::data::data_F873E0)) + 1.0f));
            u2 = f = F(V(m) * m);
        }
        if (f > 0.0f && 0.0f > acc) push = MinOf(F(((V(acc) * acc) * G(::game::exe::var::data::data_F873C0)) * f), 6.0f);
        const float om = F(V(1.0f) - ClampOf(F(V(p.a1) / 10.0f), 0.0f, 1.0f));
        const V omk = V(om) * kc;
        const float lf = F(V(u2) * omk), pf = F(omk * push);
        if (lf > 0.0f) {
            const float l = F((V(G(::game::exe::var::planes::weight)) * 9.81f) * lf);
            for (int i = 0; i < 3; ++i) AddTo(D(0x28 + 4 * i), F(V(p.a3[i]) * l));
        }
        if (pf > 0.0f) {
            const float l = F((V(G(::game::exe::var::planes::weight)) * 9.81f) * pf);
            for (int i = 0; i < 3; ++i) AddTo(D(0x10 + 4 * i), F(V(p.a3[i]) * l));
        }
        if (!(static_cast<double>(speed) > 0.01)) return;
        const float a2b = K(0x198) == 0.0f ? a2 : F(V(a2) + 0.5f);
        const float w = a2b > 0.0f ? MaxOf(2.0f, p.cls508) : p.cls508;
        float rc = ClampOf(F((V(w) + a2b) / w), 0.0f, 1.8f);
        if (!(rc > 0.0f)) return;
        speed = MaxOf(speed, G(::game::exe::var::data::data_F873DC));
        if (1.0f > rc) { const V n = V(1.0f) - rc; rc = F(V(1.0f) - n * n); }
        const float lift = F(((V(rc) * speed) * speed) * K(0x1A0));
        AddTo(D(0x34), F(V(dir[0]) * lift)); AddTo(D(0x38), F(V(0.0) * lift)); AddTo(D(0x3C), F(V(lift) * dir[2]));
        const float x = C(0x3C), top = G(::game::exe::var::data::data_F873C8);
        const int s = 0.0f > x ? 1 : x > 0.0f ? -1 : 0;
        AddTo(D(0x04), ClampOf(F((((V(rc) * s) * x) * x) * G(::game::exe::var::data::data_F873C4)), Neg(top), top));
    }
    static void Small(float& x, float eps) { if (fabsf(x) < eps) x = 0.0f; }
    static void Unit(float* v) { const float l = Sqrt(Len2S<PC>(v)), i = l > 0.0f ? F(V(1.0f) / l) : 0.0f; for (int k = 0; k < 3; ++k) v[k] = F(V(v[k]) * i); }
    void Integrate() {                            // 7D8470
        const float *m = p.m, *inv = &C(0xB0), dt = p.dt;
        float v[3];
        Rot<PC>(&D(0x28), inv, v); for (int i = 0; i < 3; ++i) AddTo(D(0x1C + 4 * i), v[i]);
        Rot<PC>(&D(0x10), inv, v); for (int i = 0; i < 3; ++i) AddTo(D(0x04 + 4 * i), v[i]);
        Rot<PC>(&D(0x34), inv, v); for (int i = 0; i < 3; ++i) AddTo(D(0x40 + 4 * i), v[i]);
        for (int i = 0; i < 3; ++i) { Small(D(0x1C + 4 * i), 0.001f); Small(D(0x04 + 4 * i), 0.001f); Small(D(0x40 + 4 * i), 0.001f); }
        float* vel = &D(0x64);
        for (int i = 0; i < 3; ++i) {
            D(0x70 + 4 * i) = vel[i];
            float x = F(V(D(0x1C + 4 * i)) * dt + vel[i]), r = F(V(D(0x04 + 4 * i)) * dt), fr = D(0x40 + 4 * i);
            if (!(0.0f < fr)) fr = Neg(fr);
            const float stop = F(V(fr) * dt);
            if (x < 0.0f) { x = F((V(0.0f <= r ? r : 0.0f) + x) + stop); if (0.0f < x) x = 0.0f; }
            else { x = F((V(0.0f < r ? 0.0f : r) + x) - stop); if (x < 0.0f) x = 0.0f; }
            vel[i] = x;
        }
        for (int i = 0; i < 3; ++i) { AddTo(vel[i], D(0x88 + 4 * i)); Small(vel[i], 0.01f); }
        if (0.0f < D(0xC8) && vel[2] < D(0xCC)) vel[2] = D(0xCC);
        const bool ground = Byte(p.dyn, 0xA4) || 0.0f < D(0x94);
        if (ground && static_cast<double>(Abs(vel[2])) < 1e-05) vel[1] = 0.0f;
        Rot<PC>(vel, m, &D(0xA8));
        if (0.0f < D(0xC0)) {                     // turn the velocity toward the wanted direction (+B4) over the align time
            const float s = Len2<PC>(vel), sp = static_cast<double>(s) <= 1e-10 ? 0.0f : Sqrt(s);
            float w[3];
            Rot<PC>(&D(0xB4), inv, w);
            Unit(w); Unit(vel);
            const float k = D(0xC0), k1 = F(V(1.0f) - k);
            for (int i = 0; i < 3; ++i) vel[i] = F(V(F(V(k1) * vel[i])) + F(V(k) * w[i]));
            Unit(vel);
            for (int i = 0; i < 3; ++i) { vel[i] = F(V(sp) * vel[i]); Small(vel[i], 0.01f); }
        }
        float* wv = &D(0x4C);
        Rot<PC>(vel, m, wv);
        if (Byte(p.dyn, 0xC4) && -0.001f <= wv[1]) {   // above 3 m/s lose 10 % of the speed on the up axis
            const float s = Len2<PC>(vel), sp = 1e-10 < static_cast<double>(s) ? Sqrt(s) : 0.0f;
            if (3.0f < sp) {
                vel[1] = F(V(vel[1]) - V(sp) * 0.1f);
                Unit(vel);
                for (int i = 0; i < 3; ++i) { vel[i] = F(V(sp) * vel[i]); Small(vel[i], 0.01f); }
                Rot<PC>(vel, m, wv);
            }
        }
        if (ground && 0.0f < Len2<PC>(wv)) {      // into the ground: remove it
            const float n = F((V(D(0x9C)) * wv[1] + V(wv[0]) * D(0x98)) + V(D(0xA0)) * wv[2]);
            if (n < 0.0f) for (int i = 0; i < 3; ++i) wv[i] = F(V(wv[i]) - F(V(D(0x98 + 4 * i)) * n));
            Rot<PC>(wv, inv, vel);
            SetByte(p.dyn, 0xA4, 0);
        }
        for (int i = 0; i < 3; ++i) D(0x7C + 4 * i) = F(V(F(V(vel[i]) - D(0x70 + 4 * i))) / dt);
        Rot<PC>(&D(0x7C), m, &D(0x58));
        if (0.0f < D(0xC0)) { const float t0 = F(V(D(0xC0)) - dt); D(0xC0) = 0.0f <= t0 ? t0 : 0.0f; }
    }
    void Finish() {                               // 7DC696, 7D9C80, 7D80C0
        SetByte(p.dyn, 0xC4, Is(U_904) ? p904 : 0);
        if (!Is(G_GATE)) D(0xC0) = 0.0f;
        Integrate();
        const float dt = p.dt;
        for (int i = 0; i < 3; ++i) {
            const uint32_t o = 4 * i;
            C(0x3C + o) = D(0x64 + o); C(0x18 + o) = D(0x4C + o); C(0x54 + o) = D(0x58 + o); C(0x60 + o) = D(0x7C + o);
        }
        if (dt >= 0.25f) for (int i = 0; i < 3; ++i) C(0x30 + 4 * i) = C(0x18 + 4 * i);
        else {                                    // velocity smoothed over 0.25 s
            const float w = F(V(0.25f) - dt);
            for (int i = 0; i < 3; ++i) {
                const float a = F(V(C(0x18 + 4 * i)) * dt), b = F(V(C(0x30 + 4 * i)) * w);
                C(0x30 + 4 * i) = F(V(F(V(b) + a)) * 4.0f);
            }
        }
        Rot<PC>(&C(0x3C), p.m, &C(0x18));
        Rot<PC>(&C(0x48), p.m, &C(0x24));
        SpeedTerms();
        const float now = C(0x44);
        if (dt == 0.0f) {
            C(0x78) = 0.0f; C(0x7C) = now;
            for (int i = 0; i < 3; ++i) C(0x54 + 4 * i) = C(0x60 + 4 * i) = G(::game::exe::var::nowhere + 4 * i);
        } else {
            const float old = C(0x7C);
            C(0x7C) = now;
            C(0x78) = F((V(now) - old) / dt);
        }
    }
    uint8_t p904 = 1;                             // the exe copies the byte of plane +904
    void Run() {
        p904 = static_cast<uint8_t>(p.flags >> 24);
        Timers(); BodyFrame(); ControlRates(); BeginStep();
        const uint32_t mode = Mode();
        if (mode == 1) {
            if (p.a1 == 0.0f) { Finish(); return; }
            D(0x98) = 0.0f; D(0x9C) = 1.0f; D(0xA0) = 0.0f;
            D(0x94) = F(-(V(p.ubfc) - K(0x1FC)));
        }
        Thrust(); LiftAndGravity(); Drag(); Damping();
        if (mode == 0) Ceiling(); else if (mode == 1) GroundRoll(); else Assist();
        Finish();
    }
};
inline void Compute(Rec& r, const Tuning& t) {
    if (r.flags & F_PC24) Law<24>{r, t}.Run(); else Law<53>{r, t}.Run();
}
}  // namespace plk
