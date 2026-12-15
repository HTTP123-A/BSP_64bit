// phys_clean.h - pure physics helpers as plain C++ values (namespace phyc). CHUA THU trong game.
// Date 14/12/2026, job stage11_math_1412, agent phys (part 3: physics helpers that only need the math library).
//
// Rules (same as mgf:: in mg_fast.h): no Env, no exe addresses, no globals. Arguments are structs / floats by value or
// reference; results returned or written through references (reads and writes in exe order where aliasing matters).
// template <class R>: R = float <=> caller x87 PC24, R = double <=> PC53; one rounded op per x87 op, F() = fstp dword.
// Outputs that can come from an op with TWO NaN operands run with FastOps and, only when that output is a NaN, once
// more with X87Ops (x87 NaN rule). Build /O2 /fp:precise, x86 /arch:SSE2, no FMA.
// Helpers marked "DUP mgf" repeat a math_geom function; the coordinator can swap them for the mgf_* one later.
#pragma once
#include "../../../math/math_geom/src/mg_fast.h"

namespace phyc {

using mgf::F;
using mgf::FastOps;
using mgf::Mat44f;
using mgf::Vec2f;
using mgf::Vec3f;
using mgf::Vec4f;
using mgf::X87Ops;
using u32 = uint32_t;

struct Mat33f {   // 9 floats, row-major (Mit_* matrices of the dynamics library)
    float m[9];
};
struct PlaneRecord {   // one plane of BSP_NativePlaneSet: normal, distance, one more float (stride 14h)
    float nx, ny, nz, d, extra;
};
struct AvoidBand {   // BSP_PilotAvoidBands entry: forbidden interval (lo, hi)
    float lo, hi;
};
struct NearBox {   // BSP_ShipAi obstacle node +20h..+3Ch: centre, axis A, axis B, half extents along A and B
    Vec2f centre;
    Vec2f axis_a;
    Vec2f axis_b;
    float extent_a, extent_b;
};
static_assert(sizeof(Mat33f) == 36 && sizeof(PlaneRecord) == 20 && sizeof(AvoidBand) == 8 && sizeof(NearBox) == 32,
              "phyc layouts");

// fld dword + fstp dword (exe copies through the x87 stack): same bits, a signalling NaN comes out quiet
inline float x87_copy(float v) { return mgf::float_of(mgf::x87_copy_bits(mgf::bits_of(v))); }
// and eax, 7FFFFFFFh on the stored bits (fabs on memory, NaN keeps its payload)
inline float abs_bits(float v) { return mgf::float_of(mgf::bits_of(v) & 0x7FFFFFFFu); }

// ------------------------------------------------------------------ DUP mgf: 00419440 BSP_Vector3f_Length
// |v|: x*x, y*y, z*z and the total stored as float (mgf::length_squared_stored), CRT sqrt, stored as float
template <class R> inline float vec3_length(const Vec3f& v) { return mgf::crt_sqrt_float(mgf::length_squared_stored<R>(v)); }

// ------------------------------------------------------------------ DUP mgf: 00B62D10 BSP_Vector4f_Transform
// out = v * M (row vector): out[c] = ((x M[c] + y M[4+c]) + z M[8+c]) + w M[12+c]. v is copied first; out[c] is
// written before column c+1 is read (out may alias M).
template <class R, template <class> class Ops> inline float vec4_column_with(float x, float y, float z, float w,
                                                                             const Mat44f& M, int c) {
    using O = Ops<R>;
    return F(O::add(O::add(O::add(O::mul(x, M.m[c]), O::mul(y, M.m[4 + c])), O::mul(z, M.m[8 + c])),
                    O::mul(w, M.m[12 + c])));
}
template <class R> inline float vec4_column(float x, float y, float z, float w, const Mat44f& M, int c) {
    const float r = vec4_column_with<R, FastOps>(x, y, z, w, M, c);
    return r == r ? r : vec4_column_with<R, X87Ops>(x, y, z, w, M, c);
}
template <class R> inline void vec4_transform(Vec4f& out, const Vec4f& v, const Mat44f& M) {
    const float y = x87_copy(v.y), x = x87_copy(v.x), z = x87_copy(v.z), w = x87_copy(v.w);
    out.x = vec4_column<R>(x, y, z, w, M, 0);
    out.y = vec4_column<R>(x, y, z, w, M, 1);
    out.z = vec4_column<R>(x, y, z, w, M, 2);
    out.w = vec4_column<R>(x, y, z, w, M, 3);
}

// ================================================================== dynamics bodies
// 00C37F40 Dyn_Body_SetMass: the body keeps 1/mass (fld1; fdivrp; fstp)
template <class R> inline float inverse_mass(float mass) { return F(R(1) / R(mass)); }

// 00C31FC0 Dyn_Body_GetMass: fixed body (flag bit 0) -> 0, else 1 / (stored inverse mass)
template <class R> inline float mass_from_inverse(bool fixed, float inverse_mass_value) {
    return fixed ? 0.0f : F(R(1) / R(inverse_mass_value));
}

// 00C35360 Dyn_Body_AddForce: force accumulator += f, component by component (x: acc + f, y/z: f + acc)
template <class R> inline void add_force(Vec3f& acc, const Vec3f& f) {
    acc.x = F(X87Ops<R>::add(acc.x, f.x));
    acc.y = F(X87Ops<R>::add(f.y, acc.y));
    acc.z = F(X87Ops<R>::add(f.z, acc.z));
}

// 00401FE0 Mit_Mat33_MulVec: out[i] = (M[3i+1] vy + M[3i] vx) + M[3i+2] vz. v is copied first; out[i] is written
// before row i+1 of M is read (out may alias M).
template <class R, template <class> class Ops> inline float mat33_row_with(const float* row, float vx, float vy, float vz) {
    using O = Ops<R>;
    return F(O::add(O::add(O::mul(row[1], vy), O::mul(vx, row[0])), O::mul(row[2], vz)));
}
template <class R> inline float mat33_row(const float* row, float vx, float vy, float vz) {
    const float r = mat33_row_with<R, FastOps>(row, vx, vy, vz);
    return r == r ? r : mat33_row_with<R, X87Ops>(row, vx, vy, vz);
}
template <class R> inline void mat33_mul_vec(Vec3f& out, const Mat33f& M, const Vec3f& v) {
    const float vy = x87_copy(v.y), vx = x87_copy(v.x), vz = x87_copy(v.z);
    out.x = mat33_row<R>(M.m + 0, vx, vy, vz);
    out.y = mat33_row<R>(M.m + 3, vx, vy, vz);
    out.z = mat33_row<R>(M.m + 6, vx, vy, vz);
}

// ================================================================== convex hull builder (DYN_ConvexHull_*)
// 00C482B0 DYN_ConvexHull_NormalizeVector: out = in / |in|, |in| == 0 -> divide by 0.1 (NaN length is kept).
// in.y and in.z are read again after out.x is written (out may alias in).
template <class R> inline void hull_normalize(Vec3f& out, const Vec3f& in) {
    const float x = x87_copy(in.x);
    float length = mgf::crt_sqrt_float(mgf::length_squared<R>(Vec3f{x, in.y, in.z}));
    if (length == 0.0f) length = 0.1f;
    const float inv = F(R(1) / R(length));
    out.x = F(X87Ops<R>::mul(x, inv));
    out.y = F(X87Ops<R>::mul(inv, in.y));
    out.z = F(X87Ops<R>::mul(inv, in.z));
}

// 00C48170 DYN_ConvexHull_TriangleNormal: e1 = b - a, e2 = a - c, n = e2 x e1 stored as float, out = n / |n|;
// |n| == 0 -> out = (1, 0, 0). All inputs are read before out is written.
template <class R, template <class> class Ops> inline float cross_term_with(float p, float q, float r, float s) {
    using O = Ops<R>;   // p*q - r*s, the exe's operand order
    return F(O::sub(O::mul(p, q), O::mul(r, s)));
}
template <class R> inline float cross_term(float p, float q, float r, float s) {
    const float v = cross_term_with<R, FastOps>(p, q, r, s);
    return v == v ? v : cross_term_with<R, X87Ops>(p, q, r, s);
}
template <class R> inline void triangle_normal(Vec3f& out, const Vec3f& a, const Vec3f& b, const Vec3f& c) {
    using O = X87Ops<R>;
    const float ax = x87_copy(a.x);
    const float e1x = F(O::sub(b.x, ax));
    const float ay = x87_copy(a.y);
    const float e1y = F(O::sub(b.y, ay));
    const float az = x87_copy(a.z);
    const float e1z = F(O::sub(b.z, az));
    const float e2x = F(O::sub(ax, c.x));
    const float e2y = F(O::sub(ay, c.y));
    const float e2z = F(O::sub(az, c.z));
    const float nx = cross_term<R>(e2y, e1z, e1y, e2z);
    const float ny = cross_term<R>(e1x, e2z, e1z, e2x);
    const float nz = cross_term<R>(e1y, e2x, e1x, e2y);
    const float length = mgf::crt_sqrt_float(mgf::length_squared<R>(Vec3f{nx, ny, nz}));
    if (length == 0.0f) {
        out.x = 1.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        return;
    }
    const float inv = F(R(1) / R(length));
    out.x = F(O::mul(nx, inv));
    out.y = F(O::mul(ny, inv));
    out.z = F(O::mul(inv, nz));
}

// 00C51740 DYN_ConvexHull_PointAboveTriangle: triangle (v0, v1, v2), n = triangle_normal(v1, v2, v0);
// true when n . (p - v0) > eps (NaN -> false)
template <class R> inline bool point_above_triangle(const Vec3f& v0, const Vec3f& v1, const Vec3f& v2, const Vec3f& p,
                                                    float eps) {
    Vec3f n;
    triangle_normal<R>(n, v1, v2, v0);
    const float dx = F(R(p.x) - R(v0.x));
    const float dy = F(R(p.y) - R(v0.y));
    const float dz = F(R(p.z) - R(v0.z));
    const float dot = F((R(dx) * R(n.x) + R(n.y) * R(dy)) + R(n.z) * R(dz));
    return dot > eps;
}

// ================================================================== planes
// 00B650B0 BSP_Plane_Normalize: (n, d) *= 1/|n|; |n| <= 0 or NaN -> everything * 0.
// inv is never a NaN, so every op has at most one NaN operand (plain ops).
template <class R> inline void plane_normalize(Vec4f& p) {
    const float length = vec3_length<R>(Vec3f{p.x, p.y, p.z});
    const float inv = (length > 0.0f) ? F(R(1) / R(length)) : 0.0f;
    p.x = F(R(p.x) * R(inv));
    p.y = F(R(p.y) * R(inv));
    p.z = F(R(inv) * R(p.z));
    p.w = F(R(inv) * R(p.w));
}

// 00B65BA0 BSP_Plane_Transform: out = plane * M (plane copied first, result copied to out)
template <class R> inline void plane_transform(Vec4f& out, const Vec4f& plane, const Mat44f& M) {
    const Vec4f copy = plane;
    Vec4f result;
    vec4_transform<R>(result, copy, M);
    out = result;
}

// 00B999F0 BSP_Plane_IntersectSegment: signed distances d0, d1 of p0, p1 to the plane (n . p - d, stored),
// t = d0 / (d0 - d1), out = p0 + (p1 - p0) t. All inputs are read before out is written.
template <class R, template <class> class Ops> inline Vec3f plane_segment_point_with(const Vec4f& plane, const Vec3f& p0,
                                                                                   const Vec3f& p1) {
    using O = Ops<R>;
    const float y0 = x87_copy(p0.y), x0 = x87_copy(p0.x), z0 = x87_copy(p0.z), d = x87_copy(plane.w);
    const float dot0 = F(O::add(O::add(O::mul(x0, plane.x), O::mul(y0, plane.y)), O::mul(z0, plane.z)));
    const float dist0 = F(O::sub(dot0, d));
    const float x1 = x87_copy(p1.x), y1 = x87_copy(p1.y), z1 = x87_copy(p1.z);
    const float ex = F(O::sub(x1, x0));
    const float ey = F(O::sub(y1, y0));
    const float ez = F(O::sub(z1, z0));
    const float dot1 = F(O::add(O::add(O::mul(x1, plane.x), O::mul(y1, plane.y)), O::mul(z1, plane.z)));
    const float dist1 = F(O::sub(dot1, d));
    const float t = F(O::div(dist0, O::sub(dist0, dist1)));
    const float qx = F(O::mul(ex, t));
    const float qy = F(O::mul(ey, t));
    const float qz = F(O::mul(t, ez));
    return Vec3f{F(O::add(x0, qx)), F(O::add(y0, qy)), F(O::add(z0, qz))};
}
template <class R> inline void plane_intersect_segment(Vec3f& out, const Vec4f& plane, const Vec3f& p0, const Vec3f& p1) {
    Vec3f r = plane_segment_point_with<R, FastOps>(plane, p0, p1);
    if (r.x != r.x || r.y != r.y || r.z != r.z) r = plane_segment_point_with<R, X87Ops>(plane, p0, p1);
    out = r;
}

// 00B651E0 BSP_NativePlaneSet_ClassifySphere: for each plane i, dist = n . c - d (stored). dist < -r -> 0xAAA (outside
// one plane); dist > r -> mask |= 1 << 2i. Returns the mask (starts as `mask`). Results are compares only (no NaN payload).
template <class R> inline u32 classify_sphere(const PlaneRecord* planes, int count, const Vec4f& sphere, u32 mask) {
    if (count <= 0) return mask;
    const float neg_r = -sphere.w;
    for (int i = 0; i < count; ++i) {
        const PlaneRecord& p = planes[i];
        const float dot = F((R(p.nx) * R(sphere.x) + R(p.ny) * R(sphere.y)) + R(p.nz) * R(sphere.z));
        const float dist = F(R(dot) - R(p.d));
        if (neg_r > dist) return 0xAAAu;
        if (dist > sphere.w) mask |= 1u << ((2 * i) & 31);
    }
    return mask;
}

// ================================================================== flight / ship AI
// 006D2040 BSP_AirField_GetHeading: atan2(a, b) of two fields (+94h, +9Ch) as float
inline float airfield_heading(float a, float b) {
    return static_cast<float>(mgf::crt_atan2(static_cast<double>(x87_copy(a)), static_cast<double>(x87_copy(b))));
}

// 009F9ED0 BSP_PilotBot_CommandPitchToPoint (pure part): h = pi/2 - atan2(b, a), one 2 pi step into (-pi, pi],
// result = limit > h ? h : limit (NaN -> limit)
template <class R> inline float pitch_command(float a, float b, float limit) {
    const float angle = static_cast<float>(mgf::crt_atan2(static_cast<double>(x87_copy(b)), static_cast<double>(x87_copy(a))));
    float h = F(R(mgf::kHalfPi) - R(angle));
    if (0.0f > h) h = F(R(h) + R(mgf::kTwoPi));
    if (static_cast<double>(h) > mgf::kPi) h = F(R(h) - R(mgf::kTwoPi));
    const float lim = x87_copy(limit);
    return (lim > h) ? h : lim;
}

// 0099B940 BSP_PilotAvoidBands_Search: if v lies strictly inside a band (first one found), push it to the nearer edge
// (dl = v - lo > dh = hi - v -> hi, else lo); a band covering [-1, 1] -> false. Not inside any band -> true, v unchanged.
template <class R> inline bool avoid_bands_search(const AvoidBand* bands, int count, float& v) {
    if (count <= 0) return true;
    const float x = v;
    for (int i = 0; i < count; ++i) {
        const float lo = bands[i].lo;
        if (!(x > lo)) continue;
        const float hi = bands[i].hi;
        if (!(hi > x)) continue;
        if (-1.0f > lo && hi > 1.0f) return false;
        const float dh = F(R(hi) - R(x));
        const float dl = F(R(x) - R(lo));
        v = (dl > dh) ? x87_copy(hi) : lo;
        return true;
    }
    return true;
}

// 009D80C0 BSP_ShipAi_ObstacleNodePointInNearBox: d = p - centre; |A . d| <= extent_a and |B . d| <= extent_b
// (|x| = sign bit cleared on the stored float; NaN -> false). disabled (byte +68h) -> false.
template <class R> inline bool near_box_contains(bool disabled, const NearBox& box, const Vec2f& p) {
    if (disabled) return false;
    const float dx = F(R(p.x) - R(box.centre.x));
    const float dy = F(R(p.y) - R(box.centre.y));
    const float along = abs_bits(F(R(box.axis_a.y) * R(dy) + R(box.axis_a.x) * R(dx)));
    if (!(box.extent_a >= along)) return false;
    const float across = abs_bits(F(R(dy) * R(box.axis_b.y) + R(dx) * R(box.axis_b.x)));
    return box.extent_b >= across;
}

// 009D92E0 BSP_ShipAiPathNode_LinkAlt (pure part): planar distance of two nodes, 0 when |a-b|^2 <= 1e-10 (or NaN)
template <class R> inline float node_link_distance(const Vec2f& a, const Vec2f& b) {
    const float dx = F(R(a.x) - R(b.x));
    const float dy = F(R(a.y) - R(b.y));
    const float q = F(R(dy) * R(dy) + R(dx) * R(dx));
    if (!(static_cast<double>(q) > 1e-10)) return 0.0f;
    return mgf::crt_sqrt_float(q);
}

}  // namespace phyc
