// cam_math.h - vectors, matrices and angles of the cameras. Plain floats; metres and radians.
// Matrices: rows right / up / forward / position; a vector is a row, so v * M.
#pragma once
#include <stdint.h>
#include <string.h>
#include <xmmintrin.h>
#include <algorithm>
#include <cmath>

namespace cam64 {
constexpr float kPi = 3.14159265f, k2Pi = 2.0f * kPi, kHalfPi = 0.5f * kPi;

struct Vec3 { float x, y, z; };
inline Vec3 operator+(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator-(const Vec3& v) { return {-v.x, -v.y, -v.z}; }
inline Vec3 operator*(const Vec3& v, float s) { return {v.x * s, v.y * s, v.z * s}; }
struct Mat4 {
    float m[16];
    float* Row(int r) { return m + 4 * r; }
    const float* Row(int r) const { return m + 4 * r; }
    Vec3 RowV(int r) const { return {m[4 * r], m[4 * r + 1], m[4 * r + 2]}; }
    void SetRow(int r, const Vec3& v) { m[4 * r] = v.x; m[4 * r + 1] = v.y; m[4 * r + 2] = v.z; }
    Vec3 Pos() const { return RowV(3); }
    void SetPos(const Vec3& v) { SetRow(3, v); }
};
inline Mat4 Identity() { return {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}}; }

// ---- numbers and angles
inline float Clamp(float v, float low, float high) { return v < low ? low : v > high ? high : v; }
// on the line from (x0, y0) to (x1, y1), level outside of it
inline float Interp(float x0, float y0, float x1, float y1, float x) {
    if (x0 == x1) return y0;
    return Clamp(y0 + (y1 - y0) * (x - x0) / (x1 - x0), std::min(y0, y1), std::max(y0, y1));
}
inline float Wrapped(float a) {                                              // into (-pi, pi]
    if (a > -kPi && a <= kPi) return a;
    a = std::remainder(a, k2Pi);
    return a <= -kPi ? a + k2Pi : a;
}
inline float AddAngle(float a, float b) { return Wrapped(a + b); }
inline float SubAngle(float a, float b) { return Wrapped(a - b); }
inline float AsinClamped(float s) { return std::asin(Clamp(s, -1.0f, 1.0f)); }

// ---- vectors
inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float SumSq(const Vec3& a) { return Dot(a, a); }
inline float SquaredLength(const float* v) { return v[0] * v[0] + v[1] * v[1] + v[2] * v[2]; }
inline float Length(const Vec3& a) { return std::sqrt(SumSq(a)); }
inline float LengthOrZero(const Vec3& a) { return SumSq(a) > 1e-10f ? Length(a) : 0.0f; }
inline Vec3 Normalized(const Vec3& a) {                                      // 0 stays 0
    const float length = Length(a);
    return length > 0.0f ? a * (1.0f / length) : Vec3{0, 0, 0};
}
inline Vec3 NormalizedFloor(const Vec3& a) {                                 // a tiny one stays tiny: it counts as 1e-5 long
    const float length = SumSq(a) > 1e-10f ? Length(a) : 1e-5f;
    return {a.x / length, a.y / length, a.z / length};
}
inline Vec3 Cross(const Vec3& a, const Vec3& b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

// ---- matrices
inline Mat4 Mul(const Mat4& a, const Mat4& b) {                              // first a, then b
    Mat4 o;
    for (int r = 0; r < 4; ++r) for (int c = 0; c < 4; ++c) {
        const float* const p = a.Row(r);
        o.m[4 * r + c] = p[0] * b.m[c] + p[1] * b.m[4 + c] + p[2] * b.m[8 + c] + p[3] * b.m[12 + c];
    }
    return o;
}
inline Mat4 RotX(float a) { const float s = std::sin(a), c = std::cos(a); return {{1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0, 0, 0, 0, 1}}; }
inline Mat4 RotY(float a) { const float s = std::sin(a), c = std::cos(a); return {{c, 0, -s, 0, 0, 1, 0, 0, s, 0, c, 0, 0, 0, 0, 1}}; }
inline Mat4 RotZ(float a) { const float s = std::sin(a), c = std::cos(a); return {{c, s, 0, 0, -s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}}; }
inline Vec3 TurnDir(const Vec3& v, const Mat4& t) {                          // a direction
    const float* const m = t.m;
    return {v.x * m[0] + v.y * m[4] + v.z * m[8], v.x * m[1] + v.y * m[5] + v.z * m[9], v.x * m[2] + v.y * m[6] + v.z * m[10]};
}
inline Vec3 MovePoint(const Vec3& v, const Mat4& t) { return TurnDir(v, t) + t.Pos(); }
inline void Orthonormalize(Mat4& m) {                                        // keeps forward, then up (or right when up is along forward)
    const Vec3 forward = Normalized(m.RowV(2)), up = m.RowV(1), right = m.RowV(0);
    m.SetRow(2, forward);
    const float along = Dot(up, forward);
    if (std::abs(along) > 0.999f) {
        const Vec3 r = Normalized(right - forward * Dot(forward, right));
        m.SetRow(0, r);
        m.SetRow(1, Normalized(Cross(forward, r)));
        return;
    }
    const Vec3 u = Normalized(up - forward * along);
    m.SetRow(1, u);
    m.SetRow(0, Normalized(Cross(u, forward)));
}
// inverse of a scaled rotation + position; the fourth column is kept
inline Mat4 InverseKeepW(const Mat4& a) {
    Mat4 o = a;
    for (int r = 0; r < 3; ++r) {
        const float n = SquaredLength(a.Row(r));
        for (int c = 0; c < 3; ++c) o.m[4 * c + r] = a.m[4 * r + c] / n;
    }
    o.SetPos(-TurnDir(a.Pos(), o));
    return o;
}
inline Mat4 AffineInverse(const Mat4& a) {
    Mat4 o = InverseKeepW(a);
    o.m[3] = o.m[7] = o.m[11] = 0.0f;
    o.m[15] = 1.0f;
    return o;
}
struct Angles { float pitch, yaw, roll; };                                   // pitch about right
inline Angles AnglesOf(const Mat4& m) {
    const Vec3 r = NormalizedFloor(m.RowV(0)), u = NormalizedFloor(m.RowV(1)), f = NormalizedFloor(m.RowV(2));
    const float pitch = -AsinClamped(f.y), level = std::cos(pitch);
    if (std::abs(level) > 0.0001f) return {pitch, std::atan2(f.x / level, f.z / level), std::atan2(r.y / level, u.y / level)};
    return {pitch, std::atan2(u.x, r.x), 0.0f};                              // straight up or down
}
}  // namespace cam64
