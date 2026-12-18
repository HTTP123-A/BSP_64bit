// geometry.h - points, lines and angles for the AI. Metres and radians; on the map x = east, y = north (the game's z), y = height only in Vec3.
#pragma once
#include <algorithm>
#include <cfloat>
#include <cmath>

namespace ai {
constexpr float kFar = FLT_MAX;                                              // "nothing found"
constexpr float kPi = 3.14159265f, kDegree = kPi / 180.0f;

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Segment { Vec2 a, b; };
struct Matrix { float row[4][4]; };                                          // points are rows: p * M, row[3] = the shift

inline Vec2 operator+(const Vec2& a, const Vec2& b) { return {a.x + b.x, a.y + b.y}; }
inline Vec2 operator-(const Vec2& a, const Vec2& b) { return {a.x - b.x, a.y - b.y}; }
inline Vec2 operator*(const Vec2& a, float k) { return {a.x * k, a.y * k}; }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline float dot(const Vec2& a, const Vec2& b) { return a.x * b.x + a.y * b.y; }
inline float dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(const Vec2& v) { return std::sqrt(dot(v, v)); }
inline float length(const Vec3& v) { return std::sqrt(dot(v, v)); }
inline float distance(const Vec2& a, const Vec2& b) { return length(a - b); }
inline float distance(const Vec3& a, const Vec3& b) { return length(a - b); }
template <class V> inline V unit(const V& v) {                               // (0, 0) stays (0, 0)
    const float size = length(v), k = size > 0.0f ? 1.0f / size : 0.0f;
    V out = v;
    out.x *= k; out.y *= k;
    if constexpr (sizeof(V) == sizeof(Vec3)) out.z *= k;
    return out;
}
inline Vec3 turned(const Vec3& v, const Matrix& m) {                         // a direction
    const auto part = [&](int c) { return v.x * m.row[0][c] + v.y * m.row[1][c] + v.z * m.row[2][c]; };
    return {part(0), part(1), part(2)};
}
inline Vec3 moved(const Vec3& p, const Matrix& m) {                          // a point
    const Vec3 d = turned(p, m);
    return {d.x + m.row[3][0], d.y + m.row[3][1], d.z + m.row[3][2]};
}

inline float limited(float v, float low, float high) { return v < low ? low : v > high ? high : v; }
// y0 at x0, y1 at x1, a straight line between them and level outside
inline float blend(float x0, float y0, float x1, float y1, float x) {
    if (x0 == x1) return y0;
    return limited(y0 + (y1 - y0) * (x - x0) / (x1 - x0), std::min(y0, y1), std::max(y0, y1));
}
inline float wrapped(float angle) {                                          // into (-pi, pi]
    const float a = std::remainder(angle, 2.0f * kPi);
    return a <= -kPi ? a + 2.0f * kPi : a;
}
inline float angleDifference(float a, float b) { return wrapped(a - b); }
inline float heading(const Vec2& way) {                                      // 0 = north, clockwise, 0 .. 2 pi
    const float h = kPi / 2.0f - std::atan2(way.y, way.x);
    return h < 0.0f ? h + 2.0f * kPi : h;
}

// ---- segments
inline Vec2 nearestPoint(const Segment& s, const Vec2& p) {
    const Vec2 way = s.b - s.a;
    const float size = dot(way, way);
    return size > 0.0f ? s.a + way * limited(dot(p - s.a, way) / size, 0.0f, 1.0f) : s.a;
}
inline float distance(const Segment& s, const Vec2& p) { return distance(nearestPoint(s, p), p); }
inline bool crossing(const Segment& s, const Segment& t, Vec2& at) {
    const Vec2 d = s.b - s.a, e = t.b - t.a, between = t.a - s.a;
    const float turn = d.x * e.y - d.y * e.x;
    if (std::abs(turn) < 1e-6f) return false;                                // parallel, or one has no length
    const float alongS = (between.x * e.y - between.y * e.x) / turn, alongT = (between.x * d.y - between.y * d.x) / turn;
    if (!(alongS >= 0.0f && alongS <= 1.0f && alongT >= 0.0f && alongT <= 1.0f)) return false;
    at = s.a + d * alongS;
    return true;
}
inline float distance(const Segment& s, const Segment& t) {
    Vec2 at;
    if (crossing(s, t, at)) return 0.0f;
    return std::min({distance(s, t.a), distance(s, t.b), distance(t, s.a), distance(t, s.b)});
}
// where a circle cuts a segment: 0 .. 2 points, the first one nearer to a
inline int circleHits(const Vec2& centre, float radius, const Segment& s, Vec2 hits[2]) {
    const float size = distance(s.a, s.b);
    if (!(size > 0.0f)) return 0;
    const Vec2 way = (s.b - s.a) * (1.0f / size), to = centre - s.a;
    const float along = dot(to, way), aside = to.y * way.x - to.x * way.y;
    if (!(std::abs(aside) < radius)) return 0;
    const float half = std::sqrt(radius * radius - aside * aside);
    int n = 0;
    for (const float at : {along - half, along + half}) if (at > 0.0f && at < size) hits[n++] = s.a + way * at;
    return n;
}
}  // namespace ai
