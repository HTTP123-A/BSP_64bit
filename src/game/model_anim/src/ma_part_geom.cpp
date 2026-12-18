// ma_part_geom.cpp - nhom "geom" (port_model_anim_1211, claude3 11/12/2026): GeomMesh (luoi va cham tinh cua model):
// cay AABB (radix sort + chia doi), trace doan thang, cau, va cac ham phu (destructor, STL, note list, singleton).
// Port theo ma may bsp.exe vanilla (capstone, asm/ + asm_child/). Tinh bang float (SSE); exe chay x87 PC24 -> kiem
// bang nguong (malab REL_TOL/ULP_TOL). Radix sort / cau truc cay / chi so: khop chinh xac.
// Ham con thuan port inline: SegmentOverlapsAabb 0x85CAD0, SegmentIntersectTriangle 0x85D020 (chep tu
// hybrid\modules\math_geom\src\mg_geom.h seg_tri_85d020, R = float), Vector3f_TransformAffinePoint 0x4142E0,
// RadixSortKey0/4/8 + RadixSortByAxis, CString_CompareInsensitive 0x438E10 + __stricmp. Ham con lon / khong thuan
// (operator new/free, STL insert, TestSphere, AppendPartHit, StructuredNode reader...) goi exe qua x.call.
// _invalid_parameter_noinfo 0xBF6713 (iterator kiem tra cua STL _SECURE_SCL) cung goi qua x.call dung cho exe goi.
// CHUA THU trong game.
#include "ma_internal.h"

