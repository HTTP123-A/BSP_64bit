// ship_kernel.h - one fixed step of the motion of a ship, boat or submarine as pure C++ (stage 11 lane C, 14/12/2026). CHUA THU in game. x86 and x64.
// In the order of the exe (UnitInstance_UpdateShipMotion 0x825F20, between its two blocks of bookkeeping):
//   turning heel 0x937440 (ships) | water forces, buoyancy, planing, flooding 0x9329C0 + 0x74F930 + 0x74F2E0, with our exe patches HEEL 0xCE1220 and
//   WAVEROLL 0xCE19C0 or HEEL2 (ship_heel.cpp) | dive law 0x936DC0 (submarines, shared\sub_core.cpp) | speed 0x92D300 + 0x825EC0 (engine: class
//   acceleration +504 / braking +508) | steering 0x92E8C0 + 0x42AC60 + 0x811890 (patch RUDDER) + 0x82ECB0 + 0x82E890 + 0x825DE0 + 0x42CF10
// No pointer, no exe call: the answers of the game's objects (water heights, power-ups, health) are fields of Rec, filled by dll\features\ship_law.h.
// Reference = the exe's machine code (tests\world\ship_law32.cpp compares every byte). x87 at 24 and at 53 bits: plk::X<PC>, see plane_kernel.h.
// The two patches are SSE in the exe (plain float here), only the wave clock is x87.
#pragma once
#include "plane_kernel.h"
#include "../../modules/physics/include/bsp_ship.h"   // BspsPatch, HEEL2
#include "../../shared/sub_core.h"

