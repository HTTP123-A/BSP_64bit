// ship_motion.cpp - port 0x92E8C0 (lai: bo lai tre, yaw rate, chong lat) va 0x92D300 (toc do doc),
// cung cac ham phu 0x42AC60, 0x42CF10, 0x825DE0, 0x825EC0. Khop bit o x87 PC24 (xem ship_hydro.cpp).
#include "bsp_ship.h"

#include <cmath>
#include <cstring>

namespace {
inline float absf_bits(float x) { uint32_t u; std::memcpy(&u, &x, 4); u &= 0x7FFFFFFFu; std::memcpy(&x, &u, 4); return x; }

// 0x42AC60: *cur tien ve target toi da step
inline float slew(float cur, float target, float step) {
    const float gap = absf_bits(cur - target);
    if (step > gap) return target;
    if (!(target <= cur)) return cur + step;          // FCOMPIP ... JBE
    return cur - step;
}

// 0x42CF10: asin(x) = 2*atan(x/(1+sqrt(1-x*x))), kep +-pi/2
inline float asin_42cf10(float x, BspsAtanFn at, void* ctx) {
    if (x > 1.0f) return 1.5707963705062866f;          // 0xCE3C64
    if (-1.0f > x) return -1.5707963705062866f;        // 0xCE3CCC
    const float t = x * x;
    const float u = 1.0f - t;
    const float s = std::sqrt(u);                      // CRT 0xBF7030
    const float q = x / (s + 1.0f);                    // FADD qword 1.0 ; FDIVR qword x
    const float a = at ? at(ctx, q) : (float)std::atan((double)q);
    return a + a;
}

// 0x825DE0: yaw rate muc tieu
inline float yaw_target(float rate, const BspsSteerIn* in) {
    if (!(0.0f < in->unit_1030)) return rate;          // COMISS 0, [1030h] ; JB
    const float a = absf_bits(rate);
    const float g = in->g220;
    if (a >= g || std::isnan(a) || std::isnan(g)) {    // FCOMPI ; JAE (CF=0: >= hoac ...)
        if (a >= g) return rate;
    }
    const float m = (g - a) * in->g224;
    const float b = (m > a) ? a : m;                   // FCOMPI m, a ; JBE
    const float r = b * in->unit_1030;
    if (!(rate < 0.0f)) return r + rate;               // COMISS rate, 0 ; JB
    return rate - r;
}
}  // namespace

extern "C" void bsps_steer(const BspsSteerIn* in, BspsYawFn yaw, BspsAtanFn at, void* ctx, BspsSteerOut* o) {
    const float step = in->dt * 0.5f;                                   // 0x92E8C3 (qword 0.5)
    const float rud = slew(in->rudder, in->to_turn, step);              // 0x92E8EF
    const float* b = in->body;
    const float r0x = b[0], r0y = b[1], r0z = b[2], r1x = b[3], r1y = b[4], r1z = b[5], r2x = b[6], r2y = b[7], r2z = b[8];
    const float wx = in->w[0], wy = in->w[1], wz = in->w[2];
    const float rate = -yaw(ctx, rud);                                  // 0x92E950 + FCHS
    const float yt = yaw_target(rate, in);                              // 0x92E966
    float rate1 = (r1y * wy + wx * r1x) + r1z * wz;                     // 0x92E96F
    const float rate2 = (r2y * wy + wx * r2x) + r2z * wz;               // 0x92E99B
    float rate0 = (r0y * wy + wx * r0x) + r0z * wz;                     // 0x92E9B5
    if (in->kind0e) {
        const float a = asin_42cf10(r2y, at, ctx);                      // 0x92E9E9
        const float aa = (a > 0.0f) ? a : (-0.0f - a);
        if (aa > 0.2617993950843811f) {                                 // 0xD05AA8
            const int s = (0.0f > a) ? -1 : ((a > 0.0f) ? 1 : 0);
            const float e = (float)((double)s * 0.26179938779914941) - a;   // FILD * qword 0xD19628, FSUBRP
            rate0 = rate0 - e * (in->dt * 10.0f);                       // 0x92EA5F..6B
        }
    }
    const float maxStep = in->dt + in->dt;                              // 0x92EA79
    const float gap = absf_bits(rate1 - yt);
    if (maxStep > gap) rate1 = yt;
    else if (!(yt <= rate1)) rate1 = rate1 + maxStep;
    else rate1 = rate1 - maxStep;
    // 0x92EAD3..0x92EB8B: w' = ((row1*rate1) + (row2*rate2)) + row0*rate0
    o->w[0] = (r1x * rate1 + r2x * rate2) + r0x * rate0;
    o->w[1] = (r1y * rate1 + r2y * rate2) + r0y * rate0;
    o->w[2] = (r1z * rate1 + r2z * rate2) + r0z * rate0;
    o->rudder = rud;
    o->yaw_rate = rate;
    o->yaw_target = yt;
}

extern "C" void bsps_axial(const BspsAxialIn* in, BspsAxialOut* o) {
    const float* b = in->body;
    const float r2x = b[6], r2y = b[7], r2z = b[8];
    const float vx = in->v[0], vy = in->v[1], vz = in->v[2];
    const float len = std::sqrt((r2x * r2x + 0.0f * 0.0f) + r2z * r2z);   // 0x92D32C..0x92D363
    const float fx = r2x / len, fy = 0.0f / len, fz = r2z / len;
    const float vf = (vx * fx + vy * fy) + fz * vz;                     // 0x92D398..0x92D3C6
    const float px = fx * vf, py = fy * vf, pz = vf * fz;
    const float rx = vx - px, ry = vy - py, rz = vz - pz;
    const float pa = (r2y > 0.0f) ? r2y : (-0.0f - r2y);                // 0x92D402 (COMISS > 0)
    const float tgt = (1.0f - pa) * in->target;                         // 0x92D438
    float retard = in->retard;                                          // 0x825EC0
    if (in->unit_1038 > 0.0f) retard = ((in->g228 - 1.0f) * in->unit_1038 + 1.0f) * retard;
    float acc;
    if (vf > tgt) {                                                     // FCOMI vf, tgt ; JBE
        const float av = (vf > 0.0f) ? vf : (-0.0f - vf);
        if (3.0f > av) acc = in->accel + in->accel;                     // 0xCE3854, FADD ST,ST
        else if (vf > 0.0f) acc = retard;
        else acc = in->accel;
    } else {
        acc = (0.0f > vf) ? retard : in->accel;
    }
    const float maxStep = acc * in->dt;
    const float gap = absf_bits(vf - tgt);
    float nv;
    if (maxStep > gap) nv = tgt;
    else if (!(tgt <= vf)) nv = vf + maxStep;
    else nv = vf - maxStep;
    o->v[0] = fx * nv + rx;                                             // 0x92D538..0x92D584
    o->v[1] = nv * fy + ry;
    o->v[2] = nv * fz + rz;
    o->speed_fwd = vf;
    o->accel_used = acc;
}
