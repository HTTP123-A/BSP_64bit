#pragma once
#include <stdint.h>
#include <cmath>

struct BspCoreLawLiftIn {
    uint32_t ramp_reset_eax;   // EAX cua 0x7BBC50(unit) (chi AL)
    float lift_ramp;           // ctl+90h
    float step;                // tham so step cua CoreLaw ([esp+5Ch] trong khuc)
    float body_vy, body_vz;    // ctl+40h, ctl+44h
    float q0;                  // [esp+14h] = 0x7D99C0() / class+184h (tinh truoc khuc)
    float level_flight;        // g 0xF8732C
    float lift_scale;          // ctl+9Ch
    float accel_cheat_mul;     // g 0xF873FC
    float dyn20, dyn2c;        // dyn(ctl+10h)+20h, +2Ch truoc khuc
    uint32_t extra_gravity;    // byte ctl+94h
    float lost_drag_timer;     // unit(ctl+8)+C3Ch
    float lost_drag_time;      // g 0xF87344
    float extra_gravity_mul;   // g 0xF87348
};
struct BspCoreLawLiftOut {
    float lift_ramp, dyn20, dyn2c;
};
struct BspCoreLawDragIn {
    float velocity[3], force[3];
    float body_vz, scale, timer, timer_limit, control, drag_call_result;
};
struct BspCoreLawDragOut {
    float force[3], speed;
};
struct BspCoreLawStartIn {
    uint32_t mode, enable_modifier, modifier_present;
    float second_arg, unit_bfc, class_1fc, speed_result, stall_speed;
    float throttle, thrust_result, unit_cc8, modifier_result;
    float dyn24, dyn94, dyn98, dyn9c, dyna0;
};
struct BspCoreLawStartOut {
    float dyn24, dyn94, dyn98, dyn9c, dyna0, speed_ratio;
    uint32_t early_exit;
};
struct BspCoreLawPostIn {
    float step, dyn64[3], dyn4c[3], dyn58[3], dyn7c[3], previous[3];
};
struct BspCoreLawPostOut {
    float ctl3c[3], ctl18[3], ctl54[3], ctl60[3], ctl30[3];
};
struct BspCoreLawDampingIn {
    float body_x, body_y, class174, class170, curve_result, unit908, dyn4, dyn8;
};
struct BspCoreLawDampingOut { float dyn4, dyn8; };
struct CoreLawTimerIn {
    uint32_t enabled, cached;
    float timer, altitude, speed, force;
};

