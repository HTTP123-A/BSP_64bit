// hot_node.h - matrices, spheres and the nodes of the game's scene tree. Row vectors: point * matrix, the place of a thing is row 3.
#pragma once
#include "hot.h"
#include <cstdint>
#include <cstring>

namespace hot {
struct Matrix { float row[4][4]; };
struct Sphere { Vec3 centre; float radius; };
struct Plane { Vec3 normal; float distance; u32 kind; };                 // ? kind: 7 = a side of a camera's view
struct PlaneSet { Plane planes[16]; s32 count; };
AT(PlaneSet, count, 0x140);

enum NodeFlags : u32 { kWorldReady = 2, kInverseReady = 8 };
struct Node {
    u32 table;
    u8 unknown04[4];
    Sphere bounds;
    u8 unknown18[0x18];
    Ref<Node> parent, firstChild;
    u32 unknown38;
    Ref<Node> next;
    u8 unknown40[8];
    u32 views;                                                            // bit set of the views it is drawn in
    float screenScale;                                                    // of a camera
    float shadowDistance;
    u8 unknown54[8];
    u32 flags;
    Matrix inverseWorld;                                                  // of a camera: the view
    u32 sizeFromParent;
    u8 unknownA4[8];
    float opacity;
    Matrix local, world;
    u8 unknown130[8];
    u32 boundsState;
    Sphere worldBounds;
    const Vec3& place() const { return *reinterpret_cast<const Vec3*>(world.row[3]); }
};
AT(Node, bounds, 0x08); AT(Node, parent, 0x30); AT(Node, next, 0x3C); AT(Node, views, 0x48); AT(Node, shadowDistance, 0x50); AT(Node, flags, 0x5C);
AT(Node, sizeFromParent, 0xA0); AT(Node, opacity, 0xAC); AT(Node, world, 0xF0); AT(Node, boundsState, 0x138); AT(Node, worldBounds, 0x13C);

// ---- matrices
struct Rows { __m128 r[4]; };
inline Rows load(const Matrix& m) { return {_mm_loadu_ps(m.row[0]), _mm_loadu_ps(m.row[1]), _mm_loadu_ps(m.row[2]), _mm_loadu_ps(m.row[3])}; }
inline void store(Matrix& m, const Rows& from) { for (int i = 0; i < 4; ++i) _mm_storeu_ps(m.row[i], from.r[i]); }
template <int LANE> __m128 lane(__m128 v) { return _mm_shuffle_ps(v, v, LANE * 0x55); }
inline __m128 turn(__m128 v, const Rows& m) {
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(lane<0>(v), m.r[0]), _mm_mul_ps(lane<1>(v), m.r[1])), _mm_mul_ps(lane<2>(v), m.r[2]));
}
inline __m128 firstThree(__m128 v) { return _mm_and_ps(v, _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0))); }
// a * b, all four columns (row vectors: a point through a, then through b)
__forceinline Rows multiplied(const Rows& a, const Rows& b) {
    Rows result;
    for (int i = 0; i < 4; ++i) result.r[i] = _mm_add_ps(turn(a.r[i], b), _mm_mul_ps(lane<3>(a.r[i]), b.r[3]));
    return result;
}
// The same product as the exe's 0x413920, bit for bit at the x87 precision of the calling thread (control word): at 24 bits every operation rounds
// to a float's 24 bits but keeps a wide exponent, so the SSE product in float is the same except for results below FLT_MIN (made again here);
// at 53 bits the sums run in double and only the stored element is a float.
inline double roundTo24Bits(double x) {                                   // keeps the exponent of a double (x87 at 24 bits)
    uint64_t u; std::memcpy(&u, &x, 8);
    if ((u & 0x7FF0000000000000ull) == 0x7FF0000000000000ull) return x;
    const uint64_t low = u & 0x1FFFFFFFull, half = 0x10000000ull;
    u &= ~0x1FFFFFFFull;
    if (low > half || (low == half && (u & 0x20000000ull))) u += 0x20000000ull;
    std::memcpy(&x, &u, 8);
    return x;
}
template <bool Bits24> float elementLikeX87(const Matrix& a, const Matrix& b, int i, int j) {   // ((a1 b1j + a0 b0j) + a2 b2j) + a3 b3j
    const auto r = [](double x) { return Bits24 ? roundTo24Bits(x) : x; };
    double sum = r(r(static_cast<double>(a.row[i][1]) * b.row[1][j]) + r(static_cast<double>(a.row[i][0]) * b.row[0][j]));
    sum = r(sum + r(static_cast<double>(a.row[i][2]) * b.row[2][j]));
    sum = r(sum + r(static_cast<double>(a.row[i][3]) * b.row[3][j]));
    return static_cast<float>(sum);
}
inline Matrix multipliedLikeExe(const Matrix& a, const Matrix& b, u16 controlWord) {
    Matrix out;
    if ((controlWord & 0x300) != 0) {                                     // 53 bits (workers)
        for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) out.row[i][j] = elementLikeX87<false>(a, b, i, j);
        return out;
    }
    store(out, multiplied(load(a), load(b)));
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (std::fabs(out.row[i][j]) < 1.17549435e-38f) out.row[i][j] = elementLikeX87<true>(a, b, i, j);   // zero or below: the wide exponent counts
    return out;
}
// the inverse of rows at right angles, each with a length of its own, and a place
__forceinline Rows invertedAffine(const Rows& m) {
    __m128 x = _mm_div_ps(m.r[0], _mm_set1_ps(dot3(m.r[0], m.r[0])));
    __m128 y = _mm_div_ps(m.r[1], _mm_set1_ps(dot3(m.r[1], m.r[1])));
    __m128 z = _mm_div_ps(m.r[2], _mm_set1_ps(dot3(m.r[2], m.r[2])));
    __m128 unused = _mm_setzero_ps();
    _MM_TRANSPOSE4_PS(x, y, z, unused);
    const Rows turned{firstThree(x), firstThree(y), firstThree(z)};
    const __m128 place = _mm_sub_ps(_mm_setzero_ps(), turn(m.r[3], turned));
    return {turned.r[0], turned.r[1], turned.r[2], _mm_or_ps(firstThree(place), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f))};
}

