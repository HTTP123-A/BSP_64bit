// Ban C++ tu viet tu disasm bsp_vanilla.exe (khong chep repo decompile). Xem bsp_phys_ref.h.
// Moi so sanh "a > b" o day ung voi FCOMI/COMISS + JBE cua exe: NaN -> false (nhanh JBE).
#include "bsp_phys_ref.h"

BSP_REF_API float bsp_interp_clamped_419010(float x0, float y0, float x1, float y1, float x) {
    return corelaw::bsp_interp_clamped_419010(x0, y0, x1, y1, x);
}

BSP_REF_API int32_t bsp_stall_warning_level_7c6e10(uint32_t gate_eax, float speed, float stall_spd,
                                                   float t22c, float t230) {
    return corelaw::bsp_stall_warning_level_7c6e10(gate_eax, speed, stall_spd, t22c, t230);
}

BSP_REF_API void bsp_corelaw_lift_7db80d(const BspCoreLawLiftIn* in, BspCoreLawLiftOut* out) {
    return corelaw::bsp_corelaw_lift_7db80d(in, out);
}

BSP_REF_API void bsp_corelaw_drag_7dba32(const BspCoreLawDragIn* in, BspCoreLawDragOut* out) {
    return corelaw::bsp_corelaw_drag_7dba32(in, out);
}

BSP_REF_API float bsp_corelaw_ceiling_7dbe2e(float altitude, float ceiling, float coefficient,
                                             uint32_t installed, uint32_t matches_vtable,
                                             uint32_t class_addr, uint32_t jet) {
    return corelaw::bsp_corelaw_ceiling_7dbe2e(altitude, ceiling, coefficient, installed, matches_vtable, class_addr, jet);
}

BSP_REF_API void bsp_corelaw_apply_ceiling(float force, float ratio, float* dyn2c, float* dyn0c) {
    return corelaw::bsp_corelaw_apply_ceiling(force, ratio, dyn2c, dyn0c);
}

BSP_REF_API void bsp_corelaw_start_7db680(const BspCoreLawStartIn* in, BspCoreLawStartOut* out) {
    return corelaw::bsp_corelaw_start_7db680(in, out);
}

BSP_REF_API void bsp_corelaw_post_7dc6eb(const BspCoreLawPostIn* in, BspCoreLawPostOut* out) {
    return corelaw::bsp_corelaw_post_7dc6eb(in, out);
}

BSP_REF_API void bsp_corelaw_damping_7dbd37(const BspCoreLawDampingIn* in, BspCoreLawDampingOut* out) {
    return corelaw::bsp_corelaw_damping_7dbd37(in, out);
}

BSP_REF_API float bsp_corelaw_timer(const CoreLawTimerIn* in, uint32_t* refresh) {
    return corelaw::bsp_corelaw_timer(in, refresh);
}

BSP_REF_API uint32_t bsp_corelaw_ceiling_entry(uint32_t mode, uint32_t cached) {
    return corelaw::bsp_corelaw_ceiling_entry(mode, cached);
}

BSP_REF_API float bsp_corelaw_control_scale(float input, float floor_value, float scale) {
    return corelaw::bsp_corelaw_control_scale(input, floor_value, scale);
}

