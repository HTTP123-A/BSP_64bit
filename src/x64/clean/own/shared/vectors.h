// vectors.h - vectors, turns, poses and boxes for all subjects. A vector is a row: world = local.x * right + local.y * up + local.z * front + place.
#pragma once
#include "game.h"
#include "../hot_node.h"
#include <bit>
#include <algorithm>
#include <cfloat>
#include <cmath>

namespace game {
inline Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator-(Vec3 a) { return {-a.x, -a.y, -a.z}; }
inline Vec3 operator*(Vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline Vec3& operator+=(Vec3& a, Vec3 b) { return a = a + b; }
inline float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(Vec3 a, Vec3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float lengthSquared(Vec3 a) { return dot(a, a); }
inline float length(Vec3 a) { return std::sqrt(dot(a, a)); }
inline float lengthAsExe(Vec3 a) {                                         // as the exe (419440): each square a float, the sum in extended precision
    const float xx = a.x * a.x, yy = a.y * a.y, zz = a.z * a.z;
    return static_cast<float>(std::sqrt(static_cast<double>(static_cast<float>(static_cast<double>(yy) + xx + zz))));
}
inline Vec3 normalizedAsExe(Vec3 a) {                                     // as the exe (419510): a * (1 / length), a * 0 without a length,
    const float length = std::sqrt(dot(a, a));                             // so an infinite or NaN part gives NaN
    return a * (length > 0.0f ? 1.0f / length : 0.0f);
}
inline Vec3 dividedByLengthAsExe(Vec3 a) {                                // as the exe (42B260): the squares added in extended precision, a length of its own below 1e-5,
    const float square = static_cast<float>((static_cast<double>(a.y) * a.y + static_cast<double>(a.x) * a.x) + static_cast<double>(a.z) * a.z);
    const float length = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 1e-5f;   // and each part divided by it
    return {a.x / length, a.y / length, a.z / length};
}
inline Vec3 unit(Vec3 a) {                                                // a vector without length stays as it is
    const float l = length(a);
    return l > 0.0f ? a * (1.0f / l) : a;
}
inline Vec3 magnitude(Vec3 a) { return {std::fabs(a.x), std::fabs(a.y), std::fabs(a.z)}; }
inline Vec3 least(Vec3 a, Vec3 b) { return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)}; }
inline Vec3 most(Vec3 a, Vec3 b) { return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)}; }
inline float& axisOf(Vec3& v, int axis) { return (&v.x)[axis]; }
inline float axisOf(const Vec3& v, int axis) { return (&v.x)[axis]; }

struct Turn {                                                             // three rows; of a turned body: its axes in the world
    Vec3 right, up, front;
    Vec3 apply(Vec3 v) const { return right * v.x + up * v.y + front * v.z; }
    Vec3 applyInverse(Vec3 v) const { return {dot(right, v), dot(up, v), dot(front, v)}; }                         // only for a turn without scale
    const Vec3& row(int i) const { return (&right)[i]; }
    Turn then(const Turn& next) const { return {next.apply(right), next.apply(up), next.apply(front)}; }
};
struct Pose {
    Turn turn;
    Vec3 place;
    Vec3 toWorld(Vec3 local) const { return turn.apply(local) + place; }
    Vec3 toLocal(Vec3 world) const { return turn.applyInverse(world - place); }
    Pose then(const Pose& next) const { return {turn.then(next.turn), next.toWorld(place)}; }
};
static_assert(sizeof(Pose) == 0x30);
struct Matrix {                                                           // the same with a fourth column, as the picture needs it
    struct Row { Vec3 v; float w; } right, up, front, place;
    Turn turn() const { return {right.v, up.v, front.v}; }
    Pose pose() const { return {turn(), place.v}; }
    static Matrix of(const Pose& p) { return {{p.turn.right, 0.0f}, {p.turn.up, 0.0f}, {p.turn.front, 0.0f}, {p.place, 1.0f}}; }
    Matrix times(const Matrix& next) const {                              // the whole 4x4 product, fourth column included (0x413920)
        const auto a = std::bit_cast<hot::Matrix>(*this);
        const auto b = std::bit_cast<hot::Matrix>(next);
        const bool bits24 = (cpu().cw & 0x300) == 0;
        hot::Matrix out;
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                out.row[i][j] = bits24 ? hot::elementLikeX87<true>(a, b, i, j) : hot::elementLikeX87<false>(a, b, i, j);
        return std::bit_cast<Matrix>(out);
    }
};
static_assert(sizeof(Matrix) == 0x40);

struct Box {
    Vec3 low, high;
    Vec3 middle() const { return (low + high) * 0.5f; }
    Vec3 half() const { return (high - low) * 0.5f; }
    void add(const Box& other) { low = least(low, other.low); high = most(high, other.high); }
    bool touches(const Box& other) const {
        return low.x <= other.high.x && other.low.x <= high.x && low.y <= other.high.y && other.low.y <= high.y && low.z <= other.high.z && other.low.z <= high.z;
    }
};
inline Box boxAround(Vec3 half) { return {-half, half}; }
inline Box emptyBox() { return {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}}; }
inline Box boxInWorld(const Box& local, const Pose& pose) {               // the upright box around the turned one
    const Vec3 middle = pose.toWorld(local.middle()), half = local.half();
    const Turn size{magnitude(pose.turn.right), magnitude(pose.turn.up), magnitude(pose.turn.front)};
    const Vec3 reach = size.apply(half);
    return {middle - reach, middle + reach};
}

// ---- in doubles, for long sums
struct Exact { double x = 0.0, y = 0.0, z = 0.0; };
inline Exact operator+(Exact a, Exact b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Exact operator-(Exact a, Exact b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Exact operator-(Exact a) { return {-a.x, -a.y, -a.z}; }
inline Exact operator*(Exact a, double s) { return {a.x * s, a.y * s, a.z * s}; }
inline double dot(Exact a, Exact b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Exact cross(Exact a, Exact b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline Exact exact(Vec3 v) { return {v.x, v.y, v.z}; }
inline Vec3 rounded(Exact v) { return {static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z)}; }
}  // namespace game