namespace corelaw {

constexpr float kGravity = 9.81f;        // 0xCF9058, double = (double)9.81f
constexpr float kAoaMinSpeed = 0.1f;     // 0xD7A3A0, double = (double)0.1f
constexpr float kLiftMin = -2.0f;        // 0xCE7D7C
constexpr float kLiftMax = 2.0f;         // 0xCE3958
constexpr float kRampReset = 3.0f;       // 0xCE3854
constexpr float kRampMid = 6.0f;         // 0xCE6630
constexpr float kRampFast = 3.0f;        // 0xD7A2B0 (double 3.0)


inline float bsp_interp_clamped_419010(float x0, float y0, float x1, float y1, float x) {
    // 0x41901E FUCOMIP + LAHF/TEST AH,44h/JP: chi bang nhau co thu tu moi tra y0.
    if (x1 == x0) return y0;
    const float t = (x - x0) / (x1 - x0);
    const float v = (y1 - y0) * t + y0;          // 0x41905B FMULP, 0x41905D FADD, luu float
    const float hi = (y0 > y1) ? y0 : y1;        // 0x419065 FCOMI/JBE
    const float lo = (y1 > y0) ? y0 : y1;        // 0x419079 FCOMIP/JBE
    if (lo > v) return lo;                       // 0x419090
    if (v > hi) return hi;                       // 0x4190A9
    return v;
}

inline int32_t bsp_stall_warning_level_7c6e10(uint32_t gate_eax, float speed, float stall_spd,
                                                   float t22c, float t230) {
    if ((gate_eax & 0xFF) == 0) return 0;        // TEST AL,AL
    const float r = speed / stall_spd;           // FDIV + FSTP dword
    if (t22c > r) return 2;
    if (t230 > r) return 1;
    return 0;
}

inline void bsp_corelaw_lift_7db80d(const BspCoreLawLiftIn* in, BspCoreLawLiftOut* out) {
    // --- lift ramp, 0x7DB80D..0x7DB874 (unit != 0 luon dung: khuc trong luc doc unit+C3Ch)
    float ramp = in->lift_ramp;
    if ((in->ramp_reset_eax & 0xFF) != 0) {
        ramp = kRampReset;
    } else if (kRampReset > ramp) {
        ramp = ramp + in->step;
    } else if (kRampMid > ramp) {
        ramp = in->step * kRampFast + ramp;
    }

    // --- goc tan, 0x7DB875..0x7DB8B9: |vz| = vz neu vz > 0, nguoc lai -0.0 - vz
    const float vz = in->body_vz;
    const float speed = (vz > 0.0f) ? vz : (-0.0f - vz);
    const float aoa = (kAoaMinSpeed > speed) ? 0.0f : (-in->body_vy / vz);

    // --- he so nang, 0x7DB8BD..0x7DB90F
    const float q = in->q0 / in->level_flight * in->lift_scale;
    const float qq = (1.0f > q) ? q * q : 1.0f;
    const float coef = (1.0f + aoa) * qq;

    // --- kep [-2, 2], nhan AccelCheatMul, tran o ramp, 0x7DB913..0x7DB98D
    float c;
    if (kLiftMin > coef) c = kLiftMin;
    else if (coef > kLiftMax) c = kLiftMax;
    else c = coef;
    const float scaled = c * in->accel_cheat_mul;
    const float capped = (scaled > ramp) ? ramp : scaled;
    const float dyn20 = capped * kGravity + in->dyn20;

    // --- trong luc, 0x7DB990..0x7DBA2F. y0 = 1.0 con lai tren ngan x87 tu FLD1 cua khuc nang.
    const float g = bsp_interp_clamped_419010(0.0f, 1.0f, in->lost_drag_time, in->extra_gravity_mul,
                                              in->lost_drag_timer);
    float dyn2c = in->dyn2c - (in->accel_cheat_mul * kGravity) * g;
    if ((in->extra_gravity & 0xFF) != 0) {
        const float e = bsp_interp_clamped_419010(1.0f, 0.0f, 2.5f, 3.0f, in->lost_drag_timer);
        dyn2c = dyn2c - e * kGravity;
    }

    out->lift_ramp = ramp;
    out->dyn20 = dyn20;
    out->dyn2c = dyn2c;
}



inline void bsp_corelaw_drag_7dba32(const BspCoreLawDragIn* in, BspCoreLawDragOut* out) {
    const float* v = in->velocity;
    for (int i = 0; i < 3; ++i) out->force[i] = in->force[i];
    const float squared = (v[0]*v[0] + v[1]*v[1]) + v[2]*v[2];
    out->speed = squared > 1e-10 ? std::sqrt(squared) : 0.0f;
    if (!(out->speed > 0.001f)) return;
    const float timer_factor = bsp_interp_clamped_419010(0, 1, in->timer_limit, 0, in->timer);
    const float factor = bsp_interp_clamped_419010(-0.3f, timer_factor, 0.1f, 1, in->control);
    float magnitude = in->drag_call_result * factor;
    if (in->body_vz < 0) magnitude *= 5.0f;
    float drag[3];
    for (int i = 0; i < 3; ++i) {
        drag[i] = (v[i] / out->speed) * magnitude;
        out->force[i] += drag[i];
    }
    if (in->scale > 1) {
        const float extra = in->scale - 1;
        out->force[0] += drag[0] * extra;
        out->force[1] += (magnitude * 0.0f) * extra;
        out->force[2] += drag[2] * extra;
    }
}

inline float bsp_corelaw_ceiling_7dbe2e(float altitude, float ceiling, float coefficient,
                                             uint32_t installed, uint32_t matches_vtable,
                                             uint32_t class_addr, uint32_t jet) {
    if (installed && matches_vtable && class_addr >= 0x10000 && (jet & 0xff)) ceiling = 5000.0f;
    // Two stores, as the exe. volatile: MSVC x86 does this float return on the x87 with no store in between, so on a
    // PC53 thread (alt - ceiling) kept 53 bits and the force differed from the exe (review_corelaw_pc53, 09/12).
    const volatile float below = altitude - ceiling;
    const volatile float force = below * -coefficient;
    return force;
}

inline void bsp_corelaw_apply_ceiling(float force, float ratio, float* dyn2c, float* dyn0c) {
    if (force < 0) {
        *dyn2c += force;
        *dyn0c += bsp_interp_clamped_419010(1.5f, 1, 0.5f, 0, ratio) * force;
    }
}

inline void bsp_corelaw_start_7db680(const BspCoreLawStartIn* in, BspCoreLawStartOut* out) {
    *out = {in->dyn24, in->dyn94, in->dyn98, in->dyn9c, in->dyna0, 0.0f, 0};
    if (in->mode == 1) {
        if (in->second_arg == 0) {
            out->early_exit = 1;
            return;
        }
        out->dyn94 = -(in->unit_bfc - in->class_1fc);
        out->dyn98 = 0;
        out->dyn9c = 1;
        out->dyna0 = 0;
    }
    out->speed_ratio = in->speed_result / in->stall_speed;
    if (in->throttle > 0.01f) {
        const float modifier = in->enable_modifier && in->modifier_present ? in->modifier_result : 1.0f;
        out->dyn24 += modifier * (in->unit_cc8 * in->thrust_result);
    }
}

inline void bsp_corelaw_post_7dc6eb(const BspCoreLawPostIn* in, BspCoreLawPostOut* out) {
    for (int i = 0; i < 3; ++i) {
        out->ctl3c[i] = in->dyn64[i];
        out->ctl18[i] = in->dyn4c[i];
        out->ctl54[i] = in->dyn58[i];
        out->ctl60[i] = in->dyn7c[i];
        if (in->step >= 0.25f) {
            out->ctl30[i] = in->dyn4c[i];
        } else {
            const float next = in->dyn4c[i] * in->step;
            const float prior = in->previous[i] * (0.25f - in->step);
            out->ctl30[i] = (prior + next) * 4.0f;
        }
    }
}

inline void bsp_corelaw_damping_7dbd37(const BspCoreLawDampingIn* in, BspCoreLawDampingOut* out) {
    out->dyn4 = in->curve_result * (-in->body_x * in->class174) + in->dyn4;
    const float lateral = in->curve_result * (-in->body_y * in->class170) + in->dyn8;
    const float limit = bsp_interp_clamped_419010(0.5f, 1, 20, 100, in->unit908);
    if (-limit > lateral) out->dyn8 = -limit;
    else if (lateral > limit) out->dyn8 = limit;
    else out->dyn8 = lateral;
}

inline float bsp_corelaw_timer(const CoreLawTimerIn* in, uint32_t* refresh) {
    *refresh = 0;
    if (!in->enabled || !(in->timer > 1.0f)) return in->force;
    *refresh = !in->cached;
    const float curve = bsp_interp_clamped_419010(-8.0f, 10.0f, -1.0f, 1.0f, in->altitude);
    const float damping = in->speed * curve;
    const float remaining = in->timer - 1.0f;
    return in->force - damping * (remaining < 1.0f ? remaining : 1.0f);
}

// 0 skips the ceiling block, 1 enters directly, 2 refreshes the transform first.
inline uint32_t bsp_corelaw_ceiling_entry(uint32_t mode, uint32_t cached) {
    if (mode) return 0;
    return cached ? 1 : 2;
}

inline float bsp_corelaw_control_scale(float input, float floor_value, float scale) {
    const float threshold = 0.6f - input * 26.0f;
    return scale * (floor_value > threshold ? floor_value : threshold);
}

} // namespace corelaw