namespace ma {
namespace {

using i32 = int32_t;
constexpr u32 kInvalidParam = 0xBF6713;   // LIBCRT _invalid_parameter_noinfo (checked iterators)
constexpr u32 kNew = 0xBF55BE;            // operator new (cdecl, 1 arg)
constexpr u32 kFree = 0xBF6989;           // _free_00bf6989 (cdecl, 1 arg)
constexpr u32 kFreeB = 0xBF65AC;          // _free (cdecl, 1 arg)
constexpr u32 kRecs = 0xE19BD8;           // GeomMesh tree build: sort records (16 B: key x, y, z, tri)
constexpr u32 kRecsTmp = 0xE19BDC;        // second half of the same block (radix sort scratch)
constexpr float kFltMax = 3.40282347e+38f;

inline void g_bad(const X& x) { x.call(kInvalidParam, 0); }
inline uint16_t U16(const X& x, u32 a) { return x.at<uint16_t>(a); }
inline i32 S16(const X& x, u32 a) { return x.at<int16_t>(a); }
// cvttss2si: NaN / out of range -> 80000000h
inline i32 cvtt(float f) {
    if (!(f > -2147483904.0f && f < 2147483648.0f)) return INT32_MIN;
    return static_cast<i32>(f);
}
// vector {proxy, first, last, end} sizes as the exe computes them (signed exact division of last - first)
inline i32 vsz(const X& x, u32 v, i32 esz) { return static_cast<i32>(x.U(v + 8) - x.U(v + 4)) / esz; }
inline i32 vsz2(const X& x, u32 v) { return static_cast<i32>(x.U(v + 8) - x.U(v + 4)) >> 1; }   // sar 1

// ------------------------------------------------------------------------------------------- pure children (inline)
// x87 precision. The exe keeps unstored intermediates in 80-bit registers: PC24 (device thread, CW 007F) rounds each
// result to a 24-bit significand but the exponent range stays extended (1e30 * 1e30 does not overflow, 1e-40 is not
// denormal); PC53 rounds to 53 bits. XF<P53> emulates that exactly (double + r24 after every op); values the exe
// stores (fstp dword) go through F32. Selected per call from the caller's CW (x86 hook: fnstcw; x64 harness /
// native: PC24). Matters here: the triangle hit point cancels (o + D*t) and depends on the 24-bit intermediates.
#if defined(MA_DLL) && !defined(_M_IX86)
// x64 harness DLL only: the guest CW is not visible to x64 code, so cases_geom.py sets this when the harness runs
// with --fpcw pc53 (tests the P53 path). Never exported from the x86 hook build.
static volatile int g_force_pc53 = 0;
extern "C" __declspec(dllexport) void ma_geom_force_pc53(int on) { g_force_pc53 = on; }
#endif
inline bool caller_pc53() {
#if defined(_M_IX86) && defined(_MSC_VER)
    unsigned short cw;
    __asm fnstcw cw
    return (cw & 0x300) != 0;
#elif defined(MA_DLL)
    return g_force_pc53 != 0;
#else
    return false;
#endif
}
inline double r24(double v) {
    const double a = fabs(v);
    if (a >= 1.1754943508222875e-38 && a <= 3.4028234663852886e+38) return static_cast<double>(static_cast<float>(v));
    if (!(a > 0.0) || a == HUGE_VAL) return v;   // 0, NaN, inf
    int e;
    const double m = frexp(v, &e);
    return ldexp(nearbyint(ldexp(m, 24)), e - 24);
}
template <bool P53> struct XF {
    double v;
    XF(double d = 0.0) : v(d) {}   // NOLINT: load of a float / constant is exact
    static double rn(double d) { return P53 ? d : r24(d); }
    friend XF operator+(XF a, XF b) { return XF(rn(a.v + b.v)); }
    friend XF operator-(XF a, XF b) { return XF(rn(a.v - b.v)); }
    friend XF operator*(XF a, XF b) { return XF(rn(a.v * b.v)); }
    friend XF operator/(XF a, XF b) { return XF(rn(a.v / b.v)); }
    friend bool operator>(XF a, XF b) { return a.v > b.v; }
};
template <bool P> inline float F32(XF<P> v) { return static_cast<float>(v.v); }
template <bool P> inline XF<P> fabsx(XF<P> v) { return XF<P>(fabs(v.v)); }
#define MA_P53(call) (caller_pc53() ? call<true> : call<false>)

// 0x4142E0 BSP_Vector3f_TransformAffinePoint thiscall(v, out, m) ret 8: v copied first (aliasing),
//   out.k = ((x*m[k] + y*m[4+k]) + z*m[8+k]) + m[12+k] (one fstp per component).
template <bool P> void g_xform(const X& x, u32 v, u32 m, float o[3]) {
    using T = XF<P>;
    const T px = x.F(v), py = x.F(v + 4), pz = x.F(v + 8);
    for (u32 k = 0; k < 3; ++k)
        o[k] = F32(((T(x.F(m + 4 * k)) * px + T(x.F(m + 0x10 + 4 * k)) * py) + T(x.F(m + 0x20 + 4 * k)) * pz) +
                   T(x.F(m + 0x30 + 4 * k)));
}

// 0x85CAD0 BSP_Geometry_SegmentOverlapsAabb fastcall(ecx = bmin, edx = bmax, [4] = p0, [8] = p1) ret 8 -> AL.
// Separating axes (Arvo/Ericson): H = (p1-p0)*0.5, D = (bmax-bmin)*0.5, M = ((p0+p1) - (bmin+bmax))*0.5 (stored
// floats, per axis in the order x, z, y); |M| > |H| + D -> 0; then |Mz*Hy - My*Hz| > Dy|Hz| + |Hy|Dz,
// |My*Hx - Mx*Hy| > |Hy|Dx + Dy|Hx|, |Mz*Hx - Mx*Hz| > |Hx|Dz + Dx|Hz| -> 0 (the |.| operand is stored as float,
// the right side stays in x87); else 1. fcomi/ja: NaN never rejects. Signs inside |.| do not matter.
template <bool P> bool seg_aabb(const X& x, u32 mn, u32 mx, u32 p0, u32 p1) {
    using T = XF<P>;
    T H[3], D[3], M[3], aH[3];
    for (u32 i = 0; i < 3; ++i) {
        const T a = x.F(p0 + 4 * i), b = x.F(p1 + 4 * i), p = x.F(mn + 4 * i), q = x.F(mx + 4 * i);
        H[i] = F32((b - a) * T(0.5));
        D[i] = F32((q - p) * T(0.5));
        M[i] = F32(((b + a) - (p + q)) * T(0.5));
        aH[i] = fabsx(H[i]);
    }
    if (fabsx(M[0]) > aH[0] + D[0]) return false;
    if (fabsx(M[2]) > aH[2] + D[2]) return false;
    if (fabsx(M[1]) > aH[1] + D[1]) return false;
    if (fabsx(T(F32(M[2] * H[1] - M[1] * H[2]))) > D[1] * aH[2] + aH[1] * D[2]) return false;
    if (fabsx(T(F32(M[1] * H[0] - M[0] * H[1]))) > aH[1] * D[0] + D[1] * aH[0]) return false;
    if (fabsx(T(F32(M[2] * H[0] - M[0] * H[2]))) > aH[0] * D[2] + D[0] * aH[2]) return false;
    return true;
}

// 0x85D020 BSP_Geometry_SegmentIntersectTriangle fastcall(ecx = p0, edx = p1, [4] = A, [8] = B, [C] = C, [10] = out)
// ret 10h -> AL. Moller-Trumbore on p0 + t (p1 - p0), t in [0, 1]; |det| < 1e-4 (double constants) -> miss;
// out = hit point. (nguon: hybrid\modules\math_geom\src\mg_geom.h seg_tri_85d020; F32() = the exe's fstp dword.)
template <bool P> bool seg_tri(const X& x, u32 p0, u32 p1, u32 A, u32 B, u32 C, u32 out) {
    using T = XF<P>;
    const T ox = x.F(p0), oy = x.F(p0 + 4), oz = x.F(p0 + 8);
    const T Dx = F32(T(x.F(p1)) - ox), Dy = F32(T(x.F(p1 + 4)) - oy), Dz = F32(T(x.F(p1 + 8)) - oz);
    const T ax = x.F(A), ay = x.F(A + 4), az = x.F(A + 8);
    const T e1x = F32(T(x.F(B)) - ax), e1y = F32(T(x.F(B + 4)) - ay), e1z = F32(T(x.F(B + 8)) - az);
    const T e2x = F32(T(x.F(C)) - ax), e2y = F32(T(x.F(C + 4)) - ay), e2z = F32(T(x.F(C + 8)) - az);
    const T Px = F32(Dy * e2z - Dz * e2y);
    const T Py = F32(e2x * Dz - Dx * e2z);
    const T Pz = F32(e2y * Dx - Dy * e2x);
    const T det = F32((Py * e1y + Px * e1x) + Pz * e1z);
    if (det.v > -9.9999997473787516e-05 && 9.9999997473787516e-05 > det.v) return false;
    const T inv = F32(T(1.0) / det);
    const T Tx = F32(ox - ax), Ty = F32(oy - T(x.F(A + 4))), Tz = F32(oz - T(x.F(A + 8)));
    const T u = F32(T(F32((Py * Ty + Tx * Px) + Tz * Pz)) * inv);
    if (T(0.0) > u || u > T(1.0)) return false;
    const T Qx = F32(Ty * e1z - Tz * e1y);
    const T Qy = F32(Tz * e1x - e1z * Tx);
    const T Qz = F32(Tx * e1y - Ty * e1x);
    const T v = F32(T(F32((Qy * Dy + Qx * Dx) + Qz * Dz)) * inv);
    if (T(0.0) > v) return false;
    if (v + u > T(1.0)) return false;
    const T t = F32(inv * T(F32((Qy * e2y + Qx * e2x) + Qz * e2z)));
    if (T(0.0) > t || t > T(1.0)) return false;
    const T hx = F32(Dx * t), hy = F32(Dy * t), hz = F32(Dz * t);
    x.F(out) = F32(ox + hx);
    x.F(out + 4) = F32(oy + hy);
    x.F(out + 8) = F32(oz + hz);
    return true;
}

// 0x722210 / 0x722400 / 0x7225F0 BSP_GeomMesh_RadixSortKey0/4/8 fastcall(ecx = recs, edx = n, [4] = tmp) ret 4.
// 16-byte records, u32 key at +koff. Histogram cnt[256][4] (memset 1000h), exclusive prefix sums per byte, then
// 4 LSD passes recs -> tmp (byte 0), tmp -> recs (1), recs -> tmp (2), tmp -> recs (3). n <= 0: histogram only.
void radix_sort(const X& x, u32 recs, i32 n, u32 tmp, u32 koff) {
    u32 cnt[256][4];
    memset(cnt, 0, sizeof(cnt));
    for (i32 i = 0; i < n; ++i) {
        const u32 k = x.U(recs + 16u * static_cast<u32>(i) + koff);
        ++cnt[k & 0xFF][0];
        ++cnt[(k >> 8) & 0xFF][1];
        ++cnt[(k >> 16) & 0xFF][2];
        ++cnt[k >> 24][3];
    }
    u32 s[4] = {0, 0, 0, 0};
    for (u32 b = 0; b < 256; ++b)
        for (u32 j = 0; j < 4; ++j) { const u32 c = cnt[b][j]; cnt[b][j] = s[j]; s[j] += c; }
    if (n <= 0) return;
    for (u32 j = 0; j < 4; ++j) {
        const u32 src = (j & 1) ? tmp : recs, dst = (j & 1) ? recs : tmp;
        for (i32 i = 0; i < n; ++i) {
            const u32 r = src + 16u * static_cast<u32>(i);
            const u32 b = x.B(r + koff + j);
            const u32 d = dst + 16u * cnt[b][j]++;
            for (u32 w = 0; w < 16; w += 4) x.U(d + w) = x.U(r + w);
        }
    }
}
// 0x7230F0 BSP_GeomMesh_RadixSortByAxis stdcall(axis, start, n) ret 0Ch (ecx unused): axis 0/1/2 -> key +0/+4/+8 on
// recs = [E19BD8] + start*16, tmp = [E19BDC]; other axis: nothing.
void radix_by_axis(const X& x, u32 axis, u32 start, u32 n) {
    if (axis > 2) return;
    radix_sort(x, x.U(kRecs) + (start << 4), static_cast<i32>(n), x.U(kRecsTmp), axis * 4);
}

// ------------------------------------------------------------------------------------------- tree build
// Mesh: +18h vertices vector (12 B, first +1Ch, last +20h), +28h triangles vector (3 x i16, first +2Ch, last +30h),
//   +0Ch parts vector (2Ch B, first +0Ch, last +10h), bounds min +38h / max +44h.
// Part (2Ch B): +0 vtable, +4/+8 ids, +0Ch mesh, +10h u16 triangle index vector (first +14h, last +18h, end +1Ch),
//   +20h node min[] / +24h node max[] (12 B each, implicit binary tree 2i+1 / 2i+2), +28h node count.

// 0x7240E0 BSP_GeomMeshPart_BuildTreeNode thiscall(part, node, start, count) ret 0Ch (tail loop on the right child).
//   min = +FLT_MAX, max = -FLT_MAX; for each record [E19BD8][start..start+count): tri = rec.+0Ch, vertices
//   A, B, C (checked: tri < ntri, vi < nverts, else _invalid_parameter): per vertex `if (min > v) min = v` (x, y, z)
//   then `if (v > max) max = v`; min[node] = min, max[node] = max; ext = max - min.
//   count > 20: axis = 0; ix = cvtt(ext.x); if ext.y > ix: axis = 1, ix = cvtt(ext.y); if ext.z > ix: axis = 2;
//   RadixSortByAxis(axis, start, count); half = count / 2; BuildTreeNode(2n+1, start, half); then node 2n+2,
//   start + half, count - half.
template <bool P> void build_tree_node(const X& x, u32 part, u32 node, u32 start, i32 count) {
    for (;;) {
        float mn[3] = {kFltMax, kFltMax, kFltMax}, mx[3] = {-kFltMax, -kFltMax, -kFltMax};
        u32 ro = start << 4;
        for (i32 k = count; k > 0; --k, ro += 16) {
            const u32 t = x.U(ro + x.U(kRecs) + 0xC);
            u32 mesh = x.U(part + 0xC);
            if (x.U(mesh + 0x2C) == 0 || !(t < static_cast<u32>(vsz(x, mesh + 0x28, 6)))) g_bad(x);
            const u32 tp = x.U(mesh + 0x2C) + t * 6;
            u32 V[3];
            for (u32 j = 0; j < 3; ++j) {
                const i32 vi = S16(x, tp + 2 * j);
                mesh = x.U(part + 0xC);
                if (x.U(mesh + 0x1C) == 0 || !(static_cast<u32>(vi) < static_cast<u32>(vsz(x, mesh + 0x18, 12)))) g_bad(x);
                V[j] = x.U(mesh + 0x1C) + static_cast<u32>(vi) * 12;
            }
            for (u32 j = 0; j < 3; ++j) {
                const float v[3] = {x.F(V[j]), x.F(V[j] + 4), x.F(V[j] + 8)};
                for (u32 i = 0; i < 3; ++i) if (mn[i] > v[i]) mn[i] = v[i];
                for (u32 i = 0; i < 3; ++i) if (v[i] > mx[i]) mx[i] = v[i];
            }
        }
        using T = XF<P>;
        const float ex = F32(T(mx[0]) - T(mn[0])), ey = F32(T(mx[1]) - T(mn[1])), ez = F32(T(mx[2]) - T(mn[2]));
        const u32 o = node * 12;
        for (u32 i = 0; i < 3; ++i) x.F(x.U(part + 0x20) + o + 4 * i) = mn[i];
        for (u32 i = 0; i < 3; ++i) x.F(x.U(part + 0x24) + o + 4 * i) = mx[i];
        if (count <= 20) return;
        u32 axis = 0;
        i32 ix = cvtt(ex);
        if (static_cast<double>(ey) > static_cast<double>(ix)) { ix = cvtt(ey); axis = 1; }
        if (static_cast<double>(ez) > static_cast<double>(ix)) axis = 2;
        radix_by_axis(x, axis, start, static_cast<u32>(count));
        const i32 half = count / 2;
        build_tree_node<P>(x, part, node * 2 + 1, start, half);
        node = node * 2 + 2;
        start += static_cast<u32>(half);
        count -= half;
    }
}

// 0x724CE0 BSP_GeomMeshPart_BuildTree thiscall(part) ret 0.
//   n = idx count; nodes = (4n)/20 + 1 -> [part+28h]; [part+20h] = new(nodes*12), [part+24h] = new(nodes*12)
//   (mul overflow -> FFFFFFFFh); min[i].x = FLT_MAX, max[i].x = -FLT_MAX (only .x); recs = new(2n*16);
//   rec[i] = {key(c.x), key(c.y), key(c.z), idx[i]} with c = (A + B) + C, key(f) = bits ^ (sign ? ~0 : 80000000h);
//   [E19BD8] = recs, [E19BDC] = recs + n*16; BuildTreeNode(0, 0, n); idx[i] = (u16)rec[i].tri;
//   [E19BD8] = [E19BDC] = 0; _free(recs).
template <bool P> void build_tree(const X& x, u32 part) {
    const u32 ib = x.U(part + 0x14);
    const i32 n = ib ? vsz2(x, part + 0x10) : 0;
    const i32 nodes = static_cast<i32>(4u * static_cast<u32>(n)) / 20 + 1;
    x.I(part + 0x28) = nodes;
    auto msz = [](u32 a, u32 b) -> u32 {
        const uint64_t p = static_cast<uint64_t>(a) * b;
        return (p >> 32) ? 0xFFFFFFFFu : static_cast<u32>(p);
    };
    x.U(part + 0x20) = x.call(kNew, msz(static_cast<u32>(nodes), 12), {msz(static_cast<u32>(nodes), 12)});
    {
        const u32 sz = msz(x.U(part + 0x28), 12);
        x.U(part + 0x24) = x.call(kNew, sz, {sz});
    }
    for (i32 i = 0; i < x.I(part + 0x28); ++i) {
        x.F(x.U(part + 0x20) + 12u * static_cast<u32>(i)) = kFltMax;
        x.F(x.U(part + 0x24) + 12u * static_cast<u32>(i)) = -kFltMax;
    }
    const u32 rsz = msz(2u * static_cast<u32>(n), 16);
    const u32 recs = x.call(kNew, rsz, {rsz});
    for (i32 i = 0; i < n; ++i) {
        if (x.U(part + 0x14) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz2(x, part + 0x10)))) g_bad(x);
        const u32 t = U16(x, x.U(part + 0x14) + 2u * static_cast<u32>(i));
        const u32 r = recs + 16u * static_cast<u32>(i);
        x.U(r + 0xC) = t;
        u32 mesh = x.U(part + 0xC);
        if (x.U(mesh + 0x2C) == 0 || !(t < static_cast<u32>(vsz(x, mesh + 0x28, 6)))) g_bad(x);
        const u32 tp = x.U(mesh + 0x2C) + t * 6;
        u32 V[3];
        for (u32 j = 0; j < 3; ++j) {
            const i32 vi = S16(x, tp + 2 * j);
            mesh = x.U(part + 0xC);
            if (x.U(mesh + 0x1C) == 0 || !(static_cast<u32>(vi) < static_cast<u32>(vsz(x, mesh + 0x18, 12)))) g_bad(x);
            V[j] = x.U(mesh + 0x1C) + static_cast<u32>(vi) * 12;
        }
        for (u32 c = 0; c < 3; ++c) {
            const float s = (x.F(V[0] + 4 * c) + x.F(V[1] + 4 * c)) + x.F(V[2] + 4 * c);
            const u32 b = fb(s);
            x.U(r + 4 * c) = b ^ ((b >> 31) ? 0xFFFFFFFFu : 0x80000000u);
        }
    }
    x.U(kRecs) = recs;
    x.U(kRecsTmp) = (static_cast<u32>(n) << 4) + recs;
    build_tree_node<P>(x, part, 0, 0, n);
    for (i32 i = 0; i < n; ++i) {
        if (x.U(part + 0x14) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz2(x, part + 0x10)))) g_bad(x);
        x.at<uint16_t>(x.U(part + 0x14) + 2u * static_cast<u32>(i)) = U16(x, recs + 0xC + 16u * static_cast<u32>(i));
    }
    x.U(kRecs) = 0;
    x.U(kRecsTmp) = 0;
    x.call(kFree, recs, {recs});
}

