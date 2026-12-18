// frame_cost_calls_p3.h - [frame_cost] calls_p3 bodies: render batch rows (claude2 frame_cost2_1312, worker B, 13/12/2026). CHUA THU trong game.
// Included once by frame_cost_calls_core.h (DLL: frame_cost_calls.cpp; offline test: agents\claude2\frame_cost2_1312\partB\test).
// Both rows were lifted bodies behind render_rest's rr32 run_lift (rr::l_b55550 / rr::l_b51df0), every child call through e.call.
#pragma once

extern "C" {
using fcc::u8; using fcc::u16; using fcc::u32; using fcc::M; using fcc::A;

// ---- B55550 thiscall BSP_RenderBatch_ExecuteEntries(a, b) ret 8 (both arguments unused).
// When the scene (F8D394) says ready (slot 2C, al), the draw counter 108FBF4 is cleared and every entry of the batch's list (+C pointers,
// +10 count, both re-read per entry as the exe does) is drawn by its material: entry +4 -> +20 -> +7C, vtable slot 14
// (MaterialEffect_DispatchEntry B45360 for the material effect class, vtable D61A00).
// Chain: when 0xB45360 starts with a jump straight to fcc_b45360 (calls_p1=1 installed it; mode 2 / calls_p1=0 / calls_skip leave something
// else there) the body is called directly, otherwise the slot's address as the exe does (whatever hook is there). Tested once per batch.
// EAX: callers do not read it (not in ret_bad.inc).

// exe registers at the call: ecx = scene, eax = vtable, edx = slot. No stack argument.
__declspec(naked) u32 __fastcall fcc_b55550_ready(u32 /*scene*/, u32) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [eax + 2Ch]
        jmp edx
    }
}
// exe registers at the call: ecx = material, edx = its vtable, eax = slot 14; [esp + 4] = entry (the slot pops it: ret 4)
__declspec(naked) void __fastcall fcc_b55550_draw(u32 /*material*/, u32 /*vtable*/, u32 /*entry*/) {
    __asm {
        mov eax, dword ptr [edx + 14h]
        jmp eax
    }
}
inline bool fcc_b45360_direct() {                                    // E9 at 0xB45360 whose target is this DLL's fcc_b45360
    return M<u8>(0xB45360) == 0xE9 && 0xB45365u + M<u32>(0xB45361) == A(&fcc_b45360);
}
void __fastcall fcc_b55550(u32 self, u32, u32, u32) {
    HITCH_STAGE(K_DRAW);   // hitch_1412
    if (!static_cast<u8>(fcc_b55550_ready(M<u32>(0xF8D394), 0))) return;
    M<u32>(0x108FBF4) = 0;
    const bool direct = fcc_b45360_direct();
    for (int i = 0; i < static_cast<int>(M<u32>(self + 0x10)); ++i) {
        const u32 entry = M<u32>(M<u32>(self + 0xC) + 4 * i);
        const u32 material = M<u32>(M<u32>(M<u32>(entry + 4) + 0x20) + 0x7C);
        const u32 vtable = M<u32>(material);
        if (direct && M<u32>(vtable + 0x14) == 0xB45360u) fcc_b45360(material, vtable, entry);
        else fcc_b55550_draw(material, vtable, entry);
    }
}
void fcc_check_b55550(fcc::Frame& f) {                               // side effects only through children (+ the counter): exe code once
    f.eax = fcc::OldThis<u32>(fcc::FCC_B55550, f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = true;
}

// ---- B51DF0 thiscall BSP_RenderBatch_PrepareSort(mode) ret 4.
// The render command queue (4C11F0 singleton, global F8D440) gives the sort flag of this mode (B1CB30: byte +8 mode +4; it also writes a
// config word into the argument, read by nobody). No flag: nothing. Mode 0: every entry gets a 64-bit key at +20/+24 (below), then the list
// is sorted with RenderEntry_LessUnsignedKey64 (B51B00); other modes sort with RenderEntry_LessSignedMaterialThenFloatDescending (B51AB0).
// Sort = B1DCE0 fastcall(first, end, count, comparator) ret 8 through the exe address ([clean_cpp] draw_sort or render_rest's lifted body).
// key (64 bit) = (((((material +B0 & 3F) << 12) + (sub & FFF)) << 8) + material byte +C0) << 37, plus the low word of _ftol2(entry +14), sub =
// (object +20 -> +34 > 0 and +10 set) ? +10 -> +20 : 0. The exe builds it with _allmul (BF7DF0: x * 100h, then x * (20h << 32)) and _ftol2
// (BF7456, truncation to 64 bit, NaN / out of range = 8000000000000000h) of which it keeps the low word (edx = 0). The first part has a zero low
// word, so: key low = ftol low word, key high = part << 5 (below 2^31, no carry). Integer only: no x87, no xmm register touched.
inline u32 fcc_ftol_low(u32 bits) {                                  // low word of the exe's _ftol2 of a float (bits), truncation toward zero
    const int e = static_cast<int>((bits >> 23) & 0xFFu) - 127;      // NaN / inf: e = 128
    if (e < 0) return 0;                                             // |f| < 1 (and +-0, denormals)
    if (e >= 63) return 0;                                           // |f| >= 2^63, inf, NaN: 8000000000000000h; -2^63 itself: low word 0 too
    const u32 mant = (bits & 0x7FFFFFu) | 0x800000u;
    const u32 mag = e <= 23 ? mant >> (23 - e) : e - 23 < 32 ? mant << (e - 23) : 0u;   // low word of |f| (an integer above 2^23)
    return (bits & 0x80000000u) ? 0u - mag : mag;                    // low word of the two's complement of a negative value
}
inline u32 fcc_b51df0_high(u32 entry) {
    const u32 object = M<u32>(M<u32>(entry + 4) + 0x20);
    const u32 material = M<u32>(object + 0x7C);
    u32 sub = 0;
    if (M<short>(object + 0x34) > 0 && M<u32>(object + 0x10)) sub = M<u32>(M<u32>(object + 0x10) + 0x20);
    return ((((M<u32>(material + 0xB0) & 0x3Fu) << 12) + (sub & 0xFFFu)) * 0x100u + M<u8>(material + 0xC0)) << 5;
}
void __fastcall fcc_b51df0(u32 self, u32, u32 mode) {
    HITCH_STAGE(K_DRAW);   // hitch_1412
    u32 queue = M<u32>(0xF8D440);                                    // 4C11F0 inline while the singleton exists
    if (!queue) {
        ++fcc_fallback[fcc::FCC_B51DF0];
        queue = fcc::ExeCdecl<u32>(0x4C11F0);
    }
    u8 sort = 0;
    u32 config = mode;
    fcc::ExeThis<u32>(0xB1CB30, queue, mode, A(&sort), A(&config));
    if (!sort) return;
    if (mode == 0) {
        for (int i = 0; i < static_cast<int>(M<u32>(self + 0x10)); ++i) {
            const u32 entry = M<u32>(M<u32>(self + 0xC) + 4 * i);
            const u32 high = fcc_b51df0_high(entry);
            const u32 low = fcc_ftol_low(M<u32>(entry + 0x14));
            M<u32>(entry + 0x20) = low;
            M<u32>(entry + 0x24) = high;
        }
    }
    const u32 first = M<u32>(self + 0xC);
    const u32 end = first + 4 * M<u32>(self + 0x10);
    reinterpret_cast<void(__fastcall*)(u32, u32, u32, u32)>(static_cast<uintptr_t>(0xB1DCE0))(
        first, end, static_cast<u32>(static_cast<int>(end - first) >> 2), mode ? 0xB51AB0u : 0xB51B00u);
}
// mode 2: the exe code runs once; for mode 0 with the sort flag set every entry's key (the sort only moves the pointers) must equal the body's
void fcc_check_b51df0(fcc::Frame& f) {
    const u32 mode = f.a[0];
    f.eax = fcc::OldThis<u32>(fcc::FCC_B51DF0, f.ecx, f.edx, mode);
    f.ok = true;
    const u32 queue = M<u32>(0xF8D440);
    if (mode != 0 || !queue || !M<u8>(queue + 4)) return;
    for (int i = 0; i < static_cast<int>(M<u32>(f.ecx + 0x10)); ++i) {
        const u32 entry = M<u32>(M<u32>(f.ecx + 0xC) + 4 * i);
        f.ok = f.ok && M<u32>(entry + 0x20) == fcc_ftol_low(M<u32>(entry + 0x14)) && M<u32>(entry + 0x24) == fcc_b51df0_high(entry);
    }
}
}  // extern "C"
