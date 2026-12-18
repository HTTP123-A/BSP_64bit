// last3_flight.h - [last3] 7DB680 PlaneFlight_CoreLaw as plain C++ (claude2 last3_1312, 13/12/2026). CHUA THU trong game.
// thiscall(ctl, float dt, float a1, float a2, const float* a3), ret 10h, void. Called from 7DC86E, 7DCD64, 7DD48E (the arrestor module hooks
// those call sites and then calls 0x7DB680, which reaches this body).
//
// Objects (pointer fields of the flight controller `ctl`):
//   ctl+08 unit (the plane)   ctl+0C cls (plane class / flight spec)   ctl+10 dyn (PlaneDynamics, 0xD0 bytes)
//   ctl+04 / +05 bytes for the thrust law (set by the callers), ctl+18 world velocity, ctl+30 smoothed velocity, ctl+3C body velocity,
//   ctl+54 world accel, ctl+60 body accel, ctl+90 lift ramp, ctl+94 extra-gravity flag, ctl+98 drag scale, ctl+9C lift scale,
//   ctl+AC wheel-steer accumulator, ctl+B0 inverse matrix, ctl+FC mode (0 airborne, 1 on the ground, other: a2/a3 driven).
// Steps (exe blocks): Begin 7DB680, GroundPose 7DB6FD, Thrust 7DB744, LiftRamp 7DB80D, Lift 7DB875, Gravity 7DB990, Drag 7DBA32
// (+ ExtraGravityBrake 7DBC77), Damping 7DBD37, then by mode: Ceiling 7DBE1C | GroundRoll 7DBEB3 | Assist 7DC205, then Post 7DC696.
// Arithmetic: the exe runs x87 chains; here each chain is computed in double and rounded to float exactly where the exe stores a dword
// (fstp dword / a float argument). At x87 53 bit this is the exe's own result; at 24 bit (main thread) the exe rounds every op to 24 bit,
// the result differs in the last bits only (no branch here compares an unrounded chain except where noted).
// Children: every exe function is called through its address, same order and arguments as the exe; the one exception is the CRT
// sqrt helper BF7030 (_CIsqrt, argument in st0, not callable as a C function): std::sqrt, correctly rounded like fsqrt.
#pragma once
#include <cmath>
#include <cstring>
#include <limits>

#ifdef L3_FLIGHT_COVER   // offline test only: branch counters (setup_flight.inc defines the array)
extern "C" long l3_flight_cov[64];
#define L3F_COV(n) (++l3_flight_cov[n])
#else
#define L3F_COV(n) ((void)0)
#endif