// 0x725380 BSP_GeomMesh_BuildBoundsAndTrees thiscall(mesh) ret 0. bounds min (+38h) = FLT_MAX, max (+44h) =
//   -FLT_MAX; for v in vertices (checked iterator: first > last -> _invalid_parameter, deref past last too):
//   `if (min > v) min = v`, `if (v > max) max = v` (x, y, z); then BuildTree on each part (checked index).
template <bool P> void build_bounds_and_trees(const X& x, u32 mesh) {
    for (u32 i = 0; i < 3; ++i) { x.F(mesh + 0x38 + 4 * i) = kFltMax; x.F(mesh + 0x44 + 4 * i) = -kFltMax; }
    const u32 vec = mesh + 0x18;
    u32 p = x.U(vec + 4);
    if (p > x.U(vec + 8)) g_bad(x);
    for (;;) {
        const u32 end = x.U(mesh + 0x20);
        if (x.U(mesh + 0x1C) > end) g_bad(x);
        if (p == end) break;
        if (!(p < x.U(vec + 8))) g_bad(x);
        for (u32 i = 0; i < 3; ++i) {
            if (x.F(mesh + 0x38 + 4 * i) > x.F(p + 4 * i)) {
                if (!(p < x.U(vec + 8))) g_bad(x);
                x.U(mesh + 0x38 + 4 * i) = x.U(p + 4 * i);
            }
            if (!(p < x.U(vec + 8))) g_bad(x);
        }
        for (u32 i = 0; i < 3; ++i) {
            if (x.F(p + 4 * i) > x.F(mesh + 0x44 + 4 * i)) {
                if (!(p < x.U(vec + 8))) g_bad(x);
                x.U(mesh + 0x44 + 4 * i) = x.U(p + 4 * i);
            }
            if (!(p < x.U(vec + 8))) g_bad(x);
        }
        p += 12;
    }
    const i32 np = x.U(mesh + 0xC) ? vsz(x, mesh + 0x8, 0x2C) : 0;
    for (i32 i = 0; i < np; ++i) {
        if (x.U(mesh + 0xC) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz(x, mesh + 0x8, 0x2C)))) g_bad(x);
        build_tree<P>(x, x.U(mesh + 0xC) + 0x2Cu * static_cast<u32>(i));
    }
}

// ------------------------------------------------------------------------------------------- trace
// Segment block (exe local of TraceSegment): +0 min, +0Ch max (unused here), +18h p0, +24h p1 (shortened on each
// hit), +30h hit point.
// 0x7238E0 BSP_GeomMeshElement_TraceSegmentNode thiscall(part, seg, node, start, count) ret 10h -> AL.
//   !SegmentOverlapsAabb(min[node], max[node], seg+18h, seg+24h) -> 0.
//   count <= 20: (checked: ntri != 0, start < nidx, nverts != 0) for k < count: tri = tris[idx[start+k]];
//     SegmentIntersectTriangle(seg+18h, seg+24h, V[t0], V[t1], V[t2], seg+30h) -> hit = 1, seg+24h = seg+30h.
//   else r1 = Node(2n+1, start, count/2), r2 = Node(2n+2, start + count/2, count - count/2) -> r1 || r2.
template <bool P> bool trace_node(const X& x, u32 part, u32 seg, u32 node, u32 start, i32 count) {
    const u32 o = node * 12;
    if (!seg_aabb<P>(x, x.U(part + 0x20) + o, x.U(part + 0x24) + o, seg + 0x18, seg + 0x24)) return false;
    if (count > 20) {
        const i32 half = count >> 1;
        const bool r1 = trace_node<P>(x, part, seg, node * 2 + 1, start, half);
        const bool r2 = trace_node<P>(x, part, seg, node * 2 + 2, start + static_cast<u32>(half), count - half);
        return r1 || r2;
    }
    u32 mesh = x.U(part + 0xC);
    if (x.U(mesh + 0x2C) == 0 || vsz(x, mesh + 0x28, 6) == 0) g_bad(x);
    const u32 tris = x.U(mesh + 0x2C);
    if (x.U(part + 0x14) == 0 || !(start < static_cast<u32>(vsz2(x, part + 0x10)))) g_bad(x);
    const u32 ip = x.U(part + 0x14) + start * 2;
    mesh = x.U(part + 0xC);
    if (x.U(mesh + 0x1C) == 0 || vsz(x, mesh + 0x18, 12) == 0) g_bad(x);
    const u32 vb = x.U(mesh + 0x1C);
    bool hit = false;
    for (i32 k = 0; k < count; ++k) {
        const u32 tp = tris + 6u * U16(x, ip + 2u * static_cast<u32>(k));
        const u32 A = vb + 12u * static_cast<u32>(S16(x, tp)), B = vb + 12u * static_cast<u32>(S16(x, tp + 2)),
                  C = vb + 12u * static_cast<u32>(S16(x, tp + 4));
        if (seg_tri<P>(x, seg + 0x18, seg + 0x24, A, B, C, seg + 0x30)) {
            hit = true;
            for (u32 i = 0; i < 12; i += 4) x.U(seg + 0x24 + i) = x.U(seg + 0x30 + i);
        }
    }
    return hit;
}