namespace shk {

constexpr uint32_t kElem = BSPS_MAX_ELEM, kLeak = BSPS_MAX_LEAK, kElemF = 8, kLeakF = 5;
enum Flag : uint32_t {
    F_PC24 = 1,
    K_SHIP = 2, K_DIVE = 4,              // the controller's force function: 0x937440 | 0x936DC0 | neither: 0x9329C0 alone (0x937630)
    U_DISABLED = 8,                      // ctrl +14
    U_DEAD = 16,                         // unit +5D
    U_SUB = 32, U_BOAT = 64,             // IsKindOf 8 (submarine), 0Eh (torpedo boat)
    U_HUMAN = 128,                       // unit +61 == 0: rudder from the drawn rudder (patch RUDDER)
    S_MOVE = 256, S_STEER = 512,         // the tick goes on to 0x92D300 / to 0x92E8C0
    H_HEEL2 = 1024, H_SUBFADE = 2048,    // [heel] model=1, sub_waveroll=1
    D_NEEDAIR = 4096, D_NEEDAIRFN = 8192, D_SEABED = 16384, L_FLAG = 32768, E_RAIN = 65536,
    Y_MODS = 1u << 17,                   // power-ups exist: yaw rate * factor
    D_1278 = 1u << 18, D_126C = 1u << 19,
};
struct State {                           // in and out
    float v[3], w[3];                    // body: linear, angular velocity
    float force[3], torque[3];           // body: forces of this step so far
    float f0[3], t0[3];                  // ctrl +378, +384
    float scratch[6];                    // ctrl +68..+7C
    float rudder, pitch;                 // ctrl +80, +398
    float leakTotal, leakRate;           // flooding +28, +2C
    float sink, sink1274, ring[2];       // unit +1270, +1274, order ring +844, +848
    uint32_t bits;                       // D_1278 D_126C L_FLAG
    BspsHeelState heel;
};
struct Rec {                             // every field 4 bytes
    State s;
    uint32_t key, bodyKey, flags, n, leaks, at;   // key = unit, bodyKey = its physics body (VelIn::key); at = first float in the pool: n x kElemF, then leaks x kLeakF
    float dt, target, toTurn;            // speed wanted, rudder wanted (unit +984)
    float body[12];                      // B+8: rows r0 r1 r2, position
    float pose[9];                       // unit +CC, +DC, +EC: rows
    float mass, length, width, c4f8, c500, accel, retard;
    float speedRef, yawFactor, u9dc, u1088, u1030, u1038, health, leakCeiling, leakCapacity;
    float waveHeight, choppy; uint32_t clock[2], phase;
    float bands[4], hullY, seabed, c510, c514, upSpeed, downSpeed, stopTime, diveAccel, plane1240, plane1244; int32_t band;
    float invInertia[3]; uint32_t unitType, step;   // HEEL2
};
static_assert(sizeof(State) == 4 * 33 + sizeof(BspsHeelState) && sizeof(Rec) == sizeof(State) + 4 * 71, "ship record: no padding");
// element: coeff, waterline, deck, keel, position x y z, water height there. leak: rate, water, position x y z
struct Tuning {                          // the same for every ship of a batch
    float g[0xDC];                       // ShipGlobals +220..+58F
    BspsPatch patch;                     // constants of HEEL / WAVEROLL (its clock, waves, phase are in Rec)
    float lagK;                          // [0x122F000]
    BspsHeelParams heel;
    float G(uint32_t off) const { return g[(off - 0x220) >> 2]; }
};

#if defined(_M_IX86)
inline float SinD(double a) { float r; __asm { fld a
                                               fsin
                                               fstp r } return r; }
#else
#ifndef BSP_X87T_ABI   // the bytes read their arguments from rcx, rdx, r8, r9 (Windows x64); g++ (the Linux host) calls them the same way
#if defined(__GNUC__)
#define BSP_X87T_ABI __attribute__((ms_abi))
#else
#define BSP_X87T_ABI
#endif
#endif
//                                                        fld qword [rcx]  fsin  fstp dword [rdx]  ret
__declspec(allocate(".x87t")) __declspec(selectany) extern const uint8_t kSinD[] = {0xDD, 0x01, 0xD9, 0xFE, 0xD9, 0x1A, 0xC3, 0xCC};
inline float SinD(double a) { float r; reinterpret_cast<void (BSP_X87T_ABI *)(const double*, float*)>(reinterpret_cast<uintptr_t>(kSinD))(&a, &r); return r; }
#endif
inline float AbsBits(float x) { uint32_t u; memcpy(&u, &x, 4); u &= 0x7FFFFFFFu; memcpy(&x, &u, 4); return x; }

// 0x74F930, the part the gather needs too: rates and water of one step; returns the total. leak = leaks x kLeakF
template <int PC> inline float LeakTotal(float* leak, uint32_t n, float ceiling, float dt, float& rate) {
    using V = plk::X<PC>;
    rate = 0.0f;
    for (uint32_t i = 0; i < n; ++i) {
        float* l = leak + kLeakF * i;
        if (0.001f > l[0]) l[0] = 0.0f;
        const float capped = l[0] > ceiling ? ceiling : l[0];
        rate = plk::F(V(l[0]) + rate);
        l[1] = plk::F(V(plk::F(V(capped) * dt)) + l[1]);
    }
    float total = 0.0f;
    for (uint32_t i = 0; i < n; ++i) total = plk::F(V(leak[kLeakF * i + 1]) + total);
    return total;
}
// 0x4142E0 with the body's matrix (rows of 3)
template <int PC> inline void Point(const float* m, float x, float y, float z, float* o) {
    using V = plk::X<PC>;
    for (int k = 0; k < 3; ++k) o[k] = plk::F(((V(m[k]) * x + V(m[3 + k]) * y) + V(m[6 + k]) * z) + m[9 + k]);
}

template <int PC> struct Step {
    using V = plk::X<PC>;
    Rec& r; const Tuning& t; float* elem; float* leak;
    static float F(V a) { return plk::F(a); }
    static float Dot(const float* a, const float* b) { return F((V(a[1]) * b[1] + V(a[0]) * b[0]) + V(a[2]) * b[2]); }
    static void Mul(const float* a, float s, float* o) { for (int k = 0; k < 3; ++k) o[k] = F(V(a[k]) * s); }
    static void Cross(const float* a, const float* b, float* o) {   // 0x4F9B30
        const float x = F(V(a[1]) * b[2] - V(b[1]) * a[2]), y = F(V(b[0]) * a[2] - V(a[0]) * b[2]), z = F(V(a[0]) * b[1] - V(b[0]) * a[1]);
        o[0] = x; o[1] = y; o[2] = z;
    }
    static float Towards(float cur, float want, float step) {       // 0x42AC60
        if (step > AbsBits(F(V(cur) - want))) return want;
        return want > cur ? F(V(cur) + step) : F(V(cur) - step);
    }
    void AddTo(float* acc, const float* a) { for (int k = 0; k < 3; ++k) acc[k] = acc[k] + a[k]; }

    void TurnHeel() {                                               // 0x937440
        if (r.flags & U_DEAD) return;
        const float fwd = Dot(r.s.v, r.body + 6), ratio = F(V(fwd) / r.speedRef);
        const float k = F((V(1) - plk::Abs(r.pose[1])) * plk::Abs(ratio) * r.toTurn * t.G(0x588));
        float a[3], b[3];
        Mul(r.pose + 6, k, a);
        Mul(a, F(V(r.mass) * r.mass), b);
        for (int i = 0; i < 3; ++i) a[i] = F(V(b[i]) / 10000.0);
        AddTo(r.s.torque, a);
    }

    void Water() {                                                  // 0x9329C0
        State& s = r.s;
        if (r.flags & U_DISABLED) {
            for (int k = 0; k < 3; ++k) s.v[k] = s.w[k] = s.f0[k] = s.t0[k] = 0.0f;
            return;
        }
        const int mat = r.flags & U_SUB ? 2 : 100.0 > static_cast<double>(r.mass) ? 1 : 0;
        const float* c = &t.g[(0x4E0 - 0x220 + 0x38 * mat) >> 2];
        const float expo = mat == 1 ? 2.0f : c[11];
        float tot = F(V(r.mass) + s.leakTotal);
        if (1.0f > tot) tot = 1.0f;
        const float water = s.leakTotal, mix = r.flags & U_SUB ? 0.0f : 0.5f;
        const float *r0 = r.body, *r1 = r.body + 3, *r2 = r.body + 6, *pos = r.body + 9;
        const V count(static_cast<double>(r.n));
        float carried = 0.0f, sumAbove = 0.0f, sumSpan = 0.0f;
        float vIn[3], wIn[3]; memcpy(vIn, s.v, 12); memcpy(wIn, s.w, 12);
        for (uint32_t i = 0; i < r.n; ++i) {
            const float* e = elem + kElemF * i;
            float wp[3], arm[3], vr[3], ef[3] = {}, tmp[3];
            Point<PC>(r.body, e[4], e[5], e[6], wp);
            Point<PC>(r.body, e[4], 0.0f, e[6], arm);
            for (int k = 0; k < 3; ++k) arm[k] = F(V(arm[k]) - pos[k]);
            const float above = F(V(wp[1]) - e[7]);
            Cross(wIn, arm, vr);
            for (int k = 0; k < 3; ++k) vr[k] = F(V(vr[k]) + vIn[k]);
            const float span = F(V(e[2]) - e[3]);
            sumAbove = sumAbove + above; sumSpan = sumSpan + span;   // HEEL2 only
            float out = above > span ? span : above;
            if (0.0f > out) out = 0.0f;
            const float depth = F(V(span) - out), full = F(V(e[1]) - e[3]);
            const float buoy = F(V(e[0]) * F(V(depth) * (V(depth) / full * mix + (V(1) - mix))));
            const float sq = F((V(vr[1]) * vr[1] + V(vr[0]) * vr[0]) + V(vr[2]) * vr[2]), speed = plk::Sqrt(sq);
            if (depth > 0.0f && !(sq == 0.0f)) {
                const float part = F(V(depth) / span);
                if (expo == 1.0f) carried = part; else if (expo == 2.0f) carried = F(V(part) * part); else if (expo == 0.5f) carried = plk::Sqrt(part);
                const float ds = F(V(r.mass) / count * carried * 10.0);
                float dir[3], up[3], fw[3], lt[3];
                const float l2 = F((V(vr[1]) * vr[1] + V(vr[0]) * vr[0]) + V(vr[2]) * vr[2]);
                const float len = static_cast<double>(l2) > 1.0842021724855044e-10 ? plk::Sqrt(l2) : static_cast<float>(1.0e-5);
                for (int k = 0; k < 3; ++k) dir[k] = F(V(vr[k]) / len);
                Mul(r1, Dot(r1, dir), up); Mul(r2, Dot(r2, dir), fw); Mul(r0, Dot(r0, dir), lt);
                Mul(lt, F(V(sq) * c[5] + V(speed) * c[4]), lt); Mul(lt, ds, lt);
                for (int k = 0; k < 3; ++k) ef[k] = 0.0f - lt[k];
                Mul(fw, F(V(speed) * c[6] * ds), fw);
                for (int k = 0; k < 3; ++k) ef[k] = F(V(ef[k]) - fw[k]);
                const int up0 = 0.0f > dir[1] ? 0 : 2;
                Mul(up, F(V(sq) * c[up0 + 1] + V(speed) * c[up0]), up); Mul(up, ds, up);
                for (int k = 0; k < 3; ++k) ef[k] = F(V(ef[k]) - up[k]);
            }
            // no element may turn its own movement round within this step
            const float dtm = F(V(r.dt) / tot);
            float dv[3]; Mul(ef, dtm, dv);
            float af = Dot(r2, dv), al = Dot(r0, dv), au = Dot(r1, dv);
            const float vf = Dot(r2, vr), vl = Dot(r0, vr), vu = Dot(r1, vr);
            const float lim = F(V(-1.0) / count);
            if (static_cast<double>(lim) > (V(af) / vf).v) af = F(V(lim) * vf);
            if (static_cast<double>(lim) > (V(al) / vl).v) al = F(V(lim) * vl);
            if (static_cast<double>(lim) > (V(au) / vu).v) au = F(V(lim) * vu);
            float up[3], lt[3], fw[3], fe[3];
            Mul(r1, F(V(au) / dtm), up); Mul(r0, F(V(al) / dtm), lt); Mul(r2, F(V(af) / dtm), fw);
            for (int k = 0; k < 3; ++k) fe[k] = F(V(F(V(F(V(fw[k]) + lt[k])) + up[k])) + (k == 1 ? buoy : 0.0f));
            const float ahead = Dot(r2, vIn);
            if (!(r.flags & U_DEAD) && i == r.n - 1 && mat == 1 && ahead > 0.0f) {   // boats plane
                float lift[3], half[3];
                Mul(r1, F(V(F(V(r.width) * r.length * depth / span)) * ahead), lift);
                Mul(r2, F(V(r.length) * 0.5), half);
                Cross(lift, half, tmp);
                for (int k = 0; k < 3; ++k) s.t0[k] = F(V(s.t0[k]) - tmp[k]);
            }
            AddTo(s.f0, fe);
            Cross(arm, fe, tmp);
            AddTo(s.t0, tmp);
        }
        // flooding
        float total = LeakTotal<PC>(leak, r.leaks, r.leakCeiling, r.dt, s.leakRate);
        if (total > 0.0f && !(r.flags & U_DEAD)) {
            const float q = F((V(1) - r.health) * t.G(0x404) * r.leakCapacity / total);
            if (1.0f > q) {
                for (uint32_t i = 0; i < r.leaks; ++i) { float* l = leak + kLeakF * i; l[1] = F(V(l[1]) * q); l[0] = 0.0f; }
                total = F(V(q) * total);
            }
        }
        s.leakTotal = total;
        s.bits = total > 0.01f ? s.bits | L_FLAG : s.bits & ~static_cast<uint32_t>(L_FLAG);
        float h[3] = {};
        for (uint32_t i = 0; i < r.leaks; ++i) {                    // 0x74F2E0
            const float* l = leak + kLeakF * i;
            const float* m = r.pose;
            const float x = F((V(m[3]) * l[3] + V(m[0]) * l[2]) + V(m[6]) * l[4]), z = F((V(m[2]) * l[2] + V(m[5]) * l[3]) + V(m[8]) * l[4]);
            const float a = F(V(l[1]) * z * 10.0), b = F(V(l[1]) * x * 10.0);
            h[2] = F(V(h[2]) - b); h[0] = F(V(h[0]) + a);
        }
        float* q = s.scratch;
        q[0] = q[2] = 0.0f; q[1] = 0.0f - F(V(water) * 10.0);
        for (int k = 0; k < 3; ++k) q[3 + k] = h[k] + 0.0f;
        AddTo(s.f0, q);
        Roll(sumAbove, sumSpan, vIn, wIn);
        AddTo(s.t0, q + 3);
        if (r.flags & H_HEEL2) Heel2(vIn, wIn);
        AddTo(s.force, s.f0); AddTo(s.torque, s.t0);
        for (int k = 0; k < 3; ++k) s.f0[k] = s.t0[k] = 0.0f;
    }

    void Roll(float sumAbove, float sumSpan, const float* v, const float* w) {   // patches 0xCE1220, 0xCE19C0; SSE except the clock
        const BspsPatch& P = t.patch; float* T = r.s.t0;
        const float *r0 = r.body, *r1 = r.body + 3, *r2 = r.body + 6;
        if (P.heel && !(r.flags & H_HEEL2)) {
            float c = ((w[0] * r1[0] + w[1] * r1[1]) + w[2] * r1[2]) * ((v[0] * r2[0] + v[1] * r2[1]) + v[2] * r2[2]);
            c = c < P.heel_amax ? c : P.heel_amax; c = c > P.heel_amin ? c : P.heel_amin;
            const float k = r0[1] * P.heel_lim;
            float f = c >= 0.0f ? P.heel_one - k : P.heel_one + k;
            f = f < P.heel_one ? f : P.heel_one; f = f > 0.0f ? f : 0.0f;
            c = c * f * P.heel_k * r.mass;
            for (int i = 0; i < 3; ++i) T[i] = r2[i] * c + T[i];
        }
        if (!P.heel || !P.waveroll) return;
        float amp = r.waveHeight * P.wr_kh * static_cast<float>(sqrt(static_cast<double>(r.choppy * P.wr_kc)));
        if (r.flags & E_RAIN) amp = amp * P.wr_rain;
        amp = amp - P.wr_base;
        amp = amp > P.wr_min ? amp : P.wr_min; amp = amp < P.wr_max ? amp : P.wr_max;
        if ((r.flags & H_SUBFADE) && (r.flags & U_SUB)) amp = amp * (1.0f - bsps_sub_fraction(sumAbove / static_cast<float>(r.n), sumSpan / static_cast<float>(r.n)));
        if (!(amp > P.wr_min)) return;
        amp = amp * r.mass;
        int64_t clock; memcpy(&clock, r.clock, 8);
        const V at(static_cast<double>(clock)), ph(static_cast<double>(r.phase));
        const float a = amp * P.wr_roll * SinD((at * P.wr_k1 + ph * P.wr_p1).v), b = amp * P.wr_pitch * SinD((at * P.wr_k2 + ph * P.wr_p2).v);
        for (int i = 0; i < 3; ++i) T[i] = r2[i] * a + T[i];
        for (int i = 0; i < 3; ++i) T[i] = r0[i] * b + T[i];
    }
    void Heel2(const float* v, const float* w) {                    // our own law: plain float at any x87 precision
        BspsHydroIn in; BspsHeelIn h; BspsHeelOut o; float wh[kElem];
        in.dt = r.dt; in.disabled = 0; in.is_sub = r.flags & U_SUB ? 1 : 0; in.mass = r.mass; in.length = r.length; in.width = r.width; in.n_elem = r.n;
        memcpy(in.body, r.body, 48); memcpy(in.v, v, 12); memcpy(in.w, w, 12);
        for (uint32_t i = 0; i < r.n; ++i) { const float* e = elem + kElemF * i; BspsElement& d = in.elem[i]; d.coeff = e[0]; d.waterline = e[1]; d.deck = e[2]; d.keel = e[3]; memcpy(d.pos, e + 4, 12); wh[i] = e[7]; }
        h.rudder = r.s.rudder; memcpy(h.inv_inertia, r.invInertia, 12); h.unit_type = r.unitType; h.step = r.step;
        if (bsps_heel(&in, &h, &t.heel, wh, nullptr, nullptr, &r.s.heel, &o) == 0) AddTo(r.s.t0, o.torque);
    }

    void Dive(const float* v, const float* w) {                     // 0x936DC0 behind its call of the water forces; v, w as before them
        State& s = r.s;
        SubDiveIo d{};
        memcpy(d.lin, v, 12); memcpy(d.ang, w, 12); memcpy(d.m, r.body, 36); memcpy(d.lin2, s.v, 12); memcpy(d.m2, r.body + 6, 12);
        d.speedRef = r.speedRef; memcpy(d.bands, r.bands, 16); d.hullY = r.hullY; d.seabed = r.seabed; d.cls510 = r.c510; d.cls514 = r.c514;
        d.upSpeed = r.upSpeed; d.downSpeed = r.downSpeed; d.stopTime = r.stopTime; d.accel = r.diveAccel; d.plane1240 = r.plane1240; d.plane1244 = r.plane1244;
        d.sink = s.sink; d.sink1274 = s.sink1274; d.pitch = s.pitch; d.band = r.band;
        d.needAir = r.flags & D_NEEDAIR ? 1 : 0; d.needAirFn = r.flags & D_NEEDAIRFN ? 1 : 0; d.dead = r.flags & U_DEAD ? 1 : 0; d.seabedOn = r.flags & D_SEABED ? 1 : 0;
        d.flag1278 = s.bits & D_1278 ? 1 : 0; d.flag126C = s.bits & D_126C ? 1 : 0;
        if constexpr (PC == 24) sub_dive(&d, r.dt); else sub_dive_pc53(&d, r.dt);
        memcpy(s.v, d.lin, 12); memcpy(s.w, d.ang, 12); s.sink = d.sink; s.sink1274 = d.sink1274; s.pitch = d.pitch; s.ring[0] = d.ring844; s.ring[1] = d.ring848;
        s.bits = (s.bits & ~static_cast<uint32_t>(D_1278 | D_126C)) | (d.flag1278 ? D_1278 : 0u) | (d.flag126C ? D_126C : 0u);
    }

    void Speed() {                                                  // 0x92D300
        const float ax = r.body[6], ay = r.body[7], az = r.body[8]; float* v = r.s.v;
        const float len = plk::Sqrt(F((V(ax) * ax + 0.0) + V(az) * az));
        const float d[3] = {F(V(ax) / len), F(V(0) / len), F(V(az) / len)};
        const float is = Dot(v, d), want = F((V(1) - plk::Abs(ay)) * r.target);
        float side[3]; Mul(d, is, side);
        for (int k = 0; k < 3; ++k) side[k] = F(V(v[k]) - side[k]);
        float rate = r.retard;                                      // 0x825EC0
        if (r.u1038 > 0.0f) rate = F(((V(t.G(0x228)) - 1.0) * r.u1038 + 1.0) * r.retard);
        if (is > want) { if (3.0f > plk::Abs(is)) rate = F(V(r.accel) + r.accel); else if (!(is > 0.0f)) rate = r.accel; }
        else if (!(0.0f > is)) rate = r.accel;
        const float now = Towards(is, want, F(V(rate) * r.dt));
        for (int k = 0; k < 3; ++k) v[k] = F(V(F(V(d[k]) * now)) + side[k]);
    }

    float YawRate(float rudder) {                                   // 0x811890
        if (r.flags & U_HUMAN && !memcmp(&rudder, &r.toTurn, 4)) rudder = F(V(r.u1088) * t.lagK);
        const float axis = F(V(Dot(r.s.v, r.body + 6)) / r.c500), x = AbsBits(axis);   // 0x92D730, 0x82ECB0
        const float den = t.G(0x44C) >= x ? plk::Interp<PC>(t.G(0x444), t.G(0x440), t.G(0x44C), t.G(0x448), x) : plk::Interp<PC>(t.G(0x44C), t.G(0x448), t.G(0x43C), t.G(0x438), x);
        const float yaw = F(V(F(V(r.c4f8) / den)) * axis * rudder * r.u9dc);
        return r.flags & Y_MODS ? F(V(yaw) * r.yawFactor) : yaw;
    }
    float TurnAssist(float rate) {                                  // 0x825DE0
        if (0.0f >= r.u1030) return rate;
        const float a = AbsBits(rate), g = t.G(0x220);
        if (a >= g) return rate;
        const float m = F((V(g) - a) * t.G(0x224)), b = F(V(m > a ? a : m) * r.u1030);
        return rate >= 0.0f ? F(V(b) + rate) : F(V(rate) - b);
    }
    static float Asin(float x) {                                    // 0x42CF10
        if (x > 1.0f) return 1.5707963705062866f;
        if (-1.0f > x) return -1.5707963705062866f;
        const float q = F(V(x) / (V(plk::Sqrt(F(V(1) - F(V(x) * x)))) + 1.0)), a = static_cast<float>(atan(static_cast<double>(q)));
        return a + a;
    }
    void Steer() {                                                  // 0x92E8C0
        State& s = r.s;
        const float *r0 = r.body, *r1 = r.body + 3, *r2 = r.body + 6;
        s.rudder = Towards(s.rudder, r.toTurn, F(V(r.dt) * 0.5));
        const float want = TurnAssist(-YawRate(s.rudder));
        float turn = Dot(r1, s.w); const float roll = Dot(r2, s.w); float nod = Dot(r0, s.w);
        if (r.flags & U_BOAT) {                                     // boats: not more than 15 degrees nose up or down
            const float a = Asin(r2[1]);
            if (plk::Abs(a) > 0.2617993950843811f) {
                const double sign = 0.0f > a ? -1.0 : a > 0.0f ? 1.0 : 0.0;
                const float e = F(V(sign) * 0.2617993950843811 - a);
                nod = F(V(nod) - V(e) * (V(r.dt) * 10.0));
            }
        }
        turn = Towards(turn, want, r.dt + r.dt);
        for (int k = 0; k < 3; ++k) s.w[k] = F(V(F(V(F(V(r1[k]) * turn)) + F(V(r2[k]) * roll))) + F(V(r0[k]) * nod));
    }

    void Run() {
        float v[3], w[3]; memcpy(v, r.s.v, 12); memcpy(w, r.s.w, 12);
        if (r.flags & K_SHIP) TurnHeel();
        Water();
        if (r.flags & K_DIVE) Dive(v, w);
        if (r.flags & S_MOVE) { Speed(); if (r.flags & S_STEER) Steer(); }
    }
};
// pool = the floats r.at counts from; leak rates and water are updated in it
inline void Compute(Rec& r, const Tuning& t, float* pool) {
    float* e = pool + r.at; float* l = e + kElemF * r.n;
    if (r.flags & F_PC24) Step<24>{r, t, e, l}.Run(); else Step<53>{r, t, e, l}.Run();
}
inline uint32_t PoolNeed(const Rec& r) { return kElemF * r.n + kLeakF * r.leaks; }

}  // namespace shk