// ---- x87 PC53 (CW 027F) pieces, see corelaw53 in corelaw_core.h
BSP_REF_API float bsp_interp_clamped_419010_pc53(float x0, float y0, float x1, float y1, float x) {
    return corelaw53::bsp_interp_clamped_419010(x0, y0, x1, y1, x);
}
BSP_REF_API void bsp_corelaw_lift_7db80d_pc53(const BspCoreLawLiftIn* in, BspCoreLawLiftOut* out) {
    corelaw53::bsp_corelaw_lift_7db80d(in, out);
}
BSP_REF_API void bsp_corelaw_drag_7dba32_pc53(const BspCoreLawDragIn* in, BspCoreLawDragOut* out) {
    corelaw53::bsp_corelaw_drag_7dba32(in, out);
}
BSP_REF_API float bsp_corelaw_ceiling_7dbe2e_pc53(float altitude, float ceiling, float coefficient,
                                                  uint32_t installed, uint32_t matches_vtable,
                                                  uint32_t class_addr, uint32_t jet) {
    return corelaw53::bsp_corelaw_ceiling_7dbe2e(altitude, ceiling, coefficient, installed, matches_vtable, class_addr, jet);
}
BSP_REF_API void bsp_corelaw_apply_ceiling_pc53(float force, float ratio, float* dyn2c, float* dyn0c) {
    corelaw53::bsp_corelaw_apply_ceiling(force, ratio, dyn2c, dyn0c);
}
BSP_REF_API void bsp_corelaw_damping_7dbd37_pc53(const BspCoreLawDampingIn* in, BspCoreLawDampingOut* out) {
    corelaw53::bsp_corelaw_damping_7dbd37(in, out);
}
BSP_REF_API float bsp_corelaw_timer_pc53(const CoreLawTimerIn* in, uint32_t* refresh) {
    return corelaw53::bsp_corelaw_timer(in, refresh);
}
BSP_REF_API float bsp_corelaw_control_scale_pc53(float input, float floor_value, float scale) {
    return corelaw53::bsp_corelaw_control_scale(input, floor_value, scale);
}

BSP_REF_API void bsp_corelaw_end(uint32_t controller, uint32_t step_bits, CoreLawEndCall call) {
    call(0x7dc80e, controller, 0);
    call(0x7dc81d, controller, step_bits);
}

// CoreLaw (whole function + segments) is built twice from the same source: x87 PC24 (CW 007F) and
// PC53 (CW 027F, game worker threads). Only pc24() (rounding of one ST op) and the spots marked kPc53
// differ; every `fstp dword` stays a float cast in both.
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstddef>
namespace corelaw_x87_pc24 {
constexpr bool kPc53 = false;
#include "corelaw_body.inc"
#include "corelaw_flight.inc"
}  // namespace corelaw_x87_pc24
namespace corelaw_x87_pc53 {
constexpr bool kPc53 = true;
#define bsp_corelaw_lifted bsp_corelaw_lifted_pc53
#define bsp_corelaw bsp_corelaw_pc53
#include "corelaw_body.inc"
#include "corelaw_flight.inc"
#undef bsp_corelaw
#undef bsp_corelaw_lifted
}  // namespace corelaw_x87_pc53

#include <cmath>
#include <initializer_list>
// ======================================================================= P2 (logic-64, 08/12): plane dynamics integrator
// PlaneDynamics_BeginStep 0x7D7C00 (thiscall this, const float pos[3], const float vel[3], ret 8) and
// PlaneDynamics_IntegrateStep 0x7D8470 (thiscall this, float dt, const float* M, const float* Minv, ret 0Ch).
// `d` = the PlaneDynamics object (0xD0 bytes); M / Minv = 4x4 float matrices (rows of 4, only [0..10] used).
// Fields (offsets): 04 torque acc, 10 local torque in, 1C force acc, 28 local force in, 34 local friction in,
// 40 friction acc, 4C world velocity out, 58 world accel out, 64 body velocity, 70 previous body velocity,
// 7C body accel, 88 velocity bias, 94 grounded timer, 98 ground normal, A4 on-ground flag (byte), A8 world velocity
// copy, B4 wanted direction (local), C0 align timer, C4 cap flag (byte), C8/CC min forward speed gate / value.
namespace {
inline float& F(uint8_t* d, int off) { return *reinterpret_cast<float*>(d + off); }
inline uint8_t B(uint8_t* d, int off) { return d[off]; }
// 0x42D0D0 with flag 0: v * M (rotation part), exe order
inline void Rot(const float* i, const float* m, float* o) {
    const float x = i[0], y = i[1], z = i[2];
    o[0] = (y * m[4] + x * m[0]) + z * m[8];
    o[1] = (m[1] * x + m[5] * y) + m[9] * z;   // asm order (the decompile shows it reversed)
    o[2] = (m[2] * x + m[6] * y) + m[10] * z;
}
inline float SqrtF(float s) { return static_cast<float>(std::sqrt(static_cast<double>(s))); }   // 0xBF7030 on a float
inline float InvLen(float y2x2z2) { const float l = SqrtF(y2x2z2); return l <= 0.0f ? 0.0f : 1.0f / l; }
inline float Len2(const float* v) { return (v[1] * v[1] + v[0] * v[0]) + v[2] * v[2]; }   // 0x419440 order
inline void Clamp(float& x, float eps) { if (std::fabs(x) < eps) x = 0.0f; }
}  // namespace

