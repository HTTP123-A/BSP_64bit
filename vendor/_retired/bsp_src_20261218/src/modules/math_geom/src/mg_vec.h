// mg_vec.h - scalar / vector3 / angle leaves of the math_geom cluster (port_math_geom_1211, 11/12/2026). CHUA THU GAME.
// Translated from bsp_vanilla.exe with capstone (asm/<addr>_*.asm, tools/fdis.py); x87 stack traced op by op.
// 14/12/2026 (stage11_math_1412): the math lives in mgf_vec.h / mg_fast.h (namespace mgf, plain values). Every Env
// function below is a THIN adapter (same name + signature as before, used by the harness dispatch, mg_game32.cpp and
// other clusters): load the structs from exe memory, call mgf::, store. Functions that write an output before they have
// read every input go through ExeWindow, so aliasing of the exe arguments (out == in, partial overlap) is kept.
#pragma once
#include "mg_core.h"
#include "mgf_vec.h"

namespace mg {

// ------------------------------------------------------------------ adapter helpers (exe memory <-> mgf values)
// loads keep the exact bits (a signalling NaN stays signalling until the mgf function copies it like the exe)
template <class E> MGF_INLINE float ldf(E& e, u32 a) { return mgf::float_of(e.r32(a)); }
template <class E> inline void stf(E& e, u32 a, float v) { e.w32(a, mgf::bits_of(v)); }
template <class E> inline mgf::Vec2f ld2f(E& e, u32 a) { return mgf::Vec2f{ldf(e, a), ldf(e, a + 4)}; }
template <class E> inline mgf::Vec3f ld3f(E& e, u32 a) { return mgf::Vec3f{ldf(e, a), ldf(e, a + 4), ldf(e, a + 8)}; }
template <class E> inline mgf::Vec4f ld4f(E& e, u32 a) { return mgf::Vec4f{ldf(e, a), ldf(e, a + 4), ldf(e, a + 8), ldf(e, a + 12)}; }
template <class E> inline mgf::Aabb3f ld_aabb3f(E& e, u32 a) { return mgf::Aabb3f{ld3f(e, a), ld3f(e, a + 12)}; }
template <class E> inline mgf::Mat44f ld_mat44f(E& e, u32 a) { mgf::Mat44f m; for (int i = 0; i < 16; ++i) m.m[i] = ldf(e, a + 4 * i); return m; }
template <class E> inline void st2f(E& e, u32 a, const mgf::Vec2f& v) { stf(e, a, v.x); stf(e, a + 4, v.y); }
template <class E> inline void st3f(E& e, u32 a, const mgf::Vec3f& v) { stf(e, a, v.x); stf(e, a + 4, v.y); stf(e, a + 8, v.z); }
inline mgf::Vec3f to_vec3f(const V3& v) { return mgf::Vec3f{v.x, v.y, v.z}; }
inline V3 to_v3(const mgf::Vec3f& v) { return V3{v.x, v.y, v.z}; }

// Exe memory of one call copied to the stack. Operand ranges that overlap in the exe are merged into one local block
// (same relative offsets), so out == in or any partial overlap behaves as in the exe; only outputs are stored back.
struct ExeWindow {
    u32 lo[4], hi[4];
    int pos[4];
    int n = 0;
    alignas(16) u8 pool[256];
    void want(u32 a, u32 size) { lo[n] = a; hi[n] = a + size; ++n; }
    template <class E> void load(E& e) {
        for (bool merged = true; merged;) {
            merged = false;
            for (int i = 0; i < n && !merged; ++i)
                for (int j = i + 1; j < n && !merged; ++j)
                    if (lo[i] < hi[j] && lo[j] < hi[i]) {
                        lo[i] = lo[i] < lo[j] ? lo[i] : lo[j];
                        hi[i] = hi[i] > hi[j] ? hi[i] : hi[j];
                        lo[j] = lo[n - 1];
                        hi[j] = hi[n - 1];
                        --n;
                        merged = true;
                    }
        }
        int used = 0;
        for (int i = 0; i < n; ++i) {
            pos[i] = used;
            u32 a = lo[i];
            for (; a + 4 <= hi[i]; a += 4, used += 4) { const u32 w = e.r32(a); std::memcpy(pool + used, &w, 4); }
            for (; a < hi[i]; ++a) pool[used++] = e.r8(a);
            used = (used + 3) & ~3;
        }
    }
    u8* ptr(u32 a) {
        for (int i = 0; i < n; ++i)
            if (lo[i] <= a && a < hi[i]) return pool + pos[i] + (a - lo[i]);
        return pool;   // not reached: every operand was registered with want()
    }
    template <class T> T& ref(u32 a) { return *reinterpret_cast<T*>(ptr(a)); }
    template <class E> void store(E& e, u32 a, u32 size) {
        for (u32 k = 0; k < size; k += 4) { u32 w; std::memcpy(&w, ptr(a + k), 4); e.w32(a + k, w); }
    }
};

// 00401170 BSP_Math_AbsFloat (stdcall x; ret 4) -> ST0 = float |x|
inline float abs_401170(u32 x) { return mgf::abs_float(fb(x)); }
// 004011D0 BSP_Math_SqrtFloat (stdcall x; ret 4) -> ST0 = float sqrt(x)
inline float sqrt_4011d0(u32 x) { return mgf::sqrt_float(fb(x)); }
// 00411FF0 BSP_Float_Equals (ecx = &a, [4] = b; ret 4) -> eax = (*a == b), NaN -> 0
template <class E> inline u32 float_equals_411ff0(E& e, u32 a, u32 b) { return mgf::float_equals(ldf(e, a), fb(b)) ? 1u : 0u; }
// 00412E20 BSP_Math_TangentX87Float (stdcall x; ret 4)
template <class R> inline float tan_412e20(u32 x) { return mgf::tan_x87<R>(fb(x)); }
// 00414EB0 BSP_Geometry_HeadingAngle (ecx = v; ret 0) -> ST0
template <class R, class E> inline float heading_angle_414eb0(E& e, u32 v) { return mgf::heading_angle<R>(ld2f(e, v)); }
// 00414F50 BSP_Geometry_ContainsPoint (ecx = rect {minx, miny, maxx, maxy}, [4] = p; ret 4) -> eax
template <class E> inline u32 rect_contains_414f50(E& e, u32 rc, u32 p) {
    const mgf::Rect2f rect{ldf(e, rc), ldf(e, rc + 4), ldf(e, rc + 8), ldf(e, rc + 12)};
    return mgf::rect_contains_point(rect, ld2f(e, p)) ? 1u : 0u;
}
// 004155B0 BSP_Float_ClampByPointer (ecx = &v, edx = &lo, [4] = &hi; ret 4) -> ST0 (hi read only when needed)
template <class E> inline float clamp_ptr_4155b0(E& e, u32 v, u32 lo, u32 hi) {
    const float value = ldf(e, v), low = ldf(e, lo);
    const float high = (low > value) ? low : ldf(e, hi);
    return mgf::clamp_by_pointer(value, low, high);
}
// 00419010 BSP_Math_InterpolateClamped (stdcall x0, y0, x1, y1, x; ret 14h) -> ST0 (float)
template <class R> inline float interp_419010(float x0, float y0, float x1, float y1, float x) {
    return mgf::interpolate_clamped<R>(x0, y0, x1, y1, x);
}
// 00419260 BSP_Vector2f_ReciprocalLength (ecx = v; ret 0) -> ST0
template <class R, class E> inline float v2_rcp_length_419260(E& e, u32 v) { return mgf::vec2_reciprocal_length<R>(ld2f(e, v)); }
// 004193E0 / 00419440 BSP_Vector3f_LengthSquared / Length (ecx = v; ret 0) -> ST0
template <class R> inline float len2_spill(float x, float y, float z) { return mgf::length_squared_stored<R>(mgf::Vec3f{x, y, z}); }
template <class R, class E> inline float vec3_length_sq_4193e0(E& e, u32 v) { return mgf::length_squared_stored<R>(ld3f(e, v)); }
template <class R, class E> inline float vec3_length_419440(E& e, u32 v) { return mgf::vec3_length<R>(ld3f(e, v)); }
template <class R> inline float length3(const V3& v) { return mgf::vec3_length<R>(to_vec3f(v)); }
// 00419510 BSP_Vector3f_Normalize (ecx = out, edx = in; ret 0; eax = out). out may alias in.
template <class R, class E> inline u32 vec3_normalize_419510(E& e, u32 out, u32 in) {
    ExeWindow w;
    w.want(out, 12);
    w.want(in, 12);
    w.load(e);
    mgf::vec3_normalize_to<R>(w.ref<mgf::Vec3f>(out), w.ref<mgf::Vec3f>(in));
    w.store(e, out, 12);
    return out;
}
// 00427C90 BSP_Vector3f_SubtractTo (ecx = a, [4] = out, [8] = b; ret 8; eax = out): out = a - b
template <class R, class E> inline u32 vec3_sub_427c90(E& e, u32 a, u32 out, u32 b) {
    ExeWindow w;
    w.want(out, 12);
    w.want(a, 12);
    w.want(b, 12);
    w.load(e);
    mgf::vec3_subtract_to<R>(w.ref<mgf::Vec3f>(out), w.ref<mgf::Vec3f>(a), w.ref<mgf::Vec3f>(b));
    w.store(e, out, 12);
    return out;
}
// 00427D10 BSP_Aabb3_IncludePoint (ecx = box {min3, max3}, [4] = p; ret 4; eax = box)
template <class E> inline u32 aabb_include_427d10(E& e, u32 box, u32 p) {
    ExeWindow w;
    w.want(box, 24);
    w.want(p, 12);
    w.load(e);
    mgf::include_point(w.ref<mgf::Aabb3f>(box), w.ref<mgf::Vec3f>(p));
    w.store(e, box, 24);
    return box;
}
// 00427E30 BSP_Vector3f_LengthSquared (ecx = v; ret 0) -> ST0, no float spills
template <class R, class E> inline float vec3_length_sq_427e30(E& e, u32 v) { return mgf::length_squared<R>(ld3f(e, v)); }
// 0042AC60 BSP_Math_StepTowards (ecx = &cur, [4] = target, [8] = step; ret 8)
template <class R, class E> inline void step_towards_42ac60(E& e, u32 cur, u32 target, u32 step) {
    float c = ldf(e, cur);
    mgf::step_towards<R>(c, fb(target), fb(step));
    stf(e, cur, c);
}
// 0042AEB0 BSP_Vector3f_AddInPlace (ecx = a, [4] = b; ret 4; eax = a): a += b
template <class R, class E> inline u32 vec3_add_42aeb0(E& e, u32 a, u32 b) {
    ExeWindow w;
    w.want(a, 12);
    w.want(b, 12);
    w.load(e);
    mgf::vec3_add_in_place<R>(w.ref<mgf::Vec3f>(a), w.ref<mgf::Vec3f>(b));
    w.store(e, a, 12);
    return a;
}
// 0042B260 BSP_Geometry_NormalizeVectorWithFloor (ecx = v, in place; ret 0)
template <class R, class E> inline void normalize_floor_42b260(E& e, u32 v) {
    mgf::Vec3f x = ld3f(e, v);
    mgf::normalize_with_floor<R>(x);
    st3f(e, v, x);
}
// 0042B2F0 BSP_Vector3_LengthFloatThreshold (ecx = v; ret 0) -> ST0
template <class R, class E> inline float length_thr_42b2f0(E& e, u32 v) { return mgf::vec3_length_or_zero<R>(ld3f(e, v)); }
template <class R> inline float length_thr(const V3& v) { return mgf::vec3_length_or_zero<R>(to_vec3f(v)); }
// 0042CF10 BSP_Geometry_AsinClamped (stdcall x; ret 4) -> ST0
template <class R> inline float asin_clamped_42cf10(float x) { return mgf::asin_clamped<R>(x); }
// 00438AA0 BSP_Math_AddWrappedAngle (stdcall a, b; ret 8) -> ST0. Same as the exe: +-inf loops forever.
template <class R> inline float add_wrapped_438aa0(float a, float b) { return mgf::add_wrapped_angle<R>(a, b); }
// 00453F40 BSP_Vector3_ExactEquals (ecx = a, [4] = b; ret 4) -> eax
template <class E> inline u32 vec3_equals_453f40(E& e, u32 a, u32 b) { return mgf::vec3_equals(ld3f(e, a), ld3f(e, b)) ? 1u : 0u; }
// 00475DF0 BSP_Vector4_ExactEquals (ecx = a, [4] = b; ret 4) -> eax
template <class E> inline u32 vec4_equals_475df0(E& e, u32 a, u32 b) { return mgf::vec4_equals(ld4f(e, a), ld4f(e, b)) ? 1u : 0u; }
// 00481D40 BSP_Vector3_ComponentMax (ecx = out, edx = a, [4] = b; ret 4; eax = out); inputs all read first
template <class E> inline u32 vec3_max_481d40(E& e, u32 out, u32 a, u32 b) {
    st3f(e, out, mgf::vec3_component_max(ld3f(e, a), ld3f(e, b)));
    return out;
}
// 004E5D20 BSP_Color_ScaleRgbaByScalar (ecx = c, [4] = s; ret 4; eax = c)
template <class R, class E> inline u32 color_scale_4e5d20(E& e, u32 c, float s) {
    mgf::Vec4f v = ld4f(e, c);
    mgf::color_scale<R>(v, s);
    stf(e, c, v.x); stf(e, c + 4, v.y); stf(e, c + 8, v.z); stf(e, c + 12, v.w);
    return c;
}
// 004F9B30 BSP_Vector3f_Cross (ecx = out, edx = a, [4] = b; ret 4; eax = out). out may alias a or b.
template <class R, class E> inline u32 cross_4f9b30(E& e, u32 out, u32 a, u32 b) {
    ExeWindow w;
    w.want(out, 12);
    w.want(a, 12);
    w.want(b, 12);
    w.load(e);
    mgf::vec3_cross_to<R>(w.ref<mgf::Vec3f>(out), w.ref<mgf::Vec3f>(a), w.ref<mgf::Vec3f>(b));
    w.store(e, out, 12);
    return out;
}
template <class R> inline V3 cross(const V3& a, const V3& b) { return to_v3(mgf::vec3_cross<R>(to_vec3f(a), to_vec3f(b))); }
// 004FA230 BSP_Vector3f_AssignCross (ecx = out, edx = a, [4] = b; ret 4; eax = out): tmp = a x b; out = tmp
template <class R, class E> inline u32 assign_cross_4fa230(E& e, u32 out, u32 a, u32 b) {
    st3f(e, out, mgf::vec3_cross<R>(ld3f(e, a), ld3f(e, b)));
    return out;
}
// 004F9D80 BSP_Color_StaticGrey / 0059ADC0 BSP_Color_StaticWhite (no args; ret 0) -> eax = static color (init once)
// ENV remains: the colour and its init flag are exe globals; only the value comes from mgf.
template <class E> inline u32 static_color(E& e, u32 flag, u32 col, const mgf::Vec4f& value) {
    if (!(e.r8(flag) & 1)) {
        e.w32(flag, e.r32(flag) | 1u);
        e.wf(col, value.x); e.wf(col + 4, value.y); e.wf(col + 8, value.z); e.wf(col + 12, value.w);
    }
    return col;
}
template <class E> inline u32 color_grey_4f9d80(E& e) { return static_color(e, ::game::exe::var::data::data_E18D74, ::game::exe::var::data::data_E18D64, mgf::kColorGrey); }
template <class E> inline u32 color_white_59adc0(E& e) { return static_color(e, ::game::exe::var::data::data_E19528, ::game::exe::var::data::data_E19518, mgf::kColorWhite); }

// 00569E40 BSP_Math_RemapLinear (ecx = &x, edx = &y, [4] = &a, [8] = &b, [C] = &c; ret 0Ch) -> ST0
template <class R, class E> inline float remap_569e40(E& e, u32 px, u32 py, u32 pa, u32 pb, u32 pc) {
    return mgf::remap_linear<R>(ldf(e, px), ldf(e, py), ldf(e, pa), ldf(e, pb), ldf(e, pc));
}
// 005803E0 BSP_Float3_LerpRounded (ecx = out, edx = a, [4] = b, [8] = &t; ret 8; eax = out); inputs all read first
template <class R, class E> inline u32 lerp3_5803e0(E& e, u32 out, u32 a, u32 b, u32 pt) {
    const mgf::Vec3f av = ld3f(e, a), bv = ld3f(e, b);
    st3f(e, out, mgf::vec3_lerp_rounded<R>(av, bv, ldf(e, pt)));
    return out;
}
// 00605070 BSP_Math_WrapAngleInPlace (ecx = &a; ret 0)
template <class R, class E> inline void wrap_angle_605070(E& e, u32 pa) {
    float a = ldf(e, pa);
    mgf::wrap_angle<R>(a);
    stf(e, pa, a);
}
// 006BC0C0 BSP_Geometry_HeadingToDirection (ecx = out float2, [4] = h; ret 4; eax = out)
template <class R> inline float heading_angle(float h) { return mgf::heading_to_angle<R>(h); }
template <class R, class E> inline u32 heading_dir_6bc0c0(E& e, u32 out, float h) {
    st2f(e, out, mgf::heading_to_direction<R>(h));
    return out;
}
// 007BA2E0 BSP_Math_HeadingToDirectionXZ (same, out = (cos, 0, sin))
template <class R, class E> inline u32 heading_dir_xz_7ba2e0(E& e, u32 out, float h) {
    st3f(e, out, mgf::heading_to_direction_xz<R>(h));
    return out;
}
// 00709AC0 BSP_Vector3f_Sub (ecx = out, edx = a, [4] = b; ret 4): tmp = a - b; out = tmp. eax = b (left from mov eax,[esp+10h])
template <class R, class E> inline u32 vec3_sub_709ac0(E& e, u32 out, u32 a, u32 b) {
    st3f(e, out, mgf::vec3_difference<R>(ld3f(e, a), ld3f(e, b)));
    return b;
}
// 00722C20 BSP_Vector3f_AccumulateAbsScaled (ecx = v, s, x, y, z; ret 10h): v += (|s|, |x|, |y|) * z
template <class R, class E> inline void accum_abs_722c20(E& e, u32 v, u32 s, u32 x, u32 y, u32 z) {
    mgf::Vec3f a = ld3f(e, v);
    mgf::accumulate_abs_scaled<R>(a, fb(s), fb(x), fb(y), fb(z));
    st3f(e, v, a);
}
// 00722B20 BSP_Vector3f_MinMax (ecx = a, edx = b, [4] = mn, [8] = mx; ret 8). Re-reads a/b after writing mn (aliasing).
template <class E> inline void minmax_722b20(E& e, u32 a, u32 b, u32 mn, u32 mx) {
    ExeWindow w;
    w.want(a, 12);
    w.want(b, 12);
    w.want(mn, 12);
    w.want(mx, 12);
    w.load(e);
    mgf::vec3_min_max(w.ref<mgf::Vec3f>(a), w.ref<mgf::Vec3f>(b), w.ref<mgf::Vec3f>(mn), w.ref<mgf::Vec3f>(mx));
    w.store(e, mn, 12);
    w.store(e, mx, 12);
}
// 007B8F20 BSP_Aabb_Center (ecx = box {min3, max3}, [4] = out; ret 4; eax = out); box all read first
template <class R, class E> inline u32 aabb_center_7b8f20(E& e, u32 box, u32 out) {
    st3f(e, out, mgf::aabb_center<R>(ld_aabb3f(e, box)));
    return out;
}

// cvttss2si
inline u32 cvtt(float f) { return static_cast<u32>(mgf::truncate_float_to_int(f)); }
// 009FF3A0 BSP_Math_MinFloatToInt (ecx = int n, [4] = f; ret 4) -> eax = trunc(f > n ? n : f)
inline u32 min_float_int_9ff3a0(u32 n, float f) { return static_cast<u32>(mgf::min_float_to_int(static_cast<i32>(n), f)); }
// 00B50020 BSP_vector4_add (ecx = a, [4] = out, [8] = b; ret 8; eax = out) / 00B6D630 BSP_matrix_add (16 floats)
template <class R, class E> inline u32 vec4_add_b50020(E& e, u32 a, u32 out, u32 b) {
    ExeWindow w;
    w.want(out, 16);
    w.want(a, 16);
    w.want(b, 16);
    w.load(e);
    mgf::vec4_add_to<R>(w.ref<mgf::Vec4f>(out), w.ref<mgf::Vec4f>(a), w.ref<mgf::Vec4f>(b));
    w.store(e, out, 16);
    return out;
}
template <class R, class E> inline u32 m4_add_b6d630(E& e, u32 a, u32 out, u32 b) {
    ExeWindow w;
    w.want(out, 64);
    w.want(a, 64);
    w.want(b, 64);
    w.load(e);
    mgf::mat44_add_to<R>(w.ref<mgf::Mat44f>(out), w.ref<mgf::Mat44f>(a), w.ref<mgf::Mat44f>(b));
    w.store(e, out, 64);
    return out;
}
template <class R, class E> inline u32 add_n(E& e, u32 a, u32 out, u32 b, u32 n) {
    return n == 16 ? m4_add_b6d630<R>(e, a, out, b) : vec4_add_b50020<R>(e, a, out, b);
}
// 0046FDD0 BSP_Vector3_ProjectOntoAxis (ecx = out, edx = v, [4] = axis; ret 4; eax = out); inputs all read first
template <class R, class E> inline u32 project_axis_46fdd0(E& e, u32 out, u32 v, u32 axis) {
    const mgf::Vec3f ax = ld3f(e, axis), vv = ld3f(e, v);
    st3f(e, out, mgf::vec3_project_onto_axis<R>(vv, ax));
    return out;
}
// 0085BF90 BSP_Aabb_PointDistanceSquared (ecx = p, edx = bmin, [4] = bmax; ret 4) -> ST0
template <class R, class E> inline float aabb_dist2_85bf90(E& e, u32 p, u32 mn, u32 mx) {
    return mgf::aabb_point_distance_squared<R>(ld3f(e, p), ld3f(e, mn), ld3f(e, mx));
}
// 0093EFC0 BSP_Matrix44_NotEqual (ecx = a, [4] = b; ret 4) -> eax = any a[i] != b[i] (NaN -> 1)
template <class E> inline u32 m4_not_equal_93efc0(E& e, u32 a, u32 b) { return mgf::mat44_not_equal(ld_mat44f(e, a), ld_mat44f(e, b)) ? 1u : 0u; }
// 00ADEB40 BSP_Vector3f_TripleProduct (stdcall a3, b3, c3 by value; ret 24h) -> ST0 = a . (b x c)
template <class R> inline float triple_adeb40(const V3& a, const V3& b, const V3& c) {
    return mgf::vec3_triple_product<R>(to_vec3f(a), to_vec3f(b), to_vec3f(c));
}

// 00521370 BSP_Direction_ToPitchYaw (ecx = dir, edx = &pitch, [4] = &yaw; ret 4). pitch is written before dir.x/z are read.
template <class R, class E> inline void pitch_yaw_521370(E& e, u32 d, u32 pp, u32 py) {
    ExeWindow w;
    w.want(d, 12);
    w.want(pp, 4);
    w.want(py, 4);
    w.load(e);
    mgf::direction_to_pitch_yaw<R>(w.ref<mgf::Vec3f>(d), w.ref<float>(pp), w.ref<float>(py));
    w.store(e, pp, 4);
    w.store(e, py, 4);
}

// CRT _ftol2 (00BF7420) on an SSE2 CPU: cvttsd2si of the x87 value as double
inline u32 ftol_sse2(double v) { return static_cast<u32>(mgf::ftol_sse2(v)); }
// 004FB850 BSP_Color_ConvertFloatRgbaToArgb (ecx = out u8[4] (B,G,R,A), [4] = float rgba*; ret 4; eax = out)
// bytes stored in the exe order R, G, B, A (out overlapping the colour itself is not modelled)
template <class R, class E> inline u32 color_argb_4fb850(E& e, u32 out, u32 c) {
    const u32 argb = mgf::color_to_argb<R>(ld4f(e, c));
    e.w8(out + 2, static_cast<u8>(argb >> 16));
    e.w8(out + 1, static_cast<u8>(argb >> 8));
    e.w8(out, static_cast<u8>(argb));
    e.w8(out + 3, static_cast<u8>(argb >> 24));
    return out;
}

}  // namespace mg
