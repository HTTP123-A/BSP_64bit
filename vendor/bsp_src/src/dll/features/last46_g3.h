// last46 g3: D3D9Renderer bind methods + stream tail calls as plain C++ (claude2 last46_1312 worker G, 13/12/2026). CHUA THU trong game.
// Same frame as g2 (last46_g2.h): thiscall on the renderer, device = [renderer+1A10h]; guard byte [0108D6DCh] != 0 (DX11 host / recorder)
// -> the exe's own code (trampoline, ++l46_fallback); guard off -> C++. Rows: last46_g3_rows.inc. Notes: work\g3_notes.md.
#pragma once

namespace l46g3 {
using l46::u8; using l46::u32; using l46::M;
__forceinline bool Guard() { return M<u8>(int(::game::exe::var::render::guardFlag)) != 0; }
__forceinline u32 Dev(u32 self) { return M<u32>(self + 0x1A10); }
template <class... T> __forceinline u32 DCall(u32 dev, u32 off, T... a) {   // IDirect3DDevice9 slot (stdcall)
    return reinterpret_cast<u32(__stdcall*)(u32, T...)>(static_cast<uintptr_t>(M<u32>(M<u32>(dev) + off)))(dev, a...);
}
__forceinline void RefSet(u32 slot, u32 p) {   // ref-counted slot assign (inline in the exe, = B23710): AddRef [CE221C], Release [CE2220]
    const u32 old = M<u32>(slot);
    if (old == p) return;
    M<u32>(slot) = p;
    if (p) l46::ExeStd<u32>(M<u32>(int(::game::exe::var::imports::interlockedIncrement)), p + 4);
    if (old && !l46::ExeStd<u32>(M<u32>(int(::game::exe::var::imports::interlockedDecrement)), old + 4)) l46::VCall<void>(old, 0);
}
}  // namespace l46g3