BSP_REF_API void bsp_beginstep_7d7c00(uint8_t* d, const float* pos, const float* vel, const float* zero3) {
    for (int i = 0; i < 3; ++i) { F(d, 0x4C + 4 * i) = pos[i]; F(d, 0x64 + 4 * i) = vel[i]; }
    for (int o : {0x1C, 0x28, 0x04, 0x10, 0x40, 0x34})
        for (int i = 0; i < 3; ++i) F(d, o + 4 * i) = zero3[i];   // 0xF87574.. (a global zero vector)
    F(d, 0x94) = 0.0f;
}

BSP_REF_API void bsp_integrate_7d8470(uint8_t* d, float dt, const float* M, const float* Minv) {
    float v[3];
    Rot(&F(d, 0x28), Minv, v); for (int i = 0; i < 3; ++i) F(d, 0x1C + 4 * i) = v[i] + F(d, 0x1C + 4 * i);
    Rot(&F(d, 0x10), Minv, v); for (int i = 0; i < 3; ++i) F(d, 0x04 + 4 * i) = v[i] + F(d, 0x04 + 4 * i);
    Rot(&F(d, 0x34), Minv, v); for (int i = 0; i < 3; ++i) F(d, 0x40 + 4 * i) = F(d, 0x40 + 4 * i) + v[i];
    for (int o : {0x1C, 0x20, 0x24, 0x04, 0x08, 0x0C, 0x40, 0x44, 0x48}) Clamp(F(d, o), 0.001f);
    for (int i = 0; i < 3; ++i) F(d, 0x70 + 4 * i) = F(d, 0x64 + 4 * i);
    // velocity per axis: force, then torque-like term and friction that can only slow down
    for (int i = 0; i < 3; ++i) {
        float x = F(d, 0x1C + 4 * i) * dt + F(d, 0x64 + 4 * i);
        float t = F(d, 0x04 + 4 * i) * dt;
        float fr = F(d, 0x40 + 4 * i);
        if (!(0.0f < fr)) fr = 0.0f - fr;   // asm: comiss fr, 0 / jbe -> 0.0f (D7A208) - fr
        if (x < 0.0f) {
            const float add = (0.0f <= t) ? t : 0.0f;
            x = (add + x) + fr * dt;
            if (0.0f < x) x = 0.0f;
        } else {
            if (0.0f < t) t = 0.0f;
            x = (t + x) - fr * dt;
            if (x < 0.0f) x = 0.0f;
        }
        F(d, 0x64 + 4 * i) = x;
    }
    float* vel = &F(d, 0x64);
    for (int i = 0; i < 3; ++i) vel[i] = vel[i] + F(d, 0x88 + 4 * i);
    for (int i = 0; i < 3; ++i) Clamp(vel[i], 0.01f);
    if (0.0f < F(d, 0xC8) && vel[2] < F(d, 0xCC)) vel[2] = F(d, 0xCC);
    if (B(d, 0xA4) || 0.0f < F(d, 0x94)) {
        float a = vel[2];
        if (a <= 0.0f) a = -0.0f - a;
        if (static_cast<double>(a) < 1e-05) vel[1] = 0.0f;
    }
    Rot(vel, M, &F(d, 0xA8));
    if (0.0f < F(d, 0xC0)) {   // turn the velocity toward the wanted direction (B4) over the align time
        const float s = Len2(vel);
        const float speed = static_cast<double>(s) <= 1e-10 ? 0.0f : SqrtF(s);
        float w[3];
        Rot(&F(d, 0xB4), Minv, w);
        const float iw = InvLen(Len2(w));
        const float wx = iw * w[0], wy = w[1] * iw, wz = iw * w[2];
        const float vx = vel[0], vy = vel[1], vz = vel[2];
        const float iv = InvLen(Len2(vel));
        vel[0] = iv * vx; vel[1] = vy * iv; vel[2] = iv * vz;
        const float k = F(d, 0xC0), k1 = 1.0f - k;
        float b[3] = {k1 * vel[0] + k * wx, vel[1] * k1 + wy * k, k1 * vel[2] + k * wz};
        const float ib = InvLen(Len2(b));
        vel[0] = ib * b[0]; vel[1] = b[1] * ib; vel[2] = ib * b[2];
        vel[0] = speed * vel[0]; vel[1] = vel[1] * speed; vel[2] = speed * vel[2];
        for (int i = 0; i < 3; ++i) Clamp(vel[i], 0.01f);
    }
    float* wv = &F(d, 0x4C);   // world velocity = body velocity * M (asm 0x7D8C6E: same order as 0x42D0D0)
    Rot(vel, M, wv);

    if (B(d, 0xC4) && -0.001f <= wv[1]) {   // climbing cap: above 3 m/s lose 10 % of the speed on the up axis
        const float s = Len2(vel);
        if (1e-10 < static_cast<double>(s)) {
            const float sp = SqrtF(s);
            if (3.0f < sp) {
                vel[1] = vel[1] - static_cast<float>(static_cast<double>(sp) * static_cast<double>(0.1f));
                const float iv = InvLen(Len2(vel));
                vel[0] = iv * vel[0]; vel[1] = vel[1] * iv; vel[2] = iv * vel[2];
                vel[0] = sp * vel[0]; vel[1] = vel[1] * sp; vel[2] = sp * vel[2];
                for (int i = 0; i < 3; ++i) Clamp(vel[i], 0.01f);
                Rot(vel, M, wv);
            }
        }
    }
    if ((B(d, 0xA4) || 0.0f < F(d, 0x94)) && 0.0f < Len2(wv)) {
        const float n = (F(d, 0x9C) * wv[1] + wv[0] * F(d, 0x98)) + F(d, 0xA0) * wv[2];   // into the ground: remove it
        if (n < 0.0f) {
            wv[0] = wv[0] - F(d, 0x98) * n;
            wv[1] = wv[1] - F(d, 0x9C) * n;
            wv[2] = wv[2] - n * F(d, 0xA0);
        }
        Rot(wv, Minv, vel);
        d[0xA4] = 0;
    }
    for (int i = 0; i < 3; ++i) F(d, 0x7C + 4 * i) = (vel[i] - F(d, 0x70 + 4 * i)) / dt;
    Rot(&F(d, 0x7C), M, &F(d, 0x58));
    if (0.0f < F(d, 0xC0)) { const float t = F(d, 0xC0) - dt; F(d, 0xC0) = (0.0f <= t) ? t : 0.0f; }
}