// 0x723AA0 BSP_GeomMeshElement_TraceSegment thiscall(part, p0*, p1*, out*) ret 0Ch -> AL.
//   seg = {MinMax(p0, p1) (dead), p0, p1}; TraceSegmentNode(seg, 0, 0, nidx) -> out = hit point, 1; else 0.
template <bool P> bool trace_part(const X& x, MaCalls* c, u32 part, u32 p0, u32 p1, u32 out) {
    alignas(16) u8 hs[0x40];
    Local seg(c, hs, 0x3C);
    for (u32 i = 0; i < 12; i += 4) { x.U(seg.addr + 0x18 + i) = x.U(p0 + i); x.U(seg.addr + 0x24 + i) = x.U(p1 + i); }
    const i32 n = x.U(part + 0x14) ? vsz2(x, part + 0x10) : 0;
    if (!trace_node<P>(x, part, seg.addr, 0, 0, n)) return false;
    for (u32 i = 0; i < 12; i += 4) x.U(out + i) = x.U(seg.addr + 0x30 + i);
    return true;
}

// 0x723D60 BSP_GeomMesh_TraceSegmentClosestElement thiscall(mesh, p0*, p1*, out*) ret 0Ch -> EAX part or 0.
//   q = *p1; for each part i (checked): TraceSegment(part; p0, &q, out) -> (checked) q = *out, best = part.
template <bool P> u32 trace_closest(const X& x, MaCalls* c, u32 mesh, u32 p0, u32 p1, u32 out) {
    alignas(16) u8 hq[16];
    Local q(c, hq, 12);
    for (u32 i = 0; i < 12; i += 4) x.U(q.addr + i) = x.U(p1 + i);
    const i32 np = x.U(mesh + 0xC) ? vsz(x, mesh + 0x8, 0x2C) : 0;
    u32 best = 0;
    for (i32 i = 0; i < np; ++i) {
        if (x.U(mesh + 0xC) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz(x, mesh + 0x8, 0x2C)))) g_bad(x);
        if (trace_part<P>(x, c, x.U(mesh + 0xC) + 0x2Cu * static_cast<u32>(i), p0, q.addr, out)) {
            if (x.U(mesh + 0xC) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz(x, mesh + 0x8, 0x2C)))) g_bad(x);
            for (u32 k = 0; k < 12; k += 4) x.U(q.addr + k) = x.U(out + k);
            best = x.U(mesh + 0xC) + 0x2Cu * static_cast<u32>(i);
        }
    }
    return best;
}

}  // namespace

// ================================================================================================ entries
MA_DEF(geom_radix0) { MA_X; radix_sort(x, ecx, static_cast<i32>(a[1]), a[0], 0); return 0; }
MA_DEF(geom_radix4) { MA_X; radix_sort(x, ecx, static_cast<i32>(a[1]), a[0], 4); return 0; }
MA_DEF(geom_radix8) { MA_X; radix_sort(x, ecx, static_cast<i32>(a[1]), a[0], 8); return 0; }
MA_DEF(geom_radix_by_axis) { MA_X; radix_by_axis(x, a[0], a[1], a[2]); return 0; }
MA_DEF(geom_build_tree_node) { MA_X; MA_P53(build_tree_node)(x, ecx, a[0], a[1], static_cast<i32>(a[2])); return 0; }
MA_DEF(geom_build_tree) { MA_X; MA_P53(build_tree)(x, ecx); return 0; }
MA_DEF(geom_build_bounds) { MA_X; MA_P53(build_bounds_and_trees)(x, ecx); return 0; }
// regs: a[2] = edx (bmax); ecx = bmin
MA_DEF(geom_seg_aabb) { MA_X; return MA_P53(seg_aabb)(x, ecx, a[2], a[0], a[1]) ? 1u : 0u; }
// regs: a[4] = edx (p1); ecx = p0
MA_DEF(geom_seg_tri) { MA_X; return MA_P53(seg_tri)(x, ecx, a[4], a[0], a[1], a[2], a[3]) ? 1u : 0u; }
MA_DEF(geom_trace_node) { MA_X; return MA_P53(trace_node)(x, ecx, a[0], a[1], a[2], static_cast<i32>(a[3])) ? 1u : 0u; }
MA_DEF(geom_trace_part) { MA_X; return MA_P53(trace_part)(x, c_, ecx, a[0], a[1], a[2]) ? 1u : 0u; }
MA_DEF(geom_trace_closest) { MA_X; return MA_P53(trace_closest)(x, c_, ecx, a[0], a[1], a[2]); }

// 0x723E90 BSP_GeomMesh_TraceSegmentIntoHitRecord thiscall(mesh, mWorld, mLocal, p0, p1, rec) ret 14h -> AL.
//   q1 = xform(p1, mLocal), q0 = xform(p0, mLocal); part = ClosestElement(q0, q1, &h); !part -> 0 (EAX 0);
//   w = xform(h, mWorld): rec+8 = w, rec+30h = [part+4], rec+34h = [part+8], rec+38h = part; 1.
template <bool P> u32 trace_hit_record(const X& x, MaCalls* c_, u32 ecx, const u32* a) {
    alignas(16) u8 hb[0x30];
    Local L(c_, hb, 0x24);
    const u32 A = L.addr, B = L.addr + 0xC, C = L.addr + 0x18;
    float o[3];
    g_xform<P>(x, a[3], a[1], o);
    for (u32 i = 0; i < 3; ++i) x.F(B + 4 * i) = o[i];
    g_xform<P>(x, a[2], a[1], o);
    for (u32 i = 0; i < 3; ++i) { x.F(A + 4 * i) = o[i]; x.F(C + 4 * i) = o[i]; }
    const u32 part = trace_closest<P>(x, c_, ecx, C, B, A);
    if (!part) return 0;
    g_xform<P>(x, A, a[0], o);
    const u32 rec = a[4];
    for (u32 i = 0; i < 3; ++i) x.F(rec + 8 + 4 * i) = o[i];
    x.U(rec + 0x30) = x.U(part + 4);
    x.U(rec + 0x38) = part;
    x.U(rec + 0x34) = x.U(part + 8);
    return (rec & 0xFFFFFF00u) | 1u;
}

MA_DEF(geom_trace_hit_record) { MA_X; return MA_P53(trace_hit_record)(x, c_, ecx, a); }

// 0x723F80 BSP_GeomMesh_CollectSphereHits thiscall(mesh, unused, m, center, radius, list) ret 14h -> AL.
//   c = xform(center, m); for each part (checked): TestSphere 0x723B70(part; &c, &radius, &d) (exe; d = the exe
//   arg slot of m, reused) -> (checked x2) AppendPartHit 0x6D2E30(list; &{[part+4], [part+8], 0, d}), hit = 1.
template <bool P> u32 collect_sphere_hits(const X& x, MaCalls* c_, u32 ecx, const u32* a) {
    float o[3];
    g_xform<P>(x, a[2], a[1], o);
    alignas(16) u8 hc[16], hd[16], hr[16], hrec[16];
    Local cc(c_, hc, 12), d(c_, hd, 4), rad(c_, hr, 4), rec(c_, hrec, 16);
    for (u32 i = 0; i < 3; ++i) x.F(cc.addr + 4 * i) = o[i];
    x.U(d.addr) = a[1];
    x.U(rad.addr) = a[3];
    const i32 np = x.U(ecx + 0xC) ? vsz(x, ecx + 0x8, 0x2C) : 0;
    u32 hit = 0;
    for (i32 i = 0; i < np; ++i) {
        const u32 off = 0x2Cu * static_cast<u32>(i);
        if (x.U(ecx + 0xC) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz(x, ecx + 0x8, 0x2C)))) g_bad(x);
        if (!(x.call(0x723B70, x.U(ecx + 0xC) + off, {cc.addr, rad.addr, d.addr}) & 0xFF)) continue;
        x.U(rec.addr + 8) = 0;
        x.U(rec.addr + 0xC) = x.U(d.addr);
        if (x.U(ecx + 0xC) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz(x, ecx + 0x8, 0x2C)))) g_bad(x);
        x.U(rec.addr) = x.U(x.U(ecx + 0xC) + off + 4);
        if (x.U(ecx + 0xC) == 0 || !(static_cast<u32>(i) < static_cast<u32>(vsz(x, ecx + 0x8, 0x2C)))) g_bad(x);
        x.U(rec.addr + 4) = x.U(x.U(ecx + 0xC) + off + 8);
        x.call(0x6D2E30, a[4], {rec.addr});
        hit = 1;
    }
    return hit;
}

MA_DEF(geom_collect_sphere_hits) { MA_X; return MA_P53(collect_sphere_hits)(x, c_, ecx, a); }


