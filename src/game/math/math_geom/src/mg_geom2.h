// mg_geom2.h - Env adapters of mgf_geom2.h (job stage11_math_1412, agent rl, 14/12/2026). CHUA THU trong game.
// The functions here were machine-translated before (rest_lift rl_lifted*.h, fxlift.py); they are NOT hooked by
// mg_game32.cpp yet (the generator adds them: prolog / ret N per function in work\ag_rl\NOTES_rl.md).
// Each adapter: load the structs as raw bits (a signalling NaN stays signalling until the mgf:: code), call, store.
// R = float (PC24) | double (PC53).
#pragma once
#include "mg_mat.h"
#include "mgf_geom2.h"

namespace mg {

// raw 32-bit words -> any POD of floats
template <class T, class E> inline T ld_raw(E& e, u32 a) {
    static_assert(sizeof(T) % 4 == 0, "float struct");
    T r;
    u32 w[sizeof(T) / 4];
    for (u32 i = 0; i < sizeof(T) / 4; ++i) w[i] = e.r32(a + 4 * i);
    std::memcpy(&r, w, sizeof(T));
    return r;
}
template <class T, class E> inline void st_raw(E& e, u32 a, const T& v) {
    u32 w[sizeof(T) / 4];
    std::memcpy(w, &v, sizeof(T));
    for (u32 i = 0; i < sizeof(T) / 4; ++i) e.w32(a + 4 * i, w[i]);
}
inline mgf::Vec2f vec2_of_bits(u32 x, u32 y) { const u32 w[2] = {x, y}; mgf::Vec2f v; std::memcpy(&v, w, 8); return v; }

// 00B63D50 BSP_Matrix_BuildOrthogonalScaledAffineInverse (ecx = out, edx = in; ret 0). out may alias in.
template <class R, class E> inline void affine_inverse_b63d50(E& e, u32 out, u32 in) {
    mgf::Mat44f m = ldm(e, in);
    if (out == in) {
        mgf::affine_inverse<R>(m, m);
        stm(e, out, m);
    } else {
        mgf::Mat44f o;
        mgf::affine_inverse<R>(o, m);
        stm(e, out, o);
    }
}

// 009D7780 BSP_OrientedRect_DistanceToPoint (ecx = owner, rect at owner + 0x20; [4] = p; ret 4) -> ST0
template <class R, class E> inline float oriented_rect_distance_9d7780(E& e, u32 owner, u32 p) {
    return mgf::oriented_rect_distance<R>(ld_raw<mgf::OrientedRect2f>(e, owner + 0x20), ld_raw<mgf::Vec2f>(e, p));
}

// 0071CF30 BSP_OrientedRect_ClampPoint (ecx = box; [4] = out, [8] p.x, [C] p.y, [10] d.x, [14] d.y; ret 14h) -> eax = out
template <class R, class E> inline u32 oriented_box_clamp_71cf30(E& e, u32 box, u32 out, u32 px, u32 py, u32 dx, u32 dy) {
    const mgf::Vec2f r = mgf::oriented_box_clamp<R>(ld_raw<mgf::OrientedBox2f>(e, box), vec2_of_bits(px, py), vec2_of_bits(dx, dy));
    st_raw(e, out, r);
    return out;
}

// 0085CDB0 BSP_Geometry_SegmentBoxHit (ecx = out, edx = box min, [4] = box max, [8] = a, [C] = b; ret 0Ch) -> al
template <class R, class E> inline u32 segment_box_hit_85cdb0(E& e, u32 out, u32 lo, u32 hi, u32 a, u32 b) {
    mgf::Vec3f h;
    if (!mgf::segment_box_hit<R>(ldv3(e, lo), ldv3(e, hi), ldv3(e, a), ldv3(e, b), h)) return 0;
    stv3(e, out, h);
    return 1;
}

// 0085DF60 BSP_Geometry_SphereTriangleDistance (ecx = p, edx = v0, [4] = v1, [8] = v2; ret 8) -> ST0 = squared distance
template <class R, class E> inline float sphere_triangle_85df60(E& e, u32 p, u32 v0, u32 v1, u32 v2) {
    return mgf::sphere_triangle_distance_sq<R>(ldv3(e, p), ldv3(e, v0), ldv3(e, v1), ldv3(e, v2));
}

// 0046FF70 BSP_Geometry_PointSegmentDistance (ecx = p, edx = a, [4] = b; ret 4) -> ST0
template <class R, class E> inline float point_segment_distance_46ff70(E& e, u32 p, u32 a, u32 b) {
    return mgf::point_segment_distance<R>(ldv3(e, p), ldv3(e, a), ldv3(e, b));
}
// 00470150 BSP_Geometry_PointProjectsOntoSegment (ecx = p, edx = a, [4] = b; ret 4) -> al (eax = 0 / 1 or al = 0)
template <class R, class E> inline u32 point_projects_470150(E& e, u32 p, u32 a, u32 b) {
    return mgf::point_projects_onto_segment<R>(ldv3(e, p), ldv3(e, a), ldv3(e, b)) ? 1u : 0u;
}

// 004F4B50 BSP_Segment2f_ClampedClosestPoint (ecx = segment {a, b}, [4] = out, [8] = p; ret 8) -> eax = out.
// The p pointer bits are the stale s of the degenerate case (see mgf::segment_clamped_closest).
template <class R, class E> inline u32 segment_closest_4f4b50(E& e, u32 seg, u32 out, u32 p) {
    const mgf::Vec2f r = mgf::segment_clamped_closest<R>(ld_raw<mgf::Segment2f>(e, seg), ld_raw<mgf::Vec2f>(e, p), mgf::float_of(p));
    st_raw(e, out, r);
    return out;
}
// 004F4520 BSP_Circle2f_IntersectionsByCenters (ecx = c0, edx = c1, [4] = r0, [8] = r1, [C] = out1, [10] = out2;
// ret 10h) -> eax = 2 / 1 / 0 / -1 / -2. Tangent case: the exe writes out2 then out1 (same values).
template <class R, class E> inline u32 circle_intersections_4f4520(E& e, u32 c0, u32 c1, u32 r0, u32 r1, u32 o1, u32 o2) {
    mgf::Vec2f a, b;
    const int n = mgf::circle_intersections<R>(ld_raw<mgf::Vec2f>(e, c0), ld_raw<mgf::Vec2f>(e, c1), mgf::float_of(r0), mgf::float_of(r1), a, b);
    if (n == 1) { st_raw(e, o2, b); st_raw(e, o1, a); }
    if (n == 2) { st_raw(e, o1, a); st_raw(e, o2, b); }
    return static_cast<u32>(n);
}

// 0046F940 BSP_Geometry_ClosestPointsBetweenLines (ecx = o1, edx = d1, [4] = o2, [8..10] = d2 by value,
// [14] = out1 or 0, [18] = out2 or 0; ret 18h) -> ST0 = distance
template <class R, class E> inline float closest_lines_46f940(E& e, u32 o1, u32 d1, u32 o2, u32 d2x, u32 d2y, u32 d2z, u32 out1, u32 out2) {
    const u32 w[3] = {d2x, d2y, d2z};
    mgf::Vec3f d2, p1, p2;
    std::memcpy(&d2, w, 12);
    const float dist = mgf::closest_points_between_lines<R>(ldv3(e, o1), ldv3(e, d1), ldv3(e, o2), d2, &p1, &p2);
    if (out1) stv3(e, out1, p1);
    if (out2) stv3(e, out2, p2);
    return dist;
}

}  // namespace mg