// ----------------------------------------------------------------------- P2 at x87 PC53 (CW 027F, game worker threads)
// Same algorithm as bsp_integrate_7d8470, but the x87 keeps a 53-bit mantissa between stores: every chain of ops that
// stays in ST is done in double and rounded to float only where the asm does `fstp/fst dword`. A single op on float
// operands gives the same bits either way (53 >= 2*24+2: double rounding is harmless), so only the chains change:
//   - 0x42D0D0 and the inline copies at 0x7D8855 / 0x7D8C6B / 0x7D8F89: v*M, 3 products + 2 adds, one store;
//   - 0x7D8641: x = f*dt + v (one store);  0x7D86CA / 0x7D870F: (t + x) - fr*dt / (add + x) + fr*dt (one store);
//   - Len2 at 0x7D88E0 / 0x7D8D08 / 0x7D8E42: products and sums all in ST, one store ("Len2D");
//     Len2 at 0x7D8951 / 0x7D8A13 / 0x7D8B39 and 0x419440: each product stored as float first ("Len2F");
//   - 0x7D8D60: vel.y - sp * 0.1 (qword 0x00D7A3A0 = (double)0.1f), one store;
//   - 0x7D8E71: n = (n.y*w.y + w.x*n.x) + n.z*w.z, one store.
// sqrt 0xBF7030: at CW 027F the CRT runs fsqrt directly (53 bits) and every caller here stores the result as float.
// The x87 exponent is wider than double's, but float products/sums never leave the double range, so no extra cases.
namespace pc53 {
inline float R(double x) { return static_cast<float>(x); }
inline void Rot(const float* i, const float* m, float* o) {
    const double x = i[0], y = i[1], z = i[2];
    const float r0 = R((y * m[4] + x * m[0]) + z * m[8]);
    const float r1 = R((m[1] * x + m[5] * y) + m[9] * z);
    const float r2 = R((m[2] * x + m[6] * y) + m[10] * z);
    o[0] = r0; o[1] = r1; o[2] = r2;
}
inline float Len2D(const float* v) {
    const double x = v[0], y = v[1], z = v[2];
    return R((y * y + x * x) + z * z);
}
inline float Len2F(const float* v) {   // products stored as float, sum kept in ST
    const float xx = v[0] * v[0], yy = v[1] * v[1], zz = v[2] * v[2];
    return R((static_cast<double>(yy) + xx) + zz);
}
}  // namespace pc53