// ----------------------------------------------------------------------- x87 PC53 (CW 027F, game worker threads)
// Same functions as above, following the asm (corelaw_steps.inc is the instruction-level copy). The x87 keeps 53 bits
// between stores: a chain of ST ops is done in double and rounded to float only at `fstp dword`. A single op on
// float operands gives the same bits either way (53 >= 2*24+2), so only the chains below differ from PC24.
namespace corelaw53 {
using corelaw::kGravity;
inline float R(double x) { return static_cast<float>(x); }

// 0x419010: t = (x - x0) / (x1 - x0) and v = (y1 - y0) * t + y0 stay in ST; v is stored at 0x41905F.
inline float bsp_interp_clamped_419010(float x0, float y0, float x1, float y1, float x) {
    if (x1 == x0) return y0;
    const double t = (static_cast<double>(x) - x0) / (static_cast<double>(x1) - x0);
    const float v = R((static_cast<double>(y1) - y0) * t + y0);
    const float hi = (y0 > y1) ? y0 : y1;
    const float lo = (y1 > y0) ? y0 : y1;
    if (lo > v) return lo;
    if (v > hi) return hi;
    return v;
}

inline void bsp_corelaw_lift_7db80d(const BspCoreLawLiftIn* in, BspCoreLawLiftOut* out) {
    float ramp = in->lift_ramp;
    if ((in->ramp_reset_eax & 0xFF) != 0) {
        ramp = corelaw::kRampReset;
    } else if (corelaw::kRampReset > ramp) {
        ramp = ramp + in->step;
    } else if (corelaw::kRampMid > ramp) {
        ramp = R(static_cast<double>(in->step) * 3.0 + ramp);                 // 0x7DB862..86F (qword 3.0)
    }
    const float vz = in->body_vz;
    const float speed = (vz > 0.0f) ? vz : (-0.0f - vz);
    const float aoa = (corelaw::kAoaMinSpeed > speed) ? 0.0f : (-in->body_vy / vz);
    const float q = in->q0 / in->level_flight * in->lift_scale;              // two stores ([esp+30h], [esp+18h])
    const float qq = (1.0f > q) ? q * q : 1.0f;                              // stored at [esp+30h]
    const float coef = R((1.0 + static_cast<double>(aoa)) * qq);             // 0x7DB8F1: 1 + aoa stays in ST
    float c;
    if (corelaw::kLiftMin > coef) c = corelaw::kLiftMin;
    else if (coef > corelaw::kLiftMax) c = corelaw::kLiftMax;
    else c = coef;
    const float scaled = c * in->accel_cheat_mul;
    const float capped = (scaled > ramp) ? ramp : scaled;
    const double g981 = static_cast<double>(kGravity);                       // qword 0xCF9058 = (double)9.81f
    const float dyn20 = R(static_cast<double>(capped) * g981 + in->dyn20);   // 0x7DB97E..98B
    const float g = bsp_interp_clamped_419010(0.0f, 1.0f, in->lost_drag_time, in->extra_gravity_mul,
                                              in->lost_drag_timer);
    // 0x7DB9C9: dyn2c (kept as qword) - g * (cheat * 9.81), one store
    float dyn2c = R(static_cast<double>(in->dyn2c) - static_cast<double>(g) * (static_cast<double>(in->accel_cheat_mul) * g981));
    if ((in->extra_gravity & 0xFF) != 0) {
        const float e = bsp_interp_clamped_419010(1.0f, 0.0f, 2.5f, 3.0f, in->lost_drag_timer);
        dyn2c = R(static_cast<double>(dyn2c) - static_cast<double>(e) * g981);   // 0x7DBA25
    }
    out->lift_ramp = ramp;
    out->dyn20 = dyn20;
    out->dyn2c = dyn2c;
}

inline void bsp_corelaw_drag_7dba32(const BspCoreLawDragIn* in, BspCoreLawDragOut* out) {
    const float* v = in->velocity;
    for (int i = 0; i < 3; ++i) out->force[i] = in->force[i];
    const double x = v[0], y = v[1], z = v[2];
    const float squared = R((y * y + x * x) + z * z);                        // 0x7DBA4F..0x7DBA69, one store
    out->speed = squared > 1e-10 ? R(std::sqrt(static_cast<double>(squared))) : 0.0f;   // 0xBF7030 fsqrt, fstp dword
    if (!(out->speed > 0.001f)) return;
    const float timer_factor = bsp_interp_clamped_419010(0, 1, in->timer_limit, 0, in->timer);
    const float factor = bsp_interp_clamped_419010(-0.3f, timer_factor, 0.1f, 1, in->control);
    float magnitude = in->drag_call_result * factor;
    if (in->body_vz < 0) magnitude *= 5.0f;
    float drag[3];
    for (int i = 0; i < 3; ++i) {
        drag[i] = (v[i] / out->speed) * magnitude;                            // quotient and product each stored
        out->force[i] += drag[i];
    }
    if (in->scale > 1) {
        const float extra = in->scale - 1;
        out->force[0] += drag[0] * extra;
        out->force[1] += (magnitude * 0.0f) * extra;
        out->force[2] += drag[2] * extra;
    }
}

// 0x7DBE2E: (altitude - ceiling) stored, * -coefficient stored: single ops, same as PC24.
inline float bsp_corelaw_ceiling_7dbe2e(float altitude, float ceiling, float coefficient, uint32_t installed,
                                        uint32_t matches_vtable, uint32_t class_addr, uint32_t jet) {
    return corelaw::bsp_corelaw_ceiling_7dbe2e(altitude, ceiling, coefficient, installed, matches_vtable,
                                               class_addr, jet);
}

inline void bsp_corelaw_apply_ceiling(float force, float ratio, float* dyn2c, float* dyn0c) {
    if (force < 0) {
        *dyn2c += force;
        const float k = bsp_interp_clamped_419010(1.5f, 1, 0.5f, 0, ratio);
        *dyn0c = R(static_cast<double>(k) * force + *dyn0c);                 // 0x7DBE9B..0x7DBEA2, one store
    }
}

inline void bsp_corelaw_damping_7dbd37(const BspCoreLawDampingIn* in, BspCoreLawDampingOut* out) {
    const float a = -in->body_x * in->class174;                              // [esp+34h]
    const float b = -in->body_y * in->class170;                              // [esp+2Ch]
    const double curve = in->curve_result;                                   // stored float [esp+40h]
    out->dyn4 = R(curve * a + in->dyn4);                                     // 0x7DBD70..0x7DBD7C
    const float lateral = R(curve * b + in->dyn8);                           // 0x7DBD82..0x7DBD8E
    const float limit = bsp_interp_clamped_419010(0.5f, 1, 20, 100, in->unit908);
    if (-limit > lateral) out->dyn8 = -limit;
    else if (lateral > limit) out->dyn8 = limit;
    else out->dyn8 = lateral;
}

// 0x7DBC77: curve and speed*curve are kept as qwords ([esp+28h]); force - min(t-1, 1) * (speed*curve), one store.
inline float bsp_corelaw_timer(const CoreLawTimerIn* in, uint32_t* refresh) {
    *refresh = 0;
    if (!in->enabled || !(in->timer > 1.0f)) return in->force;
    *refresh = !in->cached;
    const float curve = bsp_interp_clamped_419010(-8.0f, 10.0f, -1.0f, 1.0f, in->altitude);
    const double damping = static_cast<double>(in->speed) * curve;
    const float remaining = in->timer - 1.0f;
    const float m = remaining < 1.0f ? remaining : 1.0f;                     // 0x415510 returns a float
    return R(static_cast<double>(in->force) - m * damping);
}

// 0x7DBEB7: 0.6 - input * 26.0 (two qwords) in ST, one store.
inline float bsp_corelaw_control_scale(float input, float floor_value, float scale) {
    const float threshold = R(static_cast<double>(0.6f) - static_cast<double>(input) * 26.0);
    return scale * (floor_value > threshold ? floor_value : threshold);
}

} // namespace corelaw53