// ================================================================================================ misc (dtor / STL / notes)
namespace {
// 0x438E10 BSP_CString_CompareInsensitive fastcall(a, b) -> 0 equal: a == b -> 0; !a -> -1; !b -> 1; else
// __stricmp 0xBF7FBF (__locale_changed [109DE1Ch] == 0 in the game -> ___ascii_stricmp: ASCII tolower).
int g_cmp_ins(const X& x, u32 s1, u32 s2) {
    if (s1 == s2) return 0;
    if (!s1) return -1;
    if (!s2) return 1;
    for (;; ++s1, ++s2) {
        int c1 = x.B(s1), c2 = x.B(s2);
        if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
        if (c2 >= 'A' && c2 <= 'Z') c2 += 32;
        if (c1 != c2) return c1 - c2;
        if (!c1) return 0;
    }
}
// legacy std::string (VS2008, 1Ch): +0 proxy, +4 buf[16] / ptr, +14h size, +18h capacity (>= 10h -> heap ptr at +4).
// 0x719FA0 BSP_ModelNoteList_FindIfNameEquals fastcall(first, last, string by value) ret 1Ch -> EAX iterator.
//   for p = first; p != last; p += 8: if NameEquals_Predicate 0x718C70(&str; p) & FF -> break (exe call);
//   destroy the by-value string: cap >= 10h -> _free(ptr). str = guest address of the by-value string.
u32 find_if_name(const X& x, u32 first, u32 last, u32 str) {
    u32 p = first;
    for (; p != last; p += 8)
        if (x.call(0x718C70, str, {p}) & 0xFF) break;
    if (x.U(str + 0x18) >= 0x10) x.call(kFreeB, 0, {x.U(str + 4)});
    return p;
}
// 0x71AAE0 BSP_ModelNoteList_FindByName thiscall(out, contA, first, contB, last, string by value (7 dw)) ret 2Ch.
//   tmp = {size 0, cap 0Fh, buf[0] = 0}; AssignSubstring 0x408120(&tmp; &src, 0, -1) (exe); it =
//   FindIfNameEquals(first, last, tmp) (inline; tmp is its by-value arg); out = {contA, it};
//   src.cap >= 10h -> _free(src.ptr). EAX = out. src = guest address of the by-value string.
u32 find_by_name(const X& x, MaCalls* c, u32 out, u32 contA, u32 first, u32 last, u32 src) {
    alignas(16) u8 ht[0x20];
    Local tmp(c, ht, 0x1C);
    x.U(tmp.addr + 0x14) = 0;
    x.U(tmp.addr + 0x18) = 0xF;
    x.B(tmp.addr + 4) = 0;
    x.call(0x408120, tmp.addr, {src, 0, 0xFFFFFFFFu});
    const u32 it = find_if_name(x, first, last, tmp.addr);
    x.U(out) = contA;
    x.U(out + 4) = it;
    if (x.U(src + 0x18) >= 0x10) x.call(kFreeB, 0, {x.U(src + 4)});
    return out;
}
long g_atomic_add(const X& x, u32 addr, long d) {
    volatile long* p = &x.at<long>(addr);
#ifdef _MSC_VER
    return _InterlockedExchangeAdd(p, d) + d;
#else
    return __sync_add_and_fetch(p, d);
#endif
}
}  // namespace

// 0x725830 BSP_GeomMeshElement_Destruct thiscall(part) ret 0: [part] = 0xCFDBC8 (vtable); [+20h], [+24h] nonzero ->
//   _free 0xBF6989; [+14h] nonzero -> _free 0xBF65AC; [+14h] = [+18h] = [+1Ch] = 0. EAX = garbage (void).
static void elem_destruct(const X& x, u32 e) {
    const u32 m0 = x.U(e + 0x20);
    x.U(e) = 0xCFDBC8;
    if (m0) x.call(kFree, 0, {m0});
    if (x.U(e + 0x24)) x.call(kFree, 0, {x.U(e + 0x24)});
    if (x.U(e + 0x14)) x.call(kFreeB, 0, {x.U(e + 0x14)});
    x.U(e + 0x14) = 0;
    x.U(e + 0x18) = 0;
    x.U(e + 0x1C) = 0;
}
MA_DEF(geom_elem_destruct) { MA_X; elem_destruct(x, ecx); return 0; }

// 0x726960 BSP_GeomMeshResourceItem_Destruct thiscall(item) ret 0 (SEH frame only): [+2Ch] -> _free 0xBF65AC, zero
//   +2Ch/30h/34h; [+1Ch] -> _free, zero +1Ch/20h/24h; Vector_Tidy_GeomMeshElement 0x7256A0(item+8);
//   ResourceItem_DestroyReferenceBase 0xB86890(item) (exe calls).
MA_DEF(geom_res_item_destruct) {
    MA_X;
    if (x.U(ecx + 0x2C)) x.call(kFreeB, 0, {x.U(ecx + 0x2C)});
    x.U(ecx + 0x2C) = 0;
    x.U(ecx + 0x30) = 0;
    x.U(ecx + 0x34) = 0;
    if (x.U(ecx + 0x1C)) x.call(kFreeB, 0, {x.U(ecx + 0x1C)});
    x.U(ecx + 0x1C) = 0;
    x.U(ecx + 0x20) = 0;
    x.U(ecx + 0x24) = 0;
    x.call(0x7256A0, ecx + 8);
    x.call(0xB86890, ecx);
    return 0;
}

// 0x726B10 STL_UninitFillN_GeomMeshElements fastcall(dst, n = edx, const elem* val, 3 unused) ret 10h (SEH: the
//   catch funclet destroys the constructed range and rethrows; not ported): while n (unsigned) --: ConstructGeomMesh
//   Element 0x7267B0(ecx = dst, edx = val) (exe), dst += 2Ch. regs: a[4] = edx.
MA_DEF(geom_uninit_fill_n) {
    MA_X;
    u32 dst = ecx;
    for (u32 n = a[4]; n; --n, dst += 0x2C) x.call(0x7267B0, dst, {}, a[0]);
    return 0;
}

// 0x7149D0 BSP_MeshCategory_FromName thiscall(const char* name) -> EAX index in the table of char* at 0xE08138
//   (null terminated: lwing, rwing, fuselage, ...) with CompareInsensitive == 0, else -1.
MA_DEF(geom_mesh_category) {
    MA_X;
    if (x.U(0xE08138) == 0) return 0xFFFFFFFFu;
    for (u32 i = 0;; ) {
        if (g_cmp_ins(x, ecx, x.U(0xE08138 + 4 * i)) == 0) return i;
        ++i;
        if (x.U(0xE08138 + 4 * i) == 0) return 0xFFFFFFFFu;
    }
}

// 0x719FA0 (see find_if_name). a[0..6] = the by-value string, a[7] = edx (last).
MA_DEF(geom_find_if_name) {
    MA_X;
    alignas(16) u8 hs[0x20];
    Local s(c_, hs, 0x1C);
    for (u32 i = 0; i < 7; ++i) x.U(s.addr + 4 * i) = a[i];
    return find_if_name(x, ecx, a[7], s.addr);
}
// 0x71AAE0 (see find_by_name). a[4..10] = the by-value string.
MA_DEF(geom_find_by_name) {
    MA_X;
    alignas(16) u8 hs[0x20];
    Local s(c_, hs, 0x1C);
    for (u32 i = 0; i < 7; ++i) x.U(s.addr + 4 * i) = a[4 + i];
    return find_by_name(x, c_, ecx, a[0], a[1], a[3], s.addr);
}

// 0x71AD50 BSP_Model_FindNoteNode thiscall(model, const char* name) ret 4 -> EAX node or 0.
//   tmp = {size 0, cap 0Fh, buf[0] = 0}; CharacterString_AssignCounted 0x408720(&tmp; name, strlen(name)) (exe);
//   v = model+7Ch (notes vector {proxy, first, last}, 8-byte {name, node}); checked: first <= last;
//   it = FindByName(v, first, v, last, tmp) (inline); checked again; it.cont != v -> _invalid_parameter;
//   it.ptr == last -> 0; else (it.ptr < it.cont.last checked) [it.ptr + 4].
MA_DEF(geom_find_note_node) {
    MA_X;
    alignas(16) u8 ht[0x20], hl[16];
    Local tmp(c_, ht, 0x1C), L(c_, hl, 8);
    x.U(tmp.addr + 0x18) = 0xF;
    x.U(tmp.addr + 0x14) = 0;
    x.B(tmp.addr + 4) = 0;
    u32 len = 0;
    while (x.B(a[0] + len)) ++len;
    x.call(0x408720, tmp.addr, {a[0], len});
    const u32 v = ecx + 0x7C;
    u32 last = x.U(ecx + 0x84);
    if (x.U(v + 4) > last) g_bad(x);
    const u32 first = x.U(v + 4);
    if (first > x.U(v + 8)) g_bad(x);
    find_by_name(x, c_, L.addr, v, first, last, tmp.addr);
    last = x.U(v + 8);
    if (x.U(v + 4) > last) g_bad(x);
    const u32 cont = x.U(L.addr);
    if (cont == 0 || cont != v) g_bad(x);
    const u32 p = x.U(L.addr + 4);
    if (p == last) return 0;
    if (cont == 0) g_bad(x);
    if (!(p < x.U(cont + 8))) g_bad(x);
    return x.U(p + 4);
}

