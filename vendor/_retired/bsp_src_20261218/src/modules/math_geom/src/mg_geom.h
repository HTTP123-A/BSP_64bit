// mg_geom.h - 2D/3D geometry tests of the math_geom cluster (port_math_geom_1211, 11/12/2026). CHUA THU GAME.
// Thin Env adapters (job stage11_math_1412, 14/12/2026): load the structs, call the clean mgf:: function of
// mgf_geom.h, store, return. R = float (PC24) | double (PC53). Children outside the cluster are called through the exe.
#pragma once
#include "mg_mat.h"
#include "mgf_geom.h"

namespace mg {

template <class E> inline mgf::Vec2f geom_ld2(E& e, u32 a) { return mgf::Vec2f{e.rf(a), e.rf(a + 4)}; }
template <class E> inline mgf::Vec3f geom_ld3(E& e, u32 a) { return mgf::Vec3f{e.rf(a), e.rf(a + 4), e.rf(a + 8)}; }
template <class E> inline void geom_st2(E& e, u32 a, const mgf::Vec2f& v) { e.wf(a, v.x); e.wf(a + 4, v.y); }

// 004F2FD0 BSP_Circle2f_ContainsPoint (ecx = circle {cx, cy, r}, [4] = p; ret 4) -> eax: r*r > dx^2 + dy^2
template <class R, class E> inline u32 circle_contains_4f2fd0(E& e, u32 c, u32 p) {
    const mgf::Circle2f circle{geom_ld2(e, c), e.rf(c + 8)};
    return mgf::circle_contains<R>(circle, geom_ld2(e, p)) ? 1u : 0u;
}
// 004F3090 BSP_Rect2f_SeparationDistance (ecx = a {x0, y0, x1, y1}, [4] = b; ret 4) -> ST0: 0 if overlapping
template <class R, class E> inline float rect_separation_4f3090(E& e, u32 a, u32 b) {
    const mgf::Rect2f ra{e.rf(a), e.rf(a + 4), e.rf(a + 8), e.rf(a + 0xC)};
    const mgf::Rect2f rb{e.rf(b), e.rf(b + 4), e.rf(b + 8), e.rf(b + 0xC)};
    return mgf::rect_separation<R>(ra, rb);
}
// 004F3730 BSP_Math_SegmentCrossing2D (ecx = p0, edx = p1, [4] = q0, [8] = q1, [C] = float2* out; ret 0Ch) -> al
// ENV remains (the call): child 004F3630 BSP_Math_SegmentParameters2D (ecx = p0, edx = &d, q0, &e, &s, &t; ret 10h)
// stays in the exe; the math before / after it is mgf::segment_crossing_setup / segment_crossing_finish.
constexpr u32 kSegParams2D = ::game::exe::fn::other::BSP_Math_SegmentParameters2D;
template <class R, class E> inline u32 segment_crossing_4f3730(E& e, u32 p0, u32 p1, u32 q0, u32 q1, u32 out) {
    const mgf::SegmentCrossingSetup su =
        mgf::segment_crossing_setup<R>(geom_ld2(e, p0), geom_ld2(e, p1), geom_ld2(e, q0), geom_ld2(e, q1));
    const u32 mk = e.local_mark();
    const u32 d = e.local(8), ev = e.local(8), ps = e.local(4), pt = e.local(4);
    geom_st2(e, d, su.d);
    geom_st2(e, ev, su.e);
    e.w32(ps, q1);    // the exe reuses its arg slots ([esp+20h] = q1, [esp+1Ch] = q0) as the s / t outputs
    e.w32(pt, q0);
    const u32 ok = ci(e, kSegParams2D, p0, {q0, ev, ps, pt}, d) & 0xFF;
    const float s = e.rf(ps), t = e.rf(pt);
    e.local_release(mk);
    if (!ok) return 0;
    mgf::Vec2f o;
    if (!mgf::segment_crossing_finish<R>(su, s, t, o)) return 0;
    geom_st2(e, out, o);
    return 1;
}
// 004F4430 BSP_Circle2D_TangentPoints (ecx = circle, [4] = a, [8] = out1, [C] = out2; ret 0Ch) -> al
// ENV remains (the call): child 004F3810 BSP_Circle2D_TangentChord (ecx = circle, [4] = a, [8] = &T1, [C] = &T2; ret 0Ch)
// stays in the exe; out1 = T1 + T2, out2 = T1 - T2 is mgf::tangent_points_from_chord.
constexpr u32 kTangentChord = ::game::exe::fn::other::BSP_Circle2D_TangentChord;
template <class R, class E> inline u32 circle_tangents_4f4430(E& e, u32 c, u32 a, u32 o1, u32 o2) {
    const u32 mk = e.local_mark();
    const u32 t1 = e.local(8), t2 = e.local(8);
    const u32 ok = ci(e, kTangentChord, c, {a, t1, t2}, t1) & 0xFF;
    const mgf::Vec2f T1 = geom_ld2(e, t1), T2 = geom_ld2(e, t2);
    e.local_release(mk);
    if (!ok) return 0;
    mgf::Vec2f out1, out2;
    mgf::tangent_points_from_chord<R>(T1, T2, out1, out2);
    geom_st2(e, o1, out1);
    geom_st2(e, o2, out2);
    return 1;
}

// 0085D020 BSP_Geometry_SegmentIntersectTriangle (ecx = p0, edx = p1, [4] = A, [8] = B, [C] = C, [10] = out; ret 10h) -> al
template <class R, class E> inline u32 seg_tri_85d020(E& e, u32 p0, u32 p1, u32 A, u32 B, u32 C, u32 out) {
    mgf::Vec3f hit;
    if (!mgf::segment_triangle<R>(geom_ld3(e, p0), geom_ld3(e, p1), geom_ld3(e, A), geom_ld3(e, B), geom_ld3(e, C), hit))
        return 0;
    e.wf(out, hit.x);
    e.wf(out + 4, hit.y);
    e.wf(out + 8, hit.z);
    return 1;
}

}  // namespace mg