BSP_REF_API void bsp_integrate_7d8470_pc53(uint8_t* d, float dt, const float* M, const float* Minv) {
    using pc53::R;
    float v[3];
    pc53::Rot(&F(d, 0x28), Minv, v); for (int i = 0; i < 3; ++i) F(d, 0x1C + 4 * i) = v[i] + F(d, 0x1C + 4 * i);
    pc53::Rot(&F(d, 0x10), Minv, v); for (int i = 0; i < 3; ++i) F(d, 0x04 + 4 * i) = v[i] + F(d, 0x04 + 4 * i);
    pc53::Rot(&F(d, 0x34), Minv, v); for (int i = 0; i < 3; ++i) F(d, 0x40 + 4 * i) = F(d, 0x40 + 4 * i) + v[i];
    for (int o : {0x1C, 0x20, 0x24, 0x04, 0x08, 0x0C, 0x40, 0x44, 0x48}) Clamp(F(d, o), 0.001f);
    for (int i = 0; i < 3; ++i) F(d, 0x70 + 4 * i) = F(d, 0x64 + 4 * i);
    for (int i = 0; i < 3; ++i) {
        float x = R(static_cast<double>(F(d, 0x1C + 4 * i)) * dt + F(d, 0x64 + 4 * i));   // 0x7D8643..864B
        float t = F(d, 0x04 + 4 * i) * dt;
        float fr = F(d, 0x40 + 4 * i);
        if (!(0.0f < fr)) fr = 0.0f - fr;
        const float frdt = fr * dt;                                                         // [esp+24h]
        if (x < 0.0f) {
            const float add = (0.0f <= t) ? t : 0.0f;
            x = R((static_cast<double>(add) + x) + frdt);                                   // 0x7D870F..871B
            if (0.0f < x) x = 0.0f;
        } else {
            if (0.0f < t) t = 0.0f;
            x = R((static_cast<double>(t) + x) - frdt);                                     // 0x7D86CA..86D6
            if (x < 0.0f) x = 0.0f;
        }
        F(d, 0x64 + 4 * i) = x;
    }
    float* vel = &F(d, 0x64);
    for (int i = 0; i < 3; ++i) vel[i] = vel[i] + F(d, 0x88 + 4 * i);
    for (int i = 0; i < 3; ++i) Clamp(vel[i], 0.01f);
    if (0.0f < F(d, 0xC8) && vel[2] < F(d, 0xCC)) vel[2] = F(d, 0xCC);
    if (B(d, 0xA4) || 0.0f < F(d, 0x94)) {
        float a = vel[2];
        if (a <= 0.0f) a = -0.0f - a;
        if (static_cast<double>(a) < 1e-05) vel[1] = 0.0f;
    }
    pc53::Rot(vel, M, &F(d, 0xA8));
    if (0.0f < F(d, 0xC0)) {
        const float s = pc53::Len2D(vel);
        const float speed = static_cast<double>(s) <= 1e-10 ? 0.0f : SqrtF(s);
        float w[3];
        pc53::Rot(&F(d, 0xB4), Minv, w);
        const float iw = InvLen(pc53::Len2F(w));
        const float wx = iw * w[0], wy = w[1] * iw, wz = iw * w[2];
        const float vx = vel[0], vy = vel[1], vz = vel[2];
        const float iv = InvLen(pc53::Len2F(vel));
        vel[0] = iv * vx; vel[1] = vy * iv; vel[2] = iv * vz;
        const float k = F(d, 0xC0), k1 = 1.0f - k;
        float b[3] = {k1 * vel[0] + k * wx, vel[1] * k1 + wy * k, k1 * vel[2] + k * wz};   // each product stored first
        const float ib = InvLen(pc53::Len2F(b));
        vel[0] = ib * b[0]; vel[1] = b[1] * ib; vel[2] = ib * b[2];
        vel[0] = speed * vel[0]; vel[1] = vel[1] * speed; vel[2] = speed * vel[2];
        for (int i = 0; i < 3; ++i) Clamp(vel[i], 0.01f);
    }
    float* wv = &F(d, 0x4C);
    pc53::Rot(vel, M, wv);

    if (B(d, 0xC4) && -0.001f <= wv[1]) {
        const float s = pc53::Len2D(vel);
        if (1e-10 < static_cast<double>(s)) {
            const float sp = SqrtF(s);
            if (3.0f < sp) {
                vel[1] = R(static_cast<double>(vel[1]) - static_cast<double>(sp) * static_cast<double>(0.1f));
                const float iv = InvLen(pc53::Len2F(vel));                                  // 0x419510 -> 0x419440
                vel[0] = iv * vel[0]; vel[1] = vel[1] * iv; vel[2] = iv * vel[2];
                vel[0] = sp * vel[0]; vel[1] = vel[1] * sp; vel[2] = sp * vel[2];
                for (int i = 0; i < 3; ++i) Clamp(vel[i], 0.01f);
                pc53::Rot(vel, M, wv);
            }
        }
    }
    if ((B(d, 0xA4) || 0.0f < F(d, 0x94)) && 0.0f < pc53::Len2D(wv)) {
        const float n = R((static_cast<double>(F(d, 0x9C)) * wv[1] + static_cast<double>(wv[0]) * F(d, 0x98))
                          + static_cast<double>(F(d, 0xA0)) * wv[2]);
        if (n < 0.0f) {
            wv[0] = wv[0] - F(d, 0x98) * n;
            wv[1] = wv[1] - F(d, 0x9C) * n;
            wv[2] = wv[2] - n * F(d, 0xA0);
        }
        pc53::Rot(wv, Minv, vel);
        d[0xA4] = 0;
    }
    for (int i = 0; i < 3; ++i) F(d, 0x7C + 4 * i) = (vel[i] - F(d, 0x70 + 4 * i)) / dt;
    pc53::Rot(&F(d, 0x7C), M, &F(d, 0x58));
    if (0.0f < F(d, 0xC0)) { const float t = F(d, 0xC0) - dt; F(d, 0xC0) = (0.0f <= t) ? t : 0.0f; }
}