// 0x716FE0 BSP_GeomMeshResourceParser_GetSingleton cdecl() -> EAX [E19BD0] (created once):
//   mgr = SingletonLifetime_GetManager 0x415350(); lk = [mgr+10h]; lk: InterlockedIncrement(lk) (IAT 0xCE2218),
//   [lk+18h] += 1; if ![E19BD0]: p = operator_new 0xBF681B(8); p: [p+4] = 0xCFD7E4, [p] = 0xCFD800,
//   [p+4] = 0xCFD7FC; [E19BD0] = p (or 0); Register 0xBD0C30(GetManager(); p ? p+4 : 0);
//   lk: [lk+18h] -= 1, InterlockedDecrement(lk) (IAT 0xCE2210). Atomics inline (no IAT call).
MA_DEF(geom_parser_singleton) {
    MA_X;
    if (x.U(0xE19BD0)) return x.U(0xE19BD0);
    const u32 mgr = x.call(0x415350, 0);
    const u32 lk = x.U(mgr + 0x10);
    if (lk) {
        g_atomic_add(x, lk, 1);
        x.U(lk + 0x18) += 1;
    }
    if (x.U(0xE19BD0) == 0) {
        const u32 p = x.call(0xBF681B, 0, {8});
        if (p) {
            x.U(p + 4) = 0xCFD7E4;
            x.U(p) = 0xCFD800;
            x.U(p + 4) = 0xCFD7FC;
            x.U(0xE19BD0) = p;
        } else {
            x.U(0xE19BD0) = 0;
        }
        const u32 r = x.U(0xE19BD0) ? x.U(0xE19BD0) + 4 : 0;
        const u32 m2 = x.call(0x415350, 0);
        x.call(0xBD0C30, m2, {r});
    }
    if (lk) {
        x.U(lk + 0x18) -= 1;
        g_atomic_add(x, lk, -1);
    }
    return x.U(0xE19BD0);
}

// 0x727A90 BSP_GeomMeshResourceParser_Parse stdcall(node) ret 4 (ecx unused; SEH frame only):
//   p = operator_new 0xBF681B(50h); item = p ? GeomMeshResourceItem_Construct 0x7268D0(p) : 0;
//   ParsePayload 0x727310(item; node) (exe call, also with item 0); EAX item.
MA_DEF(geom_parser_parse) {
    MA_X;
    const u32 p = x.call(0xBF681B, 0, {0x50});
    const u32 item = p ? x.call(0x7268D0, p) : 0;
    x.call(0x727310, item, {a[0]});
    return item;
}

// 0x6FA320 BSP_ConvexObject_BuildDebugMesh fastcall(convex, edx = matrix) ret 0 (SEH frame only).
//   V = {data, n, cap} = 0, A = {u16* data, ..} = 0 (exe locals); GetVertices 0xC356D0(convex; &V), GetAdjacency
//   0xC35630(convex; &A) (Dyn library, exe calls); e = 0 (u16 cursor into A):
//   for i < V.n (unsigned): Pi = xform(V[i], M); c = A[e++]; repeat c times: j = A[e++]; j >= i ->
//   Pj = xform(V[j], M), DebugDraw_LineRgbaFloatsOneColour 0x85FB30(ecx = &Pi, edx = &Pj; {1,1,1,1}) (exe).
//   A.data -> _free 0xBF6989; V.data -> _free. Pi / Pj adjacent locals (Pj = &Pi + 0Ch) like the exe.
template <bool P> void convex_debug_mesh(const X& x, MaCalls* c, u32 convex, u32 m) {
    alignas(16) u8 hv[16], ha[16], hp[32];
    Local V(c, hv, 12), Adj(c, ha, 12), Pp(c, hp, 24);
    for (u32 i = 0; i < 12; i += 4) { x.U(V.addr + i) = 0; x.U(Adj.addr + i) = 0; }
    x.call(0xC356D0, convex, {V.addr});
    x.call(0xC35630, convex, {Adj.addr});
    u32 e = 0;
    for (u32 i = 0; i < x.U(V.addr + 4); ++i) {
        float o[3];
        g_xform<P>(x, x.U(V.addr) + 12 * i, m, o);
        const u32 cnt = U16(x, x.U(Adj.addr) + 2 * (e & 0xFFFF));
        ++e;
        for (u32 k = 0; k < 3; ++k) x.F(Pp.addr + 4 * k) = o[k];
        for (u32 left = cnt; left; --left, ++e) {
            const u32 j = U16(x, x.U(Adj.addr) + 2 * (e & 0xFFFF));
            if (j < i) continue;
            g_xform<P>(x, x.U(V.addr) + 12 * j, m, o);
            for (u32 k = 0; k < 3; ++k) x.F(Pp.addr + 12 + 4 * k) = o[k];
            x.call(0x85FB30, Pp.addr, {0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u}, Pp.addr + 12);
        }
    }
    if (x.U(Adj.addr)) x.call(kFree, 0, {x.U(Adj.addr)});
    if (x.U(V.addr)) x.call(kFree, 0, {x.U(V.addr)});
}
MA_DEF(geom_convex_debug_mesh) { MA_X; MA_P53(convex_debug_mesh)(x, c_, ecx, a[0]); return 0; }

// 0x726EB0 STL_Vector_InsertN_GeomMeshElements thiscall(vec, iter{cont, where}, n, const elem* val) ret 10h
//   (vector<GeomMeshElement 2Ch> _Insert_n, VS2008; SEH funclets not ported). tmp = copy of *val (vtable 0xCFDBC8,
//   +4/+8/+0Ch, u16 vector CopyConstruct 0x58AAC0, +20h..+28h shallow); cap = (end - first)/2Ch; n == 0 -> nothing;
//   max 5D1745Dh - size < n -> _Xlen 0x725C50 (throws in the game);
//   cap < size + n: newcap = cap + cap/2 (0 on overflow), < size + n -> size + n; nb = Allocate 0x7227E0(newcap);
//     p = UninitCopy 0x726A80(first, where -> nb); p = UninitFillN 0x726C80(p, n, &tmp);
//     UninitCopy(where, last -> p); old: DestroyRange 0x725670(first, last), _free(first);
//     first/last/end = nb, nb + (size + n)*2Ch, nb + newcap*2Ch.
//   else after = (last - where)/2Ch: after < n: UninitMove 0x726D50(where, last -> where + n*2Ch);
//     UninitFillN(last, n - after, &tmp); last += n*2Ch; Fill 0x726760(where, last - n*2Ch, &tmp);
//   else last = UninitMove(last - n*2Ch, last -> last); CopyBackward 0x726C20(where, last - n*2Ch, last);
//     Fill(where, where + n*2Ch, &tmp).  Then GeomMeshElement_Destruct(&tmp) (inline).
// The exe passes a 4th dword to 0x726A80 whose low byte is 0 and upper bytes are stack garbage (the allocator tag
// of _Uninit_copy, unused): the port passes 0.
MA_DEF(geom_vec_insert_n) {
    MA_X;
    const u32 v = ecx, where = a[1], n = a[2], val = a[3];
    alignas(16) u8 ht[0x30];
    Local tl(c_, ht, 0x2C);
    const u32 tmp = tl.addr;
    x.U(tmp + 4) = x.U(val + 4);
    x.U(tmp + 8) = x.U(val + 8);
    x.U(tmp) = 0xCFDBC8;
    x.U(tmp + 0xC) = x.U(val + 0xC);
    x.call(0x58AAC0, tmp + 0x10, {val + 0x10});
    for (u32 o = 0x20; o < 0x2C; o += 4) x.U(tmp + o) = x.U(val + o);
    const u32 first = x.U(v + 4);
    const u32 cap = first ? static_cast<u32>(static_cast<i32>(x.U(v + 0xC) - first) / 0x2C) : 0;
    auto size = [&](u32 f) { return f ? static_cast<u32>(static_cast<i32>(x.U(v + 8) - f) / 0x2C) : 0u; };
    if (n) {
        if (0x5D1745Du - size(first) < n) x.call(0x725C50, first);
        if (cap < size(first) + n) {
            const u32 h = cap >> 1;
            u32 nc = (0x5D1745Du - h < cap) ? 0 : cap + h;
            if (nc < size(first) + n) nc = size(x.U(v + 4)) + n;
            const u32 nb = x.call(0x7227E0, nc, {}, 0);
            u32 p = x.call(0x726A80, x.U(v + 4), {nb, v, nb, 0}, where);
            p = x.call(0x726C80, v, {p, n, tmp});
            x.call(0x726A80, where, {p, v, p, 0}, x.U(v + 8));
            const u32 f2 = x.U(v + 4);
            const u32 tot = n + size(f2);
            if (f2) {
                x.call(0x725670, v, {f2, x.U(v + 8)});
                x.call(kFreeB, 0, {x.U(v + 4)});
            }
            x.U(v + 0xC) = nc * 0x2C + nb;
            x.U(v + 8) = tot * 0x2C + nb;
            x.U(v + 4) = nb;
        } else {
            const u32 last = x.U(v + 8);
            const u32 nb = n * 0x2C;
            if (static_cast<u32>(static_cast<i32>(last - where) / 0x2C) < n) {
                x.call(0x726D50, v, {where, last, nb + where});
                const u32 l2 = x.U(v + 8);
                x.call(0x726C80, v, {l2, n - static_cast<u32>(static_cast<i32>(l2 - where) / 0x2C), tmp});
                x.U(v + 8) += nb;
                x.call(0x726760, 0, {where, x.U(v + 8) - nb, tmp});
            } else {
                const u32 src = last - nb;
                x.U(v + 8) = x.call(0x726D50, v, {src, last, last});
                x.call(0x726C20, 0, {where, src, last});
                x.call(0x726760, 0, {where, nb + where, tmp});
            }
        }
    }
    elem_destruct(x, tmp);
    return 0;
}