namespace l3flight {
using l3::u8; using l3::u32; using l3::M; using l3::A;

constexpr double kG = (double)9.81f;   // 0xCF9058 (double of 9.81f)
// float constants of .rdata whose decimal spelling is not obvious: exact bits (memcpy, the DLL may build as C++17)
inline float Bits(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
static const float kPi3 = Bits(0x3F860A92u);       // 0xD05AAC pi/3
static const float kTaxiFast = Bits(0x40DE38E4u);  // 0xD0686C / 0xD06878 (double) 6.944444 (25 km/h)
static const float kTaxiSlow = Bits(::game::exe::floatBits(1.388889f));  // 0xCF8AAC 1.388889 (5 km/h)
static const float kTaxiBack = Bits(::game::exe::floatBits(-5.555556f));  // 0xD06870 -5.555556

// exe globals (tuning values, .data)
inline float G(u32 va) { return M<float>(va); }
enum : u32 {
    gLevelFlight = ::game::exe::var::planes::liftSpeed, gAccelMul = ::game::exe::var::planes::weight, gLostDragTime = ::game::exe::var::data::data_F87344, gExtraGravMul = ::game::exe::var::data::data_F87348,
    gCeiling = ::game::exe::var::data::data_F872F0, gCeilingCoef = ::game::exe::var::data::data_F872F4, gSteerLo = ::game::exe::var::data::data_F8737C, gSteerHi = ::game::exe::var::data::data_F87380,
    gStallY0 = ::game::exe::var::data::data_F87370, gStallX0 = ::game::exe::var::data::data_F87374, gStallX1 = ::game::exe::var::data::data_F87378,
    gLiftPow = ::game::exe::var::data::data_F873B8, gLiftPowMax = ::game::exe::var::data::data_F873BC, gPushMul = ::game::exe::var::data::data_F873C0, gYawMul = ::game::exe::var::data::data_F873C4, gYawMax = ::game::exe::var::data::data_F873C8,
    gMinRollSpeed = ::game::exe::var::data::data_F873DC, gDiveDiv = ::game::exe::var::data::data_F873E0,
    gModsOn = ::game::exe::var::modifiersOn, gMods = ::game::exe::var::modifiers,
};

// exe children
inline float Interp(float x0, float y0, float x1, float y1, float x) { return l3::ExeStd<float>(::game::exe::fn::math::rampThroughTwo, x0, y0, x1, y1, x); }   // InterpolateClamped
inline float MinRef(u32 a, u32 b) { return l3::ExeFast<float>(::game::exe::fn::other::BSP_Math_MinFloatByRef, a, b); }              // b > a ? a : b
inline float MaxRef(u32 a, u32 b) { return l3::ExeFast<float>(::game::exe::fn::other::BSP_Math_MaxFloatByRef, a, b); }              // a > b ? a : b
inline float ClampRef(u32 v, u32 lo, u32 hi) { return l3::ExeFast<float>(::game::exe::fn::other::BSP_Math_ClampFloatByRef, v, lo, hi); }
inline void ClampInPlace(u32 v, u32 lo, u32 hi) { l3::ExeFast<void>(::game::exe::fn::other::BSP_Math_ClampInPlace, v, lo, hi); }
inline float ForwardSpeed(u32 ctl) { return l3::ExeThis<float>(::game::exe::fn::planes::forwardSpeed, ctl); }
inline void RefreshWorld(u32 unit) { l3::ExeThis<void>(::game::exe::fn::entity::refreshWorld, unit); }

// x87 power as the exe writes it: fyl2x, frndint, f2xm1, fscale (an infinite or invalid exponent product gives NaN, as inf - inf)
inline float X87Pow(float base, float e) {
    const double y = (double)e * std::log2((double)base);
    if (!std::isfinite(y)) return std::numeric_limits<float>::quiet_NaN();
    return (float)std::exp2(y);
}

// what the steps share (the exe's stack locals)
struct Law {
    u32 ctl, unit, cls, dyn;
    float dt, a1, a2;
    u32 a3;
    u8 flag904;        // unit+904, copied to dyn+C4 at the end
    float throttle;    // unit+BBC
    float q0;          // forward speed / stall speed (cls+184)
    float speed;       // |ctl+18| (0 when tiny)
    float dir[3];      // ctl+18 copy, normalised when speed > 0.001
};

// 7DB680: tick timers, body frame, control rates, begin the dynamics step
inline void Begin(Law& L) {
    l3::ExeThis<void>(::game::exe::fn::render::BSP_PlaneFlight_TickContactTimers, L.ctl, L.dt);                         // TickContactTimers
    l3::ExeThis<void>(::game::exe::fn::planes::refreshLocal, L.ctl);                               // RefreshBodyFrame
    l3::ExeThis<void>(::game::exe::fn::render::BSP_PlaneFlight_ControlRateLaw, L.ctl, L.dt);                         // ControlRateLaw
    l3::ExeThis<void>(::game::exe::fn::planes::beginStep, M<u32>(L.ctl + 0x10), L.ctl + 0x18, L.ctl + 0x3C);   // BeginStep(dyn, velocity, body velocity)
    L.unit = M<u32>(L.ctl + 8);
    L.flag904 = M<u8>(L.unit + 0x904);
}

// 7DB702 (mode 1): ground pose height / normal
inline void GroundPose(Law& L) {
    const float h = (float)-((double)M<float>(L.unit + 0xBFC) - M<float>(M<u32>(L.ctl + 0xC) + 0x1FC));
    const u32 dyn = M<u32>(L.ctl + 0x10);
    M<float>(dyn + 0x98) = 0.0f;
    M<float>(dyn + 0x9C) = 1.0f;
    M<float>(dyn + 0xA0) = 0.0f;
    M<float>(dyn + 0x94) = h;
}

// 7DB744: speed ratio; engine thrust (with the game modifiers) added to dyn+24
inline void Thrust(Law& L) {
    L.throttle = M<float>(L.unit + 0xBBC);
    L.cls = M<u32>(L.ctl + 0xC);
    const float fwd = ForwardSpeed(L.ctl);
    L.q0 = (float)((double)fwd / M<float>(L.cls + 0x184));
    if (!(L.throttle > 0.01f)) return;
    L3F_COV(1);
    const float c64 = M<float>(L.unit + 0xC64);
    float t = l3::ExeFast<float>(::game::exe::fn::render::BSP_PlaneFlight_ThrustAccel, L.cls, (u32)M<u8>(L.ctl + 4), c64, L.throttle, (u32)M<u8>(L.ctl + 5));   // ThrustAccel
    t = (float)((double)M<float>(L.unit + 0xCC8) * t);
    float mod = 1.0f;
    if (M<u8>(gModsOn) && M<u32>(M<u32>(gMods) + 0xD0)) { L3F_COV(2); mod = l3::ExeThis<float>(::game::exe::fn::sea::modifierProduct, M<u32>(gMods), 6u, L.unit); }
    const float add = (float)((double)mod * t);
    const u32 dyn = M<u32>(L.ctl + 0x10);
    M<float>(dyn + 0x24) = (float)((double)add + M<float>(dyn + 0x24));
}

// 7DB80D: lift ramp ctl+90 (reset to 3 on an owned ground site, else grows with dt up to 6)
inline void LiftRamp(Law& L) {
    if (L.unit && (l3::ExeThis<u32>(::game::exe::fn::planes::BSP_Plane_IsGroundedOnOwnedSite, L.unit) & 0xFF)) { L3F_COV(3); M<float>(L.ctl + 0x90) = 3.0f; return; }
    const float r = M<float>(L.ctl + 0x90);
    if (3.0f > r) { L3F_COV(4); M<float>(L.ctl + 0x90) = (float)((double)r + L.dt); }
    else if (6.0f > r) { L3F_COV(5); M<float>(L.ctl + 0x90) = (float)((double)L.dt * 3.0 + r); }
}

// 7DB875: lift from angle of attack and speed ratio, clamped to [-2, 2] g and to the ramp, added to dyn+20
inline void Lift(Law& L) {
    const float vz = M<float>(L.ctl + 0x44);
    const float s = vz > 0.0f ? vz : -0.0f - vz;
    const float aoa = 0.1f > s ? (L3F_COV(39), 0.0f) : (float)(-(double)M<float>(L.ctl + 0x40) / vz);
    float q = (float)((double)L.q0 / G(gLevelFlight));
    q = (float)((double)q * M<float>(L.ctl + 0x9C));
    const float qq = 1.0f > q ? (L3F_COV(40), (float)((double)q * q)) : 1.0f;
    const float coef = (float)((1.0 + aoa) * qq);
    const float c = -2.0f > coef ? (L3F_COV(41), -2.0f) : (coef > 2.0f ? (L3F_COV(42), 2.0f) : coef);
    const float scaled = (float)((double)c * G(gAccelMul));
    const float ramp = M<float>(L.ctl + 0x90);
    const float capped = scaled > ramp ? (L3F_COV(43), ramp) : scaled;
    const u32 dyn = M<u32>(L.ctl + 0x10);
    M<float>(dyn + 0x20) = (float)((double)capped * kG + M<float>(dyn + 0x20));
}

// 7DB990: gravity on dyn+2C (fades in with the lost-drag timer unit+C3C), extra gravity when ctl+94
inline void Gravity(Law& L) {
    u32 dyn = M<u32>(L.ctl + 0x10);
    double d2c = M<float>(dyn + 0x2C);
    const float g = Interp(0.0f, 1.0f, G(gLostDragTime), G(gExtraGravMul), M<float>(L.unit + 0xC3C));
    M<float>(dyn + 0x2C) = (float)(d2c - ((double)G(gAccelMul) * kG) * g);
    if (!M<u8>(L.ctl + 0x94)) return;
    L3F_COV(6);
    dyn = M<u32>(L.ctl + 0x10);
    d2c = M<float>(dyn + 0x2C);
    const float e = Interp(1.0f, 0.0f, 2.5f, 3.0f, M<float>(L.unit + 0xC3C));
    M<float>(dyn + 0x2C) = (float)(d2c - (double)e * kG);
}

// 7DBC77: with ctl+94 and a lost-drag timer above 1 s: forward speed bleeds off dyn+0C (by altitude)
inline void ExtraGravityBrake(Law& L) {
    if (!M<u8>(L.ctl + 0x94)) return;
    const u32 unit = M<u32>(L.ctl + 8);
    const float c3c = M<float>(unit + 0xC3C);
    if (!(c3c > 1.0f)) return;
    L3F_COV(7);
    float t = (float)((double)c3c - 1.0);
    float one = 1.0f;
    if (!M<u8>(unit + 0xC8)) { L3F_COV(8); RefreshWorld(unit); }
    const u32 dyn = M<u32>(L.ctl + 0x10);
    const double d0c = M<float>(dyn + 0xC);
    const double h = Interp(-8.0f, 10.0f, -1.0f, 1.0f, M<float>(unit + 0x100));
    const double p = (double)ForwardSpeed(L.ctl) * h;
    const double m = MinRef(A(&one), A(&t));
    M<float>(M<u32>(L.ctl + 0x10) + 0xC) = (float)(d0c - m * p);
}

// 7DBA32: air drag along the velocity (7D9140 magnitude, timer / control factor, x5 when sinking), extra drag scale ctl+98
inline void Drag(Law& L) {
    const u32 v = L.ctl + 0x18;
    L.dir[0] = M<float>(v); L.dir[1] = M<float>(v + 4); L.dir[2] = M<float>(v + 8);
    const float sq = (float)(((double)L.dir[0] * L.dir[0] + (double)L.dir[1] * L.dir[1]) + (double)L.dir[2] * L.dir[2]);
    L.speed = 0.0f;
    if (!((double)sq > 1e-10)) { L3F_COV(9); return; }
    L.speed = (float)std::sqrt((double)sq);   // BF7030
    if (!(L.speed > 0.001f)) { L3F_COV(10); return; }
    L3F_COV(11);
    for (float& d : L.dir) d = (float)((double)d / L.speed);
    const float c64 = M<float>(L.unit + 0xC64);
    const float tf = Interp(0.0f, 1.0f, G(gLostDragTime), 0.0f, M<float>(L.unit + 0xC3C));
    const float factor = Interp(-0.3f, tf, 0.1f, 1.0f, c64);
    const u32 pA = L.unit + 0x9E4, pB = L.unit + 0xBB0;
    const float r = l3::ExeThis<float>(::game::exe::fn::planes::drag, M<u32>(L.ctl + 0xC), L.speed, M<float>(pA + 0xC), c64, M<float>(pB + 0x10), M<float>(pB + 4));   // DragAccel
    float mag = (float)((double)r * factor);
    if (0.0f > M<float>(L.ctl + 0x44)) { L3F_COV(12); mag = (float)((double)mag * 5.0); }
    const float d0 = (float)((double)L.dir[0] * mag), d1 = (float)((double)L.dir[1] * mag), d2 = (float)((double)L.dir[2] * mag);
    u32 f = M<u32>(L.ctl + 0x10) + 0x10;
    M<float>(f) = (float)((double)M<float>(f) + d0);
    M<float>(f + 4) = (float)((double)d1 + M<float>(f + 4));
    M<float>(f + 8) = (float)((double)d2 + M<float>(f + 8));
    const float scale = M<float>(L.ctl + 0x98);
    if (scale > 1.0f) {
        L3F_COV(13);
        const float e1 = (float)((double)mag * 0.0);
        const float ex = (float)((double)scale - 1.0);
        const float x0 = (float)((double)d0 * ex), x1 = (float)((double)e1 * ex), x2 = (float)((double)ex * d2);
        f = M<u32>(L.ctl + 0x10) + 0x10;
        M<float>(f) = (float)((double)M<float>(f) + x0);
        M<float>(f + 4) = (float)((double)x1 + M<float>(f + 4));
        M<float>(f + 8) = (float)((double)x2 + M<float>(f + 8));
    }
    ExtraGravityBrake(L);
}

// 7DBD37: rate damping of dyn+04 / dyn+08 by the body velocity, dyn+08 clamped by the roll limit (unit+908)
inline void Damping(Law& L) {
    const u32 cls = M<u32>(L.ctl + 0xC);
    const float dx = (float)((double)M<float>(cls + 0x174) * -(double)M<float>(L.ctl + 0x3C));
    const float dy = (float)(-(double)M<float>(L.ctl + 0x40) * M<float>(cls + 0x170));
    const float cv = l3::ExeStd<float>(::game::exe::fn::planes::response, L.q0);   // AeroResponseCurve
    u32 dyn = M<u32>(L.ctl + 0x10);
    M<float>(dyn + 4) = (float)((double)cv * dx + M<float>(dyn + 4));
    dyn = M<u32>(L.ctl + 0x10);
    M<float>(dyn + 8) = (float)((double)cv * dy + M<float>(dyn + 8));
    const float lim = Interp(0.5f, 1.0f, 20.0f, 100.0f, M<float>(M<u32>(L.ctl + 8) + 0x908));
    const u32 p = M<u32>(L.ctl + 0x10) + 8;
    const float nl = -lim, y = M<float>(p);
    M<float>(p) = nl > y ? nl : (y > lim ? lim : y);
}

// 7DBE1C (mode 0): service ceiling, pushes the plane down above it (dyn+2C) and slows it (dyn+0C)
inline void Ceiling(Law& L) {
    const u32 unit = M<u32>(L.ctl + 8);
    if (!M<u8>(unit + 0xC8)) { L3F_COV(14); RefreshWorld(unit); }
    float ceiling = G(gCeiling);
    if (l3_ceiljet) {   // exe patch CEILJET (1251900): unit [vtable] == [1255004], class unit+538h >= 10000h with jet engines (+144h) -> [125193C] (5000)
        const u32 jetCls = M<u32>(unit + 0x538);
        if (M<u32>(unit) == M<u32>(0x1255004) && jetCls >= 0x10000 && M<u8>(jetCls + 0x144)) ceiling = M<float>(0x125193C);
    }
    const float below = (float)((double)M<float>(unit + 0x100) - ceiling);
    const float force = (float)((double)below * -(double)G(gCeilingCoef));
    if (!(0.0f > force)) return;
    L3F_COV(15);
    u32 dyn = M<u32>(L.ctl + 0x10);
    M<float>(dyn + 0x2C) = (float)((double)force + M<float>(dyn + 0x2C));
    dyn = M<u32>(L.ctl + 0x10);
    const float r = Interp(1.5f, 1.0f, 0.5f, 0.0f, L.q0);
    M<float>(dyn + 0xC) = (float)((double)r * force + M<float>(dyn + 0xC));
}

// 7DBF16..7DC083 (mode 1, unit+904 set, ctl+AC > 0.1): wheel steering accumulator ctl+AC; false = it is zeroed
inline bool SteerAccumulate(Law& L, u32 ac) {
    const float hdg = l3::VCall<float>(L.unit, 0x50);
    float h = hdg;
    if (M<u8>(L.unit + 0xBF8) && M<u32>(L.unit + 0xBF4)) { L3F_COV(18); h = M<float>(l3::ExeThis<u32>(::game::exe::fn::planes::BSP_Plane_GetGroundContactOwner, L.unit) + 0x88); }
    const float dh = l3::ExeStd<float>(::game::exe::fn::math::turnBetween, hdg, h);   // SubtractWrappedAngle
    const float adh = dh > 0.0f ? dh : -0.0f - dh;
    if (!(kPi3 > adh)) { L3F_COV(44); return false; }
    float v2[2] = {M<float>(L.ctl + 0x3C), M<float>(L.ctl + 0x44)};
    if (!((double)l3::ExeThis<float>(::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, A(v2)) > (double)kTaxiFast)) return false;
    L3F_COV(19);
    v2[0] = M<float>(L.ctl + 0x3C); v2[1] = M<float>(L.ctl + 0x44);
    const u32 tun = l3::ExeCdecl<u32>(::game::exe::fn::settings::tuning);                 // GameTuning_GetSingleton
    const float len = l3::ExeThis<float>(::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, A(v2));
    M<float>(ac) = (float)((double)len * L.dt * M<float>(tun + 0x518) + M<float>(ac));
    const u32 tun2 = l3::ExeCdecl<u32>(::game::exe::fn::settings::tuning);
    const float m = MinRef(tun2 + 0x51C, ac);
    M<float>(ac) = m;
    const u32 unit = M<u32>(L.ctl + 8);
    if (l3::ExeThis<u32>(::game::exe::fn::planes::BSP_Plane_GetGroundContactOwner, unit)) {
        L3F_COV(20);
        const u32 own = l3::ExeThis<u32>(::game::exe::fn::planes::BSP_Plane_GetGroundContactOwner, unit);
        M<float>(ac) = (float)((double)Interp(160.0f, 1.4f, 250.0f, 1.0f, M<float>(own + 0xB4)) * m);
    }
    return true;
}

// 7DBEB3 (mode 1): on the ground: wheel brake / rolling drag (dyn+48), steering accumulator, ground yaw (dyn+40)
inline void GroundRoll(Law& L) {
    const float t1 = (float)((double)(float)0.6f - (double)L.throttle * 26.0);
    const float t2 = M<float>(L.unit + 0xBB0 + 0x10);
    const float mx = t2 > t1 ? (L3F_COV(45), t2) : t1;
    const float brake = (float)((double)M<float>(M<u32>(L.ctl + 0xC) + 0x1E0) * mx);
    const u32 ac = L.ctl + 0xAC;
    if (!L.flag904) { L3F_COV(16); M<float>(ac) = 0.0f; }
    else if (M<float>(ac) > 0.1f) { L3F_COV(17); if (!SteerAccumulate(L, ac)) M<float>(ac) = 0.0f; }
    float cl = ClampRef(L.ctl + 0x68, gSteerLo, gSteerHi);
    const u32 o3c = M<u32>(M<u32>(L.ctl + 8) + 0x3C);
    if (o3c) {
        L3F_COV(21);
        const u32 mat = l3::ExeThis<u32>(::game::exe::fn::entity::inverseOf, M<u32>(L.ctl + 8));   // EntityPose_GetDerivedAffineInverse
        float tmp[3], out[3];
        const u32 vec = l3::VCall<u32>(o3c, 0x34, A(tmp));
        l3::ExeFast<u32>(::game::exe::fn::entity::intoWorld, A(out), vec, mat, 0u);              // TransformDirection (no normalise)
        const float z = out[2];
        const float r = 0.0f > z ? (L3F_COV(22), Interp(kTaxiBack, 0.35f, 0.0f, 1.0f, z)) : Interp(kTaxiSlow, 1.0f, kTaxiFast, 1.3f, z);
        cl = (float)((double)r * cl);
    }
    const float stall = M<float>(M<u32>(L.ctl + 0xC) + 0x184);
    const float x1 = (float)((double)stall * G(gStallX1));
    const float x0 = (float)((double)stall * G(gStallX0));
    cl = (float)((double)Interp(x0, G(gStallY0), x1, 0.0f, L.speed) * cl);
    const u32 dyn = M<u32>(L.ctl + 0x10);
    M<float>(dyn + 0x48) = (float)(((double)cl + brake) + M<float>(dyn + 0x48));
    const float acv = M<float>(ac);
    if (acv > 0.0f) { L3F_COV(23); const u32 d = M<u32>(L.ctl + 0x10); M<float>(d + 0xC) = (float)((double)M<float>(d + 0xC) - acv); }
    const float w = (float)((double)M<float>(L.ctl + 0x3C) * 2.0);
    const float aw = w > 0.0f ? w : -0.0f - w;
    const u32 d = M<u32>(L.ctl + 0x10);
    M<float>(d + 0x40) = (float)((double)M<float>(d + 0x40) + aw);
}

// 7DC205 (other modes): lift (dyn+28) and push (dyn+10) along the direction a3 from a2 (> 0: power law, else dive ratio) and the
// unit's acceleration, faded by the lost-drag timer and a1; then a side force (dyn+34) and yaw (dyn+04) from the speed
inline void Assist(Law& L) {
    const float k = (float)(1.0 - (double)M<float>(L.unit + 0xC3C) * 0.5);
    const float kc = 0.0f > k ? 0.0f : k;
    const float a2 = L.a2;
    float u2, F, push = 0.0f;
    bool pushOk = true;
    if (a2 > 0.0f) {
        L3F_COV(24);
        const float u = (float)(1.0 + a2);
        float pw = 0.0f;
        if (!(u == 0.0f)) pw = X87Pow(0.0f > u ? -0.0f - u : u, G(gLiftPow));
        float one = 1.0f;
        u2 = ClampRef(A(&pw), A(&one), gLiftPowMax);
        F = 1.0f;
    } else {
        L3F_COV(25);
        float zero = 0.0f;
        const float d = (float)((double)M<float>(L.cls + 0x508) * G(gDiveDiv));
        float v = (float)(1.0 + (double)a2 / d);
        const float m = MaxRef(A(&zero), A(&v));
        F = (float)((double)m * m);
        u2 = F;
        pushOk = F > 0.0f;
    }
    if (pushOk) {
        const float acc = M<float>(L.unit + 0xACC);
        if (0.0f > acc) {
            L3F_COV(26);
            float six = 6.0f;
            float F2 = (float)((double)F * ((double)acc * acc * G(gPushMul)));
            push = MinRef(A(&F2), A(&six));
        }
    }
    float s = (float)((double)L.a1 / 10.0), zero = 0.0f, one = 1.0f;
    const float om = (float)(1.0 - ClampRef(A(&s), A(&zero), A(&one)));
    const double omk = (double)om * kc;
    const float lf = (float)((double)u2 * omk);
    const float pf = (float)(omk * push);
    const u32 a3 = L.a3;
    if (lf > 0.0f) {
        L3F_COV(27);
        const float lfa = (float)((double)lf * ((double)G(gAccelMul) * kG));
        const float f0 = (float)((double)M<float>(a3) * lfa), f1 = (float)((double)M<float>(a3 + 4) * lfa), f2 = (float)((double)lfa * M<float>(a3 + 8));
        const u32 p = M<u32>(L.ctl + 0x10) + 0x28;
        M<float>(p) = (float)((double)f0 + M<float>(p));
        M<float>(p + 4) = (float)((double)f1 + M<float>(p + 4));
        M<float>(p + 8) = (float)((double)f2 + M<float>(p + 8));
    }
    if (pf > 0.0f) {
        L3F_COV(28);
        const float pfa = (float)((double)G(gAccelMul) * kG * pf);
        const float f0 = (float)((double)pfa * M<float>(a3)), f1 = (float)((double)M<float>(a3 + 4) * pfa), f2 = (float)((double)pfa * M<float>(a3 + 8));
        const u32 p = M<u32>(L.ctl + 0x10) + 0x10;
        M<float>(p) = (float)((double)M<float>(p) + f0);
        M<float>(p + 4) = (float)((double)f1 + M<float>(p + 4));
        M<float>(p + 8) = (float)((double)f2 + M<float>(p + 8));
    }
    if (!((double)L.speed > 0.01)) return;
    L3F_COV(29);
    const u32 cls = M<u32>(L.ctl + 0xC);
    float a2b = a2;
    if (!(M<float>(cls + 0x198) == 0.0f)) { L3F_COV(30); a2b = (float)((double)a2 + 0.5); }
    float w = M<float>(cls + 0x508);
    if (a2b > 0.0f) { L3F_COV(31); float two = 2.0f; w = MaxRef(A(&two), A(&w)); }
    float ratio = (float)(((double)w + a2b) / w), lo = 0.0f, hi = 1.8f;
    float rc = ClampRef(A(&ratio), A(&lo), A(&hi));
    if (!(rc > 0.0f)) return;
    L3F_COV(32);
    const float spd = MaxRef(A(&L.speed), gMinRollSpeed);
    if (1.0f > rc) { L3F_COV(33); const double t = 1.0 - rc; rc = (float)(1.0 - t * t); }
    const float lift = (float)((double)rc * spd * spd * M<float>(cls + 0x1A0));
    const float g0 = (float)((double)L.dir[0] * lift), g1 = (float)(0.0 * lift), g2 = (float)((double)lift * L.dir[2]);
    const u32 p = M<u32>(L.ctl + 0x10) + 0x34;
    M<float>(p) = (float)((double)g0 + M<float>(p));
    M<float>(p + 4) = (float)((double)g1 + M<float>(p + 4));
    M<float>(p + 8) = (float)((double)g2 + M<float>(p + 8));
    const float x = M<float>(L.ctl + 0x3C);
    const int sgn = 0.0f > x ? -1 : (x > 0.0f ? 1 : 0);
    float yaw = (float)((double)rc * (double)(-sgn) * x * x * G(gYawMul));
    float lo2 = -0.0f - G(gYawMax);
    ClampInPlace(A(&yaw), A(&lo2), gYawMax);
    const u32 d = M<u32>(L.ctl + 0x10);
    M<float>(d + 4) = (float)((double)yaw + M<float>(d + 4));
}

// 7DC696: ground flag, align timer gate, integrate, copy the dynamics outputs back to the controller, smoothed velocity, world velocity
inline void Post(Law& L) {
    M<u8>(M<u32>(L.ctl + 0x10) + 0xC4) = L.flag904;
    const u32 unit = M<u32>(L.ctl + 8);
    if (!unit || !(l3::VCall<u32>(unit + 0x72C, 0x38) & 0xFF)) { L3F_COV(46); M<float>(M<u32>(L.ctl + 0x10) + 0xC0) = 0.0f; }
    l3::ExeThis<void>(::game::exe::fn::planes::integrate, M<u32>(L.ctl + 0x10), L.dt, M<u32>(L.ctl + 8) + 0x74, L.ctl + 0xB0);   // IntegrateStep(dt, M, Minv)
    const u32 dyn = M<u32>(L.ctl + 0x10);
    for (int i = 0; i < 3; ++i) M<float>(L.ctl + 0x3C + 4 * i) = M<float>(dyn + 0x64 + 4 * i);   // body velocity
    for (int i = 0; i < 3; ++i) M<float>(L.ctl + 0x18 + 4 * i) = M<float>(dyn + 0x4C + 4 * i);   // world velocity
    for (int i = 0; i < 3; ++i) M<float>(L.ctl + 0x54 + 4 * i) = M<float>(dyn + 0x58 + 4 * i);   // world accel
    for (int i = 0; i < 3; ++i) M<float>(L.ctl + 0x60 + 4 * i) = M<float>(dyn + 0x7C + 4 * i);   // body accel
    float sm[3];
    if (L.dt >= 0.25f) {
        L3F_COV(34);
        for (int i = 0; i < 3; ++i) sm[i] = M<float>(L.ctl + 0x18 + 4 * i);
    } else {
        L3F_COV(35);
        float a[3], b[3];
        for (int i = 0; i < 3; ++i) a[i] = (float)((double)M<float>(L.ctl + 0x18 + 4 * i) * L.dt);
        const float w = (float)(0.25 - L.dt);
        for (int i = 0; i < 3; ++i) b[i] = (float)((double)M<float>(L.ctl + 0x30 + 4 * i) * w);
        for (int i = 0; i < 3; ++i) sm[i] = (float)((double)(float)((double)b[i] + a[i]) * 4.0);
    }
    for (int i = 0; i < 3; ++i) M<float>(L.ctl + 0x30 + 4 * i) = sm[i];
    l3::ExeThis<void>(::game::exe::fn::planes::toWorldVelocity, L.ctl);                               // BodyToWorldVelocity
    l3::ExeThis<void>(::game::exe::fn::planes::updateForward, L.ctl, L.dt);                         // UpdateRateOf44
}

inline void CoreLaw(u32 ctl, float dt, float a1, float a2, u32 a3) {
    Law L{};
    L.ctl = ctl; L.dt = dt; L.a1 = a1; L.a2 = a2; L.a3 = a3;
    Begin(L);
    if (M<u32>(ctl + 0xFC) == 1) {
        if (a1 == 0.0f) { L3F_COV(0); Post(L); return; }   // 7DB6F7: on the ground with a1 = 0: only the integration
        GroundPose(L);
    }
    Thrust(L);
    LiftRamp(L);
    Lift(L);
    Gravity(L);
    Drag(L);
    Damping(L);
    const u32 mode = M<u32>(ctl + 0xFC);   // 7DBE0E reads the mode again
    if (mode == 0) { L3F_COV(36); Ceiling(L); }
    else if (mode == 1) { L3F_COV(37); GroundRoll(L); }
    else { L3F_COV(38); Assist(L); }
    Post(L);
}
}  // namespace l3flight

// thiscall(ctl, float dt, float a1, float a2, const float* a3), ret 10h
// l3_plane_hook ([world_motion] planes, plane_law.cpp): 1 = the plane is done
extern "C" __declspec(selectany) int(__cdecl* l3_plane_hook)(l3::u32 ctl, float dt, float a1, float a2, l3::u32 a3) = nullptr;
extern "C" void __fastcall l3_7db680(l3::u32 ctl, l3::u32, float dt, float a1, float a2, l3::u32 a3) {
    if (l3_plane_hook && l3_plane_hook(ctl, dt, a1, a2, a3)) return;
    l3flight::CoreLaw(ctl, dt, a1, a2, a3);
}

// mode 2: the exe code runs once; afterwards the copies the exe makes after the integration step must hold (body velocity ctl+3C =
// dyn+64, and with dt >= 0.25 the smoothed velocity ctl+30 = dyn+4C; the two last children write only ctl+18..2C and ctl+54..7C).
void l3_check_7db680(l3::Frame& f) {
    using l3::u32; using l3::M;
    float dt; std::memcpy(&dt, &f.a[0], 4);
    l3::OldThis<void>(l3::L3_7DB680, f.ecx, f.edx, f.a[0], f.a[1], f.a[2], f.a[3]);
    const u32 ctl = f.ecx, dyn = M<u32>(ctl + 0x10);
    bool ok = std::memcmp(reinterpret_cast<const void*>(static_cast<uintptr_t>(ctl + 0x3C)), reinterpret_cast<const void*>(static_cast<uintptr_t>(dyn + 0x64)), 12) == 0;
    if (dt >= 0.25f) ok = ok && std::memcmp(reinterpret_cast<const void*>(static_cast<uintptr_t>(ctl + 0x30)), reinterpret_cast<const void*>(static_cast<uintptr_t>(dyn + 0x4C)), 12) == 0;
    f.ok = ok;
    f.eax = 0;
}