#include <cstring>
// ======================================================================= B3 (logic-64): pose refresh (122 us/step at TRN3)
// BSP_Matrix_Multiply4x4 0x413920: thiscall(A = ecx, out, B), out = A * B (row-major 4x4), exe sum order per element.
BSP_REF_API void bsp_mat4mul_413920(const float* A, float* out, const float* B) {
    float r[16];
    for (int i = 0; i < 4; ++i) {
        const float a0 = A[4 * i], a1 = A[4 * i + 1], a2 = A[4 * i + 2], a3 = A[4 * i + 3];
        for (int j = 0; j < 4; ++j) r[4 * i + j] = ((a0 * B[j] + a1 * B[4 + j]) + a2 * B[8 + j]) + a3 * B[12 + j];
    }
    for (int k = 0; k < 16; ++k) out[k] = r[k];
}
// BSP_EntityPose_RefreshWorld 0x414DB0 (fastcall node): if dirty ([+C8] == 0): refresh the parent ([+3C]) first,
// world (+CC) = local (+74) * parent world, or = local when there is no parent; [+C8] = 1, [+10C] = 0.
// Here the nodes are given as `count` blocks of `stride` bytes with the parent as an index (-1 = none).
BSP_REF_API void bsp_refreshworld_414db0(uint8_t* nodes, int stride, const int* parent, int index) {
    uint8_t* n = nodes + stride * index;
    if (n[0xC8]) return;
    float tmp[16];
    const float* src = reinterpret_cast<const float*>(n + 0x74);
    if (parent[index] >= 0) {
        bsp_refreshworld_414db0(nodes, stride, parent, parent[index]);
        bsp_mat4mul_413920(reinterpret_cast<const float*>(n + 0x74), tmp, reinterpret_cast<const float*>(nodes + stride * parent[index] + 0xCC));
        src = tmp;
    }
    std::memcpy(n + 0xCC, src, 64);
    n[0xC8] = 1;
    n[0x10C] = 0;
}