// 0xC57F50 Dyn_ConvexMeshShape_Construct thiscall(owner; obj, desc) ret 8 -> EAX obj (SEH frame only):
//   [obj] = 0xD7A04C; [+204h] = 0; [+4] = owner; [+8] = [desc+10h]; [+24h] = (fld/fstp f32) [desc]; [+28h] = [desc+4];
//   [+2Ch] = [desc+8]; [+30h] = [desc+0Ch]; [+208h] = [+20Ch] = 0; [obj] = 0xD7A0AC; [+210h] = [[desc+14h]];
//   rep movsd 0Ch dwords desc+18h -> obj+34h; ConvexMeshShape_vslot0 0xC57C40(obj) (exe; not ported, see notes).
// fld/fstp of a float only changes a signaling NaN (quiet bit set): reproduced.
static u32 fldst(u32 v) {
    if ((v & 0x7F800000u) == 0x7F800000u && (v & 0x7FFFFFu) && !(v & 0x400000u)) v |= 0x400000u;
    return v;
}
MA_DEF(geom_convex_shape_construct) {
    MA_X;
    const u32 o = a[0], d = a[1];
    x.U(o) = 0xD7A04C;
    x.U(o + 0x204) = 0;
    x.U(o + 4) = ecx;
    x.U(o + 8) = x.U(d + 0x10);
    x.U(o + 0x24) = fldst(x.U(d));
    x.U(o + 0x28) = fldst(x.U(d + 4));
    x.U(o + 0x2C) = x.U(d + 8);
    x.U(o + 0x30) = x.U(d + 0xC);
    x.U(o + 0x208) = 0;
    x.U(o + 0x20C) = 0;
    x.U(o) = 0xD7A0AC;
    x.U(o + 0x210) = x.U(x.U(d + 0x14));
    for (u32 i = 0; i < 0x30; i += 4) x.U(o + 0x34 + i) = x.U(d + 0x18 + i);
    x.call(0xC57C40, o);
    return o;
}

// ---- pure vector children of 73EBA0 (inline, exact x87 order; harness stubs cannot see edx).
// 0x4F9B30 BSP_Vector3f_Cross fastcall(out, a = edx, b) ret 4 -> EAX out: x = ay*bz - az*by, y = az*bx - ax*bz,
//   z = ax*by - ay*bx (operands read as f32 copies first).
template <bool P> u32 g_cross(const X& x, u32 out, u32 a, u32 b) {
    using T = XF<P>;
    const T ay = x.F(a + 4), bz = x.F(b + 8), az = x.F(a + 8), by = x.F(b + 4);
    x.F(out) = F32(ay * bz - az * by);
    const T bx = x.F(b), ax = x.F(a);
    x.F(out + 4) = F32(az * bx - ax * bz);
    x.F(out + 8) = F32(ax * by - ay * bx);
    return out;
}
// 0x419440 BSP_Vector3f_Length thiscall(v) -> ST0 F32(sqrt(F32(F32(xx) + F32(yy) + F32(zz)))) (LIBCRT_sqrt 0xBF7030,
//   correctly rounded; double sqrt then F32 is exact for a float input).
template <bool P> float g_length(const X& x, u32 v) {
    using T = XF<P>;
    const T vx = x.F(v), vy = x.F(v + 4), vz = x.F(v + 8);
    const float xx = F32(vx * vx), yy = F32(vy * vy), zz = F32(vz * vz);
    const float s = F32((T(xx) + T(yy)) + T(zz));
    return static_cast<float>(sqrt(static_cast<double>(s)));
}
// 0x419510 BSP_Vector3f_Normalize fastcall(out, in = edx) -> EAX out: inv = len > 0 ? F32(1/len) : 0; out = in * inv.
template <bool P> u32 g_normalize(const X& x, u32 out, u32 in) {
    using T = XF<P>;
    const float len = g_length<P>(x, in);
    float inv = 0.0f;
    if (len > 0.0f) inv = F32(T(1.0) / T(len));
    x.F(out) = F32(T(x.F(in)) * T(inv));
    x.F(out + 4) = F32(T(x.F(in + 4)) * T(inv));
    x.F(out + 8) = F32(T(inv) * T(x.F(in + 8)));
    return out;
}
// 0x73E780 BSP_Plane_FromNormalAndPoint thiscall(plane; point, normal) ret 8: n = normal (fld/fstp copies),
//   d = F32((p.y*n.y + p.x*n.x) + p.z*n.z).
template <bool P> void g_plane(const X& x, u32 pl, u32 pt, u32 n) {
    using T = XF<P>;
    x.U(pl) = fldst(x.U(n));
    x.U(pl + 4) = fldst(x.U(n + 4));
    x.U(pl + 8) = fldst(x.U(n + 8));
    x.F(pl + 0xC) = F32((T(x.F(pt + 4)) * T(x.F(n + 4)) + T(x.F(pt)) * T(x.F(n))) + T(x.F(pt + 8)) * T(x.F(n + 8)));
}
// 0x73E7C0 BSP_Plane_SignedDistance thiscall(plane; point) ret 4 -> ST0 F32(F32(dot) - d).
template <bool P> float g_plane_dist(const X& x, u32 pl, u32 pt) {
    using T = XF<P>;
    const float d = F32((T(x.F(pt + 4)) * T(x.F(pl + 4)) + T(x.F(pt)) * T(x.F(pl))) + T(x.F(pt + 8)) * T(x.F(pl + 8)));
    return F32(T(d) - T(x.F(pl + 0xC)));
}