// for matrices whose last column is 0 0 0 1
inline void composeAffine(Matrix& out, const Matrix& local, const Matrix& parent) {
    const Rows a = load(local), b = load(parent);
    Rows result;
    for (int i = 0; i < 3; ++i) result.r[i] = firstThree(turn(a.r[i], b));
    const __m128 place = firstThree(_mm_add_ps(turn(a.r[3], b), b.r[3]));
    result.r[3] = _mm_or_ps(place, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
    store(out, result);
}
// as the exe (B6D4D0) where the sum is zero or below the float range: there the x87's wide exponent counts.
// row i: (l[i][0] p[0][j] + l[i][1] p[1][j]) + l[i][2] p[2][j], the place row + p[3][j]; Bits24 = the precision of the thread
template <bool Bits24> void composeAffineLikeX87(Matrix& out, const Matrix& local, const Matrix& parent) {
    const auto r = [](double x) { return Bits24 ? roundTo24Bits(x) : x; };
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 3; ++j) {
            if (!(std::fabs(out.row[i][j]) < 1.17549435e-38f)) continue;
            double sum = r(r(static_cast<double>(local.row[i][0]) * parent.row[0][j]) + r(static_cast<double>(local.row[i][1]) * parent.row[1][j]));
            sum = r(sum + r(static_cast<double>(local.row[i][2]) * parent.row[2][j]));
            if (i == 3) sum = r(sum + parent.row[3][j]);
            out.row[i][j] = static_cast<float>(sum);
        }
}
inline float longestRowSquared(const Matrix& m) {
    float longest = 0.0f;
    for (int i = 0; i < 3; ++i) {
        const __m128 row = _mm_loadu_ps(m.row[i]);
        const float square = dot3(row, row);
        if (square > longest) longest = square;
    }
    return longest;
}
inline __m128 transformPoint(const Vec3& point, const Matrix& m) {
    const Rows rows = load(m);
    return _mm_add_ps(turn(load3(&point), rows), rows.r[3]);
}
inline float depthOf(const Vec3& p, const Matrix& m) { return p.x * m.row[0][2] + p.y * m.row[1][2] + p.z * m.row[2][2] + m.row[3][2]; }
inline Sphere transformSphere(const Sphere& from, const Matrix& m) {
    Sphere out;
    _mm_storeu_ps(&out.centre.x, transformPoint(from.centre, m));
    out.radius = from.radius * std::sqrt(longestRowSquared(m));
    return out;
}

// ---- nodes
inline void refreshWorld(Node& node, bool bits24 = false) {              // bits24: the precision of the thread (the exe's B6DB70 uses B6D4D0)
    if (node.flags & kWorldReady) return;
    if (node.parent) {
        refreshWorld(*node.parent.get(), bits24);
        composeAffine(node.world, node.local, node.parent->world);
        if (bits24) composeAffineLikeX87<true>(node.world, node.local, node.parent->world);
        else composeAffineLikeX87<false>(node.world, node.local, node.parent->world);
    } else {
        store(node.world, load(node.local));
    }
    node.flags |= kWorldReady;
}

// ---- view volume
constexpr u32 kOutside = 0xAAA;                                           // else two bits a plane: 1 = wholly on the inner side
inline u32 classify(const PlaneSet& set, const Sphere& sphere, u32 sides = 0) {
    const __m128 centre = load3(&sphere.centre);
    s32 i = 0;
    // Four planes at a time, with the same addition order as dot3.
    for (; i + 4 <= set.count; i += 4) {
        const Plane* p = set.planes + i;
        __m128 x = _mm_loadu_ps(&p[0].normal.x);
        __m128 y = _mm_loadu_ps(&p[1].normal.x);
        __m128 z = _mm_loadu_ps(&p[2].normal.x);
        __m128 d = _mm_loadu_ps(&p[3].normal.x);
        _MM_TRANSPOSE4_PS(x, y, z, d);
        const __m128 xy = _mm_add_ps(_mm_mul_ps(x, splat(sphere.centre.x)), _mm_mul_ps(y, splat(sphere.centre.y)));
        const __m128 dist = _mm_sub_ps(_mm_add_ps(xy, _mm_mul_ps(z, splat(sphere.centre.z))), d);
        if (_mm_movemask_ps(_mm_cmplt_ps(dist, splat(-sphere.radius)))) return kOutside;
        unsigned mask = _mm_movemask_ps(_mm_cmpgt_ps(dist, splat(sphere.radius)));
        mask = (mask | (mask << 2)) & 0x33;
        sides |= ((mask | (mask << 1)) & 0x55) << (2 * i);
    }
    for (; i < set.count; ++i) {
        const float distance = dot3(load3(&set.planes[i].normal), centre) - set.planes[i].distance;
        if (distance < -sphere.radius) return kOutside;
        if (distance > sphere.radius) sides |= 1u << ((2 * i) & 31);
    }
    return sides;
}
}  // namespace hot