// ----------------------------------------------------------------------- B3 at x87 PC53 (CW 027F, game worker threads)
// 0x413920 keeps the 4 products and 3 sums of an element in ST and stores once (fstp dword [eax+..]):
// in double the products of two floats are exact, each sum rounds to 53 bits like the x87.
BSP_REF_API void bsp_mat4mul_413920_pc53(const float* A, float* out, const float* B) {
    float r[16];
    for (int i = 0; i < 4; ++i) {
        const double a0 = A[4 * i], a1 = A[4 * i + 1], a2 = A[4 * i + 2], a3 = A[4 * i + 3];
        for (int j = 0; j < 4; ++j)
            r[4 * i + j] = static_cast<float>(((a0 * B[j] + a1 * B[4 + j]) + a2 * B[8 + j]) + a3 * B[12 + j]);
    }
    for (int k = 0; k < 16; ++k) out[k] = r[k];
}
BSP_REF_API void bsp_refreshworld_414db0_pc53(uint8_t* nodes, int stride, const int* parent, int index) {
    uint8_t* n = nodes + stride * index;
    if (n[0xC8]) return;
    float tmp[16];
    const float* src = reinterpret_cast<const float*>(n + 0x74);
    if (parent[index] >= 0) {
        bsp_refreshworld_414db0_pc53(nodes, stride, parent, parent[index]);
        bsp_mat4mul_413920_pc53(reinterpret_cast<const float*>(n + 0x74), tmp, reinterpret_cast<const float*>(nodes + stride * parent[index] + 0xCC));
        src = tmp;
    }
    std::memcpy(n + 0xCC, src, 64);
    n[0xC8] = 1;
    n[0x10C] = 0;
}