// 0x73EBA0 BSP_MeshDecal_ClipTriangleToBox stdcall(tri, matrix, float thr, out normal) ret 10h -> AL.
//   tri: 3 points +0/+0Ch/+18h, writes the unit normal to +70h..+78h. Locals mirror the exe frame L[off]
//   (one guest block). Children inline (below, exact): Cross 0x4F9B30 (ecx out, edx a,
//   [b]) ret 4, Length 0x419440 (ST0), Normalize 0x419510 (ecx out, edx in), Plane_FromNormalAndPoint 0x73E780
//   (ecx plane; point, normal) ret 8, Plane_SignedDistance 0x73E7C0 (ecx plane; point) ret 4 -> ST0.
//   1) n = cross(v1-v0, v2-v1) * (len > 0 ? 1/len : 0) -> tri+70h.  2) P0..P2 = xform(v, M), z forced 0;
//   reject (AL 0) if all x < 0, all x > 1, all y < 0 or all y > 1 (comiss, NaN never rejects).
//   3) 2D edges ea = P1-P0, eb = P2-P1, ec = P0-P2 (z 0); nn = normalize(cross(ea, eb)); nn.z <= 0 -> reject.
//   4) C = centroid ((P1+P0)+P2)/3 (double 3.0), box center B = (0.5, 0.5, 0); for each edge e with point Pk:
//      s = normalize(cross(e, nn)); t = F32(F32((s.y*.5 + s.x*.5) + s.z*0) - F32((s.y*Pk.y + s.x*Pk.x) + s.z*0));
//      t > thr -> reject; t <= 0 counts.  All 3 counted -> out = -0.0f - n (SSE).
//   5) for Pk = P0, P1, P2: d = normalize(Pk - C) (z = 0 - C.z); plane(Pk, d); SignedDistance(plane, B) > thr ->
//      reject.  AL 1.
template <bool P> u32 clip_tri_box(const X& x, MaCalls* c, u32 tri, u32 m, u32 thrb, u32 outn) {
    using T = XF<P>;
    alignas(16) u8 hb[0xB0];
    Local Lb(c, hb, 0xA0);
    const u32 L = Lb.addr;
    auto Fl = [&](u32 o) -> float& { return x.F(L + o); };
    const float thr = bf(thrb);
    const u32 v0 = tri, v1 = tri + 0xC, v2 = tri + 0x18;
    for (u32 k = 0; k < 3; ++k) {
        Fl(0x44 + 4 * k) = F32(T(x.F(v1 + 4 * k)) - T(x.F(v0 + 4 * k)));
        Fl(0x2C + 4 * k) = F32(T(x.F(v2 + 4 * k)) - T(x.F(v1 + 4 * k)));
    }
    const u32 cr = g_cross<P>(x, L + 0x14, L + 0x44, L + 0x2C);
    const float len = g_length<P>(x, cr);
    float inv = 0.0f;
    if (len > 0.0f) inv = F32(T(1.0) / T(len));
    Fl(0x84) = F32(T(x.F(cr)) * T(inv));
    Fl(0x88) = F32(T(x.F(cr + 4)) * T(inv));
    Fl(0x8C) = F32(T(inv) * T(x.F(cr + 8)));
    x.U(tri + 0x70) = fldst(x.U(L + 0x84));
    x.U(tri + 0x74) = fldst(x.U(L + 0x88));
    x.U(tri + 0x78) = fldst(x.U(L + 0x8C));
    float o[3];
    const u32 Pp[3] = {L + 0x50, L + 0x5C, L + 0x68};
    const u32 Vv[3] = {v0, v1, v2};
    for (int i = 0; i < 3; ++i) {
        g_xform<P>(x, Vv[i], m, o);
        for (u32 k = 0; k < 3; ++k) x.F(Pp[i] + 4 * k) = o[k];
    }
    Fl(0x58) = 0.0f;
    Fl(0x64) = 0.0f;
    Fl(0x70) = 0.0f;
    for (u32 k = 0; k < 2; ++k) {
        const float a0 = x.F(Pp[0] + 4 * k), a1 = x.F(Pp[1] + 4 * k), a2 = x.F(Pp[2] + 4 * k);
        if (0.0f > a0 && 0.0f > a1 && 0.0f > a2) return 0;
        if (a0 > 1.0f && a1 > 1.0f && a2 > 1.0f) return 0;
    }
    const float P0x = Fl(0x50), P0y = Fl(0x54), P1x = Fl(0x5C), P1y = Fl(0x60), P2x = Fl(0x68), P2y = Fl(0x6C);
    Fl(0x90) = F32(T(P1x) - T(P0x));
    Fl(0x94) = F32(T(P1y) - T(P0y));
    const float z0 = F32(T(0.0) - T(0.0));
    Fl(0x10) = z0;
    Fl(0x98) = z0;
    Fl(0x1C) = z0;
    Fl(0x44) = F32(T(P2x) - T(P1x));
    Fl(0x48) = F32(T(P2y) - T(P1y));
    Fl(0x4C) = z0;
    Fl(0x14) = F32(T(P0x) - T(P2x));
    Fl(0x18) = F32(T(P0y) - T(P2y));
    g_normalize<P>(x, L + 0x2C, g_cross<P>(x, L + 0x38, L + 0x90, L + 0x44));
    if (0.0f >= Fl(0x34)) return 0;
    Fl(0x20) = F32(T(P1x) + T(P0x));
    Fl(0x24) = F32(T(P1y) + T(P0y));
    Fl(0x28) = F32(T(0.0) + T(0.0));
    const float sx = F32(T(Fl(0x20)) + T(P2x)), sy = F32(T(Fl(0x24)) + T(P2y));
    const float sz = F32(T(0.0) + T(Fl(0x28)));
    Fl(0x20) = F32(T(sx) / T(3.0));
    Fl(0x24) = F32(T(sy) / T(3.0));
    Fl(0x28) = F32(T(sz) / T(3.0));
    Fl(0x38) = 0.5f;
    Fl(0x3C) = 0.5f;
    Fl(0x40) = 0.0f;
    u32 cnt = 0;
    const u32 E[3] = {L + 0x90, L + 0x44, L + 0x14};
    for (int i = 0; i < 3; ++i) {
        const u32 sv = E[i];
        g_normalize<P>(x, sv, g_cross<P>(x, L + 0x74, sv, L + 0x2C));
        const T zk = T(x.F(sv + 8)) * T(0.0);
        const T pd = (T(x.F(sv + 4)) * T(x.F(Pp[i] + 4)) + T(x.F(sv)) * T(x.F(Pp[i]))) + zk;
        Fl(0x80) = F32(pd);
        const T cd = (T(x.F(sv + 4)) * T(0.5) + T(x.F(sv)) * T(0.5)) + zk;
        const float t = F32(T(F32(cd)) - T(Fl(0x80)));
        Fl(0x10) = t;
        if (t > thr) return 0;
        if (!(0.0f < t) && !(t != t)) ++cnt;
    }
    if (cnt == 3) {
        volatile float mz = -0.0f;
        x.F(outn) = mz - Fl(0x84);
        x.F(outn + 4) = mz - Fl(0x88);
        x.F(outn + 8) = mz - Fl(0x8C);
    }
    const float czn = F32(T(0.0) - T(Fl(0x28)));
    for (int i = 0; i < 3; ++i) {
        Fl(0x14) = F32(T(x.F(Pp[i])) - T(Fl(0x20)));
        Fl(0x18) = F32(T(x.F(Pp[i] + 4)) - T(Fl(0x24)));
        Fl(0x10) = czn;
        Fl(0x1C) = czn;
        g_normalize<P>(x, L + 0x2C, L + 0x14);
        g_plane<P>(x, L + 0x74, Pp[i], L + 0x2C);
        const float d = g_plane_dist<P>(x, L + 0x74, L + 0x38);
        if (d > thr) return 0;
    }
    return 1;
}
MA_DEF(geom_clip_tri_box) { MA_X; return MA_P53(clip_tri_box)(x, c_, a[0], a[1], a[2], a[3]); }

static const MaEntry kPart_geom[] = {
    {0x00722210, "BSP_GeomMesh_RadixSortKey0", geom_radix0, 4, 1, MA_VOID},
    {0x00722400, "BSP_GeomMesh_RadixSortKey4", geom_radix4, 4, 1, MA_VOID},
    {0x007225F0, "BSP_GeomMesh_RadixSortKey8", geom_radix8, 4, 1, MA_VOID},
    {0x007230F0, "BSP_GeomMesh_RadixSortByAxis", geom_radix_by_axis, 12, 3, MA_VOID},
    {0x007240E0, "BSP_GeomMeshPart_BuildTreeNode", geom_build_tree_node, 12, 3, MA_VOID},
    {0x00724CE0, "BSP_GeomMeshPart_BuildTree", geom_build_tree, 0, 0, MA_VOID},
    {0x00725380, "BSP_GeomMesh_BuildBoundsAndTrees", geom_build_bounds, 0, 0, MA_VOID},
    {0x0085CAD0, "BSP_Geometry_SegmentOverlapsAabb", geom_seg_aabb, 8, 2, MA_AL},
    {0x0085D020, "BSP_Geometry_SegmentIntersectTriangle", geom_seg_tri, 16, 4, MA_AL},
    {0x007238E0, "BSP_GeomMeshElement_TraceSegmentNode", geom_trace_node, 16, 4, MA_AL},
    {0x00723AA0, "BSP_GeomMeshElement_TraceSegment", geom_trace_part, 12, 3, MA_AL},
    {0x00723D60, "BSP_GeomMesh_TraceSegmentClosestElement", geom_trace_closest, 12, 3, MA_EAX},
    {0x00723E90, "BSP_GeomMesh_TraceSegmentIntoHitRecord", geom_trace_hit_record, 20, 5, MA_AL},
    {0x00723F80, "BSP_GeomMesh_CollectSphereHits", geom_collect_sphere_hits, 20, 5, MA_AL},
    {0x00725830, "BSP_GeomMeshElement_Destruct", geom_elem_destruct, 0, 0, MA_VOID},
    {0x00726960, "BSP_GeomMeshResourceItem_Destruct", geom_res_item_destruct, 0, 0, MA_VOID},
    {0x00726B10, "STL_UninitFillN_GeomMeshElements_00726b10", geom_uninit_fill_n, 16, 4, MA_VOID},
    {0x007149D0, "BSP_MeshCategory_FromName", geom_mesh_category, 0, 0, MA_EAX},
    {0x00719FA0, "BSP_ModelNoteList_FindIfNameEquals", geom_find_if_name, 28, 7, MA_EAX},
    {0x0071AAE0, "BSP_ModelNoteList_FindByName", geom_find_by_name, 44, 11, MA_EAX},
    {0x0071AD50, "BSP_Model_FindNoteNode", geom_find_note_node, 4, 1, MA_EAX},
    {0x00716FE0, "BSP_GeomMeshResourceParser_GetSingleton", geom_parser_singleton, 0, 0, MA_EAX},
    {0x00727A90, "BSP_GeomMeshResourceParser_Parse", geom_parser_parse, 4, 1, MA_EAX},
    {0x006FA320, "BSP_ConvexObject_BuildDebugMesh", geom_convex_debug_mesh, 0, 0, MA_VOID},
    {0x00726EB0, "STL_Vector_InsertN_GeomMeshElements_00726eb0", geom_vec_insert_n, 16, 4, MA_VOID},
    {0x00C57F50, "Dyn_ConvexMeshShape_Construct", geom_convex_shape_construct, 8, 2, MA_EAX},
    {0x0073EBA0, "BSP_MeshDecal_ClipTriangleToBox", geom_clip_tri_box, 16, 4, MA_AL},
};
MA_REGISTER_PART(geom, kPart_geom);

}  // namespace ma
