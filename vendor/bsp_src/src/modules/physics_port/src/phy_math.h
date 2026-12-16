// phy_math.h - toan dung chung cua phys_port. Cac ham exe duoc thay: 419010 interp, 42B2F0 length(1e-10), 419440 length,
// 419510 normalize, 4142E0/414D10 point*M, 42D0D0 dir*M, 413920 M*M, 4134F0 copy, 605070 wrap, B646E0/B64640/B64780 Rot,
// 85E4D0 xoay quanh truc, 85DAD0/85D3D0 truc chuan, 6BC0C0 heading->dir. Ma tran = 16 float hang (hang 3 = tinh tien).
#pragma once
#include "phy_env.h"
#include <algorithm>

namespace phy {

constexpr float kPi = 3.14159274f, k2Pi = 6.28318548f, kHalfPi = 1.57079637f;

struct V3 { float x, y, z; };
struct M4 { float m[16]; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len2(V3 a) { return dot(a, a); }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline float len_thr(float d2) { return d2 <= 1e-10f ? 0.0f : std::sqrt(d2); }        // 42B2F0 va ban inline
inline V3 norm(V3 a) { float l = len(a); return a * (l > 0.0f ? 1.0f / l : 0.0f); }    // 419510 / B650B0
inline float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

// 419010 (x0, y0, x1, y1, x): noi suy + kep giua y0 va y1
inline float interp(float x0, float y0, float x1, float y1, float x) {
    if (x0 == x1) return y0;
    float v = (x - x0) / (x1 - x0) * (y1 - y0) + y0;
    float lo = std::min(y0, y1), hi = std::max(y0, y1);
    return lo > v ? lo : (v > hi ? hi : v);
}
// 605070
inline float wrap_angle(float a) {
    a = (float)std::fmod((double)a, 6.2831854820251465);
    if (a <= -kPi) return a + k2Pi;
    if (a > kPi) return a - k2Pi;
    return a;
}
inline V3 heading_dir(float h) { return {std::sin(h), 0.0f, std::cos(h)}; }

inline V3 row(const M4& a, int r) { return {a.m[r * 4], a.m[r * 4 + 1], a.m[r * 4 + 2]}; }
inline void set_row(M4& a, int r, V3 v) { a.m[r * 4] = v.x; a.m[r * 4 + 1] = v.y; a.m[r * 4 + 2] = v.z; }
inline V3 xdir(V3 v, const M4& a) {
    return {v.x * a.m[0] + v.y * a.m[4] + v.z * a.m[8], v.x * a.m[1] + v.y * a.m[5] + v.z * a.m[9],
            v.x * a.m[2] + v.y * a.m[6] + v.z * a.m[10]};
}
inline V3 xpoint(V3 v, const M4& a) { return xdir(v, a) + row(a, 3); }
inline M4 mul(const M4& a, const M4& b) {
    M4 r;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            float s = 0;
            for (int k = 0; k < 4; ++k) s += a.m[i * 4 + k] * b.m[k * 4 + j];
            r.m[i * 4 + j] = s;
        }
    return r;
}
inline M4 identity() { M4 r{}; r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f; return r; }
inline M4 rot_x(float a) { M4 r = identity(); float s = std::sin(a), c = std::cos(a); r.m[5] = c; r.m[6] = s; r.m[9] = -s; r.m[10] = c; return r; }
inline M4 rot_y(float a) { M4 r = identity(); float s = std::sin(a), c = std::cos(a); r.m[0] = c; r.m[2] = -s; r.m[8] = s; r.m[10] = c; return r; }
inline M4 rot_z(float a) { M4 r = identity(); float s = std::sin(a), c = std::cos(a); r.m[0] = c; r.m[1] = s; r.m[4] = -s; r.m[5] = c; return r; }
// 85DAD0: giu huong hang Y, sua Z roi X = Y x Z
inline void ortho_y_z(M4& a) {
    V3 y = norm(row(a, 1)), z = row(a, 2);
    z = norm(z - y * dot(z, y));
    set_row(a, 1, y); set_row(a, 2, z); set_row(a, 0, norm(cross(y, z)));
}
// 85D3D0 (hang X truoc): X, roi Y, Z = X x Y
inline void ortho_x(M4& a) {
    V3 x = norm(row(a, 0)), y = row(a, 1);
    y = norm(y - x * dot(x, y));
    set_row(a, 0, x); set_row(a, 1, y); set_row(a, 2, norm(cross(x, y)));
}
// 85E4D0: xoay 3 hang truc quanh w (the gioi) mot goc |w|, tinh tien lay tu src. dst = out
inline M4 rot_ang_vel(const M4& src, V3 w) {
    float a = len_thr(len2(w));
    if (a < 1e-8f) return src;
    V3 k = w * (1.0f / a);
    float s = std::sin(-a), c = std::cos(a);
    M4 r = src;
    for (int i = 0; i < 3; ++i) {
        V3 v = row(src, i);
        set_row(r, i, v * c + cross(k, v) * s + k * (dot(k, v) * (1.0f - c)));
    }
    ortho_x(r);
    return r;
}

// --------------------------------------------------------------- truy cap bo nho
template <class E> inline V3 rv(E& e, u32 a) { return {e.rf(a), e.rf(a + 4), e.rf(a + 8)}; }
template <class E> inline void wv(E& e, u32 a, V3 v) { e.wf(a, v.x); e.wf(a + 4, v.y); e.wf(a + 8, v.z); }
template <class E> inline M4 rm(E& e, u32 a) { M4 r; for (int i = 0; i < 16; ++i) r.m[i] = e.rf(a + 4 * i); return r; }
template <class E> inline void wm(E& e, u32 a, const M4& r) { for (int i = 0; i < 16; ++i) e.wf(a + 4 * i, r.m[i]); }
template <class E> inline void copy32(E& e, u32 d, u32 s, int n) { for (int i = 0; i < n; ++i) e.w32(d + 4 * i, e.r32(s + 4 * i)); }

// vcall
template <class E> inline u32 vc(E& e, u32 obj, u32 off, std::initializer_list<u32> a = {}) { return call_i(e, vfn(e, obj, off), obj, a); }
template <class E> inline bool vcb(E& e, u32 obj, u32 off, std::initializer_list<u32> a = {}) { return (vc(e, obj, off, a) & 0xFF) != 0; }
template <class E> inline float vcf(E& e, u32 obj, u32 off, std::initializer_list<u32> a = {}) { return (float)call_d(e, vfn(e, obj, off), obj, a); }
inline u32 fu(float f) { return bitsf(f); }

// Pose the gioi cua entity: co +C8h (hop le), ma tran +CCh. 414DB0 EntityPose_RefreshWorld.
template <class E> inline u32 world_pose(E& e, u32 ent) {
    if (e.r8(ent + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, ent, {});
    return ent + 0xCC;
}
// Bien toan cuc exe hay dung
constexpr u32 gGame = ::game::exe::var::theGame;        // Game* ; +1FE4h: 0 = choi don, 1 = chu phong, 2 = khach
constexpr u32 gZeroV3 = ::game::exe::var::nowhere;      // Vector3 0
constexpr u32 gModEnabled = ::game::exe::var::modifiersOn;  // co GameplayModifiers
constexpr u32 gMods = ::game::exe::var::modifiers;        // GameplayModifiers*
template <class E> inline u32 net_role(E& e) { return e.r32(e.r32(gGame) + 0x1FE4); }
// 8E6430 GameplayModifiers_ProductForUnit(kind, unit) -> ST0, chi goi khi co modifier loai do
template <class E> inline float modifier(E& e, u32 kind, u32 list_off, u32 unit) {
    if (e.r8(gModEnabled) == 0 || e.r32(e.r32(gMods) + list_off) == 0) return 1.0f;
    return (float)call_d(e, ::game::exe::fn::sea::modifierProduct, e.r32(gMods), {kind, unit});
}

}  // namespace phy