extern "C" {
using l46g3_fn0 = l46::u32(__fastcall*)(l46::u32, l46::u32);
// B48CF0 vertex stream vslot 2Ch (native VB): tail call of the physical buffer ([+58h]) vslot 1Ch (EDX = that function, as the exe's jmp)
l46::u32 __fastcall l46_b48cf0(l46::u32 self, l46::u32) {
    const l46::u32 phys = l46::M<l46::u32>(self + 0x58);
    const l46::u32 fn = l46::M<l46::u32>(l46::M<l46::u32>(phys) + 0x1C);
    return reinterpret_cast<l46g3_fn0>(static_cast<uintptr_t>(fn))(phys, fn);
}
// B48DC0 index stream vslot 28h (native IB): tail call of [+8] vslot 1Ch
l46::u32 __fastcall l46_b48dc0(l46::u32 self, l46::u32) {
    const l46::u32 phys = l46::M<l46::u32>(self + 8);
    const l46::u32 fn = l46::M<l46::u32>(l46::M<l46::u32>(phys) + 0x1C);
    return reinterpret_cast<l46g3_fn0>(static_cast<uintptr_t>(fn))(phys, fn);
}
// B1FE50 D3D9Renderer byte getter [19ACh]: `mov al, [ecx+19ACh]; ret` - callers keep ECX/EDX (keepregs 6); the u8 return compiles to the
// same `mov al` (upper EAX bits stay as they came in, checked by the offline test)
l46::u8 __fastcall l46_b1fe50(l46::u32 self) { return l46::M<l46::u8>(self + 0x19AC); }

// stream vslots: the exe calls them through the vtable; when the slot is the exe's own B48CF0 / B48DC0 our body is called directly
__forceinline l46::u32 l46g3_native_vb(l46::u32 s) {
    const l46::u32 fn = l46::M<l46::u32>(l46::M<l46::u32>(s) + 0x2C);
    if (fn == ::game::exe::fn::render::BSP_D3D9LogicalVertexStream_GetBuffer) return l46_b48cf0(s, fn);
    return reinterpret_cast<l46g3_fn0>(static_cast<uintptr_t>(fn))(s, l46::M<l46::u32>(s));   // EDX = vtable, as the exe
}
__forceinline l46::u32 l46g3_native_ib(l46::u32 s) {
    const l46::u32 fn = l46::M<l46::u32>(l46::M<l46::u32>(s) + 0x28);
    if (fn == ::game::exe::fn::render::BSP_D3D9LogicalIndexStream_GetBuffer) return l46_b48dc0(s, fn);
    return reinterpret_cast<l46g3_fn0>(static_cast<uintptr_t>(fn))(s, l46::M<l46::u32>(s));
}

// B24710 BindTexture(slot, wrapper) ret 8: cached at 504h + slot*ACh (ref-counted); device SetTexture (+104h) with stage (slot >= 16 ->
// slot + F1h) and wrapper->vt1C() (0 for no wrapper); counter 1BC4h
void __fastcall l46_b24710(l46::u32 self, l46::u32 edx, l46::u32 slot, l46::u32 w) {
    using namespace l46g3;
    if (Guard()) { ++l46_fallback[l46::L46_B24710]; l46::OldThis<void>(l46::L46_B24710, self, edx, slot, w); return; }
    const u32 p = self + slot * 0xAC + 0x504;
    if (M<u32>(p) == w) return;
    RefSet(p, w);
    const u32 stage = slot >= 16 ? slot + 0xF1 : slot;
    const u32 tex = w ? l46::VCall<u32>(w, 0x1C) : 0;
    DCall(Dev(self), 0x104, stage, tex);
    M<u32>(self + 0x1BC4) += 1;
}
// B24840 BindVertexStream(index, stream) ret 8: per index 10h bytes at 1774h: stream (ref-counted), stride 1778h, offset 177Ch.
// Old and new not null with the same native VB (vt2Ch), stride ([vt24h()+CCh]) and offset (vt28h): only the pointer changes (B23710).
// Else: pointer, offset, stride stored; device SetStreamSource (+190h)(index, vb, offset, stride); counter 1BB4h.
void __fastcall l46_b24840(l46::u32 self, l46::u32 edx, l46::u32 idx, l46::u32 s) {
    using namespace l46g3;
    if (Guard()) { ++l46_fallback[l46::L46_B24840]; l46::OldThis<void>(l46::L46_B24840, self, edx, idx, s); return; }
    const u32 e = self + (idx << 4), slot = e + 0x1774;
    const u32 cur = M<u32>(slot);
    if (cur == s) return;
    if (cur && s) {
        const u32 a = l46g3_native_vb(cur);
        const u32 b = l46g3_native_vb(s);
        const u32 oldStride = M<u32>(e + 0x1778);
        const u32 stride = M<u32>(l46::VCall<u32>(s, 0x24) + 0xCC);
        const u32 oldOff = M<u32>(e + 0x177C);
        const u32 off = l46::VCall<u32>(s, 0x28);
        if (a == b && oldStride == stride && oldOff == off) { RefSet(slot, s); return; }
    }
    RefSet(slot, s);
    u32 vb = 0, stride = 0, off = 0;
    if (s) {
        vb = l46g3_native_vb(s);
        stride = M<u32>(l46::VCall<u32>(s, 0x24) + 0xCC);
        off = l46::VCall<u32>(s, 0x28);
    }
    M<u32>(e + 0x177C) = off;
    M<u32>(e + 0x1778) = stride;
    DCall(Dev(self), 0x190, idx, vb, off, stride);
    M<u32>(self + 0x1BB4) += 1;
}
// B24B00 BindIndexStream(stream, baseVertex) ret 8: base vertex 17BCh always; stream cached at 17B8h (ref-counted); device SetIndices (+1A0h)
// with stream->vt28h() (0 for none); counter 1BB8h
void __fastcall l46_b24b00(l46::u32 self, l46::u32 edx, l46::u32 s, l46::u32 base) {
    using namespace l46g3;
    if (Guard()) { ++l46_fallback[l46::L46_B24B00]; l46::OldThis<void>(l46::L46_B24B00, self, edx, s, base); return; }
    const bool same = M<u32>(self + 0x17B8) == s;
    M<u32>(self + 0x17BC) = base;
    if (same) return;
    RefSet(self + 0x17B8, s);
    DCall(Dev(self), 0x1A0, s ? l46g3_native_ib(s) : 0u);
    M<u32>(self + 0x1BB8) += 1;
}

// ---- mode 2 checks
void l46_check_b1fe50(l46::Frame& f) {   // only AL is the result: upper EAX bits are the caller's
    const l46::u8 r = l46::OldThis<l46::u8>(l46::L46_B1FE50, f.ecx, f.edx);
    f.ok = r == l46::M<l46::u8>(f.ecx + 0x19AC);
    f.eax = (f.eax & ~0xFFu) | r;
}
void l46_check_b24710(l46::Frame& f) {
    const l46::u32 p = f.ecx + f.a[0] * 0xAC + 0x504, c = l46::M<l46::u32>(f.ecx + 0x1BC4), same = l46::M<l46::u32>(p) == f.a[1];
    l46::OldThis<void>(l46::L46_B24710, f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = l46::M<l46::u32>(p) == f.a[1] && l46::M<l46::u32>(f.ecx + 0x1BC4) == c + (same ? 0 : 1);
}
void l46_check_b24840(l46::Frame& f) {
    const l46::u32 slot = f.ecx + (f.a[0] << 4) + 0x1774, c = l46::M<l46::u32>(f.ecx + 0x1BB4);
    l46::OldThis<void>(l46::L46_B24840, f.ecx, f.edx, f.a[0], f.a[1]);
    const l46::u32 d = l46::M<l46::u32>(f.ecx + 0x1BB4) - c;
    f.ok = l46::M<l46::u32>(slot) == f.a[1] && d <= 1;
}
void l46_check_b24b00(l46::Frame& f) {
    const l46::u32 c = l46::M<l46::u32>(f.ecx + 0x1BB8), same = l46::M<l46::u32>(f.ecx + 0x17B8) == f.a[0];
    l46::OldThis<void>(l46::L46_B24B00, f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = l46::M<l46::u32>(f.ecx + 0x17B8) == f.a[0] && l46::M<l46::u32>(f.ecx + 0x17BC) == f.a[1] &&
           l46::M<l46::u32>(f.ecx + 0x1BB8) == c + (same ? 0 : 1);
}
}  // extern "C"

// ---- B46A70 ShaderConstants_GatherAndUploadSystemPrefix (claude2 last46_1312 worker R, 13/12/2026). CHUA THU trong game.
// fastcall-like: ECX = scene context (may be 0), EDX = camera; no stack arguments, plain ret. Fills the system constants c0..c76 (77 float4, a
// local buffer like the exe's 4D0h bytes) and uploads them with SetVertexShaderConstantsF / SetPixelShaderConstantsF (start 0, count [E13078h]).
// The two upload calls go to whatever the rel32 CALL at B47611 / B47629 points to NOW (r7groups / r4 put their own thunk there: inner patch kept,
// row flag F_INNERKEEP); still the vanilla B21820 / B218C0 -> our g2 bodies directly. Lazy camera getters (B6DB70, B6FCB0, B70490, B6FCF0,
// B70510, B70FE0, B70EA0; hooked by view_cull / fast_guns) and the singleton 4DE4B0 are called as exe functions; the 2-instruction getters
// (lea / fld / mov [ecx+x]) are read inline. B404A0 (x87 transpose) and the fld getters turn a signalling NaN quiet: reproduced (QuietS/QuietV).
// Words the exe leaves undefined (stack garbage: c4, c5, .w of c6 c31 c32 c35 c36 c52 c69 c73, c42.yzw, c72.zw, c75.zw, and the blocks of the
// paths not taken) stay undefined here too.
#include <emmintrin.h>
namespace l46g3 {
constexpr l46::u32 F_INNERKEEP = 4;   // row flag: the body honours our own patch inside the function (inner_patch.inc B47611): installer may keep it
__forceinline u32 QuietS(u32 x) { return ((x & 0x7FC00000u) == 0x7F800000u && (x & 0x3FFFFFu)) ? x | 0x400000u : x; }
__forceinline __m128i QuietV(__m128i x) {
    const __m128i e = _mm_cmpeq_epi32(_mm_and_si128(x, _mm_set1_epi32(0x7FC00000)), _mm_set1_epi32(0x7F800000));
    const __m128i z = _mm_cmpeq_epi32(_mm_and_si128(x, _mm_set1_epi32(0x003FFFFF)), _mm_setzero_si128());
    return _mm_or_si128(x, _mm_and_si128(_mm_andnot_si128(z, e), _mm_set1_epi32(0x00400000)));
}
// d[4*i + j] = s[4*j + i] (4x4 floats, row stride 10h); Q = through x87 (B404A0): quiet signalling NaN
template <bool Q> __forceinline void Transpose(u32* d, u32 s) {
    const float* p = reinterpret_cast<const float*>(static_cast<uintptr_t>(s));
    __m128 r0 = _mm_loadu_ps(p), r1 = _mm_loadu_ps(p + 4), r2 = _mm_loadu_ps(p + 8), r3 = _mm_loadu_ps(p + 12);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    __m128i* o = reinterpret_cast<__m128i*>(d);
    if (Q) {
        _mm_store_si128(o, QuietV(_mm_castps_si128(r0))); _mm_store_si128(o + 1, QuietV(_mm_castps_si128(r1)));
        _mm_store_si128(o + 2, QuietV(_mm_castps_si128(r2))); _mm_store_si128(o + 3, QuietV(_mm_castps_si128(r3)));
    } else {
        _mm_store_si128(o, _mm_castps_si128(r0)); _mm_store_si128(o + 1, _mm_castps_si128(r1));
        _mm_store_si128(o + 2, _mm_castps_si128(r2)); _mm_store_si128(o + 3, _mm_castps_si128(r3));
    }
}
__forceinline void Copy4(u32* d, u32 s) { _mm_store_si128(reinterpret_cast<__m128i*>(d), _mm_loadu_si128(reinterpret_cast<const __m128i*>(static_cast<uintptr_t>(s)))); }
__forceinline u32 Fb(float f) { return _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f))); }
// fild dword; (negative: + [CE3978h] = 2^32); fstp float = unsigned -> float, one rounding
__forceinline float UFloat(u32 v) { double d = static_cast<double>(static_cast<int>(v)); if (static_cast<int>(v) < 0) d += M<float>(int(::game::exe::var::rdata::rdata_CE3978)); return static_cast<float>(d); }
using UploadFn = void(__fastcall*)(u32, u32, u32, u32, u32);
// the CALL rel32 at `site`: its current target (vanilla -> our body)
__forceinline void Upload(u32 site, u32 vanilla, UploadFn body, u32 data) {
    const u32 t = site + 5 + M<u32>(site + 1);
    const u32 ren = M<u32>(int(::game::exe::var::mission::renderer)), n = M<u32>(int(::game::exe::var::data::data_E13078));
    if (t == vanilla && body) body(ren, data, 0, data, n);
    else reinterpret_cast<UploadFn>(static_cast<uintptr_t>(t))(ren, data, 0, data, n);
}
}  // namespace l46g3

