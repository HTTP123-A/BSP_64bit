// last46 g2: D3D9Renderer per-draw methods as plain C++ (claude2 last46_1312 worker G, 13/12/2026). CHUA THU trong game.
// All thiscall on the renderer (device = [renderer+1A10h], a D3D9 device: stdcall COM slots). Rows: last46_g2_rows.inc. Notes: work\g2_notes.md.
// The exe wraps each body in an SEH frame + "guard" (byte [0108D6DCh] != 0: DX11 host / recorder: enter B33AD0, leave B33B00 under the
// renderer lock). Guard on -> the whole call goes to the exe's own code (trampoline, ++l46_fallback). Guard off (D3D9 game) -> C++ below,
// which does exactly what the exe does then (the SEH frame only protects the guard token, unused when the guard is off).
// EAX: these are void for their callers (not in ret_bad.inc); the exe leaves an HRESULT / scratch there.
#pragma once

namespace l46g2 {
using l46::u8; using l46::u32; using l46::M;
__forceinline bool Guard() { return M<u8>(int(::game::exe::var::render::guardFlag)) != 0; }
__forceinline u32 Dev(u32 self) { return M<u32>(self + 0x1A10); }
// IDirect3DDevice9 method at byte offset `off` (stdcall, this first)
template <class... T> __forceinline u32 DCall(u32 dev, u32 off, T... a) {
    return reinterpret_cast<u32(__stdcall*)(u32, T...)>(static_cast<uintptr_t>(M<u32>(M<u32>(dev) + off)))(dev, a...);
}
// ref-counted pointer slot assign (inline in the exe, same as B23710): new first, AddRef new ([CE221C](p+4)), Release old ([CE2220](p+4)),
// count 0 -> old vt[0]()
__forceinline void RefSet(u32 slot, u32 p) {
    const u32 old = M<u32>(slot);
    if (old == p) return;
    M<u32>(slot) = p;
    if (p) l46::ExeStd<u32>(M<u32>(int(::game::exe::var::imports::interlockedIncrement)), p + 4);
    if (old && !l46::ExeStd<u32>(M<u32>(int(::game::exe::var::imports::interlockedDecrement)), old + 4)) l46::VCall<void>(old, 0);
}
}  // namespace l46g2

