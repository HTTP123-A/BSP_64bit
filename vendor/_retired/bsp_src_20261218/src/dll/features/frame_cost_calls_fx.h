// frame_cost_calls_fx.h - [frame_cost] calls_p1 bodies (part 1, rows 1-6): effect / model_anim (claude2 frame_cost_1312, 13/12/2026). CHUA THU trong game.
// Included once by frame_cost_calls_core.h (DLL: frame_cost_calls.cpp; offline test: test_fc.cpp).
#pragma once

extern "C" {
using fcc::u8; using fcc::u32; using fcc::M; using fcc::A; using fcc::X87Copy;

// B45360 thiscall MaterialEffect_DispatchEntry(item) ret 4 (self = material effect, item = draw item).
//   kind = item->+10->+198. kind 2 with an override renderer (+138): that one draws the item. kind 6 of a faded item (+C4->+16 set and
//   item +18 below the fade limit D7A24C) draws nothing. Otherwise: an optional notify (+8 set, kind 0), then every pass of the item's
//   pass list (item->+C->+170) whose filter accepts the context word 109019C is drawn by the kind's renderer (+C8 + 4 kind, or +100 for a
//   faded kind 0); without a pass list the item is drawn once. Drawing = B44750 thiscall(renderer, item, pass) (render_core's hook).
// EAX: callers do not read it (no ret_bad.inc row).
inline u32 fcc_b45360_renderer(u32 self, u32 item) {               // B45489 / B45438: re-reads kind and the fade compare
    const u32 kind = M<u32>(M<u32>(item + 0x10) + 0x198);
    return M<float>(0xD7A24C) > M<float>(item + 0x18) && kind == 0 ? M<u32>(self + 0x100) : M<u32>(self + 4 * kind + 0xC8);
}
void __fastcall fcc_b45360(u32 self, u32, u32 item) {
    const u32 obj = M<u32>(item + 0x10);
    const u32 kind = M<u32>(obj + 0x198);
    if (kind == 2 && M<u32>(self + 0x138)) {                         // B45377
        fcc::ExeThis<u32>(0xB44750, M<u32>(self + 0x138), item, 0u);
        return;
    }
    if (M<u8>(M<u32>(self + 0xC4) + 0x16) && M<float>(0xD7A24C) > M<float>(item + 0x18) && kind == 6) return;   // B4538F .. B453AC
    const u32 owner = M<u32>(item + 0xC);
    const u32 list = M<u32>(owner + 0x170);
    if (M<u8>(self + 8) && kind == 0) {                              // B453CB: notify the scene (F8D394 slot C8) with owner's +48 result
        const u32 scene = M<u32>(0xF8D394);
        const u32 slot = M<u32>(scene) + 0xC8;                       // the exe reads the table before the first call, the slot after it
        const u32 r = fcc::VCall<u32>(owner, 0x48, obj, M<u32>(item + 0x1C));
        reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(static_cast<uintptr_t>(M<u32>(slot)))(scene, 0, r);
    }
    if (!list) {                                                     // B45489
        if (const u32 r = fcc_b45360_renderer(self, item)) fcc::ExeThis<u32>(0xB44750, r, item, 0u);
        return;
    }
    for (u32 i = 0; i < M<u32>(list + 0x20); ++i) {                  // B45412
        const u32 head = M<u32>(list + 0x1C);
        u32 node = M<u32>(head);
        if (node == head) fcc::ExeCdecl<void>(0xBF6713);             // the exe's checked-iterator report (empty list)
        const u32 pass = M<u32>(node + 8);
        const u32 slot = M<u32>(pass) + 0xC;
        const u32 word = M<u32>(0x109019C);                          // B7AAE0 BSP_Render_GetOverrideContextWord, inline
        if (!static_cast<u8>(reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(static_cast<uintptr_t>(M<u32>(slot)))(pass, 0, word))) continue;
        if (const u32 r = fcc_b45360_renderer(self, item)) fcc::ExeThis<u32>(0xB44750, r, item, pass);
    }
}
void fcc_check_b45360(fcc::Frame& f) {                               // side effects only through children: the exe code runs once
    f.eax = fcc::OldThis<u32>(fcc::FCC_B45360, f.ecx, f.edx, f.a[0]);
    f.ok = true;
}

// 8663B0 stdcall EffectJob_ExecuteCurrentEvent(job) ret 4: job's slot 28 with (time F87608, word F8760C). EAX = the slot's.
u32 __stdcall fcc_8663b0(u32 job) {
    HITCH_STAGE(K_FX);   // hitch_1412
    return fcc::VCall<u32>(job, 0x28, X87Copy(M<u32>(0xF87608)), M<u32>(0xF8760C));
}
void fcc_check_8663b0(fcc::Frame& f) {
    f.eax = reinterpret_cast<u32(__stdcall*)(u32)>(static_cast<uintptr_t>(fcc_orig[fcc::FCC_8663B0]))(f.a[0]);
    f.ok = true;
}

// AFD7A0 thiscall UpdateNativeParticleRecords(t, dt) ret 8 -> live count. Each record (byte index list +4, records +C of 108h) is
// updated by AFE290(t, owner time +1A0, dt); a dead one is swapped with the last index and the count (+14) drops.
u32 __fastcall fcc_afd7a0(u32 self, u32, u32 t, u32 dt) {
    HITCH_STAGE(K_FX);   // hitch_1412
    for (int i = 0; i < static_cast<int>(M<u32>(self + 0x14)); ++i) {
        const u32 rec = M<u8>(M<u32>(self + 4) + i) * 0x108u + M<u32>(self + 0xC);
        const u32 when = X87Copy(M<u32>(M<u32>(self) + 0x1A0));
        if (static_cast<u8>(fcc::ExeThis<u32>(0xAFE290, rec, X87Copy(t), when, dt))) continue;
        const int last = static_cast<int>(M<u32>(self + 0x14)) - 1;
        if (i != last) {
            const u32 idx = M<u32>(self + 4);
            const u8 a = M<u8>(idx + i), b = M<u8>(idx + last);
            M<u8>(idx + last) = a;
            M<u8>(M<u32>(self + 4) + i) = b;
            --i;
        }
        M<u32>(self + 0x14) -= 1;
    }
    return M<u32>(self + 0x14);
}
void fcc_check_afd7a0(fcc::Frame& f) {
    const int n = static_cast<int>(M<u32>(f.ecx + 0x14));
    f.eax = fcc::OldThis<u32>(fcc::FCC_AFD7A0, f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = static_cast<int>(f.eax) == static_cast<int>(M<u32>(f.ecx + 0x14)) && (n > 0 || static_cast<int>(f.eax) == n);   // the count may also GROW: an update can emit new records (seen in the game 13/12)
}

// 6FDF20 / 6FE530 thiscall M*_IsKindOf(kind) ret 4 -> 1 when kind is one of the class's ids or the object's own (+C4). Callers keep ECX and
// EDX (keepregs.inc): naked, table instead of the compare chain, [ecx + C4] read only when no id matched (as the exe).
const u8 fcc_kinds_6fdf20[0x25] = {1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1};   // 0 1 2 4 1E 20 22 24
const u8 fcc_kinds_6fe530[0x08] = {1, 1, 1, 0, 1, 1, 1, 1};   // 0 1 2 4 5 6 7
__declspec(naked) void fcc_6fdf20() {
    __asm {
        mov eax, dword ptr [esp + 4]
        cmp eax, 24h
        ja own
        cmp byte ptr [fcc_kinds_6fdf20 + eax], 0
        jne yes
    own:
        cmp eax, dword ptr [ecx + 0C4h]
        je yes
        xor eax, eax
        ret 4
    yes:
        mov eax, 1
        ret 4
    }
}
__declspec(naked) void fcc_6fe530() {
    __asm {
        mov eax, dword ptr [esp + 4]
        cmp eax, 7
        ja own
        cmp byte ptr [fcc_kinds_6fe530 + eax], 0
        jne yes
    own:
        cmp eax, dword ptr [ecx + 0C4h]
        je yes
        xor eax, eax
        ret 4
    yes:
        mov eax, 1
        ret 4
    }
}

// B74390 thiscall GeneratedModel_SetLocalBounds(const float* b) ret 4: 4 floats to +8..+14 (x87 copy), flags +138: clear 30h, set 0Bh.
// EAX = the new flags. Callers keep ECX and EDX: naked, the exe's own instructions (x87 copy keeps its SNaN behaviour).
__declspec(naked) void fcc_b74390() {
    __asm {
        mov eax, dword ptr [esp + 4]
        fld dword ptr [eax]
        fstp dword ptr [ecx + 8]
        fld dword ptr [eax + 4]
        fstp dword ptr [ecx + 0Ch]
        fld dword ptr [eax + 8]
        fstp dword ptr [ecx + 10h]
        fld dword ptr [eax + 0Ch]
        fstp dword ptr [ecx + 14h]
        mov eax, dword ptr [ecx + 138h]
        and eax, 0FFFFFFCFh
        or eax, 0Bh
        mov dword ptr [ecx + 138h], eax
        ret 4
    }
}
void fcc_check_b74390(fcc::Frame& f) {
    u32 want[4];
    for (int k = 0; k < 4; ++k) want[k] = X87Copy(M<u32>(f.a[0] + 4 * k));
    const u32 flags = (M<u32>(f.ecx + 0x138) & 0xFFFFFFCFu) | 0xBu;
    f.eax = fcc::OldThis<u32>(fcc::FCC_B74390, f.ecx, f.edx, f.a[0]);
    f.ok = f.eax == flags && M<u32>(f.ecx + 0x138) == flags;
    for (int k = 0; k < 4; ++k) f.ok = f.ok && M<u32>(f.ecx + 8 + 4 * k) == want[k];
}
}  // extern "C"