extern "C" {
void __fastcall l46_b46a70(l46::u32 ctx, l46::u32 cam) {
    using namespace l46g3;
    using l46::ExeThis; using l46::VCall;
    alignas(16) u32 c[77 * 4];
    Transpose<true>(c + 0, M<u32>(int(::game::exe::var::ship::updateSubmarine)) + 0x1D8);                                   // c0..c3   view (render service +1D8h)
    if (!(M<u8>(cam + 0x5C) & 2)) ExeThis<void>(int(::game::exe::fn::node::refreshWorld), cam);
    c[24] = M<u32>(cam + 0x120); c[25] = M<u32>(cam + 0x124); c[26] = M<u32>(cam + 0x128);     // c6.xyz
    Transpose<true>(c + 28, ExeThis<u32>(int(::game::exe::fn::cameraInput::viewOfCamera), cam));                              // c7..c10
    if (!(M<u8>(cam + 0x5C) & 2)) ExeThis<void>(int(::game::exe::fn::node::refreshWorld), cam);
    Transpose<true>(c + 44, cam + 0xF0);                                                // c11..c14
    Transpose<true>(c + 60, ExeThis<u32>(int(::game::exe::fn::planes::viewOfCamera), cam));                              // c15..c18
    Transpose<true>(c + 92, ExeThis<u32>(int(::game::exe::fn::render::projection), cam));                              // c23..c26
    Transpose<true>(c + 76, ExeThis<u32>(int(::game::exe::fn::camera::BSP_Camera_GetInverseViewProjection), cam));                              // c19..c22
    for (int i = 0; i < 16; i += 4) Copy4(c + 108 + i, int(::game::exe::var::data::data_108FC30) + 4 * i);                // c27..c30 (globals)
    u32 p = ExeThis<u32>(int(::game::exe::fn::effects::rightOfCamera), cam);
    c[124] = M<u32>(p); c[125] = M<u32>(p + 4); c[126] = M<u32>(p + 8);                       // c31.xyz
    p = ExeThis<u32>(int(::game::exe::fn::render::up), cam);
    c[128] = M<u32>(p); c[129] = M<u32>(p + 4); c[130] = M<u32>(p + 8);                       // c32.xyz
    c[132] = M<u32>(M<u32>(int(::game::exe::var::timer)) + 4);                                              // c33: x, singleton [+18h], two fld getters
    c[133] = M<u32>(l46::ExeCdecl<u32>(int(::game::exe::fn::render::clock)) + 0x18);
    c[134] = QuietS(M<u32>(M<u32>(int(::game::exe::var::effects::particleWorld)) + 0x2C));
    c[135] = QuietS(M<u32>(M<u32>(int(::game::exe::var::hotScene::detailOptions)) + 8));
    const u32 q = VCall<u32>(M<u32>(int(::game::exe::var::timer)), 0x1C);                                   // c34.x = int64 [q] / int64 [q+8]
    c[136] = Fb(static_cast<float>(static_cast<double>(M<int64_t>(q)) / static_cast<double>(M<int64_t>(q + 8))));
    const u32 rs = M<u32>(int(::game::exe::var::ship::updateSubmarine)) + 0x84;
    c[137] = Fb(static_cast<float>(M<u8>(rs + 0x24)));
    c[138] = M<u32>(rs + 0x28);
    c[139] = Fb(1.0f / M<float>(cam + 0x1C4));
    c[300] = Fb(static_cast<float>(M<u8>(cam + 0x174)));                                // c75.xy
    c[301] = Fb(static_cast<float>(M<u8>(M<u32>(int(::game::exe::var::hotScene::detailOptions)) + 0x11)));
    if (const u32 li = M<u32>(cam + 0x184)) {                                             // light: c35..c41, c72..c74
        c[288] = QuietS(M<u32>(li + 0x80)); c[289] = QuietS(M<u32>(li + 0x84));
        c[292] = QuietS(M<u32>(li + 0x88)); c[293] = QuietS(M<u32>(li + 0x8C)); c[294] = QuietS(M<u32>(li + 0x90));
        c[140] = QuietS(M<u32>(li + 0x6C)); c[141] = QuietS(M<u32>(li + 0x70)); c[142] = QuietS(M<u32>(li + 0x68));
        c[144] = QuietS(M<u32>(li + 0x74)); c[145] = QuietS(M<u32>(li + 0x78)); c[146] = QuietS(M<u32>(li + 0x7C));
        for (int i = 0; i < 16; i += 4) Copy4(c + 152 + i, li + 0x28 + 4 * i);
        Copy4(c + 148, li + 8);
        Copy4(c + 296, li + 0x18);
    }
    if (const u32 e = ctx ? M<u32>(ctx + 0x1C) : 0) {                                      // scene: c42..c52, then c53..c70, c76
        const u32 head = M<u32>(e + 0x1C), first = M<u32>(head);
        if (first == head) l46::ExeCdecl<void>(int(::game::exe::fn::crt::invalidParameter));                                  // empty list: _invalid_parameter_noinfo (as the exe)
        const u32 ls = M<u32>(e + 0x10), ob = M<u32>(first + 8);
        if (M<u32>(cam + 0x198) == 3) { Copy4(c + 172, ls + 0x28); Copy4(c + 176, ob + 0x1B4); }
        else { Copy4(c + 172, ls + 0x18); Copy4(c + 176, ob + 0x184); }
        Copy4(c + 180, ob + 0x194);
        c[208] = M<u32>(ob + 0x1E0); c[209] = M<u32>(ob + 0x1E4); c[210] = M<u32>(ob + 0x1E8);
        c[168] = M<u32>(int(::game::exe::var::rdata::rdata_CFAD80));
        for (int i = 0; i < 24; i += 4) Copy4(c + 184 + i, ls + 0x38 + 4 * i);
        if (const u32 sh = M<u32>(ob + 0x174)) {
            Transpose<false>(c + 212, sh + 0x144); Transpose<false>(c + 228, sh + 0x184);
            Transpose<false>(c + 244, sh + 0x1C4); Transpose<false>(c + 260, sh + 0x204);
            c[276] = M<u32>(sh + 0x38); c[277] = M<u32>(sh + 0x3C); c[278] = M<u32>(sh + 0x40);
            Copy4(c + 280, sh + 0x390);
            const float w = UFloat(VCall<u32>(VCall<u32>(sh, 8), 0x3C));                  // c76: size, 1 / size
            c[304] = Fb(w);
            const float h = UFloat(VCall<u32>(VCall<u32>(sh, 8), 0x40));
            c[305] = Fb(h);
            c[306] = Fb(1.0f / w); c[307] = Fb(1.0f / h);
        }
    }
    if (const u32 t = M<u32>(cam + 0x43C)) Copy4(c + 284, t);                             // c71
#ifndef L46_NO_G2
    Upload(0xB47611, int(::game::exe::fn::render::BSP_D3D9Renderer_SetVertexShaderConstantsF), &l46_b21820, l46::A(c));
    Upload(0xB47629, int(::game::exe::fn::render::BSP_D3D9Renderer_SetPixelShaderConstantsF), &l46_b218c0, l46::A(c));
#else
    Upload(0xB47611, int(::game::exe::fn::render::BSP_D3D9Renderer_SetVertexShaderConstantsF), nullptr, l46::A(c));
    Upload(0xB47629, int(::game::exe::fn::render::BSP_D3D9Renderer_SetPixelShaderConstantsF), nullptr, l46::A(c));
#endif
}
// mode 2: the exe's code once (it calls the device through the same sites); the counters of the two uploads move as the bodies predict
void l46_check_b46a70(l46::Frame& f) {
    const l46::u32 ren = l46::M<l46::u32>(int(::game::exe::var::mission::renderer)), n = l46::M<l46::u32>(int(::game::exe::var::data::data_E13078));
    const l46::u32 vs = l46::M<l46::u32>(ren + 0x1BE0), ps = l46::M<l46::u32>(ren + 0x1BE4);
    l46::OldThis<void>(l46::L46_B46A70, f.ecx, f.edx);
    const bool plain = l46::M<l46::u8>(int(::game::exe::var::render::guardFlag)) == 0 && l46::M<l46::u32>(0xB47612) == ::game::exe::fn::render::BSP_D3D9Renderer_SetVertexShaderConstantsF - 0xB47616u &&
                       l46::M<l46::u32>(0xB4762A) == ::game::exe::fn::render::BSP_D3D9Renderer_SetPixelShaderConstantsF - 0xB4762Eu;
    f.ok = !plain || (l46::M<l46::u32>(ren + 0x1BE0) == vs + (n << 4) && l46::M<l46::u32>(ren + 0x1BE4) == ps + (n << 4));
}
}  // extern "C"