extern "C" {
// B21820 SetVertexShaderConstantsF(start, data, count) ret 0Ch: device +178h, counters 1BD8h (+1), 1BE0h (+count*16). count 0: nothing.
void __fastcall l46_b21820(l46::u32 self, l46::u32 edx, l46::u32 start, l46::u32 data, l46::u32 count) {
    using namespace l46g2;
    if (!count) return;
    if (Guard()) { ++l46_fallback[l46::L46_B21820]; l46::OldThis<void>(l46::L46_B21820, self, edx, start, data, count); return; }
    DCall(Dev(self), 0x178, start, data, count);
    M<u32>(self + 0x1BD8) += 1;
    M<u32>(self + 0x1BE0) += count << 4;
}
// B218C0 SetPixelShaderConstantsF(start, data, count) ret 0Ch: device +1B4h, counters 1BDCh / 1BE4h.
void __fastcall l46_b218c0(l46::u32 self, l46::u32 edx, l46::u32 start, l46::u32 data, l46::u32 count) {
    using namespace l46g2;
    if (!count) return;
    if (Guard()) { ++l46_fallback[l46::L46_B218C0]; l46::OldThis<void>(l46::L46_B218C0, self, edx, start, data, count); return; }
    DCall(Dev(self), 0x1B4, start, data, count);
    M<u32>(self + 0x1BDC) += 1;
    M<u32>(self + 0x1BE4) += count << 4;
}
// B21B40 DrawPrimitive(prim, startVertex, count) ret 0Ch: skipped while [1D90h] != 0 or byte [1D8Ah] != 0 (device lost / no draw) or count 0;
// device +144h. (The exe also calls B1F740 = `lea eax,[ecx+10h]; ret`, result unused: nothing to do.)
void __fastcall l46_b21b40(l46::u32 self, l46::u32 edx, l46::u32 prim, l46::u32 start, l46::u32 count) {
    using namespace l46g2;
    if (M<u32>(self + 0x1D90) || M<u8>(self + 0x1D8A) || !count) return;
    if (Guard()) { ++l46_fallback[l46::L46_B21B40]; l46::OldThis<void>(l46::L46_B21B40, self, edx, prim, start, count); return; }
    DCall(Dev(self), 0x144, prim, start, count);
}
// B23F20 BindVertexLayout(decl) ret 4: cached at 17B4h (ref-counted); device SetVertexDeclaration (+15Ch) with decl->vt8() when not null;
// counter 1BACh. The exe reads the device's vtable before decl->vt8() and the device pointer again after it.
void __fastcall l46_b23f20(l46::u32 self, l46::u32 edx, l46::u32 decl) {
    using namespace l46g2;
    if (M<u32>(self + 0x17B4) == decl) return;
    if (Guard()) { ++l46_fallback[l46::L46_B23F20]; l46::OldThis<void>(l46::L46_B23F20, self, edx, decl); return; }
    RefSet(self + 0x17B4, decl);
    if (decl) {
        const u32 vt = M<u32>(Dev(self));
        const u32 d = l46::VCall<u32>(decl, 8);
        const u32 dev = Dev(self);
        reinterpret_cast<u32(__stdcall*)(u32, u32)>(static_cast<uintptr_t>(M<u32>(vt + 0x15C)))(dev, d);
    }
    M<u32>(self + 0x1BAC) += 1;
}
// B24010 DrawIndexedPrimitive(type, minIndex, numVertices, startIndex, primCount) ret 14h: skipped as B21B40, or when numVertices / primCount
// is 0, or when stream 0 (17 74h) has fewer vertices (vt+20h) than numVertices and its [54h] == 40000001h. Device +148h with base vertex 17BCh.
void __fastcall l46_b24010(l46::u32 self, l46::u32 edx, l46::u32 type, l46::u32 minIdx, l46::u32 nv, l46::u32 startIdx, l46::u32 pc) {
    using namespace l46g2;
    if (M<u32>(self + 0x1D90) || M<u8>(self + 0x1D8A)) return;
    if (Guard()) { ++l46_fallback[l46::L46_B24010]; l46::OldThis<void>(l46::L46_B24010, self, edx, type, minIdx, nv, startIdx, pc); return; }
    if (!nv || !pc) return;
    if (const u32 vb = M<u32>(self + 0x1774))
        if (nv > l46::VCall<u32>(vb, 0x20) && M<u32>(M<u32>(self + 0x1774) + 0x54) == 0x40000001u) return;
    DCall(Dev(self), 0x148, type, M<u32>(self + 0x17BC), minIdx, nv, startIdx, pc);
}
// B24460 SetRenderStateCached(state, value) ret 8: valid byte 40h+state, value 114h+4*state, device +E4h, counter 1BA0h
void __fastcall l46_b24460(l46::u32 self, l46::u32 edx, l46::u32 st, l46::u32 v) {
    using namespace l46g2;
    if (Guard()) { ++l46_fallback[l46::L46_B24460]; l46::OldThis<void>(l46::L46_B24460, self, edx, st, v); return; }
    u8& ok = M<u8>(self + 0x40 + st);
    u32& val = M<u32>(self + 0x114 + st * 4);
    if (ok && val == v) return;
    ok = 1;
    val = v;
    DCall(Dev(self), 0xE4, st, v);
    M<u32>(self + 0x1BA0) += 1;
}
// B24610 SetSamplerStateCached(stage, type, value) ret 0Ch: per stage 48h bytes: valid bytes 11CCh+type, values 11DCh+4*type; stage >= 16
// -> D3DDMAPSAMPLER.. (stage + F1h) for the device call only (+114h); counter 1BA4h
void __fastcall l46_b24610(l46::u32 self, l46::u32 edx, l46::u32 stage, l46::u32 type, l46::u32 v) {
    using namespace l46g2;
    if (Guard()) { ++l46_fallback[l46::L46_B24610]; l46::OldThis<void>(l46::L46_B24610, self, edx, stage, type, v); return; }
    u8& ok = M<u8>(self + 0x11CC + stage * 0x48 + type);
    u32& val = M<u32>(self + 0x11DC + stage * 0x48 + type * 4);
    if (ok && val == v) return;
    ok = 1;
    val = v;
    DCall(Dev(self), 0x114, stage >= 16 ? stage + 0xF1 : stage, type, v);
    M<u32>(self + 0x1BA4) += 1;
}

// ---- mode 2 checks: run the exe code once, compare with what the body predicts
void l46_check_b21820(l46::Frame& f) {
    const l46::u32 n = f.a[2], c1 = M<l46::u32>(f.ecx + 0x1BD8), c2 = M<l46::u32>(f.ecx + 0x1BE0);
    l46::OldThis<void>(l46::L46_B21820, f.ecx, f.edx, f.a[0], f.a[1], f.a[2]);
    f.ok = !n ? (M<l46::u32>(f.ecx + 0x1BD8) == c1 && M<l46::u32>(f.ecx + 0x1BE0) == c2)
              : (M<l46::u32>(f.ecx + 0x1BD8) == c1 + 1 && M<l46::u32>(f.ecx + 0x1BE0) == c2 + (n << 4));
}
void l46_check_b218c0(l46::Frame& f) {
    const l46::u32 n = f.a[2], c1 = M<l46::u32>(f.ecx + 0x1BDC), c2 = M<l46::u32>(f.ecx + 0x1BE4);
    l46::OldThis<void>(l46::L46_B218C0, f.ecx, f.edx, f.a[0], f.a[1], f.a[2]);
    f.ok = !n ? (M<l46::u32>(f.ecx + 0x1BDC) == c1 && M<l46::u32>(f.ecx + 0x1BE4) == c2)
              : (M<l46::u32>(f.ecx + 0x1BDC) == c1 + 1 && M<l46::u32>(f.ecx + 0x1BE4) == c2 + (n << 4));
}
void l46_check_b21b40(l46::Frame& f) { l46::OldThis<void>(l46::L46_B21B40, f.ecx, f.edx, f.a[0], f.a[1], f.a[2]); }   // device call only
void l46_check_b24010(l46::Frame& f) { l46::OldThis<void>(l46::L46_B24010, f.ecx, f.edx, f.a[0], f.a[1], f.a[2], f.a[3], f.a[4]); }
void l46_check_b23f20(l46::Frame& f) {
    const l46::u32 same = M<l46::u32>(f.ecx + 0x17B4) == f.a[0], c = M<l46::u32>(f.ecx + 0x1BAC);
    l46::OldThis<void>(l46::L46_B23F20, f.ecx, f.edx, f.a[0]);
    f.ok = M<l46::u32>(f.ecx + 0x17B4) == f.a[0] && M<l46::u32>(f.ecx + 0x1BAC) == c + (same ? 0 : 1);
}
void l46_check_b24460(l46::Frame& f) {
    const l46::u32 s = f.ecx, st = f.a[0], v = f.a[1];
    const bool hit = M<l46::u8>(s + 0x40 + st) && M<l46::u32>(s + 0x114 + st * 4) == v;
    const l46::u32 c = M<l46::u32>(s + 0x1BA0);
    l46::OldThis<void>(l46::L46_B24460, f.ecx, f.edx, st, v);
    f.ok = M<l46::u8>(s + 0x40 + st) != 0 && M<l46::u32>(s + 0x114 + st * 4) == v && M<l46::u32>(s + 0x1BA0) == c + (hit ? 0 : 1);
}
void l46_check_b24610(l46::Frame& f) {
    const l46::u32 s = f.ecx, st = f.a[0], ty = f.a[1], v = f.a[2];
    const l46::u32 fa = s + 0x11CC + st * 0x48 + ty, va = s + 0x11DC + st * 0x48 + ty * 4;
    const bool hit = M<l46::u8>(fa) && M<l46::u32>(va) == v;
    const l46::u32 c = M<l46::u32>(s + 0x1BA4);
    l46::OldThis<void>(l46::L46_B24610, f.ecx, f.edx, st, ty, v);
    f.ok = M<l46::u8>(fa) != 0 && M<l46::u32>(va) == v && M<l46::u32>(s + 0x1BA4) == c + (hit ? 0 : 1);
}
}  // extern "C"
