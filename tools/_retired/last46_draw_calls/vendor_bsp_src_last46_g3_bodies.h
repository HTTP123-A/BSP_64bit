// Retired 17/12 (lane E, one-path rule) from vendor/bsp_src/src/dll/features/last46_g3.h: BindTexture B24710, BindVertexStream B24840, BindIndexStream B24B00
// bodies + mode-2 checks (and the stream helpers only they used). Rows were:
//     X(L46_B24710, ::game::exe::fn::render::D3D9Renderer_BindTexture, 6, (0x64, 0xA1, 0x00, 0x00, 0x00, 0x00), l46_b24710, 8, 0, l46_check_b24710, "D3D9Renderer_BindTexture") \
//     X(L46_B24840, ::game::exe::fn::render::D3D9Renderer_BindVertexStream, 7, (0x6A, 0xFF, 0x68, 0x18, 0xD0, 0xCB, 0x00), l46_b24840, 8, 0, l46_check_b24840, "D3D9Renderer_BindVertexStream") \
//     X(L46_B24B00, ::game::exe::fn::render::D3D9Renderer_BindIndexStream, 6, (0x64, 0xA1, 0x00, 0x00, 0x00, 0x00), l46_b24b00, 8, 0, l46_check_b24b00, "D3D9Renderer_BindIndexStream") \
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
