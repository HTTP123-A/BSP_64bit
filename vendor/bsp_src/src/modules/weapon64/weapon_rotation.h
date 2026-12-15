// weapon_rotation.h - directions and rotations, in the game's own order of operations (stage 11 lane D, group 2). No game memory.
#pragma once
#include "weapon_angles.h"

namespace weapon64 {

struct Axes { Vec3 right, up, forward; };                  // rows of a rotation: a direction d turns into d.x * right + d.y * up + d.z * forward
struct PitchYaw { float pitch, yaw; };                     // yaw to the right is positive here; a turret counts it the other way round

inline Vec3 plus(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 times(const Vec3& a, float k) { return {a.x * k, a.y * k, a.z * k}; }
inline float absolute(float x) { return x > 0.0f ? x : -0.0f - x; }

// |v| without a lower limit                                                            exe 0x419440
// The exe stores every square before it adds them; the sum stays in the register.
template <class Reg> inline float length_of(const Vec3& v) { return square_root(store(load<Reg>(v.y * v.y) + load<Reg>(v.x * v.x) + load<Reg>(v.z * v.z))); }
// the direction of v, (0, 0, 0) for (0, 0, 0)                                          exe 0x419510
template <class Reg> inline Vec3 unit(const Vec3& v) { const float n = length_of<Reg>(v); return times(v, n > 0.0f ? 1.0f / n : 0.0f); }
template <class Reg> inline Vec3 cross(const Vec3& a, const Vec3& b) {                                         // exe 0x4F9B30
    const auto part = [](float p, float q, float r, float s) { return store(load<Reg>(p) * load<Reg>(q) - load<Reg>(r) * load<Reg>(s)); };
    return {part(a.y, b.z, b.y, a.z), part(a.z, b.x, b.z, a.x), part(a.x, b.y, b.x, a.y)};
}
template <class Reg> inline Vec3 turned(const Vec3& d, const Axes& m) {                                        // exe 0x42D0D0
    const auto part = [&](float r, float u, float f) { return store(load<Reg>(d.y) * load<Reg>(u) + load<Reg>(d.x) * load<Reg>(r) + load<Reg>(d.z) * load<Reg>(f)); };
    return {part(m.right.x, m.up.x, m.forward.x), part(m.right.y, m.up.y, m.forward.y), part(m.right.z, m.up.z, m.forward.z)};
}
// a point given in the axes of a body that stands at `origin`                          exe 0x4142E0
template <class Reg> inline Vec3 placed(const Vec3& p, const Axes& m, const Vec3& origin) {
    const auto part = [&](float r, float u, float f, float o) { return store(load<Reg>(p.y) * load<Reg>(u) + load<Reg>(p.x) * load<Reg>(r) + load<Reg>(p.z) * load<Reg>(f) + load<Reg>(o)); };
    return {part(m.right.x, m.up.x, m.forward.x, origin.x), part(m.right.y, m.up.y, m.forward.y, origin.y), part(m.right.z, m.up.z, m.forward.z, origin.z)};
}
template <class Reg> inline Axes both(const Axes& first, const Axes& then) {                                   // exe 0x413920; + 0.0f: no negative zeros, as there
    const auto row = [&](const Vec3& v) { const Vec3 t = turned<Reg>(v, then); return Vec3{t.x + 0.0f, t.y + 0.0f, t.z + 0.0f}; };
    return {row(first.right), row(first.up), row(first.forward)};
}

// The axes of a body that turned for one second with `rates` (radians per second around x, y, z).                 exe 0x85E4D0 from the identity, 0xB63F10, 0xB64780, 0x85D3D0
template <class Reg> inline Axes turned_for_a_second(const Vec3& rates) {
    const float angle = square_root(store(dot_yxz<Reg>(rates, rates)));
    const Vec3 axis{rates.x / angle, rates.y / angle, rates.z / angle};
    const float x = absolute(axis.x), y = absolute(axis.y), z = absolute(axis.z);
    const Vec3 side = x > y && x > z ? Vec3{0, 1, 0} : y > x && y > z ? Vec3{0, 0, 1} : Vec3{1, 0, 0};          // any direction that is not the axis
    const Vec3 f = unit<Reg>(axis), r = unit<Reg>(cross<Reg>(side, f)), u = unit<Reg>(cross<Reg>(f, r));
    const float s = static_cast<float>(std::sin(static_cast<double>(-angle))), c = static_cast<float>(std::cos(static_cast<double>(-angle)));
    const Axes intoAxis{{r.x + 0.0f, u.x + 0.0f, f.x + 0.0f}, {r.y + 0.0f, u.y + 0.0f, f.y + 0.0f}, {r.z + 0.0f, u.z + 0.0f, f.z + 0.0f}};
    const Axes around{{c, s, 0}, {-0.0f - s, c, 0}, {0, 0, 1}}, back{r, u, f};
    Axes m = both<Reg>(both<Reg>(intoAxis, around), back);
    m.right = unit<Reg>(m.right);                          // and make it a clean rotation again
    const float along = store(dot_yxz<Reg>(m.up, m.right));
    m.up = unit<Reg>(minus(m.up, times(m.right, along)));
    m.forward = unit<Reg>(cross<Reg>(m.right, m.up));
    return m;
}

struct Point2 { float x, z; };                             // on the map, seen from above

// |v| on the map, 0 below 1e-5                                                         exe 0x414C60
template <class Reg> inline float length_or_zero(Point2 v) {
    const float square = store(load<Reg>(v.x) * load<Reg>(v.x) + load<Reg>(v.z) * load<Reg>(v.z));
    return static_cast<double>(square) > 1e-10 ? square_root(square) : 0.0f;
}
// where the line a0-a1 crosses the line b0-b1; false: they do not meet                 exe 0x4F3730, 0x4F3630, 0x4F3560
template <class Reg> inline bool lines_cross(Point2 a0, Point2 a1, Point2 b0, Point2 b1, Point2& at) {
    const Point2 a{a1.x - a0.x, a1.z - a0.z}, b{b1.x - b0.x, b1.z - b0.z};
    const auto L = [](float f) { return load<Reg>(f); };
    const float turn = store(L(b.x) * L(a.z) - L(b.z) * L(a.x));
    const float size = absolute(turn) > 1.0f ? absolute(turn) : 1.0f;
    if (L(size) * L(9.99999975e-05f) > L(absolute(turn))) return false;     // side by side
    const float alongA = store((L(b0.z) * L(b.x) + L(a0.x) * L(b.z) - L(b0.x) * L(b.z) - L(a0.z) * L(b.x)) / L(turn));
    const float alongB = store((L(a0.z) * L(a.x) + L(b0.x) * L(a.z) - L(a0.x) * L(a.z) - L(b0.z) * L(a.x)) / L(-turn));
    if (!(alongA >= 0.0f && 1.0f >= alongA && alongB >= 0.0f && 1.0f >= alongB)) return false;
    at = {a0.x + a.x * alongA, a0.z + a.z * alongA};
    return true;
}

}  // namespace weapon64
