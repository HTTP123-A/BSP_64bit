#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// ci_modes.h - big camera modes of the camera/input cluster (port_camera_input_1211 round 2, claude3, 11/12/2026). CHUA THU trong game.
// Translated from the exe listing (capstone, tools\cidis.py / c.py). x87 stack values that the exe never stores are kept
// in double (PC53 view); every fstp to a float slot rounds to float (PC24 per-op rounding differs by a few ulp: threshold rule 11/12).
#pragma once
#include "ci_camera.h"

namespace ci {
namespace k {
constexpr double dPi = 3.1415927410125732, d2Pi = 6.2831854820251465;   // qword constants CE3D28 / CE3828 (float pi as double)
// 00419010 stdcall(a0, a1, a2, a3, x) -> st0: a0 == a2 ? a1 : clamp(a1 + (a3 - a1) * (x - a0) / (a2 - a0)) into [min, max](a1, a3)
inline float InterpolateClamped(float a0, float a1, float a2, float a3, float x) {
    if (a2 == a0) return a1;
    const float r = float((double(a3) - a1) * ((double(x) - a0) / (double(a2) - a0)) + a1);
    const float hi = a1 > a3 ? a1 : a3, lo = a3 > a1 ? a1 : a3;
    if (lo > r) return lo;
    if (r > hi) return hi;
    return r;
}
// 00415550 fastcall(a*, b*) -> st0: *a > *b ? *a : *b
inline float MaxFloat(float a, float b) { return a > b ? a : b; }
// c + (t - c) * k, rounded to the float slot
inline float Approach(float c, double t, double k) { const Reg r; return float(r(double(c) + r(r(t - c) * k))); }
// wrap into [-pi, pi] once (the exe compares against the qword constants)
inline float WrapOnce(float d) {
    if (-dPi > d) return float(d + d2Pi);
    if (d > dPi) return float(d - d2Pi);
    return d;
}
}  // namespace k

enum : u32 { kGameTuning = int(::game::exe::fn::settings::tuning) };
template <class E> double rd(E& e, u32 a) { const uint64_t q = uint64_t(e.r32(a)) | uint64_t(e.r32(a + 4)) << 32; double d; std::memcpy(&d, &q, 8); return d; }

// 0042F800 thiscall(chaseCam, dt), ret 4: plane chase camera offsets / roll (plane = [cam+388h], tuning = GameTuning singleton).
//  +39C..+3A8 offset targets (lerp by tuning rates), +3B0..+3BC smoothed offsets, +3C0 extra pitch, +3C4/+3CC yaw (wrapped),
//  +3C8/+3D0 roll, +3D4/+3DC and +3D8/+3E0 pitch pairs, +3E8 turn rate, +3EC rate floor, +3F0 "free look" flag.
template <class E> void PlaneChaseUpdateOffsets_42F800(E& e, u32 s, float dtf) {
    using namespace k;
    const double dt = dtf;
    u32 p = e.r32(s + 0x388);
    const float A = -e.rf(p + 0xB54), n50 = -e.rf(p + 0xB50), b58 = e.rf(p + 0xB58);
    const u32 t = e.call(kGameTuning, 0);
    p = e.r32(s + 0x388);
    const float T80 = e.rf(t + 0x80);
    if (p) {
        const u32 mode = e.r32(p + 0x900);
        if (mode == 4 || mode == 5) {
            const float x = e.rf(p + 0x9B4);
            if (3.0f > x) {
                const float r = InterpolateClamped(1.0f, e.rf(int(::game::exe::var::rdata::rdata_CE3D30)), 4.0f, 0.0f, x);
                const float v = float(double(r) * e.rf(e.r32(p + 0x538) + 0x200));
                e.wf(s + 0x3EC, MaxFloat(e.rf(s + 0x3EC), v));
            }
        }
    }
    const float x1 = e.rf(s + 0x3E8);
    const float absv = x1 > 0.0f ? x1 : -0.0f - x1;
    const float x2 = e.rf(s + 0x3EC);
    const float L14 = x1;
    float L10 = x1;
    if (x2 > 0.0f && 1.0f > absv) L10 = float((1.0 - absv) * x2 + x1);
    auto T = [&](u32 o) { return double(e.rf(t + o)); };
    auto S = [&](u32 o) { return e.rf(s + o); };
    e.wf(s + 0x39C, Approach(S(0x39C), T(0x54) * n50, T(0x58) * dt));
    e.wf(s + 0x3A0, Approach(S(0x3A0), T(0x5C) * b58 - T(0x6C) * n50, T(0x60) * dt));
    e.wf(s + 0x3A4, Approach(S(0x3A4), -T(0x64) * A + S(0x3C0), T(0x68) * dt));
    e.wf(s + 0x3A8, Approach(S(0x3A8), double(e.rf(p + 0xB28)) * T(0x74), T(0x78) * dt));
    e.wf(s + 0x3B0, Approach(S(0x3B0), S(0x39C), T(0x58) * dt));
    e.wf(s + 0x3B4, Approach(S(0x3B4), S(0x3A0), T(0x60) * dt));
    e.wf(s + 0x3B8, Approach(S(0x3B8), S(0x3A4), T(0x68) * dt));
    e.wf(s + 0x3BC, Approach(S(0x3BC), S(0x3A8), T(0x78) * dt));
    const double k3 = dt * 3.0, kr = dt * T80;
    if (e.r8(s + 0x3F0)) {
        bool dl = false;
        const u32 m2 = e.r32(p + 0x970);
        if (m2 != 0x12) {
            const double deg = L14 / dPi * 180.0;
            const float t13c = e.rf(t + 0x13C);
            if (double(t13c) >= deg) {
                if (m2 == 0xA) {
                    const bool al = e.vb(p, 0x5C, {0x16});
                    e.wf(s + 0x3C0, e.rf(t + (al ? 0x14C : 0x148)));
                    e.wf(s + 0x3D8, Approach(S(0x3D8), T(al ? 0x154 : 0x150), 3.0 * dt));
                    dl = true;
                } else {
                    const float v = float((t13c - deg) * T(0x144));
                    const float T140 = e.rf(t + 0x140);
                    const float m = T140 > v ? v : T140;
                    e.wf(s + 0x3C0, -0.0f - m);
                }
            }
        }
        e.wf(s + 0x3D4, Approach(S(0x3D4), -S(0x3E4), k3));
        if (!dl) e.wf(s + 0x3D8, Approach(S(0x3D8), -double(L10), k3));
        e.wf(s + 0x3C4, Approach(S(0x3C4), 0.0, k3));
        e.wf(s + 0x3C8, Approach(S(0x3C8), 0.0, k3));
    } else {
        e.wf(s + 0x3C0, 0.0f);
        e.wf(s + 0x3D4, Approach(S(0x3D4), 0.0, k3));
        e.wf(s + 0x3D8, Approach(S(0x3D8), 0.0, k3));
        const float tt = -S(0x3E4), c = S(0x3C4);
        double tv = tt;
        if (double(tt) - c > dPi) tv = float(tt - d2Pi);
        else if (double(c) - tt > dPi) tv = float(tt + d2Pi);
        const float v = Approach(c, tv, kr);
        e.wf(s + 0x3C8, Approach(S(0x3C8), -double(L10), kr));
        const float r = float(std::fmod(double(v), d2Pi));
        e.wf(s + 0x3C4, WrapOnce(r));
    }
    e.wf(s + 0x3DC, Approach(S(0x3DC), S(0x3D4), k3));
    e.wf(s + 0x3E0, Approach(S(0x3E0), S(0x3D8), k3));
    const float d = WrapOnce(float(double(S(0x3C4)) - S(0x3CC)));
    const float d2 = float(d + (0.0 - d) * kr);
    const float w = float(double(d2) + S(0x3CC));
    e.wf(s + 0x3CC, WrapOnce(float(std::fmod(double(w), d2Pi))));
    e.wf(s + 0x3D0, Approach(S(0x3D0), S(0x3C8), kr));
}

// 0042B260 thiscall(v3*): normalize in place; |v|^2 <= 1e-10 -> divide by 1e-5 instead (len sum order (y*y + x*x) + z*z)
template <class E> void NormalizeWithFloor_42B260(E& e, u32 v) {
    const float x = e.rf(v), y = e.rf(v + 4), z = e.rf(v + 8);
    const Reg r;
    const float l2 = float(r(r(r(double(y) * y) + r(double(x) * x)) + r(double(z) * z)));
    const float len = double(l2) > 1e-10 ? float(std::sqrt(double(l2))) : float(1e-05);
    e.wf(v, float(double(x) / len)); e.wf(v + 4, float(double(y) / len)); e.wf(v + 8, float(double(z) / len));
}
enum : u32 { kRefreshWorld = ::game::exe::fn::entity::refreshWorld, kInvalidatePose = ::game::exe::fn::entity::forgetWorld, kSpatialIndex = ::game::exe::fn::hit::space, kQuerySegment = ::game::exe::fn::hit::lineThroughTree,
             kOrthonormalizeRows = int(::game::exe::fn::math::makeSquare) };
template <class E> void EnsureWorld(E& e, u32 ent) { if (!e.r8(ent + 0xC8)) e.call(kRefreshWorld, ent); }
// tail shared by the camera-mode steps: invalidate the child poses, refresh, publish the pose to the camera (vt +34h)
template <class E> void ModePublishPose(E& e, u32 s) {
    e.w8(s + 0xC8, 0); e.w8(s + 0x10C, 0);
    for (u32 c = e.r32(s + 0x48); c; c = e.r32(c + 0x44)) e.call(kInvalidatePose, c);
    EnsureWorld(e, s);
    e.v(e.r32(s + 0x1BC), 0x34, {s + 0xCC});
}

// 00430020 thiscall(torpCam, dt), ret 4: torpedo view camera. Target [cam+398h] (torpedo) or none (keep looking along +94h).
//  Fixed 0.03 s sub-steps: rate a = step*0.08/0.03; position +A4h chases +3A8h (lerp a; height 0.04), which chases the point
//  30 m behind the torpedo (>= 3 m above water, >= hit height + 4 under the segment start..target); look dir +3B4h, up +3C0h.
//  Rows: +84h up, +94h forward, +A4h position (basis at +74h, re-orthonormalized by 0085DC80).
template <class E> void TorpedoCamStep_430020(E& e, u32 s, float dt) {
    using namespace k;
    float Lx, Ly, Lz;   // goal point (base frame +24h..+2Ch)
    u32 t = e.r32(s + 0x398);
    const u32 mk = e.mark(), dir = e.local(16);
    if (t) {
        EnsureWorld(e, t);
        Lx = e.rf(t + 0xFC); Ly = e.rf(t + 0x100); Lz = e.rf(t + 0x104);
        e.wf(s + 0x39C, Lx); e.wf(s + 0x3A0, Ly); e.wf(s + 0x3A4, Lz);
        t = e.r32(s + 0x398);
        EnsureWorld(e, t);
        e.wf(dir, e.rf(t + 0xEC)); e.wf(dir + 4, 0.0f); e.wf(dir + 8, e.rf(t + 0xF4));
        NormalizeWithFloor_42B260(e, dir);
        const double back = e.rf(int(::game::exe::var::data::data_E08080));
        Lx = float(Lx - float(e.rf(dir) * back)); Ly = float(Ly - float(back * e.rf(dir + 4))); Lz = float(Lz - float(back * e.rf(dir + 8)));
        Ly = 0.0f > Ly ? e.rf(int(::game::exe::var::data::data_E08084)) : float(double(Ly) + e.rf(int(::game::exe::var::data::data_E08084)));
    } else {
        Lx = e.rf(s + 0x39C); Lz = e.rf(s + 0x3A4);
        e.wf(dir, e.rf(s + 0x94)); e.wf(dir + 4, 0.0f); e.wf(dir + 8, e.rf(s + 0x9C));
        NormalizeWithFloor_42B260(e, dir);
        Lx = float(Lx - float(e.rf(dir) * 100.0)); Lz = float(Lz - float(e.rf(dir + 8) * 100.0));
        Ly = e.rf(int(::game::exe::var::rdata::rdata_CE38C8));
    }
    if (dt > 0.0f) {
        const float kStep = e.rf(int(::game::exe::var::data::data_E08074));
        float rem = dt;
        do {
            const float step = rem > kStep ? kStep : rem;
            const float a = float(double(e.rf(int(::game::exe::var::data::data_E08078))) * step / kStep);
            const float A4 = e.rf(s + 0xA4), A8 = e.rf(s + 0xA8), AC = e.rf(s + 0xAC);
            const u32 rec = e.local(0x58), seg = e.local(0x18);
            HitRecordReset_470470(e, rec);
            e.wf(seg, A4); e.wf(seg + 4, e.rf(int(::game::exe::var::data::data_E08084))); e.wf(seg + 8, AC);                       // start
            e.wf(seg + 12, e.rf(s + 0x39C)); e.wf(seg + 16, e.rf(s + 0x3A0)); e.wf(seg + 20, e.rf(s + 0x3A4));   // end
            const u32 sp = e.call(kSpatialIndex, 0);
            if (u8(e.call(kQuerySegment, sp, {seg, seg + 12, 0, rec, 0}))) {
                if (const u32 h = e.r32(rec + 0x38)) {
                    const u32 ent = e.r32(rec);
                    EnsureWorld(e, ent);
                    const float top = float(double(e.rf(e.r32(h + 0x24) + 4)) + e.rf(ent + 0x100) + 4.0);
                    if (top > Ly) Ly = top;
                }
            }
            const float n3a8 = Approach(e.rf(s + 0x3A8), Lx, a); e.wf(s + 0x3A8, n3a8);
            const double k04 = e.rf(int(::game::exe::var::data::data_E0807C));
            const float n3ac = Approach(e.rf(s + 0x3AC), Ly, k04); e.wf(s + 0x3AC, n3ac);
            const float n3b0 = Approach(e.rf(s + 0x3B0), Lz, a); e.wf(s + 0x3B0, n3b0);
            const float f94 = e.rf(s + 0x94), f98 = e.rf(s + 0x98), f9c = e.rf(s + 0x9C);
            const float u84 = e.rf(s + 0x84), u88 = e.rf(s + 0x88), u8c = e.rf(s + 0x8C);
            const float nA4 = Approach(A4, n3a8, a), nA8 = Approach(A8, n3ac, k04), nAC = Approach(AC, n3b0, a);
            e.wf(seg, e.rf(s + 0x39C));
            float ty = e.rf(s + 0x3A0);
            e.wf(seg + 4, 0.0f > ty ? e.rf(int(::game::exe::var::data::data_E08084)) : ty + e.rf(int(::game::exe::var::data::data_E08084)));
            e.wf(seg + 8, e.rf(s + 0x3A4));
            e.wf(seg, e.rf(seg) - nA4); e.wf(seg + 4, e.rf(seg + 4) - nA8); e.wf(seg + 8, e.rf(seg + 8) - nAC);
            NormalizeWithFloor_42B260(e, seg);
            float lx = e.rf(seg) - e.rf(s + 0x3B4), ly = e.rf(seg + 4) - e.rf(s + 0x3B8), lz = e.rf(seg + 8) - e.rf(s + 0x3BC);
            lx = lx * a; ly = ly * a; lz = lz * a;
            e.wf(s + 0x3B4, lx + e.rf(s + 0x3B4)); e.wf(s + 0x3B8, e.rf(s + 0x3B8) + ly); e.wf(s + 0x3BC, e.rf(s + 0x3BC) + lz);
            float dx = e.rf(s + 0x3B4) - f94, dy = e.rf(s + 0x3B8) - f98, dz = e.rf(s + 0x3BC) - f9c;
            dx = dx * a; dy = dy * a; dz = dz * a;
            const float fx = f94 + dx, fy = f98 + dy, fz = f9c + dz;
            float ux = 0.0f - e.rf(s + 0x3C0), uy = 1.0f - e.rf(s + 0x3C4), uz = 0.0f - e.rf(s + 0x3C8);
            ux = ux * a; uy = uy * a; uz = uz * a;
            e.wf(s + 0x3C0, ux + e.rf(s + 0x3C0)); e.wf(s + 0x3C4, e.rf(s + 0x3C4) + uy); e.wf(s + 0x3C8, e.rf(s + 0x3C8) + uz);
            float vx = e.rf(s + 0x3C0) - u84, vy = e.rf(s + 0x3C4) - u88, vz = e.rf(s + 0x3C8) - u8c;
            vx = vx * a; vy = vy * a; vz = vz * a;
            e.wf(s + 0xA4, nA4); e.wf(s + 0xA8, nA8); e.wf(s + 0xAC, nAC);
            e.wf(s + 0x94, fx); e.wf(s + 0x98, fy); e.wf(s + 0x9C, fz);
            e.wf(s + 0x8C, u8c + vz); e.wf(s + 0x84, u84 + vx); e.wf(s + 0x88, u88 + vy);
            e.call(kOrthonormalizeRows, s + 0x74);
            HitRecordDestroy_4704B0(e, rec);
            e.release(dir + 16);
            rem = float(double(rem) - kStep);
        } while (rem > 0.0f);
    }
    e.release(mk);
    ModePublishPose(e, s);
}

// ---- matrix leaves (row-major 4x4 floats)
// 004134F0 thiscall(dst, src) ret 4 -> eax dst
template <class E> u32 MatCopy_4134F0(E& e, u32 dst, u32 src) { for (u32 i = 0; i < 64; i += 4) e.w32(dst + i, e.r32(src + i)); return dst; }
// 00413920 thiscall(A, out, B) ret 8: out = A * B (sum order (a1*b4j + a0*b0j) + a2*b8j + a3*b12j)
template <class E> u32 MatMul_413920(E& e, u32 A, u32 out, u32 Bm) {
    float a[16], b[16], o[16]; e.rm(A, a); e.rm(Bm, b);
    const Reg r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            o[i * 4 + j] = float(r(r(r(r(double(a[i * 4 + 1]) * b[4 + j]) + r(double(a[i * 4]) * b[j])) + r(double(a[i * 4 + 2]) * b[8 + j])) + r(double(a[i * 4 + 3]) * b[12 + j])));
    e.wm(out, o); return out;
}
// 00B646E0 / 00B64640 fastcall(out, float* angle) -> eax out: rotation about Y / X (sin, cos rounded to float)
template <class E> u32 MatRotY_B646E0(E& e, u32 out, u32 pa) {
    const double a = e.rf(pa); const float sn = float(std::sin(a)), cs = float(std::cos(a));
    const float m[16] = {cs, 0, -0.0f - sn, 0, 0, 1, 0, 0, sn, 0, cs, 0, 0, 0, 0, 1}; e.wm(out, m); return out;
}
template <class E> u32 MatRotX_B64640(E& e, u32 out, u32 pa) {
    const double a = e.rf(pa); const float sn = float(std::sin(a)), cs = float(std::cos(a));
    const float m[16] = {1, 0, 0, 0, 0, cs, sn, 0, 0, -0.0f - sn, cs, 0, 0, 0, 0, 1}; e.wm(out, m); return out;
}
// 0042B2F0 thiscall(v3*) -> st0: |v| ((y*y + x*x) + z*z), 0 when |v|^2 <= 1e-10
template <class E> float Length_42B2F0(E& e, u32 v) {
    const float x = e.rf(v), y = e.rf(v + 4), z = e.rf(v + 8);
    const Reg r;
    const float l2 = float(r(r(r(double(y) * y) + r(double(x) * x)) + r(double(z) * z)));
    return double(l2) > 1e-10 ? float(std::sqrt(double(l2))) : 0.0f;
}
// 0042D5A0 thiscall(m, fwd*, up*) ret 8 -> eax m: rows +20h = fwd, +10h = up, then OrthonormalizeBasisRows (0085DC80)
template <class E> u32 MatSetForwardUp_42D5A0(E& e, u32 m, u32 fwd, u32 up) {
    e.wv(m + 0x20, e.rv(fwd)); e.wv(m + 0x10, e.rv(up)); e.call(kOrthonormalizeRows, m); return m;
}
enum : u32 { kUpdateFocus = ::game::exe::fn::camera::BSP_CameraMover_UpdateFocus, kExtractAngles = ::game::exe::fn::matrix::extractNormalizedBasisAngles, kGameSettings = ::game::exe::fn::settings::get, kApplyZoom = ::game::exe::fn::camera::BSP_CameraMover_ApplyZoom,
             kApplyShake = ::game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose, kWorldUp = int(::game::exe::var::data::data_F8758C) };

// 00432ED0 thiscall(capCam, dt), ret 4: ship captain camera. Ship [cam+3ACh], profile [ship+538h]. Matrix +2B8h = yaw(+384h) x
//  ship heading (or the plain yaw once +3F4h is set), pitch +388h (negative before the offset, positive after), eye offset
//  from the profile (+53Ch/+540h/+544h) x GameSettings +454h, horizontal distance x +450h -> +3A4h.
template <class E> void CaptainCamUpdate_432ED0(E& e, u32 s, float dt) {
    using namespace k;
    u32 cnt = e.r32(s + 0x3E8);
    if (cnt) { cnt -= 1; e.w32(s + 0x3E8, cnt); }
    u32 ship = e.r32(s + 0x3AC);
    if (ship) {
        const float r2 = float(double(dt) + dt), r = 1.0f > r2 ? r2 : 1.0f;
        const float n3fc = Approach(e.rf(s + 0x3FC), Reg()(Reg()(double(e.rf(ship + 0x984)) * e.rf(ship + 0x980)) * 3.0), r);
        e.wf(s + 0x3FC, n3fc);
        e.wf(s + 0x3F8, Approach(e.rf(s + 0x3F8), n3fc, r));
    }
    e.call(kUpdateFocus, s, {bf(dt), (cnt & 0xFFFFFF00u) | u32(e.r32(s + 0x3F4) == 0)});
    ship = e.r32(s + 0x3AC);
    if (ship && !e.r8(s + 0x400)) {
        const u32 prof = e.r32(ship + 0x538);
        const u32 mk = e.mark(), ang = e.local(16), tmp = e.local(64), M1 = e.local(64), M2 = e.local(64), v = e.local(16), out2 = e.local(16);
        const u32 M = s + 0x2B8;
        if (!e.r32(s + 0x3F4) && e.r8(ship + 0x5D)) {
            e.w32(s + 0x3F4, 1);
            EnsureWorld(e, ship);
            const u32 xa[2] = {ang, out2};
            e.raw(kExtractAngles, ship + 0xCC, e.local(64), xa, 2, R_EAX);   // fastcall(m, edx = out basis; &yaw, &out2)
            e.wf(s + 0x384, WrapAdd(e.rf(s + 0x384), -0.0f - e.rf(ang)));
        }
        EnsureWorld(e, ship);
        float Px = e.rf(ship + 0xFC), Pz = e.rf(ship + 0x104), Py = e.rf(prof + 0x548);
        if (!e.r32(s + 0x3F4)) {
            EnsureWorld(e, ship);
            e.wf(v, e.rf(ship + 0xEC)); e.wf(v + 4, 0.0f); e.wf(v + 8, e.rf(ship + 0xF4));
            MatSetForwardUp_42D5A0(e, M, v, kWorldUp);
            e.wf(ang, -0.0f - e.rf(s + 0x384));
            MatCopy_4134F0(e, M1, MatRotY_B646E0(e, M2, ang));
            MatCopy_4134F0(e, M, MatMul_413920(e, M1, tmp, M));
            const float f = e.rf(s + 0x3F8);
            Px = Px - float(e.rf(M) * double(f)); Py = Py - float(double(f) * e.rf(M + 4)); Pz = Pz - float(double(f) * e.rf(M + 8));
        } else {
            e.wf(ang, -0.0f - e.rf(s + 0x384));
            MatCopy_4134F0(e, M1, MatRotY_B646E0(e, tmp, ang));
            MatCopy_4134F0(e, M, M1);
        }
        const float pitch = e.rf(s + 0x388);
        if (0.0f > pitch) {
            e.wf(ang, -0.0f - pitch);
            MatCopy_4134F0(e, M1, MatRotX_B64640(e, tmp, ang));
            MatCopy_4134F0(e, M, MatMul_413920(e, M1, M2, M));
        }
        const float fx = e.rf(s + 0x2D8), fy = e.rf(s + 0x2DC), fz = e.rf(s + 0x2E0);
        EnsureWorld(e, ship);
        e.wf(v, e.rf(ship + 0xEC)); e.wf(v + 4, 0.0f); e.wf(v + 8, e.rf(ship + 0xF4));
        NormalizeWithFloor_42B260(e, v);
        const float nx = e.rf(v), ny = e.rf(v + 4), nz = e.rf(v + 8);
        const Reg rg;
        const float d1 = float(rg(rg(rg(double(fx) * nx) + rg(double(ny) * fy)) + rg(double(fz) * nz)));
        float hx = float(double(nx) * d1), hy = float(double(ny) * d1), hz = float(double(nz) * d1);
        const float ux = e.rf(kWorldUp), uy = e.rf(kWorldUp + 4), uz = e.rf(kWorldUp + 8);
        const float d2 = float(rg(rg(rg(double(uy) * fy) + rg(double(ux) * fx)) + rg(double(fz) * uz)));
        float vx = float(double(ux) * d2), vy = float(double(uy) * d2), vz = float(double(d2) * uz);
        float rx = float(fx - float(vx + hx)), ry = float(fy - float(vy + hy)), rz = float(fz - float(vz + hz));
        const float g454 = e.rf(e.call(kGameSettings, 0) + 0x454);
        const float k1 = float(double(e.rf(prof + 0x53C)) * g454);
        hx = hx * k1; hy = hy * k1; hz = hz * k1;
        const float k2 = float(double(e.rf(prof + 0x544)) * g454);
        vx = vx * k2; vy = vy * k2; vz = vz * k2;
        const float k3 = float(double(g454) * e.rf(prof + 0x540));
        rx = rx * k3; ry = ry * k3; rz = rz * k3;
        const float ox = (rx + vx) + hx, oy = (ry + vy) + hy, oz = (rz + vz) + hz;
        const float g450 = e.rf(e.call(kGameSettings, 0) + 0x450);
        e.wf(v, ox * g450); e.wf(v + 4, 0.0f); e.wf(v + 8, g450 * oz);
        e.wf(s + 0x3A4, Length_42B2F0(e, v));
        Px = Px - ox; Py = Py - oy; Pz = Pz - oz;
        if (!(pitch < 0.0f) && pitch == pitch) {
            e.wf(ang, -0.0f - pitch);
            MatCopy_4134F0(e, M1, MatRotX_B64640(e, tmp, ang));
            MatCopy_4134F0(e, M, MatMul_413920(e, M1, M2, M));
        }
        e.wf(s + 0x2E8, Px); e.wf(s + 0x2EC, Py); e.wf(s + 0x2F0, Pz);
        MatCopy_4134F0(e, s + 0x2F8, M);
        e.call(kApplyZoom, s);
        e.release(mk);
    }
    if (e.r8(s + 0x380)) { MatCopy_4134F0(e, s + 0x74, s + 0x2B8); e.call(kApplyShake, s, {bf(dt)}); }
    e.w8(s + 0x400, 0);
}

// 00419440 thiscall(v3*) -> st0: sqrt(float(x*x) + float(y*y) + float(z*z)) (products rounded to float, no floor)
template <class E> float Length_419440(E& e, u32 v) {
    const float x = e.rf(v), y = e.rf(v + 4), z = e.rf(v + 8);
    const float xx = x * x, yy = y * y, zz = z * z;
    const Reg r;
    return float(std::sqrt(double(float(r(r(double(xx) + yy) + zz)))));
}
// 00419510 fastcall(out, in) -> eax out: out = in * (|in| > 0 ? 1/|in| : 0)
template <class E> u32 Normalize_419510(E& e, u32 out, u32 in) {
    const float l = Length_419440(e, in), inv = l > 0.0f ? float(1.0 / double(l)) : 0.0f;
    const float x = e.rf(in), y = e.rf(in + 4), z = e.rf(in + 8);
    e.wf(out, x * inv); e.wf(out + 4, y * inv); e.wf(out + 8, inv * z);
    return out;
}
// 004142E0 thiscall(p, out, M) ret 8: out = p * M (affine, sum order (m1j*y + m0j*x) + m2j*z + m3j)
template <class E> void TransformAffinePoint_4142E0(E& e, u32 p, u32 out, u32 M) {
    const double x = e.rf(p), y = e.rf(p + 4), z = e.rf(p + 8);
    float o[3]; const Reg r;
    for (u32 j = 0; j < 3; j++) o[j] = float(r(r(r(r(e.rf(M + 0x10 + 4 * j) * y) + r(e.rf(M + 4 * j) * x)) + r(e.rf(M + 0x20 + 4 * j) * z)) + e.rf(M + 0x30 + 4 * j)));
    e.wf(out, o[0]); e.wf(out + 4, o[1]); e.wf(out + 8, o[2]);
}
// 0042D5E0 thiscall(m, fwd*) ret 4 -> eax m: row +20h = fwd, then OrthonormalizeBasisRows
template <class E> u32 MatSetForward_42D5E0(E& e, u32 m, u32 fwd) { e.wv(m + 0x20, e.rv(fwd)); e.call(kOrthonormalizeRows, m); return m; }
enum : u32 { kPlaceSurfaced = ::game::exe::fn::render::BSP_SubmarineCamera_PlaceSurfaced, kPlaceSubmerged = ::game::exe::fn::ships::BSP_SubmarineCamera_PlaceSubmerged, kRefreshNodeWorld = int(::game::exe::fn::node::refreshWorld) };

// 00434140 thiscall(subCam, dt), ret 4: submarine camera. Mode +40Ch: 2 periscope (pitch clamp +-0.20944, matrix =
//  RotX(-pitch) RotY(-yaw) ship, eye = node[+3F4h] point +3F8h, y + 2 (x1.1 when > 0)); 0 surfaced / 1 submerged with
//  0.5 m hysteresis on ship y vs max(depth + 2, -8); surfaced near the surface blends with the submerged placement.
//  +405h/+408h: keep the eye above min(+408h >= 3 ? +408h : 3, or -125 when +408h <= 0).
template <class E> void SubCamStep_434140(E& e, u32 s, float dt) {
    using namespace k;
    e.call(kUpdateFocus, s, {bf(dt), 1});
    if (!e.r8(s + 0x405)) {
        const u32 sh = e.r32(s + 0x3AC);
        if (!sh || e.r8(sh + 0x5D)) { e.w8(s + 0x405, 1); e.wf(s + 0x408, e.rf(s + 0x2EC)); }
    }
    const i32 cnt = e.ri(s + 0x3E8);
    if (cnt > 0) e.w32(s + 0x3E8, u32(cnt - 1));
    u32 ship = e.r32(s + 0x3AC);
    if (ship) {
        const u32 mk = e.mark(), ang = e.local(16), R1 = e.local(64), R2 = e.local(64), A = e.local(64), Bm = e.local(64), C = e.local(64), v = e.local(16), w = e.local(16);
        EnsureWorld(e, ship);
        const u32 mode = e.r32(s + 0x40C);
        const float Y = e.rf(ship + 0x100);
        ship = e.r32(s + 0x3AC);
        if (mode == 2) {
            const float p = e.rf(s + 0x388);
            float c = p;
            if (-0.20943951606750488 > double(p)) c = e.rf(int(::game::exe::var::rdata::rdata_CE3E08));
            else if (double(p) > 0.20943951606750488) c = e.rf(int(::game::exe::var::text::PwV));
            e.wf(s + 0x388, c);
            EnsureWorld(e, ship);
            e.wf(ang, -0.0f - e.rf(s + 0x384));
            MatCopy_4134F0(e, A, MatRotY_B646E0(e, R1, ang));
            e.wf(ang + 4, -0.0f - e.rf(s + 0x388));
            MatCopy_4134F0(e, Bm, MatRotX_B64640(e, R2, ang + 4));
            MatMul_413920(e, MatMul_413920(e, Bm, C, A), R1, ship + 0xCC);
            MatCopy_4134F0(e, s + 0x2B8, R1);
            const u32 node = e.r32(s + 0x3F4);
            if (!(e.r8(node + 0x5C) & 2)) e.call(kRefreshNodeWorld, node);
            TransformAffinePoint_4142E0(e, s + 0x3F8, v, node + 0xF0);
            float y = float(double(e.rf(v + 4)) + 2.0);
            if (y > 0.0f) y = float(double(y) * 1.100000023841858);
            e.wf(s + 0x2E8, e.rf(v)); e.wf(s + 0x2EC, y); e.wf(s + 0x2F0, e.rf(v + 8));
        } else {
            const float d0 = float(double(e.rf(ship + 0x1204)) + 2.0);
            const float dl = -8.0 > double(d0) ? e.rf(int(::game::exe::var::rdata::rdata_CE3CC8)) : d0;
            if (mode == 0) { if (double(dl) - 0.5 > double(Y)) e.w32(s + 0x40C, 1); }
            else if (mode == 1) { if (double(Y) > double(dl) + 0.5) e.w32(s + 0x40C, 0); }
            if (e.r32(s + 0x40C)) {
                e.call(kPlaceSubmerged, s, {bf(dt), 1});
            } else {
                e.call(kPlaceSurfaced, s, {bf(dt)});
                const double cmax = rd(e, int(::game::exe::var::rdata::rdata_CE3DE0)) + dl;   // qword constant
                if (cmax > double(Y)) {
                    const float t = InterpolateClamped(float(double(dl) + 0.5), 0.0f, float(cmax), 1.0f, Y);
                    const float Ps[3] = {e.rf(s + 0x2E8), e.rf(s + 0x2EC), e.rf(s + 0x2F0)};
                    const float Fs[3] = {e.rf(s + 0x2D8), e.rf(s + 0x2DC), e.rf(s + 0x2E0)};
                    float Ls[3];
                    for (int i = 0; i < 3; i++) Ls[i] = float(Fs[i] * 150.0f) + Ps[i];   // fmul by the 150.0 qword then round
                    e.call(kPlaceSubmerged, s, {bf(dt), 0});
                    const float Pb[3] = {e.rf(s + 0x2E8), e.rf(s + 0x2EC), e.rf(s + 0x2F0)};
                    const float Fb[3] = {e.rf(s + 0x2D8), e.rf(s + 0x2DC), e.rf(s + 0x2E0)};
                    float Lb[3], P[3], L[3];
                    for (int i = 0; i < 3; i++) Lb[i] = float(Fb[i] * 150.0f) + Pb[i];
                    const float u = 1.0f - t;
                    for (int i = 0; i < 3; i++) P[i] = Ps[i] * t + Pb[i] * u;
                    for (int i = 0; i < 3; i++) L[i] = Ls[i] * t + Lb[i] * u;
                    e.wf(w, L[0] - P[0]); e.wf(w + 4, L[1] - P[1]); e.wf(w + 8, L[2] - P[2]);
                    const u32 n = Normalize_419510(e, v, w);
                    e.wv(w, e.rv(n));
                    MatSetForward_42D5E0(e, s + 0x2B8, w);
                    e.call(kOrthonormalizeRows, s + 0x2B8);
                    e.wf(s + 0x2E8, P[0]); e.wf(s + 0x2EC, P[1]); e.wf(s + 0x2F0, P[2]);
                }
            }
        }
        e.call(kApplyZoom, s);
        e.release(mk);
    }
    if (e.r8(s + 0x405)) {
        const float x = e.rf(s + 0x408), y = e.rf(s + 0x2EC);
        float lim;
        if (x > 0.0f) lim = 3.0 > double(x) ? e.rf(int(::game::exe::var::rdata::rdata_CE3854)) : x;
        else lim = e.rf(int(::game::exe::var::rdata::rdata_CE3DD0));
        e.wf(s + 0x2EC, y > lim ? y : lim);
    }
    if (e.r8(s + 0x380)) { MatCopy_4134F0(e, s + 0x74, s + 0x2B8); e.call(kApplyShake, s, {bf(dt)}); }
}

// ---- HUD map screen "camera" (zoom / pan of the 2D tactical map)
// 0059AB10 thiscall(map, dt) ret 4: zoom animation +84h in [0, 1], direction +88h (1 = zooming in), flips at the ends
template <class E> void MapAnimateZoom_59AB10(E& e, u32 m, float dt) {
    const u8 in = e.r8(m + 0x88);
    const double K = rd(e, int(::game::exe::var::rdata::rdata_CE3D78));
    float v = in ? float(dt * K + e.rf(m + 0x84)) : float(e.rf(m + 0x84) - dt * K);
    e.wf(m + 0x84, v);
    if (!in && 0.0f > v) e.wf(m + 0x84, 0.0f);
    if (in && e.rf(m + 0x84) > 1.0f) e.wf(m + 0x84, 1.0f);
    if (!in && e.rf(m + 0x84) == 0.0f) e.w8(m + 0x88, 1);
    if (e.r8(m + 0x88) && e.rf(m + 0x84) == 1.0f) e.w8(m + 0x88, 0);
}
// 0059ABC0 thiscall(map) -> st0: +5BCh x {0.8, 0.7, 0.6, 0.5}[mode +2Ch], 0.5 past 3
template <class E> float MapZoomScaleForMode_59ABC0(E& e, u32 m) {
    static constexpr u32 kq[4] = {int(::game::exe::var::rdata::rdata_CE3D40), int(::game::exe::var::rdata::rdata_CEFFA0), int(::game::exe::var::rdata::rdata_CEFF98), int(::game::exe::var::rdata::rdata_D7A280)};
    const u32 mode = e.r32(m + 0x2C);
    return float(e.rf(m + 0x5BC) * rd(e, kq[mode > 3 ? 3 : mode]));
}
// 0059AD20 thiscall(map, v3*) ret 4: force the cursor to (x, z)
template <class E> void MapForceCursorPos_59AD20(E& e, u32 m, u32 p) { e.w8(m + 0x5F0, 1); e.wf(m + 0x5F4, e.rf(p)); e.wf(m + 0x5F8, e.rf(p + 8)); }
// 00419260 thiscall(v2*) -> st0: 1 / |v| (0 when |v| == 0), squares rounded to float
template <class E> float RecipLength2_419260(E& e, u32 v) {
    const float x = e.rf(v), y = e.rf(v + 4);
    const float l = float(std::sqrt(double(float(x * x) + float(y * y))));
    return l == 0.0f ? 0.0f : float(1.0 / double(l));
}
// 0059F7C0 thiscall(map, pos*, out*, angle*) ret 0Ch: world (x, z) -> map point (0.5-centred, scaled by +30h/+34h around
//  +54Ch/+550h), clamped to the visible frame (x: [c1 + 1/48, c2 - 1/48] by widescreen, y: [0.0778, 0.9222]), out.z = 110;
//  angle = signed acos of the direction from the clamped to the real point vs (0, -1) (edge arrow rotation).
template <class E> void MapWorldToClampedPoint_59F7C0(E& e, u32 m, u32 pos, u32 out, u32 angOut) {
    const bool ws = e.r8(e.r32(int(::game::exe::var::application)) + 0xD) != 0;
    const double k = rd(e, int(::game::exe::var::rdata::rdata_CF0000));
    const float c1 = float(rd(e, ws ? int(::game::exe::var::rdata::rdata_CEFFA8) : int(::game::exe::var::rdata::rdata_D7A270))), c2 = float(rd(e, ws ? int(::game::exe::var::rdata::rdata_CEFFB8) : int(::game::exe::var::rdata::rdata_CEFFB0)));
    const float xmin = float(c1 + k), xmax = float(c2 - k);
    auto mx = [&] { return float((double(e.rf(pos)) - e.rf(m + 0x54C)) / e.rf(m + 0x30) + e.rf(int(::game::exe::var::data::mapOriginX))); };
    auto my = [&] { return float((double(e.rf(m + 0x550)) - e.rf(pos + 8)) / e.rf(m + 0x34) + e.rf(int(::game::exe::var::data::mapOriginY))); };
    e.wf(out, mx()); e.wf(out + 8, e.rf(int(::game::exe::var::rdata::rdata_CEFFFC))); e.wf(out + 4, my()); e.wf(angOut, 0.0f);
    const float X = e.rf(out);
    if (xmin > X) e.wf(out, xmin);
    else if (X > xmax) e.wf(out, xmax);
    const float Y = e.rf(out + 4);
    if (e.rf(int(::game::exe::var::rdata::rdata_CEFFF8)) > Y) e.wf(out + 4, e.rf(int(::game::exe::var::rdata::rdata_CEFFF8)));
    else if (double(Y) > rd(e, int(::game::exe::var::rdata::rdata_CEFFF0))) e.wf(out + 4, e.rf(int(::game::exe::var::rdata::rdata_CEFFEC)));
    const float cx = e.rf(out), cy = e.rf(out + 4);
    const float ux = mx(), uy = my();
    const u32 mk = e.mark(), v = e.local(8);
    e.wf(v, ux - cx); e.wf(v + 4, uy - cy);
    const float r = RecipLength2_419260(e, v);
    const float dx = e.rf(v) * r, dy = r * e.rf(v + 4);
    e.release(mk);
    const float A = float(-double(dy) + double(dx) * 0.0), Bv = float(double(dx) + double(dy) * 0.0);
    const int sign = Bv > 0.0f ? -1 : 1;
    e.wf(angOut, float(double(float(std::acos(double(A)))) * sign));
}

// 0078CFF0 thiscall(env, cam, dt) ret 8: push the environment to the camera: water particles, light beams, clear colour,
//  fog owner [cam+184h] colours/scalars, ocean wave field (dt x 0.1). Both colour branches of the exe are identical.
template <class E> void EnvApplyToCamera_78CFF0(E& e, u32 env, u32 cam, float dt) {
    if (const u32 p = e.r32(env + 0xB0)) e.call(::game::exe::fn::ocean::BSP_OceanWaterParticles_Update, p, {cam, bf(dt)});                                // OceanWaterParticles_Update
    if (const u32 b = e.r32(env + 0xAC)) e.call(::game::exe::fn::ocean::BSP_OceanBeams_Update, b, {cam, e.r32(e.r32(kScene) + 0x64C)});        // OceanBeams_Update
    const u32 mk = e.mark(), argb = e.local(4);
    e.call(::game::exe::fn::ocean::packColour, argb, {env + 0x84});                 // Color_ConvertFloatRgbaToArgb (exe writes into its own arg slot)
    e.call(::game::exe::fn::render::clearColour, cam, {e.r32(argb)});                 // Camera_SetClearColorWord
    e.release(mk);
#ifdef X64_PORT
    auto fog = [&] { return optics::fogAddress(x32::gp(cam)); };
#else
    auto fog = [&] { return e.r32(cam + 0x184); };
#endif
    e.call(::game::exe::fn::ocean::fogColour, fog(), {env + 0x34});
    for (u32 i = 0; i < 4; i++) e.call(::game::exe::fn::ocean::fogDirection, fog(), {env + 0x44 + 16 * i, i});
    static constexpr u32 sc1[6][2] = {{int(::game::exe::fn::ocean::fog68), 0x08}, {int(::game::exe::fn::ocean::fog6C), 0x0C}, {int(::game::exe::fn::ocean::fog70), 0x10}, {int(::game::exe::fn::ocean::fog78), 0x14}, {int(::game::exe::fn::ocean::fog74), 0x18}, {int(::game::exe::fn::ocean::fog7C), 0x1C}};
    for (auto& c : sc1) e.call(c[0], fog(), {e.r32(env + c[1])});
    e.call(::game::exe::fn::render::SystemFogOwner_SetUnderwaterColor18, fog(), {env + 0x84});
    static constexpr u32 sc2[5][2] = {{int(::game::exe::fn::ocean::fog80), 0x2C}, {int(::game::exe::fn::ocean::fog84), 0x30}, {int(::game::exe::fn::ocean::fog88), 0x20}, {int(::game::exe::fn::ocean::fog8C), 0x28}, {int(::game::exe::fn::ocean::fog90), 0x24}};
    for (auto& c : sc2) e.call(c[0], fog(), {e.r32(env + c[1])});
    e.call(::game::exe::fn::ocean::BSP_OceanWaveField_Update, e.r32(env + 0xA8), {cam, bf(float(double(dt) * 0.10000000149011612))});              // OceanWaveField_Update
}

// 00452BD0 thiscall(flare, rate, a2) ret 8: lens flare from the global camera [00E188B0]. Underwater (cam y <= 0): effect off.
//  Else a 10 km segment along the view: hit -> v = max(dist along view, 1); none -> brightest entity of the scene list
//  ([[scene+19CCh]+D0h], cos(fov/4) cone) gives 100000, else from the pitch (y / sin(-pitch), clamped [1, 100000]) or 10000.
//  +4 approaches v^k (k = +1Ch) at rate x +14h, +8 approaches +4; intensity = (+8)^(1/k).
template <class E> void LensFlareUpdate_452BD0(E& e, u32 fl, float a1, float a2) {
    using namespace k;
    u32 cam = e.r32(int(::game::exe::var::data::data_E188B0));
    if (!(e.r8(cam + 0x5C) & 2)) { e.call(kRefreshNodeWorld, cam); cam = e.r32(int(::game::exe::var::data::data_E188B0)); }
    const float px = e.rf(cam + 0x120), py = e.rf(cam + 0x124), pz = e.rf(cam + 0x128);
    const u32 fx = ::game::exe::fn::render::BSP_RenderService_SetLensEffect;
    if (!(0.0f < py)) { e.call(fx, e.r32(int(::game::exe::var::ship::updateSubmarine)), {0, 0, 0, 0, 0, bf(1.0f)}); return; }
    if (!(e.r8(cam + 0x5C) & 2)) e.call(kRefreshNodeWorld, cam);
    const u32 mk = e.mark(), seg = e.local(32), rec = e.local(0x58), dir = e.local(16);
    const float wx = float(e.rf(cam + 0x110) * 10000.0), wy = float(e.rf(cam + 0x114) * 10000.0), wz = float(e.rf(cam + 0x118) * 10000.0);
    e.wf(dir, wx); e.wf(dir + 4, wy); e.wf(dir + 8, wz);
    e.wf(seg, px); e.wf(seg + 4, py); e.wf(seg + 8, pz);
    e.wf(seg + 16, wx + px); e.wf(seg + 20, wy + py); e.wf(seg + 24, wz + pz);
    HitRecordReset_470470(e, rec);
    const float inv = float(1.0 / double(e.rf(fl + 0x18)));
    const float B44 = float(1.0 + (-0.699999988079071 / (double(inv) - 1.0)) * (double(a2) - 1.0));
    const u32 sp = e.call(kSpatialIndex, 0);
    float v;
    const float c110 = e.rf(cam + 0x110), c114 = e.rf(cam + 0x114), c118 = e.rf(cam + 0x118);
    if (u8(e.call(kQuerySegment, sp, {seg, seg + 16, 0, rec, 0}))) {
        const float dx = e.rf(rec + 8) - px, dy = e.rf(rec + 12) - py, dz = e.rf(rec + 16) - pz;
        v = float((double(c114) * dy + double(c110) * dx) + double(dz) * c118);
        if (1.0f > v) v = 1.0f;
    } else {
#ifdef X64_PORT
        const float q = float(double(optics::atAddress(e.r32(int(::game::exe::var::data::data_E188B0))).angle) * 0.25);
#else
        const float q = float(double(e.rf(e.r32(int(::game::exe::var::data::data_E188B0)) + 0x1C4)) * 0.25);
#endif
        float best = float(std::cos(double(q)));
        u32 found = 0;
        for (u32 n = e.r32(e.r32(e.r32(kScene) + 0x19CC) + 0xD0); n; n = e.r32(n + 4)) {
            const u32 ent = e.r32(n + 8);
            EnsureWorld(e, ent);
            e.wf(dir, e.rf(ent + 0xFC) - px); e.wf(dir + 4, e.rf(ent + 0x100) - py); e.wf(dir + 8, e.rf(ent + 0x104) - pz);
            NormalizeWithFloor_42B260(e, dir);
            const float d = float((double(c114) * e.rf(dir + 4) + double(c110) * e.rf(dir)) + double(e.rf(dir + 8)) * c118);
            if (d > best) { best = d; found = ent; }
        }
        if (found) { EnsureWorld(e, found); v = e.rf(int(::game::exe::var::rdata::rdata_CE4BC8)); }
        else if (0.0f > e.rf(dir + 4)) {
            const float sn = float(std::sin(double(-0.0f - c114)));
            const float y = float(double(py) / sn);
            if (!(1.0f <= y) && y == y) v = 1.0f;
            else if (y > e.rf(int(::game::exe::var::rdata::rdata_CE4BC8))) v = e.rf(int(::game::exe::var::rdata::rdata_CE4BC8));
            else v = (1.0f > y) ? 1.0f : y;
        } else v = e.rf(int(::game::exe::var::rdata::rdata_CE3D64));
    }
    auto powf_ = [](float x, float k) -> float {
        if (x == 0.0f) return 0.0f;
        if (0.0f > x) x = -0.0f - x;
        return float(std::exp2(double(k) * std::log2(double(x))));
    };
    const float k = e.rf(fl + 0x1C);
    const float p = powf_(v, k);
    const double rate = double(e.rf(fl + 0x14)) * a1;
    const float n4 = Approach(e.rf(fl + 4), p, rate); e.wf(fl + 4, n4);
    const float n8 = Approach(e.rf(fl + 8), n4, rate); e.wf(fl + 8, n8);
    const float ik = float(1.0 / double(e.rf(fl + 0x1C)));
    const float sI = powf_(n8, ik);
    e.call(fx, e.r32(int(::game::exe::var::ship::updateSubmarine)), {1, bf(sI), bf(sI), bf(sI), bf(B44), bf(1.0f)});
    HitRecordDestroy_4704B0(e, rec);
    e.release(mk);
}

// 00B0EB10 stdcall(cam, out4x4) ret 8: far-plane corner rays in world orientation. Unprojects the 4 NDC corners (z = 0)
//  through the inverse perspective (fov +1C4h, aspect +1C8h, near max(+1D4h, 0.5), far +1D8h), scales by far/near and
//  rotates by the camera world 3x3 (+F0h rows). out rows = the 4 rays, w = 1. (Near points are rotated too, then dropped.)
template <class E> void CameraFarCornerRays_B0EB10(E& e, u32 cam, u32 out) {
    const u32 mk = e.mark(), P = e.local(64), Inv = e.local(64), v = e.local(16), o = e.local(16);
#ifdef X64_PORT
    const float n0 = optics::atAddress(cam).nearest, nearv = 0.5 > double(n0) ? e.rf(int(::game::exe::var::rdata::rdata_CE3800)) : n0;
#else
    const float n0 = e.rf(cam + 0x1D4), nearv = 0.5 > double(n0) ? e.rf(int(::game::exe::var::rdata::rdata_CE3800)) : n0;
#endif
#ifdef X64_PORT
    const u32 persp = e.call(::game::exe::fn::cameraInput::perspective, P, {bf(optics::atAddress(cam).angle), e.r32(cam + 0x1C8), bf(nearv), bf(optics::atAddress(cam).farthest)});   // BuildPerspective
#else
    const u32 persp = e.call(::game::exe::fn::cameraInput::perspective, P, {e.r32(cam + 0x1C4), e.r32(cam + 0x1C8), bf(nearv), e.r32(cam + 0x1D8)});   // BuildPerspective
#endif
    e.raw(int(::game::exe::fn::cameraInput::inverse), Inv, persp, nullptr, 0, R_EAX);                                                             // InvertGeneral(ecx out, edx src)
    static const float corner[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    float pt[8][3];
    for (int i = 0; i < 4; i++) {
        e.wf(v, corner[i][0]); e.wf(v + 4, corner[i][1]); e.wf(v + 8, 0.0f); e.wf(v + 12, 1.0f);
        const u32 r = Vec4Transform_B62D10(e, v, o, Inv);
        const float w = float(1.0 / double(e.rf(r + 12)));
        pt[i][0] = e.rf(r) * w; pt[i][1] = e.rf(r + 4) * w; pt[i][2] = w * e.rf(r + 8);
    }
#ifdef X64_PORT
    const float f = float(double(optics::atAddress(cam).farthest) / nearv);
#else
    const float f = float(double(e.rf(cam + 0x1D8)) / nearv);
#endif
    for (int i = 0; i < 4; i++) { pt[4 + i][0] = pt[i][0] * f; pt[4 + i][1] = pt[i][1] * f; pt[4 + i][2] = f * pt[i][2]; }
    for (int i = 0; i < 8; i++) {
        if (!(e.r8(cam + 0x5C) & 2)) e.call(kRefreshNodeWorld, cam);
        const double x = pt[i][0], y = pt[i][1], z = pt[i][2];
        const float wx = float((x * e.rf(cam + 0xF0) + double(e.rf(cam + 0x100)) * y) + z * e.rf(cam + 0x110));
        const float wy = float((x * e.rf(cam + 0xF4) + double(e.rf(cam + 0x104)) * y) + z * e.rf(cam + 0x114));
        const float wz = float((x * e.rf(cam + 0xF8) + double(e.rf(cam + 0x108)) * y) + double(e.rf(cam + 0x118)) * z);
        pt[i][0] = wx; pt[i][1] = wy; pt[i][2] = wz;
    }
    for (int i = 0; i < 4; i++) { e.wf(out + 16 * i, pt[4 + i][0]); e.wf(out + 16 * i + 4, pt[4 + i][1]); e.wf(out + 16 * i + 8, pt[4 + i][2]); e.wf(out + 16 * i + 12, 1.0f); }
    e.release(mk);
}
}  // namespace ci
