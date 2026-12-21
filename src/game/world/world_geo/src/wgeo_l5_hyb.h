// wgeo_l5_hyb.h - world_geo luot 5, group HYB (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// The two functions bsp_hybrid.exe (sha 5C77EFFF857D07FB) byte-patched IN THE BODY: ported as the HYBRID runs them
// (capstone on the hybrid bytes incl. the .text-slack caves; history: hybrid\data\community\_ultra_tools\docs\install_log.txt
// INSTGUARD 29/11, CACHEGUARD 30/11, TRACER_RAM 03/12 - PowerShell byte patches, no C source in hybrid\src). Same style as
// l3/l4: rnd3() = one x87 rounding at the caller's precision, st() = FSTP dword, x87copy = FLD/FSTP dword.
#pragma once
#include "wgeo_l4.h"
#include <emmintrin.h>
namespace wgeo {

// SSE `subss` with the constant [D7A208] = -0.0: -0 - x (not a negation: -0 - (-0) = +0, sNaN -> qNaN)
inline float neg_sub(float x) { volatile float mz = -0.0f; return mz - x; }

// ------------------------------------------------------------------ 00B55780 BuildingInstanceGenerator_WriteRecord
// stdcall-like (ECX unused) (inst, out) ret 8. HYBRID: entry = `jmp CE17FD` (INSTGUARD): if (!W2(out, 0x90)) return
// (nothing written, no RefreshWorldMatrix); W2 = 0xCE1C00 (CACHEGUARD: stdcall(ptr, size) -> eax, VirtualQuery committed +
// writable + not guard over [ptr, ptr+size), 4-entry 1 ms cache at .data 0x109FF40..73, KUSER 0x7FFE0008) is called through
// the exe (the hybrid's own child). Then the vanilla body: out+0..2C = node world matrix columns (x87copy of node+F0/100/
// 110/120, F4.., F8..), up to 3 point lights (n = cnt >= 3 (signed) ? 3 : cnt; 0 -> zeros; negative cnt passes the
// unsigned compares like >= 3): out+30+10k = light+1EC..1F8 (movss), out+60+10k = light+184..190 (mov), then out+6C =
// x87copy(inst+18), out+7C = (float)(u32)n, out+8C = x87copy(diffuse.w) with diffuse = [[inst+4]+20]+38 (B179F0 inlined).
// Getter inlined: B6DC50 node+164 (vector {begin, count}). Child through the exe: B6DB70 RefreshWorldMatrix.
constexpr u32 kHybW2 = ::game::exe::var::rdata::rdata_CE1C00;     // hybrid cave: VirtualQuery writable-range check (stdcall 2, eax)
template <class E>
void bldg_write_record_b55780(E& e, u32 inst, u32 out) {
    if (!call_i(e, kHybW2, 0, {out, 0x90})) return;                 // hybrid INSTGUARD (cave CE17FD)
    const u32 node = e.r32(inst + 0xC);
    if (!(e.r8(node + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, node, {});
    static const u32 kM[12] = {0xF0, 0x100, 0x110, 0x120, 0xF4, 0x104, 0x114, 0x124, 0xF8, 0x108, 0x118, 0x128};
    for (int i = 0; i < 12; ++i) e.w32(out + 4 * i, x87copy(e.r32(node + kM[i])));
    const u32 lv = e.r32(inst + 0xC) + 0x164;                       // Node_GetPointLights
    const u32 cnt = e.r32(lv + 4);
    const u32 n = ((i32)cnt >= 3) ? 3u : cnt;
    for (u32 k = 0; k < 3; ++k) {
        const bool has = n > k;                                      // cmp edx, k / jbe (unsigned)
        const u32 L = has ? e.r32(e.r32(lv) + 4 * k) : 0;
        for (u32 j = 0; j < 4; ++j) e.w32(out + 0x30 + 0x10 * k + 4 * j, has ? e.r32(L + 0x1EC + 4 * j) : 0);
        for (u32 j = 0; j < 4; ++j) e.w32(out + 0x60 + 0x10 * k + 4 * j, has ? e.r32(L + 0x184 + 4 * j) : 0);
    }
    e.w32(out + 0x6C, x87copy(e.r32(inst + 0x18)));
    e.wf(out + 0x7C, u32_to_f(n));
    const u32 mat = e.r32(e.r32(inst + 4) + 0x20);
    e.w32(out + 0x8C, x87copy(e.r32(mat + 0x38 + 0xC)));            // Material_GetDiffuseColor(0) + C
}

// ------------------------------------------------------------------ 00AF26A0 NativeTraceline_FillAndSubmitGeometry
// thiscall(trace) (ctx, f1, f2, a3) ret 0x10. trace: +180 geometry, +184 desc, +188 rec[] {x,y,z,width,time}, +18C head,
// +190 count, +198 time (written), +19C f, +1A4 f, +1A8 u8, +1B0/+1B4 indices into desc+4C (ptr[]), vt+48 sphere.
// desc: +20 ring, +24, +28, +2C, +30 colour, +33 u8, +4C, +58 u8 caps, +5C/+60 uv recs, +64/+68 colours, +6C, +70, +78,
// +7C. ctx+8 = camera (+198 skip flag, +5C/+F0.. node).
// HYBRID (TRACER_RAM, 11 bytes): 00AF276B `jmp CE1D40` (after Lock): vb != 0 -> [109FF88] = vb; size = vert*30h; size >
// [109FF84] (unsigned) -> free([109FF80]) if set (BF65AC), [109FF80] = new(2*size) (BF681B); new == 0 -> [84] = 0, write
// straight into vb, [88] = 0; else [84] = 2*size; the body writes into [109FF80]. vb == 0 -> [88] = 0, body writes at 0
// (crash as vanilla). 00AF30FE `jmp CE1DC0` (before GetElement, all paths): [88] != 0 -> rep movsd vert*0Ch dwords
// [80] -> [88], [88] = 0. Also 00AF1C20 VertexCopy (48 B) is SSE movups in the hybrid (exact bytes; vanilla FLD/FSTP
// quiets sNaN): port copies 12 dwords inline. 00419510 Vector3f_Normalize computed in C++ (N3 Length3).
// Children through the exe: vt[[1090AB0]]+14 timer (-> {i64 count, i64 freq}), vt+48 (trace), B71530 ClassifySphere,
// Lock vt+10 / Unlock vt+14 of the vertex stream, B6DB70 RefreshWorldMatrix (camera), B748E0 Render (ret 10h), BF681B new,
// BF65AC free. Getters inlined: B74640 [t+180], B73260 [g+64], B732C0 [[g+54]].
constexpr u32 kTrBuf = ::game::exe::var::data::data_109FF80, kTrCap = ::game::exe::var::data::data_109FF84, kTrVb = ::game::exe::var::data::data_109FF88;
template <class E>
inline void copy48(E& e, u32 dst, u32 src) {
    for (u32 i = 0; i < 48; i += 4) e.w32(dst + i, e.r32(src + i));
}
template <class E>
void trace_fill_submit_af26a0(E& e, u32 t, u32 ctx, u32 f1, u32 f2, u32 a3) {
    auto r3 = [](double v) { return st(rnd3(v)); };
    const u32 cam = e.r32(ctx + 8);
    if (e.r32(cam + 0x198) != 0) return;
    {
        const u32 tm = e.r32(::game::exe::var::timer);
        const u32 q = call_i(e, vfn(e, tm, 0x14), tm, {});
        const int64_t q0 = (int64_t)((uint64_t)e.r32(q) | ((uint64_t)e.r32(q + 4) << 32));
        const int64_t q1 = (int64_t)((uint64_t)e.r32(q + 8) | ((uint64_t)e.r32(q + 12) << 32));
        e.wf(t + 0x198, r3((double)q0 / (double)q1));               // fild q / fild q / fdivp
    }
    if ((i32)e.r32(t + 0x190) < 2) return;
    {
        const u32 sph = call_i(e, vfn(e, t, 0x48), t, {});
        if (call_i(e, ::game::exe::fn::effects::isInView, cam, {sph}) == 0xAAA) return;      // NativeCamera_ClassifySphere
    }
    const u32 geom = e.r32(t + 0x180);                               // GetGeometry(0)
    const u32 stream = e.r32(geom + 0x64);                           // GetVertexStream(0)
    const u32 cntc = e.r32(t + 0x190);
    u32 vert = cntc + cntc, prim = cntc + cntc - 2;
    if (e.r8(e.r32(t + 0x184) + 0x58) && !e.r8(t + 0x1A8)) { vert += 10; prim += 10; }
    const u32 vb = call_i(e, vfn(e, stream, 0x10), stream, {vert, 0, 0});   // Lock
    // ---- hybrid cave CE1D40 (shadow buffer)
    u32 out = vb;
    if (vb) {
        e.w32(kTrVb, vb);
        const u32 sz = vert * 0x30u;
        bool direct = false;
        if (sz > e.r32(kTrCap)) {
            const u32 nb = sz + sz;
            if (const u32 old = e.r32(kTrBuf)) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {old});   // free
            const u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {nb});                       // operator new
            e.w32(kTrBuf, p);
            if (p) {
                e.w32(kTrCap, nb);
            } else {
                e.w32(kTrCap, 0);
                out = e.r32(kTrVb);
                e.w32(kTrVb, 0);
                direct = true;
            }
        }
        if (!direct) out = e.r32(kTrBuf);
    } else {
        e.w32(kTrVb, 0);
    }
    // ---- body (vanilla AF2771..AF30FE), writes at `out`
    // The locked vertex buffer is separate from the trail records.
    const u32 start = e.r32(t + 0x18C);
    u32 cur = start;
    u32 rec = e.r32(t + 0x188);
    u32 desc = e.r32(t + 0x184);
    const float A = r3((double)e.rf(desc + 0x24) / (double)e.rf(desc + 0x2C));
    const i32 capacity = (i32)e.r32(desc + 0x20);
    const u32 nx = (u32)((i32)(cur + 1u) % capacity);
    float dir[3];
    for (int k = 0; k < 3; ++k) dir[k] = r3((double)e.rf(rec + 20 * nx + 4 * k) - (double)e.rf(rec + 20 * cur + 4 * k));
    const u32 count = e.r32(t + 0x190);
    const i32 lim = (i32)(count - 6u);
    const float B = r3(rnd3((double)(i32)e.r8(desc + 0x33) * (double)e.rf(t + 0x19C)) / (double)e.rf(desc + 0x28));
    const u32 tab = e.r32(desc + 0x4C);
    const u32 m0 = e.r32(tab + 4 * e.r32(t + 0x1B0)), m1 = e.r32(tab + 4 * e.r32(t + 0x1B4));
    const u32 m0a = e.r32(m0 + 0x14), m0b = e.r32(m0 + 0x1C), m1a = e.r32(m1 + 0x14), m1b = e.r32(m1 + 0x1C);
    u32 colour = e.r32(desc + 0x30);
    const float C = r3(1.0 / (double)(i32)(count - (u32)lim - 1u));   // fild 5 -> 1/5
    const float D = r3(1.0 / (double)(i32)count);
    u32 v = out;
    if ((i32)count > 0) {
        i32 kk = -lim;                                               // [esp+1C] = 6 - count, +1 per point
        for (u32 i = 0;;) {
            const u32 nxt = (u32)((i32)(cur + 1u) % capacity);
            const float tt = r3(rnd3((double)(i32)i * D) - 1.0);
            float w = r3(1.0 - rnd3((double)tt * tt));
            if ((i32)i > lim) w = r3(rnd3(1.0 - rnd3((double)kk * C)) * w);
            const double al = rnd3(rnd3(rnd3((double)e.rf(desc + 0x28) - (double)e.rf(rec + 20 * cur + 0x10)) * B) * w);
            colour = (colour & 0x00FFFFFFu) | ((u32)(ftol2(al) & 0xFF) << 24);   // fistp (trunc) low byte -> colour.a
            const float U = r3((double)(i32)(start + i) * A);
            const u32 p = rec + 20 * cur;
            // Quiet signalling NaNs in all four copied words, preserving payloads.
            const __m128i raw = _mm_set_epi32(e.r32(p + 12), e.r32(p + 8), e.r32(p + 4), e.r32(p));
            const __m128i mag = _mm_and_si128(raw, _mm_set1_epi32(0x7fffffff));
            const __m128i nan = _mm_cmpgt_epi32(mag, _mm_set1_epi32(0x7f800000));
            u32 pos[4];
            _mm_storeu_si128(reinterpret_cast<__m128i*>(pos), _mm_or_si128(raw, _mm_and_si128(nan, _mm_set1_epi32(0x400000))));
            for (int k = 0; k < 3; ++k) e.w32(v + 4 * k, pos[k]);
            for (int k = 0; k < 3; ++k) e.wf(v + 0xC + 4 * k, dir[k]);
            e.w32(v + 0x18, colour);
            e.w32(v + 0x1C, m0a);
            e.wf(v + 0x20, U);
            e.w32(v + 0x24, m1a);
            e.wf(v + 0x28, U);
            e.w32(v + 0x2C, pos[3]);
            for (int k = 0; k < 3; ++k) e.w32(v + 0x30 + 4 * k, pos[k]);
            for (int k = 0; k < 3; ++k) e.wf(v + 0x3C + 4 * k, dir[k]);
            e.w32(v + 0x48, colour);
            e.w32(v + 0x4C, m0b);
            e.wf(v + 0x50, U);
            e.w32(v + 0x54, m1b);
            e.wf(v + 0x58, U);
            e.wf(v + 0x5C, neg_sub(fbits(pos[3])));
            ++kk;
            ++i;
            v += 0x60;
            if (i == count) break;
            for (int k = 0; k < 3; ++k) dir[k] = r3((double)e.rf(rec + 20 * nxt + 4 * k) - (double)e.rf(rec + 20 * cur + 4 * k));
            cur = nxt;
        }
    }
    desc = e.r32(t + 0x184);
    if (e.r8(desc + 0x58) && !e.r8(t + 0x1A8)) {
        // ---- end cap: 10 vertices at v (v-60h / v-30h = the last point's pair)
        const float f1a4 = x87copy_f(e.r32(t + 0x1A4));
        const float c78 = x87copy_f(e.r32(desc + 0x78));
        u32 a2 = 0xFF;
        if (f1a4 > c78) {                                            // fcomi, jbe (NaN -> 0xFF)
            const float x = r3((double)f1a4 - (double)c78);
            a2 = (u32)ftol2(rnd3(rnd3((double)x / (double)e.rf(desc + 0x7C)) * 255.0)) & 0xFF;
        }
        auto col = [&](u32 at, u32 src) { e.w32(at, e.r32(src)); e.w8(at + 3, (u8)a2); };
        auto pair = [&](u32 a, u32 b, u32 src) { const u32 x = e.r32(src); e.w32(a, x); e.w32(b, x); };
        copy48(e, v, v - 0x60);
        col(v + 0x18, desc + 0x64);
        pair(v + 0x24, v + 0x1C, e.r32(desc + 0x5C) + 0x14);
        pair(v + 0x28, v + 0x20, e.r32(desc + 0x5C) + 0x18);
        copy48(e, v + 0x30, v - 0x30);
        col(v + 0x48, desc + 0x64);
        pair(v + 0x54, v + 0x4C, e.r32(desc + 0x5C) + 0x1C);
        pair(v + 0x58, v + 0x50, e.r32(desc + 0x5C) + 0x18);
        const float c6c = x87copy_f(e.r32(desc + 0x6C));
        // 00419510 Vector3f_Normalize(v+C): L = 00419440 (N3 Length3), L > 0 ? 1/L : 0
        const float nx3 = e.rf(v + 0xC), ny3 = e.rf(v + 0x10), nz3 = e.rf(v + 0x14);
        const float L = sc3::Length3(nx3, ny3, nz3, pc_mode() == PC53 ? sc3::Precision::PC53 : sc3::Precision::PC24);
        const float inv = ((double)L > 0.0) ? r3(1.0 / (double)L) : 0.0f;
        const float N[3] = {r3((double)nx3 * inv), r3((double)ny3 * inv), r3((double)inv * nz3)};
        const float S[3] = {r3((double)c6c * N[0]), r3((double)N[1] * c6c), r3((double)c6c * N[2])};
        copy48(e, v + 0x60, v + 0x30);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x60 + 4 * k, r3((double)e.rf(v + 0x60 + 4 * k) - (double)S[k]));
        for (int k = 0; k < 3; ++k) e.wf(v + 0x6C + 4 * k, neg_sub(e.rf(v + 0xC + 4 * k)));
        pair(v + 0x84, v + 0x7C, e.r32(desc + 0x5C) + 0x14);
        pair(v + 0x88, v + 0x80, e.r32(desc + 0x5C) + 0x20);
        copy48(e, v + 0x90, v);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x90 + 4 * k, r3((double)e.rf(v + 0x90 + 4 * k) - (double)S[k]));
        for (int k = 0; k < 3; ++k) e.wf(v + 0x9C + 4 * k, neg_sub(e.rf(v + 0xC + 4 * k)));
        pair(v + 0xB4, v + 0xAC, e.r32(desc + 0x5C) + 0x1C);
        pair(v + 0xB8, v + 0xB0, e.r32(desc + 0x5C) + 0x20);
        if (!(e.r8(cam + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, cam, {});  // RefreshWorldMatrix(camera)
        float f[3], g[3], nf[3];
        for (int k = 0; k < 3; ++k) {
            f[k] = e.rf(cam + 0xF0 + 4 * k);
            g[k] = e.rf(cam + 0x100 + 4 * k);
            nf[k] = neg_sub(f[k]);
        }
        float T80[3], T68[3], T74[3], T58[3];
        for (int k = 0; k < 3; ++k) {
            T80[k] = r3((double)nf[k] - (double)g[k]);
            T68[k] = r3((double)f[k] - (double)g[k]);
            T74[k] = r3((double)nf[k] + (double)g[k]);
            T58[k] = r3((double)f[k] + (double)g[k]);
        }
        copy48(e, v + 0xC0, v + 0x90);
        float M[3], mid[3];
        for (int k = 0; k < 3; ++k) M[k] = r3((double)e.rf(v + 0x30 + 4 * k) + (double)e.rf(v + 4 * k));
        for (int k = 0; k < 3; ++k) mid[k] = r3((double)M[k] * 0.5);
        const u32 q = v + 0x120;
        for (int k = 0; k < 3; ++k) e.wf(q + 0xC + 4 * k, T80[k]);
        col(q + 0x18, desc + 0x68);
        for (int k = 0; k < 3; ++k) e.wf(q + 4 * k, mid[k]);
        e.w32(q + 0x2C, x87copy(e.r32(desc + 0x70)));
        pair(q + 0x24, q + 0x1C, e.r32(desc + 0x60) + 0x14);
        pair(q + 0x28, q + 0x20, e.r32(desc + 0x60) + 0x20);
        copy48(e, v + 0xF0, q);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x15C + 4 * k, T68[k]);
        col(v + 0x168, desc + 0x68);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x150 + 4 * k, mid[k]);
        e.w32(v + 0x17C, x87copy(e.r32(desc + 0x70)));
        pair(v + 0x174, v + 0x16C, e.r32(desc + 0x60) + 0x1C);
        pair(v + 0x178, v + 0x170, e.r32(desc + 0x60) + 0x20);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x18C + 4 * k, T74[k]);
        col(v + 0x198, desc + 0x68);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x180 + 4 * k, mid[k]);
        e.w32(v + 0x1AC, x87copy(e.r32(desc + 0x70)));
        pair(v + 0x1A4, v + 0x19C, e.r32(desc + 0x60) + 0x14);
        pair(v + 0x1A8, v + 0x1A0, e.r32(desc + 0x60) + 0x18);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x1BC + 4 * k, T58[k]);
        col(v + 0x1C8, desc + 0x68);
        for (int k = 0; k < 3; ++k) e.wf(v + 0x1B0 + 4 * k, mid[k]);
        e.w32(v + 0x1DC, x87copy(e.r32(desc + 0x70)));
        pair(v + 0x1D4, v + 0x1CC, e.r32(desc + 0x60) + 0x1C);
        pair(v + 0x1D8, v + 0x1D0, e.r32(desc + 0x60) + 0x18);
    }
    // ---- hybrid cave CE1DC0: shadow buffer -> vertex buffer (rep movsd vert*0Ch dwords)
    if (const u32 dst = e.r32(kTrVb)) {
        const u32 src = e.r32(kTrBuf), nd = vert * 0xCu;
        for (u32 i = 0; i < nd; ++i) e.w32(dst + 4 * i, e.r32(src + 4 * i));
        e.w32(kTrVb, 0);
    }
    const u32 el = e.r32(e.r32(geom + 0x54));                       // MeshObject_GetElement(0)
    e.w32(el + 0xC, 0);
    e.w32(el + 0x14, 0);
    e.w32(el + 0x18, prim);
    e.w32(el + 0x10, vert);
    call_v(e, vfn(e, stream, 0x14), stream, {});                     // Unlock
    call_v(e, ::game::exe::fn::hotScene::drawMeshNode, t, {ctx, x87copy(f1), x87copy(f2), a3});     // NativeGeneratedModel_Render
}

}  // namespace wgeo
